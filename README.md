# 2500 A.D. 68000 toolset for Windows

The 68000 macro assembler, linker and librarian by 2500 A.D. Software, decompiled from the DOS programs and ported to Windows. The assembler is best known for assembling Sonic the Hedgehog (1991).

| Program | Original | Version |
|---|---|---|
| `m68k` | `M68K.EXE`, the assembler | 4.05a |
| `l68k` | `L68K.EXE`, the linker | 4.05a |
| `lib` | `LIB.EXE`, the librarian | 4.01d |

They run without DOS or an emulator, take the same command lines and write the same files as the originals.

## Download

The [latest release](https://github.com/break-core/ad2500/releases/latest) has the three programs, one by one or together in a ZIP file. They run on 32-bit and 64-bit Windows and don't need to be installed. They are command line programs, so start them from a terminal.

## Build

1. Install GCC for Windows, the 64-bit MinGW-w64 version, 12 or newer. The zip from [winlibs.com](https://winlibs.com) works. Either put its `bin` folder on the `PATH`, or unpack it here so that `mingw64\bin\gcc.exe` is next to `build.bat`.
2. Double-click `build.bat`, or run it from a terminal:

```powershell
.\build.bat
```

It takes a minute or two, and the programs end up in `bin`:

| Folder | Runs on |
|---|---|
| `bin\x86` | 32-bit and 64-bit Windows |
| `bin\x64` | 64-bit Windows |

`.\build.bat x86` or `.\build.bat x64` builds only one of them. Nothing else is needed, and each program is a single file you can copy anywhere.

## Try it

Assemble and link the example. This writes `hello.obj`, the listing `hello.lst` and the finished code in `hello.tsk`, placed at address 1000:

```powershell
cd examples
..\bin\x86\m68k.exe -q hello -d
..\bin\x86\l68k.exe -q -c hello -l1000 -ohello -x
```

Without arguments the programs ask for everything, just like on DOS.

## Documentation

- [docs/SYNTAX.md](docs/SYNTAX.md) describes the assembly language, with every directive, the error messages and the command lines of all three programs. Its examples are output of the original assembler.
- [docs/FORMATS.md](docs/FORMATS.md) describes the object files, the libraries and what the linker writes.
- [port/README.md](port/README.md) explains how the port works and how it differs from DOS.

## Source code

| Folder | Contents |
|---|---|
| `src/m68k`, `src/l68k`, `src/lib` | The decompiled C source of each program |
| `src/common` | What the assembler and the linker share |
| `port/code` | The same source, translated for modern compilers. `build.bat` compiles this |
| `port/runtime` | What replaces DOS and the libraries of the old compiler |

Read `src/`, not `port/code`. It is the readable version with names and comments. All of it was worked out from the programs alone, so the names of functions and variables are not the original ones.

`src/` is a matching decompilation. Compiled with Lattice C 3.10 for DOS it gives the code of the original programs byte for byte. The assembler and the linker use the options `LC1 -ml -s -w -cs` and `LC2 -v`, the librarian `LC1 -ml -cu` and `LC2`.

## License

This project is released under [CC0 1.0](LICENSE), so you can do anything you want with it. That covers the work done here, not any rights others hold in the original programs. They are not included, and this project has nothing to do with 2500 A.D. Software.
