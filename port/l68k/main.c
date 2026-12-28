// main.c
// Start of the linker

#include "linker.h"

#include <stdlib.h>
#include <string.h>

int error_count;

static char output_name[PATH_SIZE];
static char map_name[PATH_SIZE];
static char symbols_name[PATH_SIZE];

_Noreturn void stop(void)
{
    exit(1);
}

_Noreturn void bad_object_file(int file)
{
    printf("\nBad Object File : %s\n\n", files[file].name);
    stop();
}

static void ask_output(char *answer)
{
    prompt("\nOutput  Filename : ");
    if (answers_from_arguments()) {
        read_argument(answer, "oO");
    } else {
        read_answer(answer);
    }
    if (strlen(answer) > PATH_SIZE - 5) {
        printf("\nOutput Filename Exceeds Maximum Number of Characters : %d\n", PATH_SIZE - 5);
        stop();
    }
    prompt("\n");
}

// Creates an empty file, so we know early when that doesn't work
static void create_file(const char *path, const char *kind)
{
    FILE *file = fopen(path, "wb");

    if (file == NULL) {
        printf("Can't Create %s File  -  Disk May Be Full\n", kind);
        stop();
    }
    fclose(file);
}

// The output gets the name of the first object file when the user gives none
static void create_files(const char *answer)
{
    if (answer[0] != 0) {
        strcpy(output_name, answer);
        add_extension(output_name, format_extension());
    } else {
        replace_extension(output_name, files[0].name, format_extension());
    }
    create_file(output_name, "Output");
    if (options.writes_map) {
        replace_extension(map_name, output_name, "map");
        create_file(map_name, "Listing");
    }
    if (options.symbols != NO_SYMBOLS) {
        replace_extension(symbols_name, output_name, "sym");
        create_file(symbols_name, "Symbol");
    }
}

static void save_file(const char *path, const struct buffer *buffer, const char *kind)
{
    FILE *file = fopen(path, "wb");
    bool is_good = file != NULL;

    if (file != NULL) {
        is_good = buffer->size == 0 || fwrite(buffer->data, 1, buffer->size, file) == buffer->size;
        is_good = fclose(file) == 0 && is_good;
    }
    if (!is_good) {
        printf("\nError Writing %s File  -  Disk May Be Full\n\n", kind);
        stop();
    }
}

static void read_all_globals(void)
{
    for (int i = 0; i != file_count; i++) {
        FILE *file = open_input(&files[i]);

        read_globals(file, i);
        fclose(file);
    }
}

static void show_summary(void)
{
    int space = 0;

    if (missing_symbols) {
        show("\n");
    }
    show("%18sLinker Output Filename : %s\n", "", output_name);
    show("%18sDisk Listing  Filename : %s\n", "",
         options.writes_map ? map_name : "<None Specified>");
    if (options.symbols == NO_SYMBOLS) {
        show("%18sSymbol Table  Filename : <None Specified>\n\n", "");
    } else {
        show("%18sSymbol Table  Filename : %s\n", "", symbols_name);
        show("%32sFormat   : %s\n\n", "", options.symbols_name);
    }

    if (options.format == EXECUTABLE || options.format == INTEL_HEX) {
        space = 7;
    } else if (options.format != EXTENDED_HEX) {
        space = 4;
    }
    show("\n         Link Errors :  %d%*s         Output Format :  %s\n\n\f\n", error_count, space,
         "", options.format_name);
}

int main(int argc, char **argv)
{
    char answer[LINE_SIZE];

    open_answers(argc, argv);
    if (!options.is_quiet) {
        printf("\n2500 A.D. Linker  Copyright (C) 1985  -  Version 4.05a\n\n");
    }
    read_object_files();
    ask_output(answer);
    ask_libraries();
    prompt("\n");
    read_source_options(source_options);
    ask_options();
    set_format();
    create_files(answer);
    to_map = options.writes_map;

    read_all_globals();
    open_library_modules();
    place_sections();
    for (int i = 0; i != file_count; i++) {
        link_file(i);
    }
    finish_output();
    save_file(output_name, &output_file, "Linker Output");

    if (options.lists_symbols) {
        show_symbols();
    }
    if (options.is_quiet || !options.shows_map) {
        to_terminal = false;
    }
    if (options.lists_symbols) {
        show("\f");
    }
    show_map();
    if (!options.is_quiet) {
        to_terminal = true;
    }
    show_summary();

    if (options.writes_map) {
        save_file(map_name, &map_file, "Disk Listing");
    }
    if (options.symbols != NO_SYMBOLS) {
        save_file(symbols_name, &symbol_file, "Debug");
    }
    return error_count != 0 ? 1 : 0;
}
