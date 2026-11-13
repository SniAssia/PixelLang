# PixelLang language reference

## Program form

A `.pxl` program begins with exactly one `canvas(width, height);` declaration (width and height have `int` type), optionally followed immediately by one `background(color);`, then top-level statements and function definitions, and ends with one `save("art.svg");`. Nothing can appear after `save`.

The language has four expression types: `int` (signed 32-bit), `float` (double), `bool`, and `color` (packed RGB color). `let` infers the variable's immutable *type*, not its value; assignments can change its value but must match the original type. Scope is lexical, one scope per braced block. Shadowing an outer variable is allowed; redeclaring the same name in one scope is rejected. The initializer of `let` is evaluated before the new binding becomes visible.

### Literals and expressions

- Integers: `0`, `15`, `900`; floats: `0.5`, `1.25`.
- Booleans: `true`, `false`.
- Palette: `BLACK`, `WHITE`, `RED`, `GREEN`, `BLUE`, `YELLOW`, `CYAN`, `MAGENTA`, `ORANGE`, `PURPLE`, `PINK`, `GRAY`.
- Dynamic colors: `rgb(20, 180, 255)`; arguments must be `int`, each channel from 0 to 255 at runtime.
- Binary numeric operators: `+`, `-`, `*`, `/` (both same numeric type); remainder `%` (integers only).
- Comparisons: `<`, `<=`, `>`, `>=` (matching numeric operands); `==`, `!=` (matching types); logical `&&`, `||` (boolean); unary `-` (numeric) and `!` (boolean).
- Logical operators short-circuit. All other expression operands are evaluated left-to-right.
- Implicit conversions between int, float, bool and color are **not** allowed in expressions. Exception: `scale()` accepts either int or float factors and passes them as C doubles.

### Drawing

| Expression / Statement | Meaning |
| --- | --- |
| `canvas(width, height);` | Initialize canvas, strictly positive integer dimensions |
| `background(color);` | Fill whole canvas before any drawing |
| `circle(x, y, radius, color);` | Filled circle, positive radius |
| `rect(x, y, width, height, color);` | Filled rectangle, positive width and height |
| `line(x1, y1, x2, y2, color);` | Straight line with colored stroke |
| `save("filename.svg");` | Write final SVG file |
| `translate(x, y) { ... }` | Move origin for enclosed drawing statements |
| `rotate(degrees) { ... }` | Rotate around current origin in the nested SVG coordinate system |
| `scale(xfactor, yfactor) { ... }` | Scale enclosed drawings (strictly positive numeric factors) |

Drawing positions, dimensions and rotation angles are integers. Color arguments are `color`. Nested transform blocks are permitted. Transformation statements do not end in a semicolon.

### Functions

```text
fn star(x: int, tone: color) {
    circle(x, 40, 12, tone);
}
star(50, rgb(255, 100, 10));
```

`function` is a synonym for `fn`. Functions have typed parameters and **no return value**. They can call functions declared later, including recursively. Names and signatures must be distinct; duplicate declarations are rejected. They are top-level only, with their own local variable scopes and no capture of main-program variables.

### Control flow

```text
let x = 0;
while (x < 5) {
    if (x % 2 == 0) { circle(x * 20 + 10, 50, 8, RED); }
    else { circle(x * 20 + 10, 50, 8, BLUE); }
    x = x + 1;
}
```

Conditions require `bool`. Braces are mandatory. `else` is optional. Braced blocks have their own variable scopes. Comments start with `//` or are enclosed in `/* ... */`; string literals are only used for the save path and do not support escape sequences.

## Safety limitations

- Integers outside 0 to 2,147,483,647 are rejected lexically. Negative integers are parsed with unary `-`. Calculations are checked for signed overflow at runtime.
- No automatic image input, image tracing, imported photos, arbitrary Bezier curves, arrays, return values or dynamically typed values.
- Function calls are guarded at depth 512; loops are guarded at 2,000,000 iterations across the program.
- SVG content is capped at 64 MiB.
