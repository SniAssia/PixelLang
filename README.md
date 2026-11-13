# PixelLang — native Flex / Bison / C compiler

A small statically typed drawing language that compiles `.pxl` source into **C11**, which uses the supplied **C SVG runtime** to write `.svg` artwork. It includes the course baseline and three advanced features: **user-defined functions**, **nested rotation/scaling/translation**, and **`rgb(r,g,b)` colors**.

## Toolchain

- A C11 compiler (`cc`, Clang or GCC)
- **GNU Flex** (scanner generator)
- **GNU Bison** (LALR parser generator)
- Python 3 *only for the optional integration test runner* (the actual compiler uses no Python)

macOS with Homebrew:

```sh
brew install flex bison
export PATH="$(brew --prefix flex)/bin:$(brew --prefix bison)/bin:$PATH"
```

Debian / Ubuntu:

```sh
sudo apt-get install build-essential flex bison python3
```

## Build and run

```sh
make check-course-tools
make
mkdir -p build
./pixellang examples/flower.pxl -o build/flower.c
cc -std=c11 -Wall -Wextra -Wpedantic build/flower.c runtime/svg_runtime.c -Iruntime -lm -o build/flower
(cd build && ./flower)
```

The output is `build/flower.svg`. The SVG filename is controlled by the source program's final `save("...")` statement; the `-o` argument names the *generated C file*, not the artwork. The parent directory of the generated C path must already exist.

```sh
make demo          # circle.svg, pattern.svg, grid.svg, flower.svg
make test          # run Python-based integration tests on the native compiler
make test-backend  # exercise C AST/semantic/emitter/runtime without Flex/Bison
make clean
```

## Example

```text
canvas(600, 600);
background(rgb(15, 23, 42));

fn petal(size: int, tone: color) {
    rect(-15, -size, 30, size, tone);
    circle(0, -size, 15, tone);
}

let angle = 0;
while (angle < 360) {
    translate(300, 300) {
        rotate(angle) {
            scale(1.2, 1.0) {
                petal(145, rgb(236, 72, 153));
            }
        }
    }
    angle = angle + 30;
}
circle(300, 300, 48, rgb(250, 204, 21));
save("flower.svg");
```

See `examples/` for other full programs. See `docs/language.md`, `docs/grammar.md`, and `docs/architecture.md` for syntax, type/scoping rules and compiler stages.

## Files

| File | Responsibility |
| --- | --- |
| `src/lexer.l` | Flex tokens, comments, strings, numeric validation, locations |
| `src/parser.y` | Bison grammar, expressions, statement lists and AST actions |
| `include/ast.h`, `src/ast.c` | Owned C abstract syntax tree and free functions |
| `src/semantic.c` | Scoped variables, type checking, function signatures and parameter checks |
| `src/codegen.c` | C11 generation with explicit evaluation order and short-circuit logic |
| `src/main.c` | `./pixellang INPUT -o OUTPUT` CLI with atomic file replacement |
| `runtime/svg_runtime.c` | SVG output, transformations, colors, checked arithmetic, runtime guards |
| `tests/test_native.py` | Full source-to-SVG tests (runs after `make`) |
| `tests/backend_fixture.c` | C AST-to-SVG smoke test independent of scanner/parser tools |

## Diagnostics and safeguards

- Compiler errors: `file:line:column: lexical error`, `syntax error`, or `semantic error`.
- Runtime errors print `PixelLang runtime error: ...` to stderr and exit nonzero.
- Bison owns AST cleanup on parse failure; `program_free()` releases parsed and analyzed ASTs.
- `let` initializers resolve *before* the new variable is inserted into its scope; inner blocks can shadow outer variables.
- All function declarations are top level; function signatures are collected before semantic checking, so forward calls and recursion are accepted. Functions **cannot capture variables** from the main program.
- Evaluation is deterministic, left-to-right; `&&` and `||` short-circuit. Integer division/remainder by zero, overflows, invalid colors/geometry, over-deep recursion, and runaway loops are checked at runtime.
- SVG is accumulated in memory until save and then written. Limit: 64 MiB of SVG text.
- `rotate(degrees)`, `scale(sx, sy)` and `translate(dx, dy)` use standard nested SVG transforms around the current origin (use `translate` before `rotate` to position the local origin).

## Validation status

This package was created in an environment with GCC but **no Flex or Bison and no network access to install them**. The native C AST, semantic analyzer, code generator and SVG runtime **were compiled with GCC and verified using `make test-backend`**. The Flex `.l` and Bison `.y` files are included and integrated in the Makefile, but **the end-to-end Flex/Bison build and `make test` have not been executed here**. Run `make && make test && make demo` on a machine with Flex/Bison before considering the course assignment fully verified.

No Python-based compiler fallback is included: the CLI and compiler implementation are C; Flex and Bison are required by `make`.
