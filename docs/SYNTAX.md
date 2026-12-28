# The 2500 A.D. 68000 assembly language

This describes the source language of `M68K.EXE` 4.05a, the way the program reads it. It comes from the decompiled source in `src/m68k/`. No manual was used.

Every example block was assembled with the original `M68K.EXE`. The left side is what its listing shows for the line, the right side is the source. A `+` marks lines that a macro produced and `***` marks an error message. A number in brackets is the depth of the conditional.

## Contents

1. [Lines](#1-lines)
2. [Comments](#2-comments)
3. [Labels](#3-labels)
4. [Numbers and strings](#4-numbers-and-strings)
5. [Expressions](#5-expressions)
6. [Symbols with a value](#6-symbols-with-a-value)
7. [Data](#7-data)
8. [Address and alignment](#8-address-and-alignment)
9. [Sections](#9-sections)
10. [Sharing symbols between files](#10-sharing-symbols-between-files)
11. [Conditional assembly](#11-conditional-assembly)
12. [Macros](#12-macros)
13. [Files and modules](#13-files-and-modules)
14. [Addressing modes](#14-addressing-modes)
15. [Instructions](#15-instructions)
16. [Listing directives](#16-listing-directives)
17. [Switches](#17-switches)
18. [All directives](#18-all-directives)
19. [All instructions](#19-all-instructions)
20. [Error messages](#20-error-messages)
21. [Command lines](#21-command-lines)
22. [Traps](#22-traps)

## 1. Lines

A line has up to four fields, with blanks or tabs between them:

```text
label   operation   operands   comment
```

- A name in column 1 is a label. A name further in needs a colon to be one.
- Operations are instructions, directives, macros and section names. They are looked up in that order. `MACFIRST ON` puts macros first.
- Instructions, directives and registers can be in upper or lower case. **Labels, macro names and section names are case sensitive.**
- A directive can have a dot in front. An instruction can't.
- Operands have no blanks in them, because a blank ends the field. `SPACES ON` changes that.
- Lines should end with CR LF. Sources with only LF work until they use `MODULE` (see [Traps](#22-traps)).

```m68k
3200                    | start   move.w  d0,d1
4E71                    |   inner: NOP
4E71                    |         nop
01 02                   |         .dc.b   1,2
0003                    | .dc.w   3
                        |         .nop
*** ILLEGAL MNEMONIC
                        |   outer nop
*** ILLEGAL MNEMONIC
```

## 2. Comments

A line is a comment when its first character that isn't blank is `*` or `;`.

After the operands a comment needs a blank or a `;` in front of it. After a blank it can be any text, but a comma as its first character continues the operands. An instruction without operands works the same way.

```m68k
                        | * A comment
                        | ; Another comment
                        |         ; Also a comment
                        |         * This too
3200                    |         move.w  d0,d1   ; copy
3200                    |         move.w  d0,d1   copy
3200                    |         move.w  d0,d1;copy
01                      |         dc.b    1       * one
01                      |         dc.b    1       ,2
4E71                    |         nop             ; nothing
```

A `*` directly after an operand multiplies. Anything else after a blank is silently taken as a comment, also when it was meant as part of the operand:

```m68k
00                      |         dc.b    1*one
*** UNDEFINED SYMBOL
01                      |         dc.b    1 2
0002                    |         dc.w    2 + 3
```

`COMMENT` skips a whole block. The first character after it is the end mark, and everything is skipped up to and including the line that has the mark in it again.

```m68k
                        |         comment !
                        |         nothing here is assembled
                        |         move.w  nonsense
                        |         this line is skipped too ! nop
4E71                    |         nop
```

## 3. Labels

A label starts with a letter, `_` or `$`. After that nearly any character is accepted, such as digits, `_`, `$` and `.`. The first 32 characters count. A `?` at the start or the end makes the label local (below).

```m68k
4E71                    | _a$b    nop
4E71                    | a.b     nop
                        | 0000 0001               | Name    equ     1
*** ILLEGAL LABEL 1ST CHARACTER
0000 0002               | name    equ     2
00 02                   |         dc.b    Name,name
*** UNDEFINED SYMBOL
4E71                    | 9bad    nop
*** ILLEGAL LABEL 1ST CHARACTER
0000 0003               | abcdefghijklmnopqrstuvwxyz_1234567   equ 3
03                      |         dc.b    abcdefghijklmnopqrstuvwxyz_12345
```

A label can sit on a line of its own. The assembler then goes to an even address first (see [Address and alignment](#8-address-and-alignment)).

Names of instructions work as labels. Names of registers don't, although the definition gives no error:

```m68k
4E71                    | move    nop
60FC                    |         bra     move
0000 0005               | d0      equ     5
4344                    |         dc.w    d0
*** SYNTAX ERROR
```

### Local labels

A label that starts or ends with `?` is local. It is known between two normal labels, so the same name can be used again after the next one. It can start with a digit.

```m68k
4E71                    | one     nop
51C8 FFFE               | loop?   dbra    d0,loop?
6000 0002               |         bra     1?
4E71                    | 1?      nop
4E71                    | two     nop
51C9 FFFE               | loop?   dbra    d1,loop?
4E71                    | three   nop
6000 0000               |         bra     loop?
*** UNDEFINED SYMBOL
```

Every normal label ends the range, and so does a name defined with `EQU`. Symbols made with `SET`, `VAR` and `DEFL` don't, and neither does a section name.

```m68k
4E71                    | one     nop
4E71                    | a?      nop
0000 0001               | count   set     1
60FC                    |         bra     a?
0000 0002               | size    equ     2
6000 0000               |         bra     a?
*** UNDEFINED SYMBOL
```

`LLCHAR` picks another character. Without it `$` in a name has no special meaning, so sources that use `loop$` need `LLCHAR $`.

```m68k
                        |         llchar  $
4E71                    | one     nop
51C8 FFFE               | loop$   dbra    d0,loop$
4E71                    | two     nop
51C9 FFFE               | loop$   dbra    d1,loop$
```

**`LLCHAR` belongs at the top of the source.** The character isn't reset for the second pass, so labels with it that come before the line are normal ones in the first pass and local ones in the second:

```m68k
4E71                    | one     nop
4E71                    | loop$   nop
*** LABEL WAS NOT DEFINED ON PASS 1. (MIGHT CAUSE OTHER ERRORS)
                        |         llchar  $
4E71                    | two     nop
```

With `$`, `%` or `@` as the character, a local label that starts with it is read as a number where it is used. `1$` works and `$1` doesn't:

```m68k
                        |         llchar  $
4E71                    | one     nop
4E71                    | $1      nop
0001                    |         dc.w    $1
4E71                    | 1$      nop
0006                    |         dc.w    1$
```

## 4. Numbers and strings

| Base | In front | Behind |
|---|---|---|
| 16 | `$` | `H` |
| 10 | | `D` |
| 8 | `@` | `O` or `Q` |
| 2 | `%` | `B` |

```m68k
000A 000A               |         dc.w    10,10d
001F 001F 00FF          |         dc.w    $1f,1fh,0ffh
0005 0005               |         dc.w    %101,101b
000F 000F 000F          |         dc.w    @17,17o,17q
```

There is no `0x`, and `_` can't separate digits.

**A hexadecimal number with `H` doesn't need a digit in front.** So `abh` is the number AB. A symbol with such a name can be defined, but using it is an error. `LEADZERO ON` makes the leading digit necessary, and then the symbol works.

```m68k
00AB                    |         dc.w    abh
0000 0003               | fch     equ     3
0003                    |         dc.w    fch
                        |         leadzero on
0003 00FC               |         dc.w    fch,0fch
```

`RADIX` sets the base of numbers without a mark. It takes 2, 8, 10, 16 or the letters `B`, `O`, `Q`, `D` and `H`. Nothing means 10. In base 16 the suffixes `B` and `D` are digits.

```m68k
                        |         radix   16
0010 001F 010D 101B     |         dc.w    10,1f,10d,101b
                        |         radix   b
0005                    |         dc.w    101
                        |         radix
000A                    |         dc.w    10
```

Strings stand in `'` or `"`. To have a quote in a string, use the other kind around it. Where a number is expected the characters are packed, with the last one as the low byte. A string with more characters than fit is an error.

```m68k
74 65 78 74 69 74 27... |         dc.b    'text',"it's",'say "hi"'
69 74 27 73             |         dc.b    'it''s'
0041 4142               |         dc.w    'A','AB'
4142 4344 0041 4243     |         dc.l    'ABCD','ABC'
103C 0061               |         move.b  #'a',d0
62 E1                   |         dc.b    'a'+1,'a'+80h
                        |         dc.b    ''
                        |         dc.b    'open
*** SYNTAX ERROR
```

A doubled quote is no quote in the string. `'it''s'` is read as the two strings `'it'` and `'s'`.

`SQUOTE ON` lets a string in `'` stay open. It then runs to the end of the line, so nothing can follow it. The code for doubled quotes is there too, but it doesn't work in data. A doubled `"` then counts as one more character.

```m68k
                        |         squote  on
61                      |         dc.b    'a
69 74                   |         dc.b    'it''s'
*** UNDEFINED SYMBOL
69 74 22 73             |         dc.b    "it""s"
13FC 0030 612C 6430     |         move.b  #'a,d0
*** # TOO LARGE
```

`TWOCHAR ON` gives five strings of two letters a meaning of their own. `NL` is 0.

```m68k
                        |         twochar on
0D 0A 09 20 00          |         dc.b    'cr','lf','ht','sp','nl'
0D 61 62                |         dc.b    'CR','ab'
```

`MASK and,or` changes the characters of all strings that follow. Each one is ANDed with the first value and ORed with the second.

```m68k
                        |         mask    0ffh,80h
E1 E2 E3                |         dc.b    'abc'
                        |         mask    0dfh,0
41 42 43                |         dc.b    'abc'
```

`FLOAT` and `DOUBLE` take numbers such as `1.5`, `-2` and `1e3`. **Anything else gives random bytes and no error.**

## 5. Expressions

Values have 80 bits inside, with a sign. The size of the operand is checked at the end.

| Rank | Operators |
|---|---|
| highest | unary `+` `-` `~` `!` `\` `.NOT.` `>` `.HIGH.` `<` `.LOW.` |
| 6 | `**` (power) |
| 5 | `*` `/` `.MOD.` `.SHL.` `.SHR.` |
| 4 | `+` `-` |
| 3 | `&` `.AND.` |
| 2 | `^` `.OR.` `.XOR.` |
| 1 | `=` `.EQ.` `>` `.GT.` `<` `.LT.` `.UGT.` `.ULT.` |

Operators of the same rank go from left to right, and the power operator does too.

```m68k
000E 0014               |         dc.w    2+3*4,(2+3)*4
0005                    |         dc.w    10-3-2
0008 0200               |         dc.w    2**3,2**3**2
0002                    |         dc.w    17.mod.5
0010 0010               |         dc.w    1.shl.4,256.shr.4
0002 0002               |         dc.w    6&3,6.and.3
0007 0007               |         dc.w    6^3,6.or.3
0005                    |         dc.w    6.xor.3
0003                    |         dc.w    1.or.2.and.3
```

`^` is OR here and not exclusive or. There are no `|`, `<<`, `>>`, `<=`, `>=`, `<>` and `%` operators.

True is -1 and false is 0. The unsigned comparisons are `.UGT.` and `.ULT.`.

```m68k
FFFF FFFF 0000          |         dc.w    5=5,5>3,5<3
FFFF                    |         dc.w    1+2.eq.3
0000 FFFF               |         dc.w    -1.gt.1,-1.ugt.1
```

All of `~`, `!`, `\` and `.NOT.` turn over every bit. `>` or `.HIGH.` is the second byte of a value and `<` or `.LOW.` the lowest one.

```m68k
FFFE FFFE FFFE FFFE     |         dc.w    ~1,!1,\1,.not.1
0012 0034               |         dc.w    >1234h,<1234h
0012 0034               |         dc.w    .high.1234h,.low.1234h
F9 05                   |         dc.b    -(3+4),--5
```

The address of the current line is `*` or `$`.

```m68k address
000000  4E71            |         nop
000002  0002 0002       |         dc.w    *,$
000006  000A            |         dc.w    *+4
000008  0002            |         dc.w    here-*
00000A  4E71            | here    nop
```

Only parentheses group. An expression that starts with a parenthesis needs care in an operand, because it can be taken for an address register (see [Addressing modes](#14-addressing-modes)). `[` is known to the program, but gives an error in this version:

```m68k
0000                    |         dc.w    [2+3]
*** UNDEFINED SYMBOL
0000                    |         dc.w    [2+3]*4
*** UNDEFINED SYMBOL
```

Division only works for positive values. A negative dividend gives the right value with a false error, and a negative divisor always gives 0. `.SHR.` of a negative value has the same false error.

```m68k
0003                    |         dc.w    7/2
FFFD                    |         dc.w    -6/2
*** # TOO LARGE
0000                    |         dc.w    5/-2
0006                    |         dc.w    6/0
*** ATTEMPTED DIVISION BY 0
```

An address minus an address of the same section is a plain number. Other arithmetic on addresses is allowed and counts from the start of the section, which the linker then adds once.

```m68k
4E71                    | one     nop
4E71                    | two     nop
0002                    |         dc.w    two-one
0000 0004               |         dc.l    two+2
```

## 6. Symbols with a value

| Directive | Meaning |
|---|---|
| `EQU`, `EQUAL`, `=` | Fixed value |
| `SET`, `VAR`, `DEFL` | Value that can be changed later |

```m68k
0000 0005               | size    equ     5
0000 0002               | half    =       2
0000 0001               | count   set     1
0000 0002               | count   set     count+1
05 02 02                |         dc.b    size,half,count
0000 0006               | size    equ     6
*** MULTIPLE DEFINED SYMBOL
0000 0006               |         equ     3
*** MISSING LABEL
```

A symbol can be used before its line. An `EQU` that refers to a later symbol gets an error, and everything that uses it sees 0. So only one step forward is possible.

```m68k
0004                    |         dc.w    first
0000                    |         dc.w    second
0000 0004               | second  equ     first
*** LABEL VALUE CHANGED BETWEEN PASSES
0000 0004               | first   equ     4
0000                    |         dc.w    second
```

`name ASK text` prints the text during the first pass and reads one character. The symbol gets that character minus `0`, so it is meant for a digit. Answers can also follow the file names on the command line.

## 7. Data

| Directives | Data |
|---|---|
| `DC.B` `DB` `DEFB` `FCB` `BYTE` `STRING` | Bytes and strings |
| `DC.W` `DW` `DEFW` `FDB` `WORD` | 2 bytes each |
| `DC.L` `DL` `LONG` `LWORD` `LONGW` | 4 bytes each |
| `FLOAT` | 4 byte IEEE number |
| `DOUBLE` | 8 byte IEEE number |
| `ASCII` | The rest of the line, up to a `\|` |
| `FCC` | Text between two equal characters |
| `DATE` | Date and time of the run as text, then 0 |

`DC` always needs its size.

```m68k
01 74 77 6F 03          |         dc.b    1,'two',3
0001 0002 0003          |         dc.w    1, 2, 3
0000 0001 FFFF FFFF     |         dc.l    1,-1
00                      |         dc.b
0000                    |         dc.w
                        |         dc      1
*** ILLEGAL MNEMONIC
3FC0 0000 C000 0000...  |         float   1.5,-2,1e3
3FF8 0000 0000 0000     |         double  1.5
48 65 6C 6C 6F 2C 20... |         ascii   Hello, world | not this
73 6C 61 73 68          |         fcc     /slash/
```

Bytes take values from -128 to 255, and words from -32768 to 65535. A value that doesn't fit is an error. `LONGCHK OFF` drops the check for 4 byte values.

```m68k
80 FF                   |         dc.b    -128,255
00                      |         dc.b    256
*** # TOO LARGE
7FFF                    |         dc.w    -32769
*** # TOO LARGE
0000 0000               |         dc.l    4294967296
                        |         longchk off
0000 0000               |         dc.l    4294967296
01 02                   |         dc.b    1,2,
*** SYNTAX ERROR
```

These make room:

| Directives | Room |
|---|---|
| `DS` `DEFS` `RMB` | Bytes, nothing is written to the object file |
| `DS.B` `DCB.B` `BLKB` | Bytes |
| `DS.W` `DCB.W` `BLKW` | Words |
| `DS.L` `DCB.L` `BLKL` | Longs |

The last three groups fill the room. The value comes after the count and is 0 without one, so `DS.W 4` and `DCB.W 4` are the same directive. The listing doesn't show these bytes.

```m68k address
000000                  |         ds      3
000003                  |         ds.b    1
000004                  |         ds.w    2
000008                  |         dcb.b   4,0ffh
00000C                  |         blkl    1,12345678h
000010  4E71            |         nop
```

## 8. Address and alignment

`ORG` (or `ORIGIN`) sets the address inside the current section. It can't have a label.

```m68k address
000000  4E71            |         nop
000100                  |         org     100h
000100  4E71            |         nop
000200                  | here    org     200h
*** A LABEL IS ILLEGAL ON THIS INSTRUCTION
```

The assembler puts a 0 byte in front of a line when it has to start at an even address. The listing shows a `^` for it. This happens for:

- All instructions
- Words, longs and `FLOAT`, `DOUBLE`, `DS.W`, `DS.L` and their other names, unless `EVEN OFF` is in effect
- A label on a line of its own, whatever follows it and also after `EVEN OFF`

```m68k address
000000  01              |         dc.b    1
000002  4E71            | good    nop
000004  01              |         dc.b    1
000006                  | text
000006  02              |         dc.b    2
000007  03              |         dc.b    3
000008  0002 0006       |         dc.w    good,text
```

`DS` never aligns. A label in front of a macro call isn't aligned either, even when the macro starts with an instruction, so it can point to the byte before it:

```m68k address
                        | back    macro
                        |         rts
                        |         endm
000000  01              |         dc.b    1
000001                  | quit    back
000002  4E75            +         rts
000004                  +         endm
000004  0001            |         dc.w    quit
```

Bytes and words with the switch off:

```m68k address
                        |         even    off
000000  01              |         dc.b    1
000001  0002            |         dc.w    2
000004  4E71            |         nop
```

**`EVEN` alone is an error here, it is a switch.** To align by hand, use one of `I_ALIGN`, `L_ALIGN`, `F_ALIGN`, `D_ALIGN` and `P_ALIGN`. All of them align to an even address and none can have a label.

```m68k address
000000  01              |         dc.b    1
                        |         even
*** ILLEGAL ARGUMENT
000001  02 03           |         dc.b    2,3
000004                  |         i_align
000004  04              |         dc.b    4
```

`END` ends the source. An address behind it becomes the entry point.

## 9. Sections

Code starts in the section `CODE`. `DATA`, `LOW32K` and `HIGH32K` exist as well. A section is selected with its name as the operation. New ones are made with `SECTION`, and the name goes in front.

```m68k address
000000  4E71            |         nop
000000                  |         DATA
000000  01              |         dc.b    1
000000                  | tables  section
000000  02 03           |         dc.b    2,3
000002                  |         CODE
000002  4E71            |         nop
000002                  |         tables
000002  04              |         dc.b    4
000003                  |         section more
*** MISSING LABEL
```

Section names are case sensitive, so `code` isn't `CODE`:

```m68k
                        |         code
*** ILLEGAL MNEMONIC
```

`ENDS` goes back to the section before. The assembler remembers the last ones it was in.

```m68k address
000000  4E71            |         nop
000000                  |         DATA
000000  01              |         dc.b    1
                        |         ends
000002  4E71            |         nop
```

`SECTION` can be followed by these, with commas between them:

| Modifier | Meaning |
|---|---|
| `LOW32K` | Lies in the lowest 32 KB, so its labels get short addresses |
| `HIGH32K` | The same for the highest 32 KB |
| `STACKED` | The linker doesn't ask for an address and puts the parts of all files one behind the other |
| `REF_ONLY` | `STACKED`, but the bytes are left out of the output |
| `INDIRECT [address]` | `STACKED`, but the labels count from this address, or from 0. For code that is copied there before it runs |
| `OFFSET address` | The section lies at this address, and the linker doesn't ask |

```m68k address
000000                  | vars    section low32k
000000                  | flag    ds.b    1
000000                  | big     section
000000                  | table   ds.b    1
000000                  |         CODE
000000  1038 0000       |         move.b  flag,d0
000004  1039 0000 0000  |         move.b  table,d0
```

A source can have 256 sections. `ABSOLUTE` makes the labels that follow plain numbers, so the linker doesn't move them and they get short addresses. `RELATIVE` switches back.

`ABSOLUTE` is only good for data. A branch to a label under it gets the address where the distance belongs, without an error, and the linker doesn't correct it:

```m68k address
000000                  |         absolute
000100                  |         org     100h
000100  4E71            | loop    nop
000102  6600 0100       |         bne     loop
000106  4EF8 0100       |         jmp     loop
```

## 10. Sharing symbols between files

`XDEF`, `GLOBAL` and `PUBLIC` export symbols, `XREF`, `EXTERN` and `EXTERNAL` import them. `GLOBALS ON` exports every symbol that follows.

`LOW32K` or `HIGH32K` in front of an imported name gives it short addresses.

```m68k
                        |         xdef    main
                        |         xref    print,low32k flags
6100 0000               | main    bsr     print
1038 0000               |         move.b  flags,d0
1039 0000 0000          |         move.b  print,d0
0000 0004               |         dc.l    print+4
0000 0000               |         dc.l    print*2
*** LINKER WILL ONLY 'ADD' TO AN EXTERNAL
0000 0000               |         dc.l    print+flags
*** MULTIPLE EXTERNALS IN SAME OPERAND
6100                    |         bsr.s   print
*** MUST USE LONG OFFSET
```

Only a constant can be added to an imported symbol. `OPTIONS` sends option letters to the linker (`M N Z D P S A X H E T 1 2 3`). `COMREC "text"` puts a comment into the object file, and `SYMBOLS` puts all symbols into it.

## 11. Conditional assembly

| Directives | Assembles the lines when |
|---|---|
| `IF` `IFN` `IFNZ` `IFTRUE` `IFNFALSE` `COND` | the value isn't 0 |
| `IFE` `IFZ` `IFFALSE` `IFNTRUE` | the value is 0 |
| `IFDEF` `IFNDEF` | the symbol is or isn't defined |
| `IFSAME` `IFNDIFF` | two texts are the same |
| `IFDIFF` `IFNSAME` | two texts differ |
| `IFEXT` `IFNEXT` | the symbol is or isn't imported |
| `IFREL` `IFNABS` | the value is an address the linker moves |
| `IFABS` `IFNREL` | the value is a plain number |
| `IFMA n` `IFNMA n` | the macro call has or doesn't have an argument number n |

`ELSE` turns the condition over, and `ENDC` or `ENDIF` ends it. They can be nested. `IFCLEAR` ends one as well, but inside a part that is skipped it has no effect.

```m68k
0000 0001               | debug   equ     1
[01]                    |         if      debug
01                      |         dc.b    1
[01]                    |         else
                        |         dc.b    2
[00]                    |         endc
[01]                    |         if      debug=2
                        |         dc.b    3
[00]                    |         endif
[01]                    |         ifsame  'one','one'
04                      |         dc.b    4
[00]                    |         endc
[01]                    |         ifdiff  one,two
05                      |         dc.b    5
[00]                    |         endc
```

`IFDEF` only sees symbols that are defined above it, and `IF` sees later ones as well. A name that could be a number without its first digit, such as `b`, gives an error when it isn't defined, because the assembler tries to read it as one:

```m68k
[01]                    |         ifndef  other
01                      |         dc.b    1
[00]                    |         endc
[01]                    |         ifndef  b
*** UNDEFINED SYMBOL
02                      |         dc.b    2
[00]                    |         endc
[01]                    |         ifdef   later
                        |         dc.b    3
[00]                    |         endc
[01]                    |         if      later
04                      |         dc.b    4
[00]                    |         endc
0000 0001               | later   equ     1
```

## 12. Macros

The name goes in front of `MACRO`, the parameters behind it. `ENDM` or `MACEND` ends the macro.

```m68k
                        | wait    macro   count,reg
                        |         move.w  #count,reg
                        |         endm
                        |         wait    100,d1
323C 0064               +         move.w  #100,d1
                        +         endm
```

- Parameter names are replaced wherever they stand as a word, also inside strings.
- A macro has to be defined before it is called. Its name is case sensitive.
- An argument can have quotes. To have a comma in one without quotes, name a bracket with `MACDELIM` (`{`, `[` or `(`) and use it around the argument.
- Arguments that are missing give an error. `ARGCHK OFF` allows them. Arguments that are too many are ignored.
- A blank ends the arguments, so `put 1 + 2` passes `1`.

```m68k
                        | put     macro   a,b
                        |         dc.b    a,b
                        |         dc.b    'a and b'
                        |         endm
                        |         put     'x,y',2
78 2C 79 02             +         dc.b    'x,y',2
61 20 61 6E 64 20 62    +         dc.b    'a and b'
                        +         endm
                        |         put     1
01 01                   +         dc.b    1,1
*** NOT ENOUGH PARAMETERS
61 20 61 6E 64 20 62    +         dc.b    'a and b'
                        +         endm
                        |         macdelim {
                        | list    macro   values
                        |         dc.b    values
                        |         endm
                        |         list    {1,2,3}
01 02 03                +         dc.b    1,2,3
                        +         endm
                        |         Put     1,2
*** ILLEGAL MNEMONIC
```

`|` joins two pieces, because a parameter is only found as a whole word. A `#` at the end of a word becomes a number that differs in every call, which gives labels that don't clash.

```m68k
                        | make    macro   type,size
                        | type|_reg:      dc.|size 1
                        |         endm
                        |         make    vdp,w
0001                    + vdp_reg:      dc.w 1
                        +         endm
                        | wait    macro
                        | loop#:  dbra    d0,loop#
                        |         endm
                        |         wait
51C8 FFFE               + loop0002:  dbra    d0,loop0002
                        +         endm
                        |         wait
51C8 FFFE               + loop0003:  dbra    d0,loop0003
                        +         endm
```

`|<expression>` is replaced by its value in decimal. Macros can call themselves, so this gives loops:

```m68k
                        | down    macro   n
                        |         if      n
                        |         dc.b    n
                        |         down    |<n-1>
                        |         endc
                        |         endm
                        |         down    2
[01]                    +         if      2
02                      +         dc.b    2
                        +         down    1
[02]                    +         if      1
01                      +         dc.b    1
                        +         down    0
[03]                    +         if      0
                        +         dc.b    0
                        +         down    -1
[02]                    +         endc
                        +         endm
[01]                    +         endc
                        +         endm
[00]                    +         endc
                        +         endm
```

`IFMA` looks at the arguments of the call. `IFMA 0` is true when there are none. `MACEXIT` leaves the macro and closes the conditionals it opened.

```m68k
                        |         argchk  off
                        | save    macro   what
                        |         ifma    0
                        |         movem.l d0-d7/a0-a6,-(sp)
                        |         macexit
                        |         endc
                        |         movem.l what,-(sp)
                        |         endm
                        |         save
[01]                    +         ifma    0
48E7 FFFE               +         movem.l d0-d7/a0-a6,-(sp)
[00]                    +         macexit
                        |         save    d0/a0
[01]                    +         ifma    0
                        +         movem.l d0-d7/a0-a6,-(sp)
                        +         macexit
[00]                    +         endc
48E7 8080               +         movem.l d0/a0,-(sp)
                        +         endm
```

Comments in a macro are copied, and parameters in them are replaced. After `;;` they stay as they are. A macro can have the name of an instruction, but the instruction wins unless `MACFIRST ON` is set.

```m68k
                        | rts     macro
                        |         nop
                        |         endm
4E75                    |         rts
                        |         macfirst on
                        |         rts
4E71                    +         nop
                        +         endm
```

## 13. Files and modules

`INCLUDE name` reads another file at this place. The name has no quotes and ends at a blank. An included file can't include another one.

`MODULE name` and `ENDMOD` cut one source into several modules. Each is assembled on its own, with its own symbols, and together they go into a library file with the extension `.pak`. They can't stand in an included file.

`EXIT "text"` stops the assembly with this text as the error. `MESSG text` or `MESSAGE text` prints the text during the second pass.

## 14. Addressing modes

| Mode | Forms |
|---|---|
| Register | `Dn` `An` `SP` |
| Indirect | `(An)` `(An)+` `-(An)` |
| With offset | `d(An)` `(d,An)` |
| With index | `d(An,Xn)` `(d,An,Xn)` `(An,Xn)` |
| From the program counter | `label(PC)` `label(PC,Xn)` |
| Address | `address` |
| Value | `#value` |

An index register is `Dn` or `An` with `.W` or `.L`, and `.W` when nothing is given. Registers can be in either case. `USP`, `SR`, `CCR`, `VBR`, `SFC` and `DFC` work where the instruction allows them.

```m68k
3010                    |         move.w  (a0),d0
3318                    |         move.w  (a0)+,-(a1)
3028 0004               |         move.w  4(a0),d0
3028 0004               |         move.w  (4,a0),d0
3030 1004               |         move.w  4(a0,d1),d0
3030 1804               |         move.w  (4,a0,d1.l),d0
3030 9000               |         move.w  (a0,a1.w),d0
303A 0006               |         move.w  table(pc),d0
303B 1002               |         move.w  table(pc,d1),d0
0000                    | table   dc.w    0
```

The assembler picks the short or long form of an address by itself. A plain number is short when it fits into a signed word. An address of a section is long, unless the section is `LOW32K` or `HIGH32K` or `ABSOLUTE` is on.

**There is no way to ask for a size.** `(address).w` and `address.w` aren't part of the language.

```m68k
3038 7FFE               |         move.w  7ffeh,d0
3039 0000 8000          |         move.w  8000h,d0
3038 8000               |         move.w  0ffff8000h,d0
3039 0000 000E          | here    move.w  here,d0
3039 0000 0000          |         move.w  (here).w,d0
*** UNDEFINED SYMBOL
```

An offset can't start with a parenthesis, because that is read as an address register. An address can:

```m68k
30A8 0004               |         move.w  (2+2)(a0),d0
*** SYNTAX ERROR
3168 0004 0002          |         move.w  (2+2)*2(a0),d0
*** SYNTAX ERROR
3028 0008               |         move.w  2*(2+2)(a0),d0
3038 0008               |         move.w  (2+2)*2,d0
```

## 15. Instructions

All instructions of the 68000 exist, and these of the 68010: `MOVEC`, `MOVES`, `RTD`, `MOVE CCR,ea`. `LINK.L` of the 68020 works. The size is `.B`, `.W` or `.L`, and most instructions use `.W` without one.

The 68881 mnemonics are in the table but give ILLEGAL MNEMONIC in this version, because they have no code behind them.

### Forms the assembler changes

It writes the shorter instruction when there is one. There is no switch for this.

| Written | Assembled as |
|---|---|
| `ADD`, `ADDI`, `SUB`, `SUBI` with `#1` to `#8` | `ADDQ`, `SUBQ` |
| `MOVE.L #n,Dn` with n from -128 to 127 | `MOVEQ` |
| `ADD`, `SUB`, `CMP`, `AND`, `OR`, `EOR` with `#n` | `ADDI`, `SUBI`, `CMPI`, `ANDI`, `ORI`, `EORI` |
| `ADD`, `SUB`, `CMP`, `MOVE` to `An` | `ADDA`, `SUBA`, `CMPA`, `MOVEA` |
| `CMP (An)+,(An)+` | `CMPM` |
| `MOVEP (An),Dn` | `MOVEP 0(An),Dn` |
| `ABCD (An),(An)`, `SBCD (An),(An)` | the same with `-(An)` |
| A shift with one register | a shift by 1 |

```m68k
5240                    |         add.w   #1,d0
5050                    |         addi.w  #8,(a0)
0640 0009               |         add.w   #9,d0
D1FC 0000 0009          |         add.l   #9,a0
7001                    |         move.l  #1,d0
203C 0000 00C8          |         move.l  #200,d0
B348                    |         cmp.w   (a0)+,(a1)+
0C40 0001               |         cmp.w   #1,d0
E340                    |         asl.w   d0
E340                    |         asl.w   #1,d0
E1D0                    |         asl.w   (a0)
```

`MOVE.W #1,D0` stays a `MOVE`.

### Branches

`Bcc`, `BRA` and `BSR` without a size are short when the target is known and close. Going forward they always take 2 words, because the distance isn't known in the first pass. `.S` and `.B` ask for the short form and `.W` for the long one.

```m68k
4E71                    | back    nop
60FC                    |         bra     back
6000 FFFA               |         bra.w   back
6000 0006               |         bra     ahead
6002                    |         bra.s   ahead
4E71                    |         nop
4E71                    | ahead   nop
51C8 FFEC               |         dbra    d0,back
51C8 FFE8               |         dbf     d0,back
4EF9 0000 0000          |         jmp     back
60DE                    |         bra.l   back
*** ILLEGAL INSTRUCTION SIZE
```

There is no `Bcc.L`. A short branch to the next instruction can't exist on a 68000, so it is an error:

```m68k
6000                    |         bra.s   next
*** RELATIVE JUMP TOO LARGE
4E71                    | next    nop
```

`JMP.W` and `JSR.W` force a short address, which gives an error when it is an address of a normal section.

### Other forms

```m68k
48E7 F080               |         movem.l d0-d3/a0,-(sp)
4CDF 010F               |         movem.l (sp)+,a0/d0-d3
7001                    |         moveq   #1,d0
7001                    |         moveq   1,d0
4E74 0004               |         rtd     4
C188                    |         exg     a0,d0
40C0                    |         move    sr,d0
42C0                    |         move    ccr,d0
44FC 0000               |         move    #0,ccr
023C 0001               |         and.b   #1,ccr
007C 0700               |         ori     #700h,sr
4E68                    |         move.l  usp,a0
4E7A 0801               |         movec   vbr,d0
0E50 0000               |         moves.w (a0),d0
4E72 2700               |         stop    #2700h
4E41                    |         trap    #1
4E56 FFF8               |         link    a6,#-8
480E FFFF FFF8          |         link.l  a6,#-8
4380                    |         chk     d0,d1
4AFC                    |         illegal
```

`BHS` and `BLO` are other names for `BCC` and `BCS`. There is no `SHS`, `SLO`, `DBHS` or `DBLO`.

## 16. Listing directives

These need a listing to be on (see [Command lines](#21-command-lines)).

| Directive | Meaning |
|---|---|
| `LIST [ON\|OFF]`, `NOLIST`, `NLIST` | List from here, or don't. `LIST ON` only counts with a listing option that has `L` in it |
| `MACLIST ON\|OFF`, `MLIST`, `MNLIST` | List the lines macros produce |
| `CONDLIST ON\|OFF` | List the lines that conditionals skip |
| `ASCLIST ON\|OFF` | List all bytes of long strings |
| `PASS1 ON\|OFF` | List the first pass too |
| `LINKLIST` | Ask the linker to put final addresses into the listing |
| `PAGE`, `PAG`, `EJECT` | New page |
| `PL n` | Lines on a page, 62 without it |
| `PW n` | Width of a line, 132 without it |
| `TOP n` | Empty lines at the top of a page |
| `TITLE`, `TTL`, `HEADING`, `NAM` | Title of the pages |
| `SUBTITLE`, `SUBTTL`, `STTL` | Second title |

## 17. Switches

These take `ON` or `OFF`.

| Switch | At the start | When on |
|---|---|---|
| `ARGCHK` | on | Missing macro arguments are an error |
| `EVEN` | on | Words and longs are aligned |
| `GLOBALS` | off | Every symbol is exported |
| `LEADZERO` | off | Hexadecimal numbers with `H` have to start with a digit |
| `LONGCHK` | on | 4 byte values are checked for size |
| `MACFIRST` | off | Macros are looked up before instructions |
| `SPACES` | off | Blanks are allowed inside operands |
| `SQUOTE` | off | Strings can be left open, and a doubled quote is a quote |
| `TWOCHAR` | off | `'CR'`, `'LF'`, `'HT'`, `'SP'` and `'NL'` are control characters |

With `SPACES ON` a comment after the operands should start with `;`.

```m68k
                        |         spaces  on
0003 0003               |         dc.w    1 + 2 , 3 ; two values
0006                    |         dc.w    2 * 3
3200                    |         move.w  d0 , d1   ; copy
```

`FILLCHAR n` sets the byte for gaps and `RECSIZE n` the size of the records in the object file.

## 18. All directives

The assembler knows 137 names. The section on the left explains them.

| Section | Directives |
|---|---|
| [Comments](#2-comments) | `COMMENT` |
| [Labels](#3-labels) | `LLCHAR` |
| [Numbers and strings](#4-numbers-and-strings) | `LEADZERO` `MASK` `RADIX` `SQUOTE` `TWOCHAR` |
| [Symbols with a value](#6-symbols-with-a-value) | `ASK` `DEFL` `EQUAL` `EQU` `SET` `VAR` |
| [Data](#7-data) | `ASCII` `BLKB` `BLKL` `BLKW` `BYTE` `DATE` `DB` `DC.B` `DC.L` `DC.W` `DCB.B` `DCB.L` `DCB.W` `DEFB` `DEFS` `DEFW` `DL` `DOUBLE` `DS.B` `DS.L` `DS.W` `DS` `DW` `FCB` `FCC` `FDB` `FLOAT` `LONGCHK` `LONGW` `LONG` `LWORD` `RMB` `STRING` `WORD` |
| [Address and alignment](#8-address-and-alignment) | `D_ALIGN` `END` `EVEN` `F_ALIGN` `I_ALIGN` `L_ALIGN` `ORG` `ORIGIN` `P_ALIGN` |
| [Sections](#9-sections) | `ABSOLUTE` `ENDS` `RELATIVE` `SECTION` |
| [Sharing symbols between files](#10-sharing-symbols-between-files) | `COMREC` `EXTERN` `EXTERNAL` `GLOBAL` `GLOBALS` `OPTIONS` `PUBLIC` `SYMBOLS` `XDEF` `XREF` |
| [Conditional assembly](#11-conditional-assembly) | `COND` `ELSE` `ENDC` `ENDIF` `IF` `IFABS` `IFCLEAR` `IFDEF` `IFDIFF` `IFE` `IFEXT` `IFFALSE` `IFMA` `IFN` `IFNABS` `IFNDEF` `IFNDIFF` `IFNEXT` `IFNFALSE` `IFNMA` `IFNREL` `IFNSAME` `IFNTRUE` `IFNZ` `IFREL` `IFSAME` `IFTRUE` `IFZ` |
| [Macros](#12-macros) | `ARGCHK` `ENDM` `MACDELIM` `MACEND` `MACEXIT` `MACRO` |
| [Files and modules](#13-files-and-modules) | `ENDMOD` `EXIT` `INCLUDE` `MESSAGE` `MESSG` `MODULE` |
| [Listing directives](#16-listing-directives) | `ASCLIST` `CONDLIST` `EJECT` `HEADING` `LINKLIST` `LIST` `MACLIST` `MLIST` `MNLIST` `NAM` `NLIST` `NOLIST` `PAG` `PAGE` `PASS1` `PL` `PW` `STTL` `SUBTITLE` `SUBTTL` `TITLE` `TOP` `TTL` |
| [Switches](#17-switches) | `FILLCHAR` `MACFIRST` `RECSIZE` `SPACES` |

## 19. All instructions

These 123 work:

```text
ABCD ADD ADDA ADDI ADDQ ADDX AND ANDI ASL ASR
BCC BCHG BCLR BCS BEQ BGE BGT BHI BHS BLE BLO BLS BLT BMI BNE BPL BRA BSET BSR BTST BVC BVS
CHK CLR CMP CMPA CMPI CMPM
DBCC DBCS DBEQ DBF DBGE DBGT DBHI DBLE DBLS DBLT DBMI DBNE DBPL DBRA DBT DBVC DBVS DIVS DIVU
EOR EORI EXG EXT
ILLEGAL
JMP JSR
LEA LINK LSL LSR
MOVE MOVEA MOVEC MOVEM MOVEP MOVEQ MOVES MULS MULU
NBCD NEG NEGX NOP NOT
OR ORI
PEA
RESET ROL ROR ROXL ROXR RTD RTE RTR RTS
SBCD SCC SCS SEQ SF SGE SGT SHI SLE SLS SLT SMI SNE SPL ST STOP SUB SUBA SUBI SUBQ SUBX SVC SVS SWAP
TAS TRAP TRAPV TST
UNLK
```

These 169 floating point names are in the tables, but give ILLEGAL MNEMONIC:

```text
FABS FACOS FADD FASIN FATAN FATANH FBEQ FBF FBGE FBGL
FBGLE FBGT FBLE FBLT FBNE FBNGE FBNGL FBNGLE FBNGT FBNLE
FBNLT FBOGE FBOGL FBOGT FBOLE FBOLT FBOR FBSF FBSNE FBST
FBT FBUEQ FBUGE FBUGT FBULE FBULT FBUN FCMP FCOS FCOSH
FDBEQ FDBF FDBGE FDBGL FDBGLE FDBGT FDBLE FDBLT FDBNE FDBNGE
FDBNGL FDBNGT FDBNLE FDBNLT FDBOGE FDBOGL FDBOGT FDBOLE FDBOLT FDBOR
FDBSEQ FDBSF FDBSNE FDBST FDBT FDBUEQ FDBUGE FDBUGT FDBULE FDBULT
FDBUN FDIV FETOX FETOXM1 FGETEXP FGETMAN FINT FINTRZ FLOG10 FLOG2
FLOGN FLOGNP1 FMOD FMOVE FMOVECR FMOVEM FMUL FNEG FNOP FREM
FRESTORE FSAVE FSCALE FSEQ FSF FSGE FSGL FSGLDIV FSGLE FSGLMUL
FSGT FSIN FSINCOS FSINH FSLE FSLT FSNE FSNGE FSNGL FSNGLE
FSNGT FSNLE FSNLT FSOGE FSOGL FSOGT FSOLE FSOLT FSOR FSQRT
FSSEQ FSSF FSSNE FSST FST FSUB FSUEQ FSUGE FSUGT FSULE
FSULT FSUN FTAN FTANH FTENTOX FTRAPEQ FTRAPF FTRAPGE FTRAPGL FTRAPGLE
FTRAPGT FTRAPLE FTRAPLT FTRAPNE FTRAPNGE FTRAPNGL FTRAPNGLE FTRAPNGT FTRAPNLE FTRAPNLT
FTRAPOGE FTRAPOGL FTRAPOGT FTRAPOLE FTRAPOLT FTRAPOR FTRAPSEQ FTRAPSF FTRAPSNE FTRAPST
FTRAPT FTRAPUEQ FTRAPUGE FTRAPUGT FTRAPULE FTRAPULT FTRAPUN FTST FTWOTOX
```

## 20. Error messages

Only the first error of a line is shown, under the line. Errors that depend on values are found in the second pass.

| Message | Cause |
|---|---|
| `SYNTAX ERROR` | Something is missing or out of place, such as a comma or a closing quote |
| `UNDEFINED SYMBOL` | The name isn't defined, or an operator doesn't exist |
| `MULTIPLE DEFINED SYMBOL` | The name was used before |
| `ILLEGAL MNEMONIC` | No instruction, directive, macro or section has this name |
| `ILLEGAL ADDRESSING MODE` | The instruction doesn't take this operand |
| `ILLEGAL REGISTER` | The register can't stand here |
| `ILLEGAL REGISTER SIZE` | An index register has a size other than `.W` or `.L` |
| `ILLEGAL INSTRUCTION SIZE` | The instruction doesn't exist in this size |
| `ILLEGAL SIZE SPECIFIER` | The instruction takes no size, or not this one |
| `ILLEGAL ARGUMENT` | The directive doesn't take this word or value |
| `EXTRA CHARACTERS AT END OF OPERAND` | There is more text without a blank or `;` in front of it |
| `# TOO LARGE` | The value doesn't fit |
| `RELATIVE JUMP TOO LARGE` | The target of a branch is too far away, or a short branch goes to the next instruction |
| `MUST USE LONG OFFSET` | A short branch goes to an imported symbol |
| `MUST BE IN SAME SECTION` | A branch goes to another section |
| `ATTEMPTED DIVISION BY 0` |  |
| `CAN'T RESOLVE OPERAND` | The operand can't be worked out |
| `CAN'T RECOGNIZE NUMBER BASE` | The number has no known base |
| `HEX # AND SYMBOL ARE IDENTICAL` | A symbol has a name that is also a number, such as `fch` |
| `OPERAND TOKENS NOT IN SAME SEGMENT` | Meant for processors with segments |
| `ILLEGAL ASCII CHARACTER` | A character that can't be in a source |
| `ILLEGAL ASCII DESIGNATOR` | A string isn't closed |
| `ILLEGAL LABEL 1ST CHARACTER` | A label starts with a digit or a sign |
| `ILLEGAL LOCAL LABEL` | A local label can't be used here, such as with `SET` |
| `MISSING LABEL` | The directive needs a name in front |
| `A LABEL IS ILLEGAL ON THIS INSTRUCTION` | The directive can't have one |
| `LABEL VALUE CHANGED BETWEEN PASSES` | The two passes disagree, often because of an `EQU` with a later symbol |
| `LABEL WAS NOT DEFINED ON PASS 1. (MIGHT CAUSE OTHER ERRORS)` | The first pass didn't see this label |
| `ILLEGAL EXTERNAL REFERENCE` | An imported symbol can't be used here |
| `MULTIPLE EXTERNALS IN SAME OPERAND` | Only one imported symbol is possible |
| `LINKER WILL ONLY 'ADD' TO AN EXTERNAL` | Only a constant can be added to an imported symbol |
| `MAXIMUM EXTERNAL SYMBOL COUNT EXCEEDED` |  |
| `OPERAND MUST BE DEFINED AS AN 8 BIT RELOCATABLE VALUE` | An address was put into a byte. Use `<` or `>` |
| `NESTED CONDITIONAL ASSEMBLY UNBALANCE DETECTED` | `ENDC` or `ELSE` without an `IF`, or an `IF` without an end |
| `NESTED SECTION UNBALANCE` | `ENDS` without a section to go back to |
| `CODE AND DATA GENERATION NOT ALLOWED IN CURRENT SECTION` | The section only takes labels |
| `ORG'S CANNOT BE USED ALONG WITH SECTION OFFSET MODIFIERS` |  |
| `ORG'S CANNOT BE USED ALONG WITH SECTION INDIRECT MODIFIERS` |  |
| `MACRO NAME MUST APPEAR ON SAME LINE AS MACRO DEFINITION` | `MACRO` has no name in front |
| `'ENDM' OR 'MACEND' OUTSIDE OF A MACRO` |  |
| `MISSING ENDM OR MACEND DIRECTIVE DETECTED AT END OF ASSEMBLY` |  |
| `NOT ENOUGH PARAMETERS` | A macro call has too few arguments and `ARGCHK` is on |
| `MISSING DELIMITER IN MACRO CALL LINE` | The closing bracket of `MACDELIM` is missing |
| `MISSING RIGHT ANGLE BRACKET` | A `\|<` has no `>` |
| `MACRO STACK OVERFLOW` | Macros call each other too deep |
| `NON-EXISTENT INCLUDE FILE` |  |
| `ILLEGAL NESTED INCLUDE` | An included file includes another one |
| `MISSING 'MODULE' DIRECTIVE.  ASSEMBLY TERMINATED` | `ENDMOD` without `MODULE` |
| `MISSING 'ENDMOD' DIRECTIVE.  ASSEMBLY TERMINATED.` |  |
| `'MODULE' CAN'T BE IN 'INCLUDE' FILE.  ASSEMBLY TERMINATED` |  |
| `'ENDMOD' CAN'T BE IN 'INCLUDE' FILE.  ASSEMBLY TERMINATED` |  |
| `ILLEGAL DIRECTIVE IN MICROSOFT REL FORMAT` | Meant for another object format |
| `UNKOWN OPERATING SYSTEM FOR FLOATING POINT CONVERSION` | Meant for other computers |

## 21. Command lines

### Assembler

```text
m68k [-q] [option] source [object] [option] [answers]
```

Without names it asks for them. The extensions `.asm`, `.obj` and `.lst` are added. `-q` leaves out the banner. The answers go to the `ASK` directives, one character each.

| Option | Listing |
|---|---|
| `-n` | None |
| `-t` | On the terminal |
| `-p` | On the printer |
| `-d` | Into a file |
| `-d,FOLDER` | Into a file in this folder |
| `-et` `-ep` `-ed` | Only errors |
| `-lt` `-lp` `-ld` | Only what `LIST ON` turns on |

An `x` behind the option adds a table of all symbols and the lines that use them, as in `-dx`. When errors are shown on the terminal and there is no listing file, the assembler waits for a key after each one.

### Linker

```text
l68k [-q] file.lnk
l68k [-q] -c objects [-lADDRESS ...] [-oOUTPUT] [-LLIBRARY] [-options]
```

Without anything it asks. A `.lnk` file has the same answers, one per line:

1. The name of an object file.
2. One line for each of its sections with the address, in hexadecimal. An empty line puts it behind the one before. A `;` does that for all that are left.
3. The same for further files. An empty line ends them.
4. The name of the output.
5. Libraries, up to an empty line.
6. The options, with commas between them.

| Option | Meaning |
|---|---|
| `D` `P` | Load map into a `.map` file or on the printer |
| `X` | Output as a program, `.tsk` |
| `H` `E` | Intel hex or extended Intel hex, `.hex` |
| `T` | Tektronix hex, `.tek` |
| `1` `2` `3` | Motorola S19, S28 or S37, `.s19` `.s28` `.s37`. S28 is used without an option |
| `S` `A` `M` `N` `Z` | Symbol table in a `.sym` file. `A` is the short form, `M` and `N` are for Microtek and `Z` for Zax |

A line that starts with `*` is a comment.

### Librarian

`lib [name]` opens a library on a screen of its own.

| Command | Meaning |
|---|---|
| `ADD name`, `ADD ALL` | Add a module, or all modules of an object file |
| `DEL name` | Delete a module |
| `REP name`, `REP ALL` | Replace modules |
| `NEW name` | Change to another library |
| `STAT` | Show the state |
| `TOP`, `BOT` | Go to the first or last module |
| `HELP [command]` | Help |
| `EXIT`, `QUIT` | Leave with or without saving |

The first letter is enough, except for `TOP` and `BOT`. The keys `j` and `k` move the bar. The help text has the two the wrong way around. Years from 2000 on are shown as 19xx, so 2026 is 1926.

## 22. Traps

Things that surprise in sources written for other assemblers:

- `EVEN` alone is an error, and so is `DC` without a size.
- `(address).w` doesn't exist. Give RAM addresses as `0ffff8000h` and up to get the short form.
- `ADD #1` turns into `ADDQ` and `MOVE.L #1` into `MOVEQ`. Timing and size can differ from what is written.
- `abh` and `dc.w add` look alike, but the first is a number.
- `^` is OR.
- Dividing negative numbers gives errors or wrong results.
- Local labels use `?`. Sources written with `$` or `@` need `LLCHAR` at the top.
- A label on a line of its own is moved to an even address, even in front of bytes.
- `SECTION` takes the name in front, and `code` isn't `CODE`.
- Forward branches without a size are long.
- `EXTERN`, `SET` or `GLOBAL` between a local label and a branch to it can make the label unknown. The developers' own notes (`2500AD.DOC`, 1992) list this. The same notes say that more than about 1000 imported symbols break their addresses, and that more than 221 labels with the same first 4 letters end in "NOT ENOUGH MEMORY".
- A branch to a label defined under `ABSOLUTE` goes to the wrong place, and no error is shown.
- `FLOAT` and `DOUBLE` accept text that isn't a number and write random bytes.
- A string without its closing quote gives an error, but when it is the first string of the source it can also ruin the listing after it.
- With `MODULE`, a source without CR LF line ends gives errors with stray letters, because the assembler counts 2 characters back from the line to find where the module starts.
