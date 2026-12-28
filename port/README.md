# The port

The three programs, written again by hand in portable C11. They follow the decompiled code in `src/`, but they don't need its 16-bit numbers, far pointers and global variables.

| Folder | Contents |
|---|---|
| `m68k` | The assembler. `lines.c` takes a line apart, and `passes.c` runs both passes |
| `l68k` | The linker. `main.c` shows the order of its steps |
| `lib` | The librarian. `commands.c` has what the user can type |
| `common` | Buffers, files, the screen of the librarian, and one `platform_*.c` for each kind of system |

Each program has one header that says what its files share. Comments that start with `BUG:` mark mistakes of the originals that the port keeps, because sources may depend on them.

A new `.c` file also needs a line in `CMakeLists.txt`. `build.bat` finds it by itself.

## Differences from DOS

A source without errors gives the same object file and the same listing as on DOS.

### All programs

- Long file names and paths work.
- Most limits of the originals are gone, such as the size of the symbol table.
- The originals look at the keyboard while they work, and that eats typed input that comes from a file. The port only does this on a real console, so input from a file or a pipe works.
- When such input ends too early, the port stops with exit code 1. The originals wait forever.

### Assembler

- A fatal error is shown once and doesn't leave half an object file behind.
- When a line has an error, its code in the listing can be different. The originals use leftovers of other lines there.
- When `LLCHAR` changes in the middle of a source, some labels get another error message.
- An illegal label in front of `SET` or `SECTION` is an error in both passes. The original only sees it in pass 1.
- A line can't have more than 255 bytes of code. The original doesn't check this.
- Names with 32 letters are written correctly to the symbol records. The original adds a byte of the symbol's value to them.

### Linker

- It doesn't write temporary files.
- A damaged library is reported once. The original repeats it for every step of its search.
- An executable can go back to a section that had no code the first time. The original stops there.
