# sLisp

> **⚠️ Work in Progress**
> This project is heavily WIP. Nothing is final, everything can change:
> syntax, semantics, the VM instruction set, builtins, file layout, you name it.
> Don't build anything on top of it yet.

sLisp is a small Scheme-like Lisp implemented in C++23. It uses a
compile-to-bytecode pipeline:

```
source string → Lexer → Parser (AST) → Compiler (bytecode Chunk) → VM (stack interpreter)
```

## Features

- **Lisp syntax** with s-expression lists, symbols, strings, integers and booleans (`#t` / `#f`)
- **Special forms**: `define`, `lambda`, `if`, `do`, `and`, `or`, `quote` (`'` sugar), and variadic `+`, `-`, `*`, `/`
- **First-class functions and closures** with lexical scoping
- **Bytecode VM**: a stack machine operating on `Chunk`s (bytecode + constant pool)
- **Mark-and-sweep garbage collector** for values, environments and code chunks
- **Interactive REPL** with evaluation, AST inspection and disassembly modes
- **Test suite** built with Catch2

## Building

Requires CMake (≥ 4.0) and a C++23-capable compiler (GCC or Clang).
Catch2 is fetched automatically via `FetchContent`.

```sh
cmake -S . -B build
cmake --build build
```

This produces two binaries:

- `build/sLisp` — the interactive REPL
- `build/sLispTests` — the Catch2 test suite

To build with AddressSanitizer:

```sh
cmake -S . -B build -DUSE_ASAN=ON
```

## Running

Start the REPL:

```sh
./build/sLisp
```

```
> (define add (x y) (+ x y))
> (add 1 2)
3
> (println "hello, " (add 40 2))
hello,  42
> :q
```

### REPL modes

| Command  | Description                                             |
|----------|---------------------------------------------------------|
| `:eval`  | Evaluation mode (default): compile and run expressions  |
| `:ast`   | Parse input and print the resulting AST                 |
| `:diss`  | Compile input and print the disassembled bytecode       |
| `:q`     | Quit the REPL                                           |

## Language tour

```lisp
;; bindings
(define x 41)
(define y (+ x 1))

;; functions and closures
(define add (a b) (+ a b))
(define double
  (lambda (c) (* c 2))

;; conditionals
(if (> x 0) "positive" "non-positive")

;; short-circuit boolean logic
(and #t #f #t)   ; => #f
(or #f 42)       ; => 42

;; lists
(list 1 2 3)
(car (list 1 2 3))   ; => 1
(cdr (list 1 2 3))   ; => (2 3)

;; quoting
'(1 2 three "four")
```

## Documentation

- [Builtins & Language Reference](docs/BUILTINS.md) — all special forms and native functions
- [VM Instruction Set](docs/ISA.md) — the bytecode format and every opcode

## Project layout

```
src/
  parser/     lexer, parser, AST
  compiler/   AST → bytecode compiler
  vm/
    runtime/  values, environments, chunks, GC, opcodes
    builtin/  native functions (base, io, debug)
    tools/    disassembler
  main.cpp    REPL
tests/        Catch2 test suite
docs/         reference documentation
```

