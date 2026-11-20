.DEFAULT_GOAL := all
CC ?= cc
FLEX ?= flex
# Source files are noninteractive; avoid Flex's isatty(fileno(...)) probe.
FLEXFLAGS ?= --never-interactive
BISON ?= bison
PYTHON ?= python3
PKG_CONFIG ?= pkg-config
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Iinclude -Iruntime -Ibuild
LDLIBS ?= -lm

CORE_OBJS = build/ast.o build/semantic.o build/codegen.o
FRONT_OBJS = build/parser.tab.o build/lex.yy.o

.PHONY: all check-tools check-course-tools clean test test-backend preview test-preview demo help

all: check-tools pixellang

# GUI packages are queried only when explicitly building the separate viewer.
preview: all build/pixellang-preview

build/pixellang-preview: tools/preview.c | build
	@$(PKG_CONFIG) --exists gtk+-3.0 'librsvg-2.0 >= 2.52' || { echo 'Native preview needs pkg-config, GTK 3 and librsvg >= 2.52 development packages' >&2; exit 1; }
	$(CC) $(CFLAGS) $$($(PKG_CONFIG) --cflags gtk+-3.0 librsvg-2.0) $< $$($(PKG_CONFIG) --libs gtk+-3.0 librsvg-2.0) -lm -o $@

test-preview: preview
	$(PYTHON) tests/preview_checks.py

check-tools:
	@command -v $(CC) >/dev/null || { echo 'Missing a C compiler' >&2; exit 1; }
	@command -v $(FLEX) >/dev/null || { echo 'Missing Flex: install flex (e.g. brew install flex)' >&2; exit 1; }
	@command -v $(BISON) >/dev/null || { echo 'Missing Bison: install bison (e.g. brew install bison)' >&2; exit 1; }

check-course-tools: check-tools

build:
	@mkdir -p build

build/parser.tab.c: src/parser.y | build
	$(BISON) -Wall -Wcounterexamples -d -o $@ $<

build/parser.tab.h: build/parser.tab.c
	@test -f $@

build/lex.yy.c: src/lexer.l build/parser.tab.h | build
	$(FLEX) $(FLEXFLAGS) -o $@ $<

build/parser.tab.o: build/parser.tab.c include/ast.h include/parser_api.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/lex.yy.o: build/lex.yy.c build/parser.tab.h include/ast.h include/parser_api.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/%.o: src/%.c include/ast.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/ast_dot.o build/main.o: include/ast_dot.h
build/runner.o build/main.o: include/runner.h
build/runner.o: include/codegen.h
build/main.o build/runner.o build/paths.o: include/paths.h

pixellang: $(FRONT_OBJS) $(CORE_OBJS) build/ast_dot.o build/paths.o build/runner.o build/main.o
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@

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
	$(PYTHON) -m unittest discover -s tests -p 'test_*.py' -v

demo: all
	@set -eu; for name in circle pattern grid flower; do \
		./pixellang "examples/$$name.pxl" -o "build/$$name.c"; \
		$(CC) $(CFLAGS) "build/$$name.c" runtime/svg_runtime.c -Iruntime -lm -o "build/$$name"; \
		(cd build && "./$$name"); \
		echo "Generated build/$$name.svg"; \
	done

clean:
	rm -rf build pixellang

help:
	@printf '%s\n' 'make           Build headless Flex+Bison+C compiler' 'make preview   Build compiler and native GTK/librsvg viewer' 'make test      Full compiler, runtime and SVG integration tests' 'make test-preview   Verify native preview (Xvfb and xdotool for GUI checks)' 'make test-backend   Check C backend without Flex/Bison' 'make demo      Generate SVG examples' 'make clean     Remove generated files'
