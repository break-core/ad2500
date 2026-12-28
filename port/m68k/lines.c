// lines.c
// Takes a line apart into its label, operation and operands

#include "assembler.h"

#define MAX_WORD (NAME_SIZE + 1) // One more, so we can see when a name is too long

struct line line;
struct code code;
struct operand operands[OPERAND_COUNT];
int operand;
struct operation operation;
const char *cursor;
const char *quote_start;
uint16_t line_number;
struct number shown_value;

static bool is_in_comment;
static char comment_end;

void emit(int byte)
{
    if (code.size == CODE_SIZE) {
        report("TOO MUCH CODE ON ONE LINE");
        return;
    }
    code.bytes[code.size++] = (uint8_t)byte;
}

void clear_operand(int number)
{
    // BUG: the section stays, so equates have the one of some line before them
    int old_section = operands[number].section;

    operands[number] = (struct operand){.section = old_section};
}

// COMMENT, skips everything until the same character comes again
void start_comment(void)
{
    line.hides_address = true;
    if (*cursor != '\n') {
        comment_end = *cursor++;
        is_in_comment = true;
    }
}

void reset_lines(void)
{
    line_number = 0;
    is_in_comment = false;
}

static void clear_line(void)
{
    line = (struct line){0};
    for (int i = 0; i != OPERAND_COUNT; i++) {
        clear_operand(i);
    }
    memset(code.is_patched, 0, sizeof code.is_patched);
    code.size = 0;
    operand = 1;
    relocations.size = 0;
    references.size = 0;
    records_before.size = 0;
    records_after.size = 0;
    listing_text.size = 0;
}

static bool read_next_line(void)
{
    const char *error;

    clear_line();
    if (is_in_macro()) {
        read_macro_line();
        // The line could have used operands to calculate something
        error = line.error;
        clear_line();
        line.error = error;
        line.is_hidden = !options.lists_macros;
    } else if (!read_source_line()) {
        return false;
    }
    cursor = source_line;
    quote_start = cursor;
    return true;
}

// Skips the rest of a name that is too long
static void skip_name(bool stops_at_colon)
{
    while (!ends_word(*cursor) && !(stops_at_colon && *cursor == ':')) {
        cursor++;
    }
}

// A name behind blanks is only a label when it has a colon
static void read_indented_label(void)
{
    char name[MAX_WORD + 1];
    int size = 0;

    skip_blanks();
    for (; *cursor != ':'; cursor++) {
        if (ends_word(*cursor) || *cursor == '*') {
            cursor = source_line;
            return;
        }
        name[size++] = *cursor;
        if (size == MAX_WORD) {
            skip_name(false);
            cursor--;
            if (*cursor != ':') {
                cursor = source_line;
                return;
            }
            break;
        }
    }
    cursor++;
    name[size] = 0;
    line.label = add_symbol(name);
}

static void read_label(void)
{
    char name[MAX_WORD + 1];
    int size = 0;

    if (*cursor == '.') {
        return;
    }
    if (is_blank(*cursor)) {
        read_indented_label();
        return;
    }
    do {
        name[size++] = *cursor++;
        if (size == MAX_WORD) {
            skip_name(true);
        }
    } while (size != MAX_WORD && !is_blank(*cursor) && *cursor != '\n' && *cursor != ':');
    if (*cursor == ':') {
        cursor++;
    }
    name[size] = 0;
    line.label = add_symbol(name);
}

// Returns false when there is nothing behind the label
static bool read_operation(void)
{
    char word[MAX_WORD + 1] = {0};
    int size = 0;

    skip_blanks();
    if (*cursor == '\n') {
        return false;
    }
    if (*cursor == '*' || *cursor == ';') {
        line.hides_address = true;
        return false;
    }
    do {
        word[size++] = *cursor++;
    } while (size != MAX_WORD && !ends_word(*cursor));
    skip_name(false);

    memcpy(operation.text, word, NAME_SIZE);
    for (int i = 0; i != size + 1; i++) {
        operation.name[i] = to_upper(word[i]);
    }
    skip_blanks();
    quote_start = cursor;
    // BUG: broken instructions can show the letters of their name as a value
    for (int i = 0; i != NUMBER_SIZE; i++) {
        value.bytes[i] = (uint8_t)to_upper(word[i]);
    }
    return true;
}

// The name of a section works like a directive
static void run_section_name(void)
{
    const char *name = operation.text;
    struct symbol *symbol = find_symbol(*name == '.' ? name + 1 : name);

    if (symbol != NULL && (symbol->flags & IS_SECTION) != 0) {
        select_section(symbol);
    } else {
        report("ILLEGAL MNEMONIC");
    }
}

static bool run_macro(void)
{
    if (!call_macro()) {
        return false;
    }
    line.moves_address = true;
    return true;
}

static void run_operation(void)
{
    if (is_skipping()) {
        if (!run_directive()) {
            line.hides_address = true;
            line.has_no_operands = true;
        }
        return;
    }
    if (options.macros_first ? run_macro() || assemble_instruction()
                             : assemble_instruction() || run_macro()) {
        return;
    }
    if (!run_directive()) {
        run_section_name();
    }
}

// Only a comment can be behind the operands
static void check_end(void)
{
    if (line.has_no_operands && ends_word(cursor[-1])) {
        return;
    }
    if (!ends_word(*cursor)) {
        report("EXTRA CHARACTERS AT END OF OPERAND");
    }
}

static void assemble_line(void)
{
    location_symbol->value = section->location;
    location_symbol->section = (uint8_t)section->number;
    if (is_in_comment) {
        line.hides_address = true;
        is_in_comment = strchr(source_line, comment_end) == NULL;
        return;
    }
    if (*cursor == '\n' || *cursor == '*' || *cursor == ';') {
        line.hides_address = true;
        return;
    }
    read_label();
    if (read_operation()) {
        run_operation();
        check_end();
    } else if (!is_skipping()) {
        if (line.label != NULL) {
            align_location(2);
        }
        line.moves_address = true;
    }
}

static bool is_listed(void)
{
    if (line.error != NULL && (pass == 2 || !options.is_quiet || line.is_fatal)) {
        return true;
    }
    return !line.is_hidden && (line.is_forced || listing.targets != 0) &&
           (!is_skipping() || options.lists_conditionals);
}

// An error on the screen waits until the user saw it
static void wait_for_user(void)
{
    char answer[LINE_SIZE];

    if (pass == 2 && (listing.targets & (TO_PRINTER | TO_DISK)) == 0 &&
        (listing.mode == NO_LISTING || listing.mode == WHOLE_LISTING)) {
        read_answer(answer);
        listing.targets = TO_TERMINAL;
    }
}

static void finish_line(void)
{
    struct number size = number_from((uint32_t)code.size);

    last_line.size = 0;
    if (is_listed()) {
        error_count += line.error != NULL;
        list_line();
        if (line.is_fatal) {
            stop();
        }
        if (line.error != NULL) {
            wait_for_user();
        }
    }
    add_number(&section->location, &size);
    if (pass == 2) {
        write_record();
    } else if (code.size != 0) {
        section->is_used = true;
        add_number(&section->size, &size);
    }
}

// Runs one pass over the source
void assemble_lines(void)
{
    while (read_next_line()) {
        line_number++;
        start_page();
        if (is_defining_macro) {
            store_macro_line();
            check_end();
        } else {
            assemble_line();
        }
        finish_line();
    }
    if (conditionals.level != 0) {
        report("NESTED CONDITIONAL ASSEMBLY UNBALANCE DETECTED");
    } else if (is_defining_macro || is_in_macro()) {
        report("MISSING ENDM OR MACEND DIRECTIVE DETECTED AT END OF ASSEMBLY");
    }
    if (line.error != NULL) {
        error_count++;
        show_error();
        clear_line();
    }
}
