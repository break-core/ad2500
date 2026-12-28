// crossref.c
// Lists all symbols with the lines that use them, and writes them for the linker

#include "assembler.h"

#define NAME_COLUMN 54 // Where the lines that use a symbol start

static struct symbol **symbols;
static int symbol_count;

static void count_symbol(struct symbol *symbol)
{
    symbol_count += symbol != location_symbol;
}

static void collect_symbol(struct symbol *symbol)
{
    if (symbol != location_symbol) {
        symbols[symbol_count++] = symbol;
        symbol->state |= IS_LISTED;
    }
}

// Lower case counts as upper case here
static int compare_symbols(const void *a, const void *b)
{
    const char *first = (*(struct symbol *const *)a)->name;
    const char *second = (*(struct symbol *const *)b)->name;

    for (; *first != 0 || *second != 0; first++, second++) {
        int difference = (signed char)to_upper(*first) - (signed char)to_upper(*second);

        if (difference != 0) {
            return difference;
        }
    }
    return 0;
}

// Sorts by name. When two names are the same, the last one comes first.
static void sort_symbols(void)
{
    struct symbol **sorted = get_memory((size_t)symbol_count * sizeof *sorted + 1);

    // A merge sort, because qsort doesn't care about the order of equal names
    for (int size = 1; size < symbol_count; size *= 2) {
        for (int start = 0; start < symbol_count; start += 2 * size) {
            int middle = start + size < symbol_count ? start + size : symbol_count;
            int end = start + 2 * size < symbol_count ? start + 2 * size : symbol_count;
            int left = start;
            int right = middle;

            for (int i = start; i != end; i++) {
                bool takes_left =
                    right == end ||
                    (left != middle && compare_symbols(&symbols[left], &symbols[right]) < 0);

                sorted[i] = takes_left ? symbols[left++] : symbols[right++];
            }
        }
        memcpy(symbols, sorted, (size_t)symbol_count * sizeof *sorted);
    }
    free(sorted);
}

static void write_symbol(const struct symbol *symbol)
{
    add_byte(&object, 7);
    add_byte(&object, (int)strlen(symbol->name));
    add_text(&object, symbol->name);
    add_byte(&object, symbol->flags);
    add_byte(&object, symbol->type);
    add_byte(&object, symbol->data_size);
    add_byte(&object, 0);
    add_byte(&object, symbol->float_size);
    add_byte(&object, 0);
    add_byte(&object, symbol->section);
    add_bytes(&object, symbol->value.bytes, 4);
}

// The linker puts the final address into the listing
static void write_position(const struct symbol *symbol, int kind)
{
    add_byte(&object, kind);
    add_position(&object, listing_position());
    add_byte(&object, symbol->section);
}

static void add_value(const struct symbol *symbol)
{
    bool is_marked = options.has_link_listing && (symbol->flags & IN_SECTION) != 0;

    if (options.has_link_listing) {
        show_text();
    }
    if ((symbol->flags & IS_EXTERNAL) != 0) {
        add_text(&listing_text, "  ");
        if (is_marked) {
            char name[NAME_SIZE] = {0};

            memcpy(name, symbol->name, strlen(symbol->name));
            write_position(symbol, 0x10);
            add_bytes(&object, name, sizeof name);
        }
        add_text(&listing_text, "External  ");
        return;
    }
    add_byte(&listing_text, ' ');
    if (is_marked) {
        write_position(symbol, 0x0E);
        add_bytes(&object, symbol->value.bytes, 4);
    }
    add_byte(&listing_text, ' ');
    for (int i = 3; i >= 0; i--) {
        add_hex(symbol->value.bytes[i]);
    }
    add_text(&listing_text, "  ");
}

static void add_uses(const struct symbol *symbol)
{
    int column = 0;

    for (size_t i = 0; i != symbol->uses.size; i += sizeof(uint16_t)) {
        char text[16];
        uint16_t number;

        if (column == listing.reference_columns) {
            add_byte(&listing_text, '\n');
            show_text();
            start_page();
            add_fill(&listing_text, ' ', NAME_COLUMN);
            column = 0;
        }
        column++;
        memcpy(&number, symbol->uses.data + i, sizeof number);
        snprintf(text, sizeof text, "  %5u", (unsigned)number);
        add_text(&listing_text, text);
    }
}

static void list_symbol(const struct symbol *symbol)
{
    char text[NAME_SIZE + 32];
    bool is_label = (symbol->flags & (IS_EQUATE | IS_VARIABLE)) == 0;

    if (symbol->line == 0) {
        add_text(&listing_text, "  Pre");
    } else {
        snprintf(text, sizeof text, "%5u", (unsigned)symbol->line);
        add_text(&listing_text, text);
    }
    snprintf(text, sizeof text, "    %-32s%c", symbol->name, is_label ? ' ' : '=');
    add_text(&listing_text, text);
    add_value(symbol);
    add_uses(symbol);
    add_byte(&listing_text, '\n');
    show_text();
}

// Returns where the symbols start in the object file
uint32_t list_symbols(void)
{
    uint32_t symbols_at = (uint32_t)object.size;

    if (!options.has_cross_reference && !options.writes_symbols) {
        return symbols_at;
    }
    symbol_count = 0;
    for_each_symbol(count_symbol);
    symbols = get_memory((size_t)symbol_count * sizeof *symbols + 1);
    symbol_count = 0;
    for_each_symbol(collect_symbol);
    sort_symbols();

    if (options.has_cross_reference) {
        listing.targets = listing.chosen_targets;
        listing.lines = listing.page_size + 1;
        listing.title[0] = 0;
        strcpy(listing.subtitle,
               "Defined            Symbol Name               Value              References");
    }
    for (int i = 0; i != symbol_count; i++) {
        start_page();
        if (options.writes_symbols && (symbols[i]->flags & (IS_EXTERNAL | IS_SECTION)) == 0) {
            write_symbol(symbols[i]);
        }
        if (options.has_cross_reference) {
            list_symbol(symbols[i]);
        }
    }
    if (options.has_cross_reference) {
        add_byte(&listing_text, '\n');
        show_text();
    }
    free(symbols);
    return symbols_at;
}
