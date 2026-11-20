# Compiler architecture

```text
.pxl source file
    |
    v
Flex lexer: src/lexer.l
    | YYSTYPE tokens, locations
    v
Bison parser: src/parser.y
    | Program* / AST nodes
    |---- optional --ast-dot PATH ----> DOT file ----> Graphviz diagram
    v
Semantic analyzer: src/semantic.c
    | resolved types, stable Symbol and FunctionSymbol IDs
    v
C11 emitter: src/codegen.c
    | complete standalone .c source
    v
C compiler (cc or gcc)
    | links with runtime/svg_runtime.c
    v
Executable: emits SVG file specified by save(...)
    | default run mode only, after successful execution
    v
Separate GTK 3/librsvg viewer: tools/preview.c
```

### Ownership

- The main entry point opens and closes the input stream; `parse_file()` never owns it.
- Every AST node and string is freed by `program_free()`. `Program` holds symbol allocations until after code generation. Scope frames reference those owned symbols but are freed after checking each block.
- The code generator never writes generated C until semantic analysis completes successfully. A staged file is renamed to the chosen `-o` destination only after it has been written and closed.
- All C symbols use generated IDs (`px_v_1`, `px_fn_1`, `px_t_1`) to avoid accidental collisions with names in the user language or the C standard library.
- Function prototypes are emitted before definitions, enabling forward calls.
- Explicit `-o` stops after C generation. Without `-o`, the native runner writes temporary C, invokes GCC/Clang and the generated executable through argument vectors, and preserves the caller's working directory. It resolves the viewer's SVG path from `Program.save_path`. `--no-preview` stops after execution; otherwise the driver waits for the separate viewer. GTK/librsvg are linked only into that viewer. Preview failures return status 3 and preserve the SVG.
- `ast_dot_emit()` traverses the parsed AST through const pointers before semantic analysis. It emits deterministic numbered nodes and labeled edges without changing AST ownership or following symbol links. DOT is a diagnostic side output; it is never an input to semantic analysis or code generation. The CLI stages the DOT file and publishes it only after successful writes and close. Semantic errors can leave a complete syntax-tree export while still rejecting C generation.
- C expression temporaries enforce strict left-to-right evaluation. `&&` and `||` are specially emitted as guarded statement sequences. This is important because arithmetic can fail at runtime.
- Transform blocks map to nested SVG `<g transform="..."> ... </g>` elements. The runtime validates balanced groups and the input geometry.

### Design decisions

- No optimization passes: each expression creates a uniquely named C temporary.
- No implicit numeric promotion, return values, function overloading, array types, text drawing or image tracing.
- Main-program variable names cannot be captured inside function bodies. Arguments and recursive calls are supported.
- A successful `make test-backend` verifies the native C AST, analyzer, code generator, and SVG runtime independently of parser-generator availability, **not** the Flex/Bison compilation. Full validation still requires `make test` with those tools installed.
