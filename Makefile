.DEFAULT_GOAL := all
CC ?= cc
FLEX ?= flex
BISON ?= bison
PYTHON ?= python3
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Iinclude -Iruntime -Ibuild
LDLIBS ?= -lm

CORE_OBJS = build/ast.o build/semantic.o build/codegen.o build/ast_dump.o
# Default portable frontend; opt in to original Flex/Bison pipeline with FRONTEND=flex.
FRONTEND ?= portable
ifeq ($(FRONTEND),flex)
FRONT_OBJS = build/parser.tab.o build/lex.yy.o
else
FRONT_OBJS = build/portable_parser.o
endif

.PHONY: all check-tools FORCE check-course-tools clean test test-backend demo help

all: check-tools pixellang

check-tools:
	@command -v $(CC) >/dev/null || { echo 'Missing a C compiler' >&2; exit 1; }
ifeq ($(FRONTEND),flex)
	@command -v $(FLEX) >/dev/null || { echo 'Missing Flex: install flex (e.g. brew install flex)' >&2; exit 1; }
	@command -v $(BISON) >/dev/null || { echo 'Missing Bison: install bison (e.g. brew install bison)' >&2; exit 1; }

endif

check-course-tools: check-tools

build:
	@mkdir -p build

build/parser.tab.c: src/parser.y | build
	$(BISON) -Wall -Wcounterexamples -d -o $@ $<

build/parser.tab.h: build/parser.tab.c
	@test -f $@

build/lex.yy.c: src/lexer.l build/parser.tab.h | build
	$(FLEX) -o $@ $<

build/parser.tab.o: build/parser.tab.c include/ast.h include/parser_api.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/lex.yy.o: build/lex.yy.c build/parser.tab.h include/ast.h include/parser_api.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/%.o: src/%.c include/ast.h include/builtins.h include/semantic.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

pixellang: $(FRONT_OBJS) $(CORE_OBJS) build/main.o FORCE
	$(CC) $(CFLAGS) $(filter %.o,$^) $(LDLIBS) -o $@

FORCE:

build/svg_runtime.o: runtime/svg_runtime.c runtime/svg_runtime.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/backend_fixture: tests/backend_fixture.c $(CORE_OBJS) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/backend_fixture.c $(CORE_OBJS) -o $@

build/backend_negative: tests/backend_negative.c $(CORE_OBJS) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/backend_negative.c $(CORE_OBJS) -o $@

test-backend: build/backend_fixture build/backend_negative build/svg_runtime.o
	./build/backend_negative 2>build/backend_expected_errors.log
	./build/backend_fixture build/backend_generated.c
	$(CC) $(CFLAGS) -Iruntime build/backend_generated.c runtime/svg_runtime.c -lm -o build/backend_generated
	cd build && ./backend_generated
	@grep -q 'transform="scale' build/backend_fixture.svg
	@grep -q 'fill="#' build/backend_fixture.svg
	@grep -q 'while (1)' build/backend_generated.c
	@grep -q 'if (px_t_' build/backend_generated.c
	@test $$(grep -c '<circle ' build/backend_fixture.svg) -eq 2
	@echo 'Native C AST, semantic analysis, code generation and SVG runtime: PASS'

test: all
	$(PYTHON) tests/test_native.py

demo: all
	@set -eu; for name in circle pattern grid flower showcase; do \
		./pixellang "examples/$$name.pxl" -o "build/$$name.c"; \
		$(CC) $(CFLAGS) "build/$$name.c" runtime/svg_runtime.c -Iruntime -lm -o "build/$$name"; \
		(cd build && "./$$name"); \
		echo "Generated build/$$name.svg"; \
	done

clean:
	rm -rf build pixellang

help:
	@printf '%s\n' 'make           Build portable C compiler (FRONTEND=flex for Flex/Bison)' 'make test      Full compiler, runtime and SVG integration tests' 'make test-backend   Check C backend without Flex/Bison' 'make demo      Generate SVG examples' 'make clean     Remove generated files'

.PHONY: test-v2 studio
test-v2: all
	$(PYTHON) tests/test_v2.py
studio: all
	$(PYTHON) -m studio.server
