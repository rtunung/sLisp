# sLisp VM Instruction Set

> **⚠️ Work in Progress** — the instruction set is unstable and may change
> at any time.

## Execution model

The VM is a **stack machine**. Each compiled program unit is a **`Chunk`**:

```
Chunk {
    code:      vector<uint8_t>   ; flat bytecode
    constants: vector<Value*>    ; constant pool referenced by index
}
```

- Instructions are 1 byte for the opcode, plus operands where noted.
- Multi-byte operands are stored **little-endian**, raw and unaligned
  (read via `reinterpret_cast`), e.g. jump offsets are 2-byte signed ints.
- The VM executes one instruction, then increments the instruction pointer,
  then runs a GC check.
- Each function call creates a new `Environment` (child of the closure's
  captured environment) and recursively runs the closure's `Chunk`.
- The result of a `Chunk` is the value left on top of the stack
  (`nil` if the stack is empty).

### Encoding conventions

| Operand  | Size    | Notes |
|----------|---------|-------|
| const id | 1 byte  | Index into the chunk's constant pool |
| jump     | 2 bytes | Signed, little-endian, **relative to the instruction after the jump operand** |
| count    | 1 byte  | Number of arguments (max 255) |

## Instructions

### Stack & constants

#### `PUSH_CONST <const-id:1>`
Pushes the constant at `const-id` onto the stack. 2 bytes total.

#### `PUSH_CONST_LONG <const-id:3>`
Same as `PUSH_CONST` but with a 3-byte constant index, for chunks with more
than 256 constants. 4 bytes total. *(Defined but not yet emitted by the compiler.)*

#### `PUSH_NIL`
Pushes the VM's shared `nil` value. 1 byte.

#### `POP`
Discards the top value of the stack. Errors if the stack is empty. 1 byte.

### Names & environments

#### `LOAD_NAME`
Pops a `Symbol` from the stack, looks it up in the current environment
(following parent links), and pushes the bound value. Errors if the popped
value is not a symbol or the name is unbound. 1 byte.

#### `STORE_NAME`
Pops a `Symbol` and a value (value popped first, i.e. it was pushed first),
and binds the symbol in the **current** environment. Errors if the name is
not a symbol. 1 byte.


### Arithmetic

All arithmetic instructions pop **two** integers (right-hand side popped
first) and push the integer result. All error on non-integer operands.
Division by zero is not guarded.

| Opcode     | Bytes | Operation |
|------------|-------|-----------|
| `PLUS`     | 1     | `lhs + rhs` |
| `MINUS`    | 1     | `lhs - rhs` |
| `MULTIPLY` | 1     | `lhs * rhs` |
| `DIVIDE`   | 1     | `lhs / rhs` |

### Control flow

#### `JUMP <offset:2>`
Unconditionally adds `offset` to the instruction pointer (relative to the
byte following the offset operand). May be negative. 3 bytes.

#### `JUMP_IF_FALSE <offset:2>`
**Peeks** (does not pop) the top of the stack; if it is falsy (`nil` or `#f`),
jumps by `offset`. 3 bytes.

#### `JUMP_IF_TRUE <offset:2>`
Analogous to `JUMP_IF_FALSE`, jumps when the peeked value is truthy. 3 bytes.

### Functions

#### `CLOSURE <num-args:1>`
Pops a `Code` value (a `Chunk` wrapped in a value) and creates a closure
capturing the **current environment**, with `num-args` parameters. Pushes the
closure. Errors if the popped value is not a code object. 2 bytes.

#### `CALL <num-args:1>`
Pops the function value, then `num-args` argument values (first argument
popped last, i.e. pushed first).

- **Native function**: packs the arguments into a vector and invokes the C++
  handler, pushing its return value.
- **Closure**: errors if `num-args` doesn't match the closure's arity.
  Otherwise, creates a new environment whose parent is the closure's captured
  environment, binds the arguments in it (via the closure prologue of
  `STORE_NAME` instructions), and recursively executes the closure's chunk.
  The closure's result is pushed onto the caller's stack.

2 bytes.

## Instruction sizes at a glance

| Opcode           | Size (bytes) | Operands                  |
|------------------|--------------|---------------------------|
| `PUSH_CONST`     | 2            | const id (u8)             |
| `PUSH_CONST_LONG`| 4            | const id (u24, LE)        |
| `PUSH_NIL`       | 1            | —                         |
| `POP`            | 1            | —                         |
| `LOAD_NAME`      | 1            | —                         |
| `STORE_NAME`     | 1            | —                         |
| `PLUS`           | 1            | —                         |
| `MINUS`          | 1            | —                         |
| `MULTIPLY`       | 1            | —                         |
| `DIVIDE`         | 1            | —                         |
| `JUMP`           | 3            | relative offset (i16, LE) |
| `JUMP_IF_FALSE`  | 3            | relative offset (i16, LE) |
| `JUMP_IF_TRUE`   | 3            | relative offset (i16, LE) |
| `CALL`           | 2            | arg count (u8)            |
| `CLOSURE`        | 2            | arg count (u8)            |

## How Lisp maps to bytecode

Examples of what the compiler emits (viewable in the REPL with `:diss`):

```lisp
;; (+ x 1)
PUSH_CONST x
LOAD_NAME
PUSH_CONST 1
PLUS

;; (define f (x) x)
PUSH_CONST <code>        ; inner chunk: PUSH_CONST x; LOAD_NAME
CLOSURE 1
PUSH_CONST f
STORE_NAME
PUSH_NIL                 ; define evaluates to nil

;; (if c a b)
<code for c>
JUMP_IF_FALSE → else
POP
<code for a>
JUMP → end
else:
POP
<code for b>
end:
```

## Garbage collection

The VM runs a mark-and-sweep GC periodically (after a threshold of allocated
objects is exceeded; the threshold changes dynamically depending on the number of object left after the GC step). Roots are:

- every value on the VM stack
- all active environments (one per live call frame)
- the root chunk currently being executed

Marking is transitive: lists → elements, closures → captured environment +
code chunk, environments → bound values + parent, chunks → constants.
Unmarked values, environments and chunks are freed.
