# PixelLang 2 language reference

## Program layout and types

Every program starts with `canvas(width, height);` (positive ints up to 16384), optionally `background(color);`, and finishes with `save("art.svg");`. No statements after save. Drawing coordinates are integers unless documented as numeric. Numeric means int or float; expressions require matching types for arithmetic. The compiler produces C11 linked to the SVG runtime.

Types: `int` (signed 32-bit), `float` (double), `bool`, `color`, `string`, `point`, `int_array`, `float_array`, `bool_array`, `color_array`, `string_array`, `point_array`, and user-defined record types. Variables use `let name = expression;` (type inferred and fixed). Assignment is `name = expression;`. Lexical scopes in braces; shadowing allowed, duplicate names in one scope rejected. Functions do not capture main variables.

Literals: `123`, `2.5`, `true`, `false`, `"hello"` (no escape sequences; Unicode text supported), `[1, 2, 3]` (nonempty homogeneous array). Colors: BLACK WHITE RED GREEN BLUE YELLOW CYAN MAGENTA ORANGE PURPLE PINK GRAY, or `rgb(r,g,b)` (integer channels 0–255). Do not use hex color literals. Operators: `+ - * /` matching numeric types, `%` ints, `< <= > >=` matching numeric, `== !=` same scalar type, `&& || !` bool, unary `-`. Short-circuit logical operators; left-to-right expression evaluation. Strings support equality, inequality and `len` (UTF-8 byte count), not concatenation. `let a = [1, 2, 3]; a[1] = 9; let n = len(a);` Array indexes are zero-based, bounds checked. Arrays are fixed-size shared mutable references; arrays of user-defined records and multidimensional arrays are not supported.

## Drawing built-ins

- `circle(x, y, radius, color);`
- `rect(x, y, width, height, color);`
- `line(x1, y1, x2, y2, color);`
- `ellipse(x, y, rx, ry, color);`
- `triangle(x1, y1, x2, y2, x3, y3, color);`
- `polygon([x1,y1,x2,y2,x3,y3,...], color);` filled, flat int array, at least three points.
- `polyline([x1,y1,x2,y2,...], color);` open stroked path, at least two points.
- `path("M10 10 L30 40 C... Z", color);` arbitrary SVG path data, filled using nonzero winding; string is escaped. Provide valid SVG path commands.
- `bezier(x1,y1,cx1,cy1,cx2,cy2,x2,y2,color);` open cubic Bézier curve.
- `arc(x, y, radius, startDegrees, endDegrees, color);` angles numeric; nonzero sweep strictly less than 360 degrees.
- `text("Hello", x, y, fontSize, color);` SVG sans-serif, x/y baseline, positive integer size.
- `image("data:image/png;base64,...", x,y,width,height);` embedded PNG/JPEG data URI only; no file reads or remote URLs. Manual local embedding, not an external image API.

## Groups and transformations

Group statements use braces, no trailing semicolon. All draw commands inside are affected by the group. Groups may nest. `return` cannot occur inside a drawing group (to ensure SVG groups close).

- `translate(dx,dy) { ... }` int offsets.
- `rotate(degrees) { ... }` int angle.
- `scale(sx,sy) { ... }` positive numeric factors.
- `opacity(alpha) { ... }` numeric 0–1.
- `stroke(color,width) { ... }` positive numeric width; overrides line/curve color and adds border to filled shapes.
- `gradient(color1,color2,angle) { ... }` linear gradient fill, angle in degrees (numeric).
- `shadow(dx,dy,blur,color) { ... }` numeric offsets/blur, blur 0–100.
- `move(xFrom,yFrom,xTo,yTo,seconds) { ... }` repeat translation animation; numeric args, positive seconds <=3600.
- `spin(angleFrom,angleTo,seconds) { ... }` repeat rotation animation; numeric args.

Example:
```pxl
canvas(240,240);
background(WHITE);
translate(120,120) {
    rotate(35) {
        gradient(BLUE, CYAN, 45) {
            stroke(BLACK, 2) { ellipse(0,0,65,35,BLUE); }
        }
    }
}
save("art.svg");
```

## Control flow and functions

```pxl
canvas(300, 200);
fn height(i: int): int {
    return 100 + to_int(20.0 * sin(to_float(i)));
}
fn dot(x: int, y: int, c: color) { circle(x, y, 8, c); }
for (let i = 0; i < 8; i = i + 1) {
    if (i % 2 == 0) { dot(20+i*35, height(i), RED); }
    else { dot(20+i*35, height(i), BLUE); }
}
let j = 0;
while (j < 3) { rect(j*20,170,15,10,GRAY); j = j + 1; }
save("wave.svg");
```

Functions declared at top level may be called before declaration; typed parameters; optional `: type` after parameter list; `return expression;` required on every statically provable path in a value-returning function. No overloading. `function` alias for `fn`. Void calls are statements; value calls are expressions. `if (bool) { ... } else { ... }` with optional else; `while (bool) { ... }`; `for (let i = expr; bool; i = expr) { ... }`. The for initializer and step use exactly these forms. Comments `//` or `/* */`.

## Math, conversions, records

`sin(number)`, `cos(number)` use radians and return float. `sqrt(number)`, `pow(number, number)` return float (finite results required). `abs(int)` -> int. `to_int(number)` truncates toward zero and checks bounds. `to_float(number)` -> float. `seed(int);` sets deterministic pseudo-random state; `random(lo, hi)` returns int inclusive. `len(array_or_string)` -> int. `point(x,y)` -> built-in point with int fields `.x` and `.y`.

```pxl
canvas(200,200);
struct Dot { center: point; radius: int; tone: color; }
let d = Dot(point(50,60), 12, RED);
d.radius = 20;
circle(d.center.x,d.center.y,d.radius,d.tone);
let xs = [20,50,80];
for (let i = 0; i < len(xs); i = i + 1) { circle(xs[i],150,5,BLUE); }
save("dots.svg");
```

Structures are named top-level record declarations with ordered fields and positional constructors. Built-in and earlier record types can be field types. Single-level field assignment `d.radius = 20;` is supported. Nested field reads work. Record values are copied (array fields remain shared). No recursive structures, user-defined record arrays, nested field assignment, or field access via string names.

## Runtime and export

Loop iterations limited to 2 million, function depth 512, group depth 2048, SVG size 64 MiB, total allocated array storage 32 MiB per process. Runtime checks integer overflow, division by zero, invalid RGB and dimensions. Studio enforces tighter file/time/memory limits. Browser preview and SVG exports preserve SMIL animations; PNG/PDF exports are static and CairoSVG may not reproduce all SVG filter effects. Studio always writes its output to a temporary `art.svg`, irrespective of the save filename. The standalone compiler uses the requested path.
