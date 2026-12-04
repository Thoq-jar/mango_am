# Your first program in Mango Assembly

## Structure

Pretty simple:

```asm
opcode source, destination
```

The destination must be a register or `null`.

## Comments

A comment is denoted with a `#`, e.g.,

```asm
# hello!
```

## Opcodes / instructions

(in this context, an `i` suffix means immediate)

| Opcode | What                                       |
| ------ | ------------------------------------------ |
| li     | Load into register                         |
| add    | Add two numbers                            |
| addi   | Add a number and register                  |
| sub    | Subtract two numbers                       |
| subi   | Subtract a number and register             |
| mul    | Multiply two numbers                       |
| muli   | Multiply a number and register             |
| div    | Divide two numbers                         |
| divi   | Divide a number and register               |
| outc   | Print a number as if it were an ascii char |
| outn   | Print a number                             |
| halt   | Exit with given code                       |

## Registers

There are **17** 32-bit general purpose registers for you to work with.

| Register | ID   |
| -------- | ---- |
| %ra      | 0    |
| %rb      | 1    |
| %rc      | 2    |
| %rd      | 3    |
| %re      | 4    |
| %rf      | 5    |
| %rg      | 6    |
| %rh      | 7    |
| %ri      | 8    |
| %rj      | 9    |
| %rk      | 10   |
| %rl      | 11   |
| %rm      | 12   |
| %rn      | 13   |
| %ro      | 14   |
| %rp      | 15   |
| %rq      | 16   |
| null     | 0x00 |

(`null` inserts the value `0`, it is used for operands an instruction ignores).

Registers are referenced with a `%`.

## First program

Let's make a program that prints `69` to the terminal with addition!

First we need to load the number `34` into a register (let's use `ra`)

```asm
li 34, %ra
```

and now let's compute 69 by adding 35 to `ra`:

```asm
addi 35, %ra
```

and print:

```asm
outn null, %ra
```

Bwoah!! Here's an example of how `null` is used, since `outn` only reads the register in the second operand, it takes `null` as the first.

And you should see `69` in terminal.

### Taking it further

You may notice that it doesn't print a newline, if you wanted to add one you would do it as follows.

Declare the line feed (newline) char:

```asm
li 10, %rb
```

print the newline char after the number, using `outc` since it is a char:

```asm
outc null, %rb
```

> [!NOTE]
> On Windows, it uses CR+LF (Carrige Return + Line Feed)
> You will need to also declare `li 13, %rc` and print it **before** the line feed: `outc null, %rc`

### Full program

#### Without newline

```asm
li 34, %ra
addi 35, %ra
outn null, %ra
```

#### With newline

```asm
li 34, %ra
li 10, %rb

addi 35, %ra

outn null, %ra
outc null, %rb
```

##### For Windows

```asm
li 34, %ra
li 10, %rb
li 13, %rc

addi 35, %ra

outn null, %ra
outc null, %rc
outc null, %rb
```

## Labels

no.

If for SOME reason you want to use this for more than "oh, thats cool" feel free to make a compiler.

If I get board, I might just do it.
