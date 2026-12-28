// symbols.c
// Hash table with the global symbols of the open library

#include "librarian.h"

#include <stdlib.h>
#include <string.h>

#define CHAINS 256

static struct symbol *chains[CHAINS];

// Finds the link to a symbol, or the empty one at the end of its chain
static struct symbol **find_link(const char *record)
{
    const uint8_t *name = (const uint8_t *)record;
    int sum = name[0] + name[1] + name[3] + name[5] + name[7] + name[9];
    struct symbol **link = &chains[sum % CHAINS];

    while (*link != 0 && strncmp(record, (*link)->record, NAME_SIZE) != 0) {
        link = &(*link)->next;
    }
    return link;
}

struct symbol *find_symbol(const char *record)
{
    return *find_link(record);
}

// Adds a symbol, or changes the one with the same name
void add_symbol(const char *record, int module)
{
    struct symbol **link = find_link(record);

    if (*link == 0) {
        *link = calloc(1, sizeof(struct symbol));
    }
    if (*link == 0) {
        report("Not Enough Memory : ");
        return;
    }
    memcpy((*link)->record, record, SYMBOL_SIZE);
    (*link)->module = module;
}

void remove_symbol(const char *record)
{
    struct symbol **link = find_link(record);
    struct symbol *symbol = *link;

    if (symbol != 0) {
        *link = symbol->next;
        free(symbol);
    }
}

void free_symbols(void)
{
    for (int i = 0; i < CHAINS; i++) {
        while (chains[i] != 0) {
            struct symbol *next = chains[i]->next;
            free(chains[i]);
            chains[i] = next;
        }
    }
}
