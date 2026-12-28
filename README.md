# 2500 A.D. 68000 toolset

The 68000 macro assembler, linker and librarian by 2500 A.D. Software, decompiled from the DOS programs and ported to modern systems. The assembler is best known for assembling Sonic the Hedgehog (1991).

| Program | Original | Version |
|---|---|---|
| `m68k` | `M68K.EXE`, the assembler | 4.05a |
| `l68k` | `L68K.EXE`, the linker | 4.05a |
| `lib` | `LIB.EXE`, the librarian | 4.01d |

They run without DOS or an emulator, take the same command lines and write the same files as the originals. The port is written by hand in plain C11, so you can read it and change it.

## Download

The [latest release](https://github.com/break-core/ad2500/releases/latest) has the three programs, one by one or together in a ZIP file. They run on 64-bit Windows 10 and 11 and don't need to be installed. They are command line programs, so start them from a terminal.

For 32-bit or older Windows there is [v1.0](https://github.com/break-core/ad2500/releases/tag/v1.0). It does the same, but it was built from generated code that is no longer in this repository.

## Build

### Windows

1. Install GCC for Windows. The zip from [winlibs.com](https://winlibs.com) works. Either put its `bin` folder on the `PATH`, or unpack it here so that `mingw64\bin\gcc.exe` is next to `build.bat`.
2. Double-click `build.bat`, or run it from a terminal:

```powershell
.\build.bat
```

The programs end up in `bin`. Each one is a single file you can copy anywhere. A 64-bit GCC makes 64-bit programs, for 32-bit ones you need a 32-bit GCC.

### With CMake

This also works in an IDE that opens CMake projects. The programs end up in `build`:

```sh
cmake -S . -B build
cmake --build build
```

There is code for Linux and macOS too, but nobody has tried it there yet. Only GCC on Windows is tested.

## Try it

Assemble and link the example. This writes `hello.obj`, the listing `hello.lst` and the finished code in `hello.tsk`, placed at address 1000:

```powershell
cd examples
..\bin\m68k.exe -q hello -d
..\bin\l68k.exe -q -c hello -l1000 -ohello -x
```

Without arguments the programs ask for everything, just like on DOS.

## Documentation

- [docs/SYNTAX.md](docs/SYNTAX.md) describes the assembly language, with every directive, the error messages and the command lines of all three programs. Its examples are output of the original assembler.
- [docs/FORMATS.md](docs/FORMATS.md) describes the object files, the libraries and what the linker writes.
- [port/README.md](port/README.md) explains how the port is organized and how it differs from DOS.

## Source code

| Folder | Contents |
|---|---|
| `port/m68k`, `port/l68k`, `port/lib` | The port of each program, in portable C. This is what you build |
| `port/common` | What the programs of the port share, and the code for each system |
| `src/m68k`, `src/l68k`, `src/lib` | The decompiled C source of the DOS programs |
| `src/common` | What the DOS assembler and linker share |

Start with `port/` to change something or to see how the programs work, and with `src/` to see what the original code looked like. All of it was worked out from the programs alone, so the names of functions and variables are not the original ones.

`src/` is a matching decompilation. Compiled with Lattice C 3.10 for DOS it gives the code of the original programs byte for byte. The assembler and the linker use the options `LC1 -ml -s -w -cs` and `LC2 -v`, the librarian `LC1 -ml -cu` and `LC2`.

## License

This project is released under [CC0 1.0](LICENSE), so you can do anything you want with it. That covers the work done here, not any rights others hold in the original programs. They are not included, and this project has nothing to do with 2500 A.D. Software.
