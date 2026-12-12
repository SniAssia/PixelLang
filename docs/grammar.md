# Grammar overview (PixelLang 2)

See `src/parser.y` for the alternative Bison grammar and `src/portable_parser.c` for the portable native implementation.

```ebnf
program = "canvas" "(" expr "," expr ")" ";" ["background" "(" expr ")" ";"] {statement | function | record} "save" "(" string ")" ";" ;
function = ("fn" | "function") identifier "(" [parameters] ")" [":" identifier] block ;
record = "struct" identifier "{" { identifier ":" identifier ";" } "}" ;
parameters = identifier ":" identifier { "," identifier ":" identifier } ;
block = "{" {statement} "}" ;
statement = "let" identifier "=" expr ";"
          | identifier "=" expr ";"
          | identifier "[" expr "]" "=" expr ";"
          | identifier "." identifier "=" expr ";"
          | identifier "(" [arguments] ")" (";" | block)
          | "if" "(" expr ")" block ["else" block]
          | "while" "(" expr ")" block
          | "for" "(" "let" identifier "=" expr ";" expr ";" identifier "=" expr ")" block
          | "return" expr ";" | block ;
arguments = expr { "," expr } ;
```

Expressions include scalar literals, variables, calls, nonempty homogeneous array literals, index and field postfixes, parentheses, unary operators and binary operators. Precedence (highest first): postfix index/field, unary `-`/`!`, `* / %`, `+ -`, comparison, equality, `&&`, `||`. Built-in and user function calls use the same argument grammar; the semantic pass checks signatures and group usage. Color names are reserved literals. The original Flex/Bison frontend recognizes the legacy drawing/transform/RGB tokens explicitly.
