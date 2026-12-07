# Builtins & Language Reference

> **⚠️ Work in Progress** — everything here is subject to change without notice.

sLisp has two kinds of built-in bindings:

- **Special forms** — keywords recognized by the compiler (`define`, `lambda`, `if`, ...)
- **Native functions** — regular functions implemented in C++, registered into the
  global environment at VM startup

## Literals & syntax

| Syntax          | Meaning                                        |
|-----------------|------------------------------------------------|
| `42`, `-7`      | Integer literal (64-bit signed)                |
| `"text"`        | String literal                                 |
| `#t` / `#f`     | Boolean true / false                           |
| `name`          | Symbol                                         |
| `(expr ...)`    | List / function call                           |
| `'expr`         | Shorthand for `(quote expr)`                   |

Values of type `nil` exist internally (returned by `define`, `println`, etc.)
but have no literal syntax.

## Special forms

### `define`

```lisp
(define name value)
(define name (param ...) body)
```

Binds `name` in the current environment to `value`, or — with the 3-argument
function form — creates a closure from the parameter list and body.
The form itself evaluates to `nil`.

### `lambda`

```lisp
(lambda (param ...) body)
```

Creates a closure capturing the current environment. The body is a single
expression. Arguments are bound by name in a new child environment.

### `if`

```lisp
(if condition then-expr)
(if condition then-expr else-expr)
```

Evaluates `condition`, then exactly one branch. Without an `else` branch,
a falsy condition yields `nil`.

### `do`

```lisp
(do expr1 expr2 expr3 ...)
```

Evaluates each expression in order and returns the value of the last one.

### `and` / `or`

```lisp
(and a b c ...)   ; short-circuits to #f on the first falsy value
(or a b c ...)    ; short-circuits to the first truthy value
```

Both return the deciding operand's value (not a boolean). Special cases: `(and)` → `#t`,
`(or)` → `#f`.

### `quote`

```lisp
(quote expr)
'expr
```

Returns `expr` as a data value (lists, symbols, literals) without evaluating it.

### Arithmetic: `+` `-` `*` `/`

Variadic integer arithmetic compiled to dedicated opcodes:

```lisp
(+ 1 2 3)     ; => 6
(- 10 3)      ; => 7
(- 5)         ; => -5   (unary minus)
(* 2 3 4)     ; => 24
(/ 10 2)      ; => 5    (integer division)
```

Edge cases: `(+)` → `0`, `(*)` → `1`, `(-)` and `(/)` with too few arguments
are compile errors. Division by zero is not guarded against.

## Native functions

### Comparison & boolean logic

| Function            | Arity      | Description |
|---------------------|------------|-------------|
| `eq?`               | ≥ 2        | Tests equality for simple values (integers, string, boolean) and tests reference equality for complex Values types (list and closures) |
| `not`               | 1          | `#t` if the argument is falsy, otherwise `#f` |
| `<` `>` `<=` `>=` `=` | ≥ 1      | Variadic integer comparison; true only if the relation holds for every adjacent pair |

Falsy values: `nil` and `#f`. Everything else is truthy.

### List operations

| Function  | Arity | Description |
|-----------|-------|-------------|
| `car`     | 1     | First element of a non-empty list |
| `cdr`     | 1     | New list without the first element (errors on empty list) |
| `cons`    | 2     | `(cons x lst)` returns a **new** list with `x` prepended to `lst` |
| `list`    | any   | Builds a list from all arguments |
| `nth`     | 2     | `(nth i lst)` — element at index `i` (0-based, bounds-checked) |
| `append`  | any   | Concatenates all list arguments into a new list |

### I/O

| Function  | Arity | Description |
|-----------|-------|-------------|
| `println` | any   | Prints all arguments concatenated (no separator) followed by a newline; strings print without quotes. Returns `nil` |
| `readln`  | 0     | Reads one line from stdin, returns it as a string |

### Debug

| Function | Arity | Description |
|----------|-------|-------------|
| `diss`   | 1     | Disassembles a closure's bytecode and prints it; returns `nil` |

