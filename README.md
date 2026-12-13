# PixelLang

PixelLang is a statically typed language for drawing with code. Its compiler translates a `.pxl` program into C11. Running that C program with the bundled graphics runtime produces an SVG you can open in a browser. PixelLang Studio adds a local browser editor, a compiler inspector, and tools for turning a sketch or text description into editable PixelLang source.

![PixelLang showcase with a ringed planet above mountains and a seeded star field](previews/showcase.svg)

The [showcase program](examples/showcase.pxl) uses a typed record for each star, a gradient for the planet, and a `spin` block to animate its satellite.

## Build and render the examples

From the repository root, use a Linux, macOS, or Ubuntu WSL shell with GNU Make and a C11 compiler (`cc`, GCC, or Clang). The default frontend is written in C. Rebuild the checked-in native artifacts for your machine on the first build.

```sh
make -B
make demo
```

Open `build/showcase.svg` in a browser. The demo also writes `circle.svg`, `pattern.svg`, `grid.svg`, and `flower.svg` in `build/`. Each drawing has a matching source file in [examples/](examples/).

## Compile one drawing

The smallest example draws a red circle at the center of a 400 × 400 canvas. [Source](examples/circle.pxl)

```pxl
canvas(400, 400);
circle(200, 200, 50, RED);
save("circle.svg");
```

```sh
./pixellang examples/circle.pxl -o build/circle.c --ast
cc -std=c11 build/circle.c runtime/svg_runtime.c -Iruntime -lm -o build/circle
(cd build && ./circle)
```

The first command type-checks the program and writes the generated C to the required `-o` path. The optional `--ast` flag prints the typed abstract syntax tree. The second command links the drawing with the SVG runtime. The last command runs it from `build/`, so `save("circle.svg")` writes `build/circle.svg`.

For a larger example, [flower.pxl](examples/flower.pxl) defines one petal and draws it repeatedly inside nested transformations. The [language reference](docs/language.md) covers functions, loops, arrays, records, drawing primitives, styles, and animation.

## Run PixelLang Studio

With the compiler built, create a Python 3.10+ environment in the repository root. PNG and PDF export also require the Cairo system library (`libcairo2` on Ubuntu or `cairo` on Homebrew).

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install -r studio/requirements.txt
make studio
```

Open [PixelLang Studio](http://127.0.0.1:8000), choose an example, edit the source, and select **Run program**. The inspector shows diagnostics, a token preview, the typed AST, and generated C. Download the source as `.pxl`, export an animated drawing as SVG, or choose PNG or PDF for a static copy. To use another port, start the server with `PIXELLANG_PORT=8080 make studio`.

**Local image tracing** works offline. Choose **Image to code**, upload a PNG, JPEG, or WebP (up to 8 MiB), and select **Trace locally**. Adjust **Palette** and **Detail** to change how the tracer approximates the image with editable shapes.

### Optional Gemini features

**Text to code** sends your description to Google Gemini. **AI refine / reconstruct** sends the resized image and a draft from the local tracer. Studio compiles and runs the generated source and can request up to two corrections using diagnostics.

Install the optional SDK in the activated environment and set `GEMINI_API_KEY` in the shell that starts Studio. This Bash example prompts for the key without displaying it or putting it in shell history.

```bash
python -m pip install google-genai
read -rsp 'Gemini API key: ' GEMINI_API_KEY
echo
export GEMINI_API_KEY
make studio
```

Studio defaults to `gemini-3.1-flash-lite`. Set `PIXELLANG_GEMINI_MODEL` before startup to select another model available to your account. Manual editing and local tracing work without an API key.

## Compiler and tests

The portable parser and the alternative Flex/Bison frontend build the same AST. Semantic analysis resolves names and types before the backend emits C. To build the alternative frontend, install Flex and Bison and run `make FRONTEND=flex`.

| Location | What to look for |
| --- | --- |
| [src/](src/) | Portable parser, Flex/Bison sources, AST, semantic checks, and C generation |
| [include/builtins.h](include/builtins.h) | Signatures for drawing commands, groups, and built-in functions |
| [runtime/](runtime/) | SVG rendering and runtime checks used by generated programs |
| [studio/](studio/) | Browser UI, local compilation service, image tracing, and Gemini integration |
| [tests/](tests/) | Compiler integration tests, direct backend fixtures, and Studio tests |

| Command | Coverage |
| --- | --- |
| `make test` | Uses Python 3 to compile sample programs, inspect SVG output, and check diagnostics |
| `make test-backend` | Constructs ASTs in C and checks semantic errors, generated code, and rendered output |
| `make test-v2` | Exercises extended syntax, tracing, mocked AI calls, and HTTP export routes. Run in the Studio environment with Cairo installed. |

See the [grammar overview](docs/grammar.md) for syntax and precedence, or the [language reference](docs/language.md) for built-in signatures and runtime limits.
