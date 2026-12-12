# PixelLang 2 · Programmable Graphics Studio

A statically typed, graphics-oriented domain-specific language and native C source-to-source compiler. This is an extension of the original PixelLang project: its AST, scope/type analysis, C11 code generation, SVG runtime, original examples and tests are retained and extended.

**Three ways to create:** write `.pxl` code; describe an image in natural language; reconstruct an uploaded raster image into editable PixelLang code. All three paths use the native compiler. Only the approved AI text-to-code and image-to-code capabilities contact an external API (OpenAI Responses, text and vision). Local OpenCV contour tracing is offline; no icon, data or image-generation APIs are used.

## 1. Quick start (macOS or Linux)

Open a terminal in the extracted folder. You need a C compiler (`cc`/Clang/GCC), Make, and Python 3.10+ (3.11 or 3.12 recommended for package compatibility).

```bash
make
make test
make test-backend
make demo
```

The default uses a portable C lexer/parser. The extended original Flex/Bison files remain available as an alternative; select `make FRONTEND=flex` after installing Flex and Bison (on macOS `brew install flex bison`, then ensure Homebrew's versions are on PATH). The Flex/Bison path could not be built in the delivery environment; the portable frontend was exercised by tests. The same native AST, semantic checker, generator and runtime are used by both paths.

On macOS, if `cc` is missing, run `xcode-select --install`. For PDF/PNG exports CairoSVG may need the Cairo system library: `brew install cairo` (on Debian/Ubuntu `sudo apt install libcairo2`).

### Run the browser Studio

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r studio/requirements.txt
python -m studio.server
```

Open **http://127.0.0.1:8000**. Choose an example or type your own source, click Run, inspect tokens/typed AST/generated C, and export your drawing. Live compilation is optional. If a port is busy, set `PIXELLANG_PORT=8080` before starting the server. Run `python tests/test_v2.py` after installing Studio dependencies.

### Enable the two AI features

An OpenAI API key with billing/model access is needed for both AI modes. Obtain it from https://platform.openai.com/api-keys. Keep the key private; never place it in browser JavaScript, commit it, or paste it into `.pxl` files.

```bash
# macOS/Linux: type the key into your local terminal only.
export OPENAI_API_KEY='YOUR_OWN_API_KEY'
# Optional: select a text-and-image-capable model available to your account.
export PIXELLANG_MODEL='gpt-4.1-mini'
python -m studio.server
```

The default model is configurable. API usage is billed separately from ChatGPT subscriptions. The server sends user text and (in AI reconstruction mode) the resized uploaded image and local tracing draft. It requests PixelLang source, compiles/runs it, and retries up to twice using compiler diagnostics when needed. Live calls were not tested without credentials; mocked text and image requests exercise the retry pipeline. API reference: https://developers.openai.com/api/docs/guides/images-vision and https://developers.openai.com/api/reference/resources/responses/methods/create.

**Offline reconstruction works without a key:** upload a PNG/JPEG/WebP and choose Trace locally. Color quantization, contour detection, polygon approximation and simple shape recognition produce code with editable coordinates and colors. Increase the palette/detail for more complex artwork. AI mode may infer higher-level loops or functions, but this is not guaranteed. Neither method uniquely recovers an original drawing program or hidden geometry. Simple flat illustrations and logos are the intended starting point; photos are approximate.

## 2. Example program

```pxl
canvas(400, 300);
background(rgb(18, 25, 40));
fn radius(i: int): int { return 12 + i * 3; }
for (let i = 0; i < 8; i = i + 1) {
    gradient(CYAN, BLUE, 45) {
        circle(35 + i * 45, 150, radius(i), BLUE);
    }
}
text("PixelLang 2", 20, 35, 24, WHITE);
save("art.svg");
```

Run directly from the terminal:

```bash
./pixellang examples/showcase.pxl -o build/showcase.c --ast
cc -std=c11 build/showcase.c runtime/svg_runtime.c -Iruntime -lm -o build/showcase
(cd build && ./showcase)
```

Open `build/showcase.svg` in a browser. For the complete syntax, see [language reference](docs/language.md).

## 3. Architecture

```text
Manual code ───────────────────────┐
Text prompt ─ OpenAI text ─────────┤
Uploaded image ─ OpenCV / AI vision┘
                 │
        Editable PixelLang source
                 │
       Lexer and parser (C or Flex/Bison)
                 │
       AST → static semantic analysis
                 │
       Generic builtin signatures + C code generation
                 │
        System C compiler + SVG runtime
                 │
          SVG preview / export
```

| File | Responsibility |
|---|---|
| `src/portable_parser.c` | Portable scanner and recursive-descent parser |
| `src/lexer.l`, `src/parser.y` | Alternative Flex/Bison frontend |
| `src/ast.c`, `include/ast.h` | AST structures and constructors |
| `include/builtins.h` | Central registry of built-in signatures, return types and runtime names |
| `src/semantic.c` | Lexical scope, types, function/record resolution, argument and return checks |
| `src/codegen.c` | C11 lowering, temporaries and evaluation order |
| `src/ast_dump.c` | Native typed AST inspector |
| `runtime/svg_runtime.c` | Graphics primitives, styles, animation, checked arithmetic and arrays |
| `studio/engine.py` | Local compiler/execution bridge and lexical preview |
| `studio/vision.py` | Offline computer vision reconstruction |
| `studio/ai.py` | Text and vision API, compiler-guided retry |
| `studio/server.py` | Local HTTP routes, SVG/PNG/PDF exports |
| `studio/static/` | Browser interface, editor and preview |

## 4. Scope and limitations

- New primitives: ellipse, triangle, polygon, polyline, arbitrary paths, cubic Bézier, arcs, text, embedded raster image. Styles: opacity, stroke, linear gradients and drop shadows. Animation: repeated translation and rotation in SVG.
- Programming: `for`, typed return values, mathematical functions, seeded randomness, conversions, string literals, fixed-size homogeneous arrays, point and user-defined structures, field access and assignment. No nested arrays or custom-record arrays; no recursive records; no arbitrary string operations; no returning from drawing groups.
- Studio token display is a lexical preview rather than a native token dump; typed AST is produced by the compiler itself. PNG/PDF are static CairoSVG exports; effects such as drop shadows may differ from browser rendering. SVG retains animation.
- The editor executes user/AI-generated DSL only, with native type checking, escaped XML, no arbitrary C injection, temporary files, restricted child environment, loop/recursion/time/file limits. This is a **local prototype**, not a hardened public sandbox. Do not expose it through a public tunnel or deploy it for arbitrary untrusted users without OS/container isolation, authentication, quotas and security review.
- API credentials and external dependencies are not bundled. No real remote API success is claimed. Both AI capabilities use a single provider and are separate user actions.

## 5. Tests and development

`make test` runs the original 11 native integration cases; `make test-backend` runs original direct AST fixtures and five semantic negatives. `python tests/test_v2.py` covers new language functionality, local reconstruction, API mocks and HTTP/export routes. See [verification notes](docs/verification.md) for delivery test results and remaining limitations.
