// symbols.c
// The global symbols of all files and the external symbols of one

#include "linker.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define BUCKETS 64

struct external *externals;
int external_count;

// Symbols with the same hash hang together, the oldest one comes first
static struct symbol *buckets[BUCKETS];
static int symbol_count;

static int hash_name(const char *name)
{
    char letters[NAME_SIZE + 1] = {0};

    memcpy(letters, name, strlen(name));
    return (letters[0] + letters[1] + letters[3] + letters[5] + letters[7] + letters[9]) &
           (BUCKETS - 1);
}

static bool read_symbol(FILE *file, struct symbol *symbol)
{
    uint8_t data[SYMBOL_SIZE];

    memset(symbol, 0, sizeof *symbol);
    if (!read_all(file, data, SYMBOL_SIZE)) {
        return false;
    }
    memcpy(symbol->name, data, NAME_SIZE);
    symbol->value = get_number(data + 32, 10);
    symbol->segment = (uint16_t)get_number(data + 42, 2);
    symbol->section = data[44];
    memcpy(symbol->flags, data + 45, sizeof symbol->flags);
    return true;
}

struct symbol *find_symbol(const char *name)
{
    struct symbol *symbol = buckets[hash_name(name)];

    while (symbol != NULL && strcmp(symbol->name, name) != 0) {
        symbol = symbol->next;
    }
    return symbol;
}

static void add_symbol(struct symbol *symbol)
{
    struct symbol **place = &buckets[hash_name(symbol->name)];

    while (*place != NULL) {
        place = &(*place)->next;
    }
    *place = symbol;
    symbol_count++;
}

// Reads the symbols a file defines for the others
// A name that's there already still gets added, but nobody will find it
void read_globals(FILE *file, int number)
{
    int16_t count;

    go_to(file, files[number].globals_at);
    if (!read_word(file, &count)) {
        printf("\nError Reading Global Symbols in : %s\n", files[number].name);
        stop();
    }
    for (int i = (uint16_t)count; i != 0; i--) {
        struct symbol *symbol = get_memory(sizeof *symbol);
        const struct symbol *other;

        if (!read_symbol(file, symbol)) {
            printf("\nError Reading Global Symbols in : %s\n", files[number].name);
            stop();
        }
        symbol->file = number;
        other = find_symbol(symbol->name);
        if (other != NULL) {
            show("Multiple Defined Global Symbol : %s\nFound in Files '%s'  &  '%s'\n\n",
                 symbol->name, files[other->file].name, files[number].name);
            error_count++;
        }
        add_symbol(symbol);
    }
}

// Reads the symbols a file wants from the others
void read_externals(FILE *file, int number)
{
    int16_t count = 0;
    bool is_good;

    go_to(file, files[number].externals_at);
    is_good = read_word(file, &count);
    external_count = (uint16_t)count;
    free(externals);
    externals = get_memory(external_count * sizeof *externals);
    for (int i = 0; is_good && i != external_count; i++) {
        is_good = read_symbol(file, &externals[i].symbol);
    }
    if (!is_good) {
        printf("Error Reading External Symbols in : %s\n", files[number].name);
        stop();
    }
}

// Adds the start of its section to a symbol, the first time someone uses it
void finish_symbol(struct symbol *symbol)
{
    const struct section *section;

    if ((symbol->flags[0] & IN_SECTION) == 0 || (symbol->flags[3] & IS_FINAL) != 0) {
        return;
    }
    section = get_section(symbol->file, symbol->section);
    symbol->value += section->start;
    symbol->segment += section->start_segment;
    symbol->flags[3] |= IS_FINAL;
}

struct listed {
    struct symbol *symbol;
    int position;
};

// Upper and lower case count as the same
// Of equal names the later one goes first
static int compare_names(const void *left, const void *right)
{
    const struct listed *a = left;
    const struct listed *b = right;
    const char *x = a->symbol->name;
    const char *y = b->symbol->name;

    while (*x != 0 && toupper((unsigned char)*x) == toupper((unsigned char)*y)) {
        x++;
        y++;
    }
    if (*x == 0 && *y == 0) {
        return b->position - a->position;
    }
    return toupper((unsigned char)*x) - toupper((unsigned char)*y);
}

// Returns all symbols in alphabetical order
struct symbol **sort_symbols(int *count)
{
    struct listed *list = get_memory(symbol_count * sizeof *list);
    struct symbol **sorted = get_memory(symbol_count * sizeof *sorted);

    *count = 0;
    for (int i = 0; i != BUCKETS; i++) {
        for (struct symbol *symbol = buckets[i]; symbol != NULL; symbol = symbol->next) {
            if ((symbol->flags[3] & NOT_LISTED) == 0) {
                list[*count].symbol = symbol;
                list[*count].position = *count;
                (*count)++;
            }
        }
    }
    qsort(list, *count, sizeof *list, compare_names);
    for (int i = 0; i != *count; i++) {
        sorted[i] = list[i].symbol;
    }
    free(list);
    return sorted;
}
