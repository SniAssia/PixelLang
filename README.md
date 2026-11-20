# PixelLang — native Flex / Bison / C compiler

A small statically typed drawing language that compiles `.pxl` source into **C11**, which uses the supplied **C SVG runtime** to write `.svg` artwork. It includes the course baseline and three advanced features: **user-defined functions**, **nested rotation/scaling/translation**, and **`rgb(r,g,b)` colors**.

## Toolchain

- A C11 compiler (`cc`, Clang or GCC)
- **GNU Flex** (scanner generator)
- **GNU Bison** (LALR parser generator)
- Python 3 *only for the optional integration test runner* (compiler, execution driver and preview are native C)
- For the separate preview viewer: GTK 3 and librsvg >= 2.52 development packages, plus `pkg-config`

macOS with Homebrew:

```sh
brew install flex bison
export PATH="$(brew --prefix flex)/bin:$(brew --prefix bison)/bin:$PATH"
```

Debian / Ubuntu:

```sh
sudo apt-get update
sudo apt-get install build-essential flex bison python3
```

## Build and run

For submission and the normal desktop workflow, **`make preview` is the primary build command**. It builds both PixelLang and its dedicated native artwork viewer. In WSL Ubuntu:

```sh
sudo apt-get install pkg-config libgtk-3-dev librsvg2-dev
make preview
./pixellang examples/flower.pxl
```

The default command generates C, compiles it with GCC (or Clang if GCC is unavailable), executes the generated program, saves its SVG, and opens **PixelLang Preview**. Resize the window to fit the artwork; close it or press Escape to finish. The viewer uses GTK 3 and librsvg directly, with no Python GUI or rendering dependency. WSL needs a working WSLg display; native Windows process launching is not implemented.

`make` deliberately remains the compiler-only build for headless use. It does not build the viewer; use `--no-preview` to execute without one, or `-o OUTPUT.c` to generate C only. No GUI packages are needed:

```sh
make
./pixellang examples/flower.pxl --no-preview
```

Both run modes execute the generated program in the current working directory. `save("flower.svg")` therefore writes `./flower.svg`, regardless of the source filename or its directory. Absolute save paths remain absolute, and relative subdirectories must already exist. The actual `Program.save_path` determines the viewer's input. Generated C and the executable use a private temporary directory (`TMPDIR`, or `/tmp`) and are removed after execution; SVG artwork is retained.

Use `CC=clang ./pixellang examples/flower.pxl --no-preview` to select a compiler. `CC` is a single executable name or path, not a shell command such as `ccache gcc`. Compilation always includes `-std=c11 -O2 -Wall -Wextra -Wpedantic`. Compilation, execution and preview use argument vectors through POSIX process APIs, without constructing shell commands. Resource lookup uses the compiler executable's directory, so retain `runtime/` and `build/pixellang-preview` beside that directory when moving a build.

An explicit `-o` preserves the original C-only workflow: it never executes or opens a preview. `-o` and `--no-preview` cannot be combined. For example:

```sh
make check-course-tools
make
mkdir -p build
./pixellang examples/flower.pxl -o build/flower.c
cc -std=c11 -O2 -Wall -Wextra -Wpedantic build/flower.c runtime/svg_runtime.c -Iruntime -lm -o build/flower
(cd build && ./flower)
```

In this explicit C-only example, the separate executable runs from `build/`, so the artwork is `build/flower.svg`. The SVG filename is controlled by the source program's final `save("...")` statement; the `-o` argument names the *generated C file*, not the artwork. The parent directory of the generated C path must already exist.

Exit status is `0` for success, `1` for frontend/C-generation/native-compilation/execution failures, `2` for invalid arguments, and `3` when artwork was generated but preview failed. The preview launches only after successful execution. If the viewer is missing, the display is unavailable, or rendering fails, the CLI reports a preview failure and the saved SVG path; it preserves the SVG and suggests `--no-preview`. The command waits until the viewer closes. Existing runtime diagnostics and validation remain active.

During native compilation, execution, and preview, SIGINT and SIGTERM are consumed synchronously by the driver. It forwards the interruption to its owned child process group, allows up to two seconds for termination, then force-stops that group if needed. The leader is reaped before temporary C, executable and directory cleanup. Interruption returns `130` for SIGINT or `143` for SIGTERM; final SVG output is retained. SIGKILL cannot be intercepted, so forcibly killing the driver that way can leave temporary files.

Before publishing C or DOT, the CLI rejects conflicting input, C, DOT and SVG destinations. Checks account for relative/absolute spellings, `.`/`..`, existing hardlinks, symlinks, and a dangling final symlink to a new output. C-only `-o` commands also validate the declared SVG destination against those protected paths. These checks assume paths are not concurrently changed by another process.

```sh
make demo          # circle.svg, pattern.svg, grid.svg, flower.svg
make test          # run Python-based integration tests on the native compiler
make test-backend  # exercise C AST/semantic/emitter/runtime without Flex/Bison
make preview       # build compiler plus the separate native viewer
make test-preview  # optional native viewer tests
make clean
```

### Clean verification in WSL Linux

Run these commands in a WSL Ubuntu terminal after installing the packages above and changing to the repository directory. A checkout on Windows is accessible through `/mnt/c/...`; use Linux Flex, Bison, GCC and Make for the entire build.

```sh
flex --version
bison --version
gcc --version
make --version
python3 --version

make check-course-tools CC=gcc
make clean
make CC=gcc CFLAGS='-std=c11 -O2 -Wall -Wextra -Wpedantic -Werror=implicit-function-declaration'
make test CC=gcc
make test-backend CC=gcc
make demo CC=gcc
```

Run each command after the previous one succeeds. In particular, finish `make clean` before starting a build. Cleaning removes the compiler executable and `build/`, so the next build regenerates the scanner and parser from `src/lexer.l` and `src/parser.y` using the installed tools.

The Makefile uses Flex's `--never-interactive` option because the CLI reads source files. Flex would otherwise probe terminal input with `isatty(fileno(...))`. `fileno` is a POSIX interface whose declaration may be hidden in strict ISO C11 mode. Disabling the unnecessary probe removes that dependency without suppressing diagnostics or adding platform-specific declarations. See the [Flex explanation](https://westes.github.io/flex/manual/Why-do-flex-scanners-call-fileno-if-it-is-not-ANSI-compatible_003f.html). Override `FLEX` to select another installed Flex executable; changing `FLEXFLAGS` requires regenerating the scanner with `make clean` followed by `make`.

The compiler, demo-generated C and backend-generated C are built with `-Wall -Wextra -Wpedantic` by default. The Python integration suite also compiles generated C with those warnings enabled. The extra `-Werror=implicit-function-declaration` in the clean-build check turns a missing function declaration into a failure. Bison can still report the existing unused precedence declarations for `ELSE` and `IF_WITHOUT_ELSE`.

`make`, `make test` and `make test-backend` do not query or link GTK/librsvg. For optional viewer verification, install `xvfb` and `xdotool`, then run `make test-preview`. Its Xvfb check exercises the default CLI, inspects actual window pixels before and after resizing, and closes the window; other checks verify malformed SVG handling and SVG preservation when no display is available. Python drives these tests only; the program, viewer, and pixel probe are native C.

## Optional AST visualization

Use `--ast-dot PATH` to inspect the syntax tree built by Flex and Bison:

```sh
make
./pixellang examples/pattern.pxl --ast-dot build/pattern.dot -o build/pattern.c
```

The compiler writes DOT directly. Graphviz is needed only to render the diagram; on WSL Ubuntu, install it separately with `sudo apt-get install graphviz`. It is not required to build PixelLang or export DOT.

```sh
dot -Tsvg build/pattern.dot -o build/pattern-ast.svg
cc -std=c11 -O2 -Wall -Wextra -Wpedantic -Iruntime \
  build/pattern.c runtime/svg_runtime.c -lm -o build/pattern
(cd build && ./pattern)
```

Open `build/pattern-ast.svg` to inspect the AST and `build/pattern.svg` to inspect the resulting artwork. The pipeline is source → Flex/Bison → AST → semantic analysis → generated C → runtime → artwork. DOT export branches from the AST immediately after parsing; semantic analysis continues to consume that same in-memory tree.

Nodes show syntax kinds, names, values and available source locations as `@line:column`. Labeled edges show operand roles, statement order, argument order and control-flow branches. For `2 + 3 * 4`, the right child of `binary +` is `binary *`. Parentheses and punctuation are represented by the resulting tree structure. The export includes functions, parameters, calls, RGB expressions and transforms. It does not include inferred types or resolved symbol links, since semantic analysis has not run yet. Locations absent from the AST, such as the save statement's position, are omitted.

Compilation without `--ast-dot` follows the normal path and creates no DOT output. With the flag, a parsed program can produce DOT even if semantic analysis subsequently rejects it; the compiler still exits nonzero and preserves any existing C destination. A lexical or syntax error preserves any existing DOT destination. DOT writes use a staging file, and an export error stops compilation before C generation. The AST destination must differ from both the source and C destination. DOT and C are published independently; a later compilation failure does not roll back an already exported AST.

`make test` checks AST structure and unchanged C/artwork output with export enabled. When `dot` is on `PATH`, it also renders DOT and inspects the SVG diagram; otherwise that optional rendering test is reported as skipped.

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
| `include/ast_dot.h`, `src/ast_dot.c` | Optional read-only syntax-tree export as Graphviz DOT |
| `src/semantic.c` | Scoped variables, type checking, function signatures and parameter checks |
| `src/codegen.c` | C11 generation with explicit evaluation order and short-circuit logic |
| `src/main.c` | `./pixellang INPUT -o OUTPUT` CLI with atomic file replacement |
| `include/runner.h`, `src/runner.c` | Native C compilation/execution and optional viewer launch |
| `tools/preview.c` | Separate native GTK 3/librsvg SVG viewer |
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

Verification uses WSL Ubuntu with Flex 2.6.4, Bison 3.8.2, GCC 13.3.0, GNU Make 4.3 and Python 3.12.3. The headless suite has 56 tests, including twelve native execution-driver tests; the optional Graphviz rendering test requires `dot` on PATH. Separate native viewer checks use GTK 3.24.41 and librsvg 2.58.0, including actual Xvfb window pixels, resizing, closing, and unavailable-display errors. Re-run the commands above after changes; these checks do not cover every platform or possible input.

No Python-based compiler fallback is included: the CLI and compiler implementation are C; Flex and Bison are required by `make`.
