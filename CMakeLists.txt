cmake_minimum_required(VERSION 3.16)
project(ad2500 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

if(MSVC)
    add_compile_options(/W4)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
else()
    add_compile_options(-Wall -Wextra)
endif()

# Nothing should have to be installed next to the programs
if(MINGW)
    add_link_options(-static)
endif()

add_library(common STATIC
    port/common/buffer.c
    port/common/curses.c
    port/common/files.c
)
if(WIN32)
    target_sources(common PRIVATE port/common/platform_windows.c)
else()
    target_sources(common PRIVATE port/common/platform_posix.c)
endif()
target_include_directories(common PUBLIC port/common)

add_executable(librarian
    port/lib/commands.c
    port/lib/display.c
    port/lib/errors.c
    port/lib/help.c
    port/lib/load.c
    port/lib/main.c
    port/lib/modules.c
    port/lib/objects.c
    port/lib/save.c
    port/lib/symbols.c
)
target_link_libraries(librarian PRIVATE common)
set_target_properties(librarian PROPERTIES OUTPUT_NAME lib)

add_executable(linker
    port/l68k/answers.c
    port/l68k/code.c
    port/l68k/external.c
    port/l68k/hexfile.c
    port/l68k/layout.c
    port/l68k/libraries.c
    port/l68k/listing.c
    port/l68k/main.c
    port/l68k/map.c
    port/l68k/objects.c
    port/l68k/options.c
    port/l68k/output.c
    port/l68k/relocate.c
    port/l68k/report.c
    port/l68k/symbolfile.c
    port/l68k/symbols.c
)
target_link_libraries(linker PRIVATE common)
set_target_properties(linker PROPERTIES OUTPUT_NAME l68k)

add_executable(assembler
    port/m68k/addresses.c
    port/m68k/conditionals.c
    port/m68k/crossref.c
    port/m68k/data.c
    port/m68k/date.c
    port/m68k/directives.c
    port/m68k/errors.c
    port/m68k/expression.c
    port/m68k/floats.c
    port/m68k/instructions.c
    port/m68k/lines.c
    port/m68k/listing.c
    port/m68k/macros.c
    port/m68k/main.c
    port/m68k/number.c
    port/m68k/object.c
    port/m68k/options.c
    port/m68k/passes.c
    port/m68k/registers.c
    port/m68k/relocations.c
    port/m68k/sections.c
    port/m68k/source.c
    port/m68k/symbols.c
    port/m68k/terminal.c
    port/m68k/terms.c
    port/m68k/text.c
    port/m68k/values.c
)
target_link_libraries(assembler PRIVATE common)
set_target_properties(assembler PROPERTIES OUTPUT_NAME m68k)
