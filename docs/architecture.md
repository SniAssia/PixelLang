# PixelLang 2 architecture

The original native C compiler pipeline remains the core. The portable frontend and the alternative Flex/Bison grammar construct the shared AST. Semantic analysis attaches types, symbols, function signatures and built-in descriptors. The registry in `include/builtins.h` decouples generic calls from most grammar/code generation changes. Built-in drawing instructions are checked by signature; groups have block scope. Typed records lower to C structs, arrays to checked runtime storage. C generation uses temporaries to preserve evaluation order and retains the original loop and recursive-call guards.

Studio's local FastAPI backend receives source text (never raw C), calls the compiler in a temporary directory, invokes the host C compiler, then runs the executable with sanitized environment and bounded resources. The SVG is shown as an image, not injected as active markup. The native runtime fixes output to `art.svg` in Studio mode. The inspector displays a lightweight token preview, actual typed AST, generated C and diagnostics. This is not a public-hosting sandbox.

Text-to-code uses the OpenAI Responses API with the language reference as instructions. Image-to-code uses OpenCV/Pillow to quantize colors and detect contours, then emits editable primitives; the optional vision request combines that trace and the resized raster as inputs. Both AI modes validate output via native compilation and allow up to two repairs. No other external API is integrated.

SVG is the native output. Browser SVG supports SMIL rotation/translation; CairoSVG optionally provides static PNG/PDF exports. All code is editable before or after reconstruction. API calls are opt-in and the manual compiler and local tracer remain usable offline.
