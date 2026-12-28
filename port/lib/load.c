// load.c
// Reads a library, see docs/FORMATS.md for how it looks

#include "librarian.h"

#include <stdlib.h>
#include <string.h>

#define READ_ERROR "Read Error : "

// Goes to a list that starts with its size, and reads that
static bool read_count(FILE *file, int32_t *at, int16_t *count)
{
    go_to(file, *at);
    if (!read_word(file, count)) {
        report_name(READ_ERROR, library.path);
        return false;
    }
    *at = (int32_t)ftell(file);
    return true;
}

static bool read_globals(FILE *file, struct module *module)
{
    char record[SYMBOL_SIZE];

    for (int i = 0; i != (uint16_t)module->globals; i++) {
        if (!read_all(file, record, SYMBOL_SIZE)) {
            report_name(READ_ERROR, library.path);
            return false;
        }
        if (find_symbol(record) != 0) {
            report_double(record, library.path);
            return false;
        }
        add_symbol(record, module->number);
    }
    return true;
}

// Reads the entry of a module in the list at the end of the library
static bool read_entry(FILE *file, struct module *module)
{
    uint8_t data[28];
    int16_t flags;

    if (!read_all(file, module->name, NAME_SIZE) || !read_all(file, module->date, 8) ||
        !read_all(file, data, sizeof data) || !read_word(file, &flags)) {
        report_name(READ_ERROR, library.path);
        return false;
    }
    module->externals_at = get_long(data);
    module->sections_at = get_long(data + 4);
    module->code_size = get_long(data + 8);
    module->code_at = get_long(data + 12);
    module->globals_at = get_long(data + 16);
    module->symbols_size = get_long(data + 20);
    module->symbols_at = get_long(data + 24);
    module->flags = flags;
    return true;
}

// Reads the counts and the global symbols of a module
static bool read_contents(FILE *file, struct module *module)
{
    uint8_t sections;

    if (!read_count(file, &module->externals_at, &module->externals)) {
        return false;
    }
    go_to(file, module->sections_at);
    if (!read_all(file, &sections, 1)) {
        report_name(READ_ERROR, library.path);
        return false;
    }
    module->sections = sections;
    module->sections_at = (int32_t)ftell(file);

    return read_count(file, &module->globals_at, &module->globals) && read_globals(file, module);
}

// A module with an error stays in the list, but the library counts as corrupt
static bool read_modules(FILE *file)
{
    for (int i = 0; i < library.modules; i++) {
        if (library.next_number == MAX_MODULES) {
            report("Maximum Module Count Exceeded : ");
            return false;
        }
        struct module *module = new_module();
        if (module == 0) {
            return false;
        }
        module->number = library.next_number;
        strcpy(module->path, library.path);
        if (!read_entry(file, module)) {
            free(module);
            return false;
        }
        insert_module(module);
        show_modules();

        int32_t next = (int32_t)ftell(file);
        if (!read_contents(file, module)) {
            return false;
        }
        go_to(file, next);
        library.next_number++;
    }
    return true;
}

static bool read_header(FILE *file)
{
    uint8_t type;
    uint8_t data[314];

    if (!read_all(file, &type, 1)) {
        report_name(READ_ERROR, library.path);
        return false;
    }
    if (type != LIBRARY_FILE) {
        report_name("Incompatible Object Module : ", library.path);
        return false;
    }
    if (!read_all(file, data, sizeof data)) {
        report_name(READ_ERROR, library.path);
        return false;
    }
    library.cpu = data[0];
    library.segment_digits = data[1];
    library.address_digits = data[2];
    library.unknown = data[15];
    library.record_size = data[16];
    library.fill = data[17];
    memcpy(library.options, data + 18, sizeof library.options);

    int32_t externals_at = 1 + sizeof data;
    int32_t globals_at = get_long(data + 3);
    int32_t sections_at = get_long(data + 7);
    int32_t modules_at = get_long(data + 58);
    return read_count(file, &externals_at, &library.externals) &&
           read_count(file, &sections_at, &library.sections) &&
           read_count(file, &globals_at, &library.globals) &&
           read_count(file, &modules_at, &library.modules);
}

void load_library(void)
{
    FILE *file = fopen(library.path, "rb");

    if (file == NULL) {
        report_name("Cannot Open File : ", library.path);
        library.is_corrupt = true;
        return;
    }
    if (!read_header(file) || !read_modules(file)) {
        library.is_corrupt = true;
    }
    fclose(file);
}
