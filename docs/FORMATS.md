# File formats

What the assembler, the linker and the librarian write and read. It comes from the decompiled source, and names in `code style` can be found there. All offsets are hexadecimal, all sizes are decimal. Numbers have the low byte first unless something else is said.

## Contents

1. [Object file](#object-file)
2. [Records with code](#records-with-code)
3. [Relocation records](#relocation-records)
4. [Symbols](#symbols)
5. [Packed object file](#packed-object-file)
6. [Library](#library)
7. [Output of the linker](#output-of-the-linker)
8. [Symbol files](#symbol-files)

## Object file

| Offset | Size | Contents |
|---|---|---|
| 00 | 1 | `Z`, or `\` in a [packed file](#packed-object-file) when another module follows |
| 01 | 1 | Processor, 3 for the 68000 |
| 02 | 1 | Hex digits of a segment, 0 for the 68000 |
| 03 | 1 | Hex digits of an address, 8 for the 68000 |
| 04 | 4 | Position of the external symbols |
| 08 | 4 | Position of the sections |
| 0C | 4 | Position of the list of all symbols, 0 without `SYMBOLS` |
| 10 | 1 | 5, meaning unknown |
| 11 | 1 | Bytes per line of a hex file, from `RECSIZE` |
| 12 | 1 | Fill character, from `FILLCHAR` |
| 13 | 40 | Linker options from `OPTIONS`, one letter each |
| 3F | 4 | Position of the next module |
| 43 | 4 | Size of the module |
| 47 | 32 | Name of the module |
| 13B | 2 | Number of external symbols |
| 13D | | The sections |

The fields from 3F to 66 are only filled in when another module follows.

The sections start with a count byte. Each one has 55 bytes:

| Offset | Size | Contents |
|---|---|---|
| 00 | 32 | Name, padded with zeros |
| 20 | 10 | Offset given with `OFFSET` |
| 2A | 2 | Its segment |
| 2C | 10 | Size of the section |
| 36 | 1 | Flags |

`CODE`, `DATA`, `LOW32K` and `HIGH32K` are always there, in this order. After the sections come the [records with code](#records-with-code). Then follow a 2-byte count and the external symbols, each a whole [symbol](#symbols), and `7F` ends the module.

## Records with code

Each record starts with its type.

| Type | Contents |
|---|---|
| 01 | Code. A count byte, then the bytes |
| 02 | [Relocation](#relocation-records) of the last code, by the address of a section |
| 03 | Relocation of the last code, by a symbol of another file |
| 04 | The code after this goes into another section. One byte, its number |
| 05 | The code after this goes to another address. Segment (2), address (10) |
| 06 | Entry address of the program |
| 07 | A symbol for the symbol file, with the length of its name, the name, its flags and its value |
| 08 | Direct page, one byte. Not for the 68000 |
| 09 | Text for the S0 record of Motorola files |
| 0A | Name of the listing, ends with a 0 |
| 0B to 11 | Places in the listing where the linker writes final addresses |
| 7E | End of the records |

## Relocation records

A value that depends on the address of a section:

| Offset | Size | Contents |
|---|---|---|
| 0 | 1 | 02 |
| 1 | 1 | Type |
| 2 | 1 | Offset of the field in the code record before |
| 3 | 1 | Number of the section |

A value that depends on a symbol of another file:

| Offset | Size | Contents |
|---|---|---|
| 0 | 1 | 03 |
| 1 | 2 | Number of the symbol in the list of external symbols |
| 3 | 1 | Offset of the field in the code record before |
| 4 | 1 | Type |

Some types have more bytes behind that, such as the source line or the location counter. A type number means different things in the two kinds. For example, `0A` is a 32-bit value for sections and an absolute short address for external symbols.

Most types belong to other processors, since 2500 A.D. used one linker for all its assemblers. The comments in `src/l68k/reloc.c` and `src/l68k/extern.c` say what each type changes, and `src/m68k/reloc.c` has the functions that write them.

## Symbols

External and global symbols have 59 bytes each:

| Offset | Size | Contents |
|---|---|---|
| 00 | 32 | Name, padded with zeros |
| 20 | 10 | Value, or the number of an external symbol |
| 2A | 2 | Segment |
| 2C | 1 | Section |
| 2D | 9 | Flags |
| 36 | 2 | Line that defines it |
| 38 | 2 | Number in the cross reference |
| 3A | 1 | Flags |

## Packed object file

A source with `MODULE` and `ENDMOD` gives one file with the extension `.pak`. It holds a complete object file for each module, one behind the other. Every module except the last starts with `\` and has the position of the next one at 3F.

## Library

| Offset | Size | Contents |
|---|---|---|
| 00 | 1 | `[` |
| 01 | 1 | Processor, the same for all modules |
| 02 | 1 | Hex digits of a segment |
| 03 | 1 | Hex digits of an address |
| 04 | 4 | Position of the global symbols of all modules, a 2-byte count first |
| 08 | 4 | Position of the sections, a 2-byte count first |
| 0C | 4 | Position of the lists of all symbols |
| 10 | 1 | 5, meaning unknown |
| 11 | 1 | Bytes per line of a hex file |
| 12 | 1 | Fill character |
| 13 | 40 | Linker options |
| 3B | 4 | Position of the module list |
| 13B | 2 | Number of external symbols, which follow |

The parts come in the order external symbols, sections, code, global symbols, all symbols and module list. The module list is a 2-byte count and 70 bytes for each module, sorted by name:

| Offset | Size | Contents |
|---|---|---|
| 00 | 32 | Name |
| 20 | 8 | Date |
| 28 | 4 | Position of its external symbols |
| 2C | 4 | Position of its sections |
| 30 | 4 | Length of its code |
| 34 | 4 | Position of its code |
| 38 | 4 | Position of its global symbols |
| 3C | 4 | Length of its list of all symbols |
| 40 | 4 | Position of that list |
| 44 | 2 | Flags |

The linker takes a module from a library when a file uses an external symbol with the name of the module and no other file defines it.

## Output of the linker

| Option | Extension | Format |
|---|---|---|
| `X` | `.tsk` | The plain bytes from the lowest to the highest address. Gaps get the fill character |
| `H` | `.hex` | Intel hex |
| `E` | `.hex` | Extended Intel hex, with segment records |
| `T` | `.tek` | Tektronix hex |
| `1` `2` `3` | `.s19` `.s28` `.s37` | Motorola S records with addresses of 2, 3 or 4 bytes |

The last record of a hex file holds the entry address. In Intel hex that is a record of type 03, written only when the program has an entry address.

## Symbol files

Option `S` writes the byte `E0`, then the symbols, then `FF`. Each symbol is its name padded with zeros to 32 letters, segment and address with the high byte first, a 0 and the type. Option `A` leaves out the first byte and has names of 10 letters.

Option `M` writes a Microtek file. It starts with `FE`, or `F0` for the extended form of option `N`. Each object file has a 0, the length of its name, the name, a 3-byte size of what follows with the high byte first, and the number of address bytes. Its symbols are the length of the name, the name and the address, and in the extended form a type byte. The block ends with `FE` or `F0`, the file with `FF`.

Option `Z` writes a Zax file, which is text. A line `$$ name` comes before and after the symbols of a file, and each symbol has a line with a space, its name and its address with an `H`.
