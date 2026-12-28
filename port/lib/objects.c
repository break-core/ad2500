// objects.c
// Takes modules out of object files, for ADD and REP

#include "librarian.h"

#include <string.h>

#define READ_ERROR "Read Error : "

static bool is_packed;
static int32_t next_at; // Next module of a packed file

// The module's symbol has one more character in front than its name
static bool has_prefix;

// Reads the place of the next module of a packed file, and the name of this one
// Starts after the type byte
// In a damaged file the next one can be before this one, the original went in circles then
static bool read_packed(FILE *file, int32_t *next, char *name)
{
    uint8_t data[4];

    fseek(file, 62, SEEK_CUR);
    if (!read_all(file, data, 4)) {
        return false;
    }
    *next = get_long(data);
    if (*next <= ftell(file)) {
        return false;
    }
    fseek(file, 4, SEEK_CUR);
    return read_all(file, name, NAME_SIZE);
}

// Goes to a module of a packed file and takes its name
static bool take_module(FILE *file, int32_t at, const char *path)
{
    uint8_t type;

    go_to(file, at);
    if (!read_all(file, &type, 1)) {
        report_name(READ_ERROR, path);
        return false;
    }
    if (type == OBJECT_FILE) {
        return false; // That was the last one
    }
    if (!read_packed(file, &next_at, wanted_module)) {
        report_name(READ_ERROR, path);
        return false;
    }
    go_to(file, at + 1);
    return true;
}

// Goes to the wanted module of a packed file
static bool find_packed(FILE *file)
{
    int32_t at = 0;
    int32_t next;
    uint8_t type;
    char name[NAME_SIZE];

    for (;;) {
        go_to(file, at);
        if (!read_all(file, &type, 1)) {
            report_name(READ_ERROR, error_name);
            return false;
        }
        if (type == OBJECT_FILE) {
            return false;
        }
        if (!read_packed(file, &next, name)) {
            report_name(READ_ERROR, error_name);
            return false;
        }
        if (strncmp(wanted_module, name, NAME_SIZE) == 0) {
            go_to(file, at + 1);
            return true;
        }
        at = next;
    }
}

// Goes to the first module we want
static bool find_first(FILE *file, const char *path)
{
    if (!is_packed) {
        return true;
    }
    if (wants_all) {
        return take_module(file, 0, error_name);
    }
    if (find_packed(file)) {
        return true;
    }
    strcpy(error_name, wanted_module);
    strcat(error_name, " in file ");
    strcat(error_name, path);
    report_name("Cannot Find Module : ", error_name);
    return false;
}

// The assembler can put a character in front of the module's symbol, the module takes that name
// BUG: every symbol sets the flag again, so it's only right for the last one
static void check_prefix(const char *record)
{
    has_prefix = false;
    if (!is_packed && strncmp(wanted_module, record, NAME_SIZE) != 0 &&
        strncmp(wanted_module, record + 1, NAME_SIZE - 1) == 0) {
        has_prefix = true;
        memcpy(wanted_module, record, NAME_SIZE);
    }
}

static bool read_globals(FILE *file, struct module *module, bool exists)
{
    char record[SYMBOL_SIZE];

    for (int i = 0; i != (uint16_t)module->globals; i++) {
        if (!read_all(file, record, SYMBOL_SIZE)) {
            report_name(READ_ERROR, module->path);
            return false;
        }
        check_prefix(record);
        struct symbol *symbol = find_symbol(record);
        if (symbol != 0 && (!exists || symbol->module != module->number)) {
            report_double(record, module->path);
            return false;
        }
        add_symbol(record, module->number);
    }
    return true;
}

// Reads the header and the global symbols of an object file, starts after the type byte
// BUG: a module that was already there gets counted twice
static bool read_object(FILE *file, struct module *module, bool exists)
{
    uint8_t data[314];
    uint8_t sections;

    if (!read_all(file, data, sizeof data)) {
        report_name(READ_ERROR, module->path);
        return false;
    }
    if (library.modules == 0) {
        library.cpu = data[0];
        library.segment_digits = data[1];
        library.address_digits = data[2];
        if (data[18] != 0) {
            memcpy(library.options, data + 18, sizeof library.options);
        }
    } else if (data[0] != library.cpu) {
        report_name("Incompatible Object Module : ", module->path);
        return false;
    }
    module->globals_at = get_long(data + 3);
    module->sections_at = get_long(data + 7);
    module->symbols_at = get_long(data + 11);
    library.unknown = data[15];
    library.record_size = data[16];
    library.fill = data[17];

    if (!read_word(file, &module->externals)) {
        report_name(READ_ERROR, module->path);
        return false;
    }
    library.externals += module->externals;
    module->externals_at = (int32_t)ftell(file);

    go_to(file, module->sections_at);
    if (!read_all(file, &sections, 1)) {
        report_name(READ_ERROR, module->path);
        return false;
    }
    module->sections = sections;
    library.sections += module->sections;
    module->sections_at = (int32_t)ftell(file);
    module->code_at = module->sections_at + module->sections * SECTION_SIZE;

    go_to(file, module->globals_at);
    if (!read_word(file, &module->globals)) {
        report_name(READ_ERROR, module->path);
        return false;
    }
    library.globals += module->globals;
    module->globals_at = (int32_t)ftell(file);
    return read_globals(file, module, exists);
}

// Fills a module with what the object file has. Returns false if the module has to go
static bool take_object(FILE *file, const char *path, struct module *module, bool exists)
{
    module->from_object = true;
    strcpy(module->date, today);
    strcpy(module->path, path);
    bool ok = read_object(file, module, exists);
    module->flags = has_prefix ? 1 : 0;
    strcpy(module->name, wanted_module);
    return ok;
}

// Adds the wanted module, or updates the one with the same name
static void add_object(FILE *file, const char *path)
{
    struct module *module = find_module(wanted_module);
    bool exists = module != 0;

    // BUG: they never say that the library is full
    if (library.next_number == MAX_MODULES) {
        return;
    }
    if (!exists) {
        module = new_module();
        if (module == 0) {
            return;
        }
        module->number = library.next_number;
    }
    bool ok = take_object(file, path, module, exists);
    show_progress("Adding Module : ", wanted_module);
    if (!exists) {
        library.modules++;
        library.next_number++;
        insert_module(module);
    }
    if (!ok) {
        remove_module(module);
    }
}

static void replace_object(FILE *file, const char *path)
{
    struct module *module = find_module(wanted_module);

    if (module == 0) {
        if (!wants_all) {
            // BUG: they forgot to set the name, so this shows an older one
            report_name("Undefined Module : ", error_name);
        }
        return;
    }
    bool ok = take_object(file, path, module, true);
    show_progress("Replacing Module : ", wanted_module);
    if (ok) {
        highlight(module);
    } else {
        remove_module(module);
    }
}

// Runs one of the two functions above for each module we want
static void take_modules(const char *path, void (*take)(FILE *file, const char *path))
{
    FILE *file = fopen(path, "rb");
    uint8_t type;

    if (file == NULL) {
        report_name("Cannot Open File : ", path);
        return;
    }
    if (!read_all(file, &type, 1)) {
        report_name(READ_ERROR, path);
    } else if (type != OBJECT_FILE && type != PACKED_FILE) {
        report_name("Incompatible Object Module : ", path);
    } else if (wants_all && type != PACKED_FILE) {
        report("Must Be A Packed Object File : ");
    } else {
        is_packed = type == PACKED_FILE;
        bool found = find_first(file, path);
        while (found) {
            take(file, path);
            if (!wants_all) {
                break;
            }
            show_modules();
            show_error();
            found = take_module(file, next_at, path);
        }
    }
    fclose(file);
}

void add_modules(const char *path)
{
    take_modules(path, add_object);
}

void replace_modules(const char *path)
{
    take_modules(path, replace_object);
}
