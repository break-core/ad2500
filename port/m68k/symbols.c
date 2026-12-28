// symbols.c
// The symbol table
//
// Pass 2 goes through the symbols in the same order as pass 1 made them,
// so it can tell when something moved.

#include "assembler.h"

#define BUCKET_COUNT 64

struct bucket {
    struct symbol *first;
    struct symbol *last;
    struct symbol *next; // What pass 2 expects next
};

// Local labels only count between two normal labels
// This has the labels of one such place
struct range {
    struct symbol *first;
    struct symbol *last;
    uint16_t labels_before; // Normal labels without local ones, in front of this place
    struct range *next;
};

static struct bucket buckets[BUCKET_COUNT];
static struct range *first_range;
static struct range *range;
static struct symbol *next_local;
static bool range_is_used; // A local label was defined since the last normal one
static bool range_is_open; // The local labels can be found

struct symbol *location_symbol; // The $
bool symbol_found;
static uint16_t next_symbol_id;

static struct bucket *get_bucket(const char *name)
{
    char letters[10] = {0};

    for (int i = 0; i != 10 && name[i] != 0; i++) {
        letters[i] = name[i];
    }
    return &buckets[(letters[0] + letters[1] + letters[3] + letters[5] + letters[7] + letters[9]) &
                    (BUCKET_COUNT - 1)];
}

static struct symbol *append_symbol(struct symbol **first, struct symbol **last,
                                    const struct symbol *symbol)
{
    struct symbol *copy = get_memory(sizeof *copy);

    *copy = *symbol;
    copy->next = NULL;
    if (*first == NULL) {
        *first = copy;
    } else {
        (*last)->next = copy;
    }
    *last = copy;
    return copy;
}

static void free_symbols(struct symbol *symbol)
{
    while (symbol != NULL) {
        struct symbol *next = symbol->next;

        free(symbol->uses.data);
        free(symbol);
        symbol = next;
    }
}

// Forgets everything, each module starts with an empty table
void clear_symbols(void)
{
    struct symbol symbol = {.name = "$", .flags = IN_SECTION};
    struct bucket *bucket = get_bucket("$");

    for (int i = 0; i != BUCKET_COUNT; i++) {
        free_symbols(buckets[i].first);
        buckets[i] = (struct bucket){0};
    }
    while (first_range != NULL) {
        struct range *next = first_range->next;

        free_symbols(first_range->first);
        free(first_range);
        first_range = next;
    }
    range = first_range = get_memory(sizeof *range);
    location_symbol = append_symbol(&bucket->first, &bucket->last, &symbol);
}

// Goes back to the start, for each pass
void rewind_symbols(void)
{
    for (int i = 0; i != BUCKET_COUNT; i++) {
        buckets[i].next = buckets[i].first;
    }
    get_bucket("$")->next = location_symbol->next;
    range = first_range;
    next_local = range->first;
    if (pass == 2) {
        range->labels_before--;
    }
    range_is_used = false;
    range_is_open = false;
    next_symbol_id = 1;
}

static struct symbol *search(struct symbol *symbol, const char *name)
{
    while (symbol != NULL && strncmp(symbol->name, name, NAME_SIZE) != 0) {
        symbol = symbol->next;
    }
    return symbol;
}

// Only looks, find_symbol also remembers that somebody used the symbol
struct symbol *look_up(const char *name)
{
    if (is_local_name(name)) {
        return range_is_open ? search(range->first, name) : NULL;
    }
    return search(get_bucket(name)->first, name);
}

// Looks for a symbol that is used in the current operand
struct symbol *find_symbol(const char *name)
{
    struct operand *info = &operands[operand];
    struct symbol *symbol = look_up(name);

    symbol_found = symbol != NULL;
    if (symbol == NULL) {
        info->is_undefined = true;
        return NULL;
    }
    symbol->state &= (uint8_t)~IS_UNUSED;
    if (symbol->flags & IS_EXTERNAL) {
        if (info->is_external) {
            report("MULTIPLE EXTERNALS IN SAME OPERAND");
        } else {
            info->is_external = true;
            info->external = (uint16_t)low_long(&symbol->value);
        }
    }
    if (symbol->flags & (IN_SECTION | IS_EXTERNAL)) {
        info->section = symbol->section;
    }
    if (symbol->line > line_number) {
        info->is_undefined = true;
    }
    if (symbol->type & IN_LOW_32K) {
        info->in_low_32k = true;
    } else if (symbol->type & IN_HIGH_32K) {
        info->in_high_32k = true;
    }
    if (symbol->has_address) {
        info->has_address = true;
    }
    if (pass == 2 && options.has_cross_reference) {
        add_bytes(&symbol->uses, &line_number, sizeof line_number);
    }
    return symbol;
}

static bool is_first_letter(char letter)
{
    return letter == '$' || letter == '_' || (letter >= 'A' && letter <= 'Z') ||
           (letter >= 'a' && letter <= 'z');
}

// Checks if the operation on this line is a word, the point in front of it is optional
static bool is_followed_by(const char *word)
{
    const char *text = cursor;

    if (line.is_external_list) {
        return false;
    }
    if (*text == '.') {
        text++;
    }
    for (; *word != 0; word++) {
        if (to_upper(*text++) != *word) {
            return false;
        }
    }
    return ends_word(*text);
}

// These can define the same symbol more than once
static bool defines_variable(void)
{
    return is_followed_by("VAR") || is_followed_by("DEFL") || is_followed_by("SET") ||
           is_followed_by("SECTION");
}

static struct symbol *step(struct symbol **next)
{
    struct symbol *symbol = *next;

    // Something is very different in this pass, there will be errors
    if (symbol == NULL) {
        return location_symbol;
    }
    *next = symbol->next;
    return symbol;
}

static void start_range(void)
{
    range->next = get_memory(sizeof *range);
    range = range->next;
}

static struct symbol *store_symbol(struct symbol *symbol, bool is_local)
{
    struct bucket *bucket = get_bucket(symbol->name);

    if (!range_is_used && options.makes_all_global && !line.is_external_list) {
        symbol->flags |= IS_GLOBAL;
    }
    if (is_local) {
        return append_symbol(&range->first, &range->last, symbol);
    }
    return append_symbol(&bucket->first, &bucket->last, symbol);
}

// Moves on to the local labels behind this normal label
static void enter_range(void)
{
    if (pass == 1) {
        range_is_open = false;
        if (range_is_used) {
            start_range();
        } else {
            range->labels_before++;
        }
    } else {
        if (range_is_used && range->next != NULL) {
            range = range->next;
            next_local = range->first;
        }
        range_is_open = range->labels_before == 0;
        if (!range_is_open) {
            range->labels_before--;
        }
    }
    range_is_used = false;
}

// Compares a label with the one from pass 1
static void check_symbol(const struct symbol *symbol)
{
    const struct symbol *old = look_up(symbol->name);

    if (old == NULL) {
        report("LABEL WAS NOT DEFINED ON PASS 1. (MIGHT CAUSE OTHER ERRORS)");
    } else if (old->line != symbol->line) {
        report("MULTIPLE DEFINED SYMBOL");
    } else if (!(old->flags & (IS_EXTERNAL | IS_EQUATE | IS_SECTION)) && !old->was_aligned &&
               memcmp(&old->value, &symbol->value, sizeof old->value) != 0) {
        report_moved_label();
    }
}

static struct symbol *add_variable(struct symbol *symbol)
{
    struct symbol *old;

    if (is_local_name(symbol->name)) {
        report("ILLEGAL LOCAL LABEL");
        return location_symbol;
    }
    if (!is_first_letter(*symbol->name)) {
        report(ILLEGAL_LABEL);
        return NULL;
    }
    old = look_up(symbol->name);
    if (pass == 1) {
        return old != NULL ? old : store_symbol(symbol, false);
    }
    if (old == NULL) {
        return location_symbol;
    }
    // Only the first line with it made a symbol
    return old->line == symbol->line ? step(&get_bucket(symbol->name)->next) : old;
}

// Adds a label with the current address, the cursor has to be behind it
// Returns NULL when the label isn't a symbol
struct symbol *add_symbol(const char *name)
{
    struct symbol symbol = {
        .value = section->location,
        .section = (uint8_t)section->number,
        .flags = options.is_absolute ? 0 : IN_SECTION,
        .type = section->type,
        .has_address = true,
        .line = line_number,
    };
    bool is_local = is_local_name(name);
    struct symbol *result;

    if (is_skipping()) {
        return NULL;
    }
    skip_blanks();
    snprintf(symbol.name, sizeof symbol.name, "%s", name);
    if (is_followed_by("MACRO")) {
        strcpy(line.macro_name, symbol.name);
        return NULL;
    }
    symbol.id = next_symbol_id++;
    if (strcmp(name, "$") == 0) {
        return location_symbol;
    }
    if (is_followed_by("ENDS")) {
        return NULL;
    }
    if (defines_variable()) {
        return add_variable(&symbol);
    }
    if (is_local) {
        range_is_used = true;
        if (pass == 1) {
            range_is_open = true;
            return store_symbol(&symbol, true);
        }
        result = step(&next_local);
        check_symbol(&symbol);
        return result;
    }
    if (!is_first_letter(*name)) {
        report(ILLEGAL_LABEL);
        return NULL;
    }
    if (pass == 1) {
        enter_range();
        return store_symbol(&symbol, false);
    }
    result = step(&get_bucket(symbol.name)->next);
    enter_range();
    check_symbol(&symbol);
    return result;
}

// Calls a function for all symbols that aren't local, in the order of the table
void for_each_symbol(void (*use)(struct symbol *symbol))
{
    for (int i = 0; i != BUCKET_COUNT; i++) {
        for (struct symbol *symbol = buckets[i].first; symbol != NULL; symbol = symbol->next) {
            use(symbol);
        }
    }
}

// Makes the record of a symbol in the object file
void add_symbol_record(struct buffer *buffer, const struct symbol *symbol)
{
    char name[NAME_SIZE] = {0};

    memcpy(name, symbol->name, strlen(symbol->name));
    add_bytes(buffer, name, sizeof name);
    add_bytes(buffer, symbol->value.bytes, NUMBER_SIZE);
    add_fill(buffer, 0, 2); // Segment, not for the 68000
    add_byte(buffer, symbol->section);
    add_byte(buffer, symbol->flags);
    add_byte(buffer, symbol->type);
    add_byte(buffer, symbol->data_size);
    add_byte(buffer, symbol->state);
    add_byte(buffer, symbol->float_size);
    add_byte(buffer, (symbol->has_address ? 4 : 0) | symbol->was_aligned);
    add_fill(buffer, 0, 3);
    add_byte(buffer, symbol->line);
    add_byte(buffer, symbol->line >> 8);
    add_byte(buffer, symbol->id);
    add_byte(buffer, symbol->id >> 8);
    add_byte(buffer, 0);
}
