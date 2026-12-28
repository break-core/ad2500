// save.c
// Writes the library, see docs/FORMATS.md for how it looks

#include "librarian.h"

#define LAST_SYMBOL 0x7F // Ends the list of all symbols of a module

static FILE *out;

static bool write_all(const void *data, int size)
{
    if (fwrite(data, 1, (size_t)size, out) != (size_t)size) {
        report_name("Write Error : ", library.temporary);
        return false;
    }
    return true;
}

static bool write_byte(int value)
{
    uint8_t data = (uint8_t)value;
    return write_all(&data, 1);
}

static bool write_word(int value)
{
    return write_byte(value) && write_byte(value >> 8);
}

static bool write_long(int32_t value)
{
    return write_word(value) && write_word(value >> 16);
}

static int32_t here(void)
{
    return (int32_t)ftell(out);
}

// Copies bytes from the file of a module to the library
static bool copy(FILE *file, struct module *module, int32_t size)
{
    static uint8_t buffer[0x4000];

    while (size > 0) {
        int part = size < (int32_t)sizeof buffer ? size : (int32_t)sizeof buffer;
        if (!read_all(file, buffer, part)) {
            report_name("Read Error : ", module->path);
            return false;
        }
        if (!write_all(buffer, part)) {
            return false;
        }
        size -= part;
    }
    return true;
}

static bool copy_externals(FILE *file, struct module *module)
{
    go_to(file, module->externals_at);
    module->externals_at = here();
    return write_word(module->externals) &&
           copy(file, module, (uint16_t)module->externals * SYMBOL_SIZE);
}

static bool copy_sections(FILE *file, struct module *module)
{
    go_to(file, module->sections_at);
    module->sections_at = here();
    return write_byte(module->sections) && copy(file, module, module->sections * SECTION_SIZE);
}

// In an object file, the code ends at the count of the global symbols
static bool copy_code(FILE *file, struct module *module)
{
    if (module->from_object) {
        module->code_size = module->globals_at - 2 - module->code_at;
    }
    go_to(file, module->code_at);
    module->code_at = here();
    return copy(file, module, module->code_size);
}

static bool copy_globals(FILE *file, struct module *module)
{
    go_to(file, module->globals_at);
    module->globals_at = here();
    return write_word(module->globals) &&
           copy(file, module, (uint16_t)module->globals * SYMBOL_SIZE);
}

// Copies the list of all symbols
// Each one has a type, the size of its name, the name, 7 bytes of flags and the value
static bool copy_symbols(FILE *file, struct module *module)
{
    int value_size = library.segment_digits / 2 + library.address_digits / 2;
    uint8_t start[2] = {LAST_SYMBOL};
    int32_t at = module->symbols_at;

    module->symbols_at = here();
    if (at != 0) {
        go_to(file, at);
        for (;;) {
            if (!read_all(file, &start[0], 1)) {
                report_name("Read Error : ", module->path);
                return false;
            }
            if (start[0] == LAST_SYMBOL) {
                break;
            }
            if (!read_all(file, &start[1], 1)) {
                report_name("Read Error : ", module->path);
                return false;
            }
            if (!write_all(start, 2) || !copy(file, module, start[1] + 7 + value_size)) {
                return false;
            }
        }
    }
    if (!write_byte(LAST_SYMBOL)) {
        return false;
    }
    module->symbols_size = here() - module->symbols_at;
    return true;
}

// Runs one of the functions above for every module
static bool copy_all(bool (*copy_part)(FILE *file, struct module *module))
{
    for (struct module *module = first_module; module != 0; module = module->next) {
        FILE *file = fopen(module->path, "rb");
        if (file == NULL) {
            report_name("Cannot Open File : ", module->path);
            return false;
        }
        bool ok = copy_part(file, module);
        fclose(file);
        if (!ok) {
            return false;
        }
    }
    return true;
}

static bool write_list(void)
{
    if (!write_word(library.modules)) {
        return false;
    }
    for (struct module *module = first_module; module != 0; module = module->next) {
        if (!write_all(module->name, NAME_SIZE) || !write_all(module->date, 8) ||
            !write_long(module->externals_at) || !write_long(module->sections_at) ||
            !write_long(module->code_size) || !write_long(module->code_at) ||
            !write_long(module->globals_at) || !write_long(module->symbols_size) ||
            !write_long(module->symbols_at) || !write_word(module->flags)) {
            return false;
        }
    }
    return true;
}

// The positions stay empty until everything else is in the file
static bool write_header(void)
{
    static const uint8_t empty[256];

    return write_byte(LIBRARY_FILE) && write_byte(library.cpu) &&
           write_byte(library.segment_digits) && write_byte(library.address_digits) &&
           write_all(empty, 12) && write_byte(library.unknown) && write_byte(library.record_size) &&
           write_byte(library.fill) && write_all(library.options, sizeof library.options) &&
           write_all(empty, 256);
}

static bool write_library(void)
{
    if (!write_header() || !write_word(library.externals) || !copy_all(copy_externals)) {
        return false;
    }
    int32_t sections_at = here();
    if (!write_word(library.sections) || !copy_all(copy_sections) || !copy_all(copy_code)) {
        return false;
    }
    int32_t globals_at = here();
    if (!write_word(library.globals) || !copy_all(copy_globals)) {
        return false;
    }
    int32_t symbols_at = here();
    if (!copy_all(copy_symbols)) {
        return false;
    }
    int32_t list_at = here();
    if (!write_list()) {
        return false;
    }

    go_to(out, 4);
    if (!write_long(globals_at) || !write_long(sections_at) || !write_long(symbols_at)) {
        return false;
    }
    go_to(out, 59);
    return write_long(list_at);
}

// Writes the library to a temporary file
// The modules still come from the files they are in, and one of those can be the old library
void save_library(void)
{
    show_progress("Saving Library : ", library.path);
    out = fopen(library.temporary, "wb");
    if (out == NULL) {
        report_name("Cannot Create New Library : ", library.path);
        return;
    }
    write_library();
    fclose(out);
}
