/*
 * Hash table of the global symbols of the open library.
 *
 * Module at 0722:0000 (linear 07220) in the target.
 */

#include "globals.h"
#include "symbols.h"

extern char *malloc();

struct symbol *hashtab[NHASH];

/* Hash of a symbol's name, from six of its characters */
hash(name)
char *name;
{
    int num;

    num =
        (*name + *(name + 1) + *(name + 3) + *(name + 5) + *(name + 7) + *(name + 9)) & (NHASH - 1);
    return num;
}

/* Find a symbol by name. Returns 0 when there is none */
struct symbol *findsym(name)
char *name;
{
    int num;
    struct symbol *sym;

    num = hash(name);
    sym = hashtab[num];
    for (;;) {
        if (sym == 0) {
            break;
        }
        g_index = strncmp(name, sym->name, SYMLEN);
        if (g_index == 0) {
            break;
        }
        sym = sym->next;
    }
    return sym;
}

/* Add a copy of a symbol at the end of its chain. Returns 0 without memory */
struct symbol *addsym(data)
char *data;
{
    int num;
    struct symbol *new;
    struct symbol *sym;

    new = malloc(sizeof(struct symbol));
    if (new != 0) {
        num = hash(data);
        sym = hashtab[num];
        new->next = 0;
        for (g_index = 0; g_index != SYMDATA; g_index++) {
            new->name[g_index] = *data++;
        }
        if (sym == 0) {
            hashtab[num] = new;
        } else {
            while (sym->next != 0) {
                sym = sym->next;
            }
            sym->next = new;
        }
    }
    return new;
}

/* Remove a symbol by name */
delsym(name)
char *name;
{
    int num;
    struct symbol *last;
    struct symbol *sym;

    num = hash(name);
    last = sym = hashtab[num];
    for (;;) {
        if (sym == 0) {
            break;
        }
        g_index = strncmp(name, sym->name, SYMLEN);
        if (g_index == 0) {
            if (sym == last) {
                hashtab[num] = sym->next;
            } else {
                last->next = sym->next;
            }
            free(sym);
            break;
        }
        last = sym;
        sym = sym->next;
    }
}

/* Free all symbols */
freesyms()
{
    struct symbol *sym;

    g_index = 0;
    while (g_index < NHASH) {
        sym = hashtab[g_index];
        if (sym != 0) {
            freechn(sym);
        }
        hashtab[g_index] = 0;
        g_index++;
    }
}

/* Free a chain of symbols, last one first */
freechn(sym)
struct symbol *sym;
{
    if (sym != 0) {
        freechn(sym->next);
        free(sym);
    }
}

/* Copy the record of a symbol */
copysym(from, to)
char *from;
char *to;
{
    for (g_index = 0; g_index != SYMDATA; g_index++) {
        to[g_index] = *from++;
    }
}
