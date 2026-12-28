// libraries.c
// Finds the modules in the libraries that the object files need

#include "linker.h"

#include <stdlib.h>
#include <string.h>

#define ENTRY_SIZE 70 // Of a module in the list of a library

#ifdef _WIN32
#define FOLDER_SEPARATOR '\\'
#define LIST_SEPARATOR ';'
#else
#define FOLDER_SEPARATOR '/'
#define LIST_SEPARATOR ':'
#endif

static char libraries[MAX_LIBRARIES][PATH_SIZE];
static int library_count;

const char *library_path(int library)
{
    return libraries[library];
}

// Puts a folder and a name together, returns false when there's no such file
static bool try_folder(char *path, const char *folder, int size, const char *name)
{
    if (size + strlen(name) + 2 > PATH_SIZE) {
        return false;
    }
    memcpy(path, folder, size);
    if (size != 0) {
        path[size++] = FOLDER_SEPARATOR;
    }
    strcpy(path + size, name);
    return file_exists(path);
}

// Looks for a library as named, then in each folder of the LIB variable
static bool find_library(const char *name, char *path)
{
    const char *folder = getenv("LIB");

    if (try_folder(path, "", 0, name)) {
        return true;
    }
    while (folder != NULL && *folder != 0) {
        const char *end = strchr(folder, LIST_SEPARATOR);
        int size = end != NULL ? (int)(end - folder) : (int)strlen(folder);

        if (size != 0 && try_folder(path, folder, size, name)) {
            return true;
        }
        folder += size;
        if (*folder != 0) {
            folder++;
        }
    }
    return false;
}

// Reads names of libraries until an empty answer
void ask_libraries(void)
{
    char line[LINE_SIZE + 4]; // Has room for the extension

    while (library_count != MAX_LIBRARIES) {
        prompt("Library Filename : ");
        if (answers_from_arguments()) {
            read_argument(line, "LB");
        } else {
            read_answer(line);
        }
        if (line[0] == 0) {
            return;
        }
        add_extension(line, "lib");
        if (find_library(line, libraries[library_count])) {
            library_count++;
        } else {
            printf("Can't Find File  : %s \n", line);
            if (!can_ask_again()) {
                stop();
            }
        }
    }
}

static _Noreturn void bad_library(int library)
{
    printf("Error Reading Library : %s\n", libraries[library]);
    stop();
}

// Goes to the entry of a module, behind its name
// The list is sorted, so we can cut it in half until the module is left
static bool find_entry(FILE *file, int library, const char *name)
{
    uint8_t data[4];
    char entry[NAME_SIZE];
    int16_t count;
    int32_t list_at;
    int low = 0;
    int high;

    go_to(file, 0x3B);
    if (!read_all(file, data, 4)) {
        bad_library(library);
    }
    go_to(file, get_long(data));
    if (!read_word(file, &count)) {
        bad_library(library);
    }
    list_at = (int32_t)ftell(file);
    high = count - 1;
    while (low <= high) {
        int middle = (low + high) / 2;
        int order;

        go_to(file, list_at + middle * ENTRY_SIZE);
        if (!read_all(file, entry, NAME_SIZE)) {
            bad_library(library);
        }
        order = strncmp(name, entry, NAME_SIZE);
        if (order == 0) {
            return true;
        }
        if (order > 0) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return false;
}

// Adds a module behind the object files, the library is behind the name in its entry
static void add_module(FILE *file, int library, const char *name)
{
    struct input_file *input = &files[file_count];
    uint8_t entry[36];

    // The date comes first, then the places of the parts
    if (!read_all(file, entry, sizeof entry)) {
        bad_library(library);
    }
    snprintf(input->name, PATH_SIZE, "%s", name);
    input->library = library;
    input->externals_at = get_long(entry + 8);
    input->code_at = get_long(entry + 20);
    input->globals_at = get_long(entry + 24);
    input->symbols_at = get_long(entry + 32);

    go_to(file, input->symbols_at);
    if (fgetc(file) == 0x7F) {
        input->symbols_at = 0; // The list is empty
    }

    go_to(file, get_long(entry + 12));
    if (!read_sections(file, input)) {
        bad_library(library);
    }
    for (int i = 0; i != input->section_count; i++) {
        struct section *section = &input->sections[i];

        // An offset is the address here
        section->has_address = section->offset != 0 || section->offset_segment != 0;
        section->placing = section->has_address ? 0 : FOLLOWS;
    }
    read_globals(file, file_count);
    file_count++;
}

static void open_module(const char *name)
{
    for (int i = 0; i != library_count; i++) {
        FILE *file = fopen(libraries[i], "rb");
        bool is_there;

        if (file == NULL) {
            printf("Can't Open File : %s \n", libraries[i]);
            stop();
        }
        is_there = find_entry(file, i, name);
        if (is_there) {
            add_module(file, i, name);
        }
        fclose(file);
        if (is_there) {
            return;
        }
    }
}

// Adds a module for each external symbol that no file defines, if there's one of that name
// The modules can need others, so we go through them too
void open_library_modules(void)
{
    if (library_count == 0) {
        return;
    }
    for (int i = 0; i != file_count; i++) {
        FILE *file = open_input(&files[i]);

        read_externals(file, i);
        fclose(file);
        for (int j = 0; j != external_count; j++) {
            const struct symbol *symbol = &externals[j].symbol;

            if ((symbol->flags[3] & NO_LIBRARY) != 0 || find_symbol(symbol->name) != NULL) {
                continue;
            }
            open_module(symbol->name);
            if (file_count == MAX_FILES) {
                printf("Maximum File Count Exceeded : %s\n", files[i].name);
                stop();
            }
        }
    }
}
