// modules.c
// List of the modules in the open library, sorted by name

#include "librarian.h"

#include <stdlib.h>
#include <string.h>

struct module *first_module;

struct module *new_module(void)
{
    struct module *module = calloc(1, sizeof(struct module));

    if (module == 0) {
        report("Not Enough Memory : ");
    }
    return module;
}

struct module *find_module(const char *name)
{
    struct module *module = first_module;

    while (module != 0 && strcmp(name, module->name) != 0) {
        module = module->next;
    }
    return module;
}

// Two modules with the same name made the original hang here
void insert_module(struct module *module)
{
    struct module *before = 0;
    struct module *after = first_module;

    while (after != 0 && strcmp(module->name, after->name) >= 0) {
        before = after;
        after = after->next;
    }
    module->previous = before;
    module->next = after;
    if (before != 0) {
        before->next = module;
    } else {
        first_module = module;
    }
    if (after != 0) {
        after->previous = module;
    }
    highlight(module);
}

// Takes the global symbols of a module out of the symbol table
static void remove_globals(struct module *module)
{
    char record[SYMBOL_SIZE];
    FILE *file = fopen(module->path, "rb");

    if (file == NULL) {
        report_name("Read Error : ", module->path);
        return;
    }
    go_to(file, module->globals_at);
    for (int i = 0; i != (uint16_t)module->globals; i++) {
        if (read_all(file, record, SYMBOL_SIZE)) {
            remove_symbol(record);
        } else {
            report_name("Read Error : ", module->path);
        }
    }
    fclose(file);
}

void remove_module(struct module *module)
{
    library.externals -= module->externals;
    library.globals -= module->globals;
    library.sections -= module->sections;
    remove_globals(module);

    forget_module(module);
    if (module->previous != 0) {
        module->previous->next = module->next;
    } else {
        first_module = module->next;
    }
    if (module->next != 0) {
        module->next->previous = module->previous;
    }
    free(module);

    library.modules--;
    if (library.modules == 0) {
        redraw_later();
    }
}

void free_modules(void)
{
    while (first_module != 0) {
        struct module *next = first_module->next;
        if (next != 0) {
            next->previous = 0;
        }
        forget_module(first_module);
        free(first_module);
        first_module = next;
    }
}
