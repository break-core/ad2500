# How the port works

The programs were written for a compiler with a 16-bit `int` and 4-byte pointers, and they depend on both. A modern compiler would accept most of the code and get different answers. So the port doesn't compile `src/` directly.

- `translate.py` reads `src/` and writes `code/`. An `int` is still 16 bits there, shifts and constants follow the rules of Lattice C, and pointers are 32 bits wide in both builds.
- `layout/` lists where every variable of the originals lies. The port puts them at the same distances, because some of the code writes past the end of an array. That way it hits the same variables.
- `runtime/` replaces DOS and the Lattice library. `console.c` replaces the Lattice Curses library that the librarian draws with. It only uses `kernel32.dll`.

## Changing something

A change in `runtime/` only needs `build.bat` again. After a change in `src/`, run the translator first. It needs Python and `pip install pycparser`.

```powershell
python port/translate.py
```

A new global variable also needs a line in `layout/`, with a free address.

## Differences from DOS

- Long file names and paths work wherever the program has room for them.
- The originals look at the keyboard while they work, and that eats typed input that comes from a file. The port only does this on a real console, so input from a file or a pipe works.
- When such input ends too early, the port stops with exit code 1. The originals wait forever.
- Memory the originals never cleared holds zeros here. It shows in the object file behind the names of the four standard sections.
- Very large sources that ran out of memory on DOS can work here. When the port reaches the limit of the originals' own tables, it stops with the same "Not Enough Memory".
- Two mistakes in a source make the originals use memory they never filled, so the results differ. One is `FLOAT` with something that isn't a number. The other is a string without its closing quote before any other string. The assembler reports an error for the second one.
