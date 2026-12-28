// directives.c
// The table of all directives, and the ones for settings and symbols

#include "assembler.h"

#define TITLE_SIZE 0x57

// Reads ON or OFF
static bool read_switch(void)
{
    if (to_upper(cursor[0]) == 'O' && to_upper(cursor[1]) == 'N') {
        if (ends_word(cursor[2])) {
            cursor += 2;
            return true;
        }
    } else if (to_upper(cursor[0]) == 'O' && to_upper(cursor[1]) == 'F' &&
               to_upper(cursor[2]) == 'F') {
        cursor += 3;
        if (ends_word(*cursor)) {
            return false;
        }
    }
    report(ILLEGAL_ARGUMENT);
    return false;
}

// Moves behind a comma, returns false when there is none
static bool read_separator(void)
{
    skip_blanks();
    if (*cursor != ',') {
        return false;
    }
    cursor++;
    return true;
}

// Reads a text in quotes, but only keeps what fits
static bool read_quoted(char *text, int size)
{
    int i = 0;

    if (*cursor != '"') {
        report(SYNTAX_ERROR);
        return false;
    }
    for (cursor++; *cursor != '"' && *cursor != '\n' && i != size - 1; cursor++) {
        text[i++] = *cursor;
    }
    text[i] = 0;
    if (*cursor != '"') {
        report(SYNTAX_ERROR);
    }
    while (!is_blank(*cursor) && *cursor != '\n') {
        cursor++;
    }
    return true;
}

// Symbols

static void show_value(void)
{
    line.format = AS_VALUE;
    shown_value = value;
}

// Reads the value for EQU and SET
static void read_symbol_value(bool is_variable)
{
    if (section->type == IN_LOW_32K) {
        read_signed(2);
        return;
    }
    read_expression();
    // BUG: SET checks the opposite of what EQU does
    if (section->type == IN_HIGH_32K && operands[1].is_relative != is_variable &&
        ((value.bytes[3] & value.bytes[2]) != 0xFF || (value.bytes[1] & 0x80) == 0)) {
        report_late(TOO_LARGE);
    }
}

// The symbol takes over what we know about its value
static void set_symbol(struct symbol *symbol, uint8_t kind)
{
    symbol->flags = (uint8_t)((symbol->flags | kind) & ~IN_SECTION);
    symbol->section = (uint8_t)operands[1].section;
    symbol->has_address = operands[1].has_address;
    if (operands[1].is_relative) {
        symbol->flags |= IN_SECTION;
    }
}

// EQU
static void set_equate(void)
{
    struct symbol *symbol = line.label;

    line.hides_address = true;
    line.format = AS_VALUE;
    section->flags |= SECTION_HAS_CODE;
    if (symbol == NULL) {
        report(MISSING_LABEL);
        return;
    }
    read_symbol_value(false);
    refuse_external(1);
    show_value();
    if (pass == 1) {
        symbol->value = value;
    } else if (memcmp(&symbol->value, &value, sizeof value) != 0) {
        report_moved_label();
    }
    set_symbol(symbol, IS_EQUATE);
    if (operands[1].is_external) {
        symbol->flags |= IS_EXTERNAL | IN_SECTION;
    }
    if (operands[1].in_low_32k) {
        symbol->type |= IN_LOW_32K;
    } else if (operands[1].in_high_32k) {
        symbol->type |= IN_HIGH_32K;
    }
}

// SET
static void set_variable(void)
{
    struct symbol *symbol = line.label;

    line.hides_address = true;
    line.format = AS_VALUE;
    if (symbol == NULL) {
        report(MISSING_LABEL);
        return;
    }
    section->flags |= SECTION_HAS_CODE;
    read_symbol_value(true);
    refuse_external(1);
    show_value();
    symbol->value = value;
    set_symbol(symbol, IS_VARIABLE);
    if (operands[1].is_external) {
        symbol->flags |= IS_EXTERNAL;
    }
}

// ASK, the user types a digit for the label
static void ask_value(void)
{
    char answer[LINE_SIZE];

    line.hides_address = true;
    line.format = AS_VALUE;
    if (line.label == NULL) {
        report(MISSING_LABEL);
        return;
    }
    if (pass == 1) {
        const char *argument = next_argument();

        for (; *cursor != '\n'; cursor++) {
            putchar(*cursor);
        }
        putchar(' ');
        if (argument != NULL) {
            answer[0] = *argument;
            printf("%c\n", answer[0]);
        } else {
            read_answer(answer);
            if (answer[0] == 0) {
                answer[0] = '\n'; // BUG: they use this like a digit, so the value is 218
            }
        }
        line.label->value = number_from((uint8_t)(answer[0] - '0'));
        line.label->flags = (uint8_t)((line.label->flags | IS_EQUATE) & ~IN_SECTION);
    }
    shown_value = number_from(line.label->value.bytes[0]);
}

// GLOBAL
static void declare_globals(void)
{
    char name[NAME_SIZE + 1];

    line.hides_address = true;
    // Pass 1 doesn't know all symbols yet
    if (pass == 1) {
        return;
    }
    do {
        struct symbol *symbol;

        read_word_text(name, sizeof name);
        symbol = find_symbol(name);
        if (symbol == NULL) {
            report(UNDEFINED_SYMBOL);
        } else {
            if ((symbol->flags & IS_EXTERNAL) != 0) {
                report(ILLEGAL_EXTERNAL);
            }
            symbol->flags |= IS_GLOBAL;
        }
    } while (read_separator());
}

// ABSOLUTE
static void use_absolute_labels(void)
{
    options.is_absolute = true;
    location_symbol->flags &= (uint8_t)~IN_SECTION;
}

// RELATIVE
static void use_relative_labels(void)
{
    options.is_absolute = false;
    location_symbol->flags |= IN_SECTION;
}

// LLCHAR
static void set_local_mark(void)
{
    line.hides_address = true;
    if (*cursor == '\n') {
        report(ILLEGAL_LABEL);
    } else {
        options.local_mark = *cursor++;
    }
}

// SYMBOLS
static void write_all_symbols(void)
{
    line.hides_address = true;
    options.writes_symbols = true;
}

// Numbers and strings

// RADIX
static void set_radix(void)
{
    static const struct {
        const char *name;
        int radix;
    } names[] = {{"B", 2}, {"2", 2},  {"Q", 8},   {"O", 8}, {"8", 8},
                 {"D", 0}, {"10", 0}, {"16", 16}, {"H", 16}};

    line.hides_address = true;
    options.radix = 0;
    if (ends_word(*cursor)) {
        return;
    }
    for (size_t i = 0; i != sizeof names / sizeof *names; i++) {
        size_t size = strlen(names[i].name);

        if (to_upper(cursor[0]) == names[i].name[0] &&
            (size == 1 || cursor[1] == names[i].name[1])) {
            cursor += size;
            options.radix = names[i].radix;
            return;
        }
    }
    cursor++;
    report(ILLEGAL_ARGUMENT);
}

// MASK
static void set_masks(void)
{
    line.hides_address = true;
    read_any_sign(1);
    options.and_mask = value.bytes[0];
    if (!read_separator()) {
        report(SYNTAX_ERROR);
        options.and_mask = 0xFF;
        options.or_mask = 0;
        return;
    }
    skip_blanks();
    read_any_sign(1);
    options.or_mask = value.bytes[0];
}

// Listing

static bool can_switch_listing(void)
{
    return pass == 1 ? listing.shows_pass_1 : listing.mode == SWITCHED_LISTING;
}

static void turn_listing_off(void)
{
    if (can_switch_listing()) {
        listing.targets = 0;
        line.is_forced = true;
    }
}

// LIST
static void set_listing(void)
{
    bool is_off =
        to_upper(cursor[0]) == 'O' && to_upper(cursor[1]) == 'F' && to_upper(cursor[2]) == 'F';

    line.hides_address = true;
    if (is_off && listing.mode == SWITCHED_LISTING) {
        // BUG: this can go below 0, which counts as a full page
        listing.lines--;
    }
    if (is_off && ends_word(cursor[3])) {
        cursor += 3;
        turn_listing_off();
        return;
    }
    if (to_upper(cursor[0]) == 'O' && to_upper(cursor[1]) == 'N' && ends_word(cursor[2])) {
        cursor += 2;
    }
    if (can_switch_listing()) {
        listing.targets = listing.chosen_targets;
    }
}

// NOLIST
static void stop_listing(void)
{
    line.hides_address = true;
    turn_listing_off();
}

// MLIST
static void list_macros(void)
{
    line.hides_address = true;
    options.lists_macros = true;
}

// MNLIST
static void hide_macros(void)
{
    line.hides_address = true;
    options.lists_macros = false;
}

// PASS1
static void list_pass_1(void)
{
    line.hides_address = true;
    listing.shows_pass_1 = read_switch();
    listing.targets = listing.shows_pass_1 ? listing.chosen_targets : 0;
    line.is_forced = true;
}

// PAGE
static void end_page(void)
{
    line.hides_address = true;
    if ((listing.targets & (TO_PRINTER | TO_DISK)) != 0) {
        listing.lines = listing.page_size;
    }
}

// PL
static void set_page_size(void)
{
    line.hides_address = true;
    read_unsigned(2);
    listing.page_size = value.bytes[0];
}

// PW
static void set_page_width(void)
{
    line.hides_address = true;
    read_unsigned(1);
    listing.width = (value.bytes[0] - 1) & 0xFF;
    listing.reference_columns = (listing.width - 55) / 7 - 1;
}

// TOP
static void set_top_margin(void)
{
    line.hides_address = true;
    read_unsigned(1);
    listing.top_margin = value.bytes[0];
}

static void read_title(char *title)
{
    int i = 0;

    line.hides_address = true;
    if (*cursor != '\n') {
        strcpy(title, "        ");
        for (i = 8; *cursor != '\n' && i != TITLE_SIZE; cursor++) {
            title[i++] = *cursor;
        }
        skip_line();
    }
    title[i] = 0;
}

static void set_title(void)
{
    read_title(listing.title);
}

static void set_subtitle(void)
{
    read_title(listing.subtitle);
}

// Settings for the linker

// LINKLIST
static void let_linker_list(void)
{
    line.hides_address = true;
    if (pass == 1 && (listing.chosen_targets & TO_DISK) != 0 && listing.chosen_mode != NO_LISTING) {
        options.has_link_listing = true;
    }
}

// OPTIONS
static void set_link_options(void)
{
    line.hides_address = true;
    for (size_t i = 0; i != sizeof options.link_options && !ends_word(*cursor); i++) {
        char letter = to_upper(*cursor);

        if (strchr("MNZDPSAXHET123", letter) != NULL) {
            options.link_options[i] = *cursor;
        } else {
            report(ILLEGAL_ARGUMENT);
        }
        // These need all symbols
        if (letter == 'M' || letter == 'N' || letter == 'Z') {
            options.writes_symbols = true;
        }
        cursor++;
        if (read_separator()) {
            skip_blanks();
        }
    }
}

// COMREC
static void put_comment(void)
{
    char text[0x51];

    line.hides_address = true;
    if (read_quoted(text, sizeof text)) {
        add_byte(&records_before, 9);
        add_bytes(&records_before, text, strlen(text) + 1);
    }
}

// FILLCHAR
static void set_fill(void)
{
    line.hides_address = true;
    read_any_sign(1);
    options.fill = value.bytes[0];
}

// RECSIZE
static void set_record_size(void)
{
    line.hides_address = true;
    read_unsigned(1);
    if (value.bytes[0] == 0) {
        report(ILLEGAL_ARGUMENT);
    }
    options.record_size = value.bytes[0];
}

// The rest

// MESSG
static void show_user_message(void)
{
    if (pass == 2) {
        for (; *cursor != '\n'; cursor++) {
            putchar(*cursor);
        }
        putchar('\n');
    }
}

// EXIT
static void exit_with_message(void)
{
    static char text[0x50];
    int i = 0;

    skip_blanks();
    if (*cursor == '"') {
        cursor++;
    } else {
        report(SYNTAX_ERROR);
    }
    for (; *cursor != '"' && *cursor != '\n' && i != sizeof text - 1; cursor++) {
        text[i++] = *cursor;
    }
    text[i] = 0;
    report(text);
    line.is_fatal = true;
}

struct directive {
    const char *name;
    void (*run)(void);
    bool *setting;           // For the ones that are only ON or OFF
    bool works_when_skipped; // Inside of a conditional that is false
};

// Sorted by name
static const struct directive directives[] = {
    {"=", set_equate, NULL, false},
    {"ABSOLUTE", use_absolute_labels, NULL, false},
    {"ARGCHK", NULL, &options.checks_arguments, false},
    {"ASCII", put_ascii, NULL, false},
    {"ASCLIST", NULL, &options.lists_all_bytes, false},
    {"ASK", ask_value, NULL, false},
    {"BLKB", fill_bytes, NULL, false},
    {"BLKL", fill_longs, NULL, false},
    {"BLKW", fill_words, NULL, false},
    {"BYTE", put_bytes, NULL, false},
    {"COMMENT", start_comment, NULL, false},
    {"COMREC", put_comment, NULL, false},
    {"COND", if_true, NULL, true},
    {"CONDLIST", NULL, &options.lists_conditionals, false},
    {"DATE", put_date, NULL, false},
    {"DB", put_bytes, NULL, false},
    {"DC.B", put_bytes, NULL, false},
    {"DC.L", put_longs, NULL, false},
    {"DC.W", put_words, NULL, false},
    {"DCB.B", fill_bytes, NULL, false},
    {"DCB.L", fill_longs, NULL, false},
    {"DCB.W", fill_words, NULL, false},
    {"DEFB", put_bytes, NULL, false},
    {"DEFL", set_variable, NULL, false},
    {"DEFS", reserve_bytes, NULL, false},
    {"DEFW", put_words, NULL, false},
    {"DL", put_longs, NULL, false},
    {"DOUBLE", put_doubles, NULL, false},
    {"DS", reserve_bytes, NULL, false},
    {"DS.B", fill_bytes, NULL, false},
    {"DS.L", fill_longs, NULL, false},
    {"DS.W", fill_words, NULL, false},
    {"DW", put_words, NULL, false},
    {"D_ALIGN", align_section, NULL, false},
    {"EJECT", end_page, NULL, true},
    {"ELSE", else_branch, NULL, true},
    {"END", set_entry, NULL, true},
    {"ENDC", end_if, NULL, true},
    {"ENDIF", end_if, NULL, true},
    {"ENDM", end_macro, NULL, false},
    {"ENDMOD", end_module, NULL, true},
    {"ENDS", end_section, NULL, false},
    {"EQU", set_equate, NULL, false},
    {"EQUAL", set_equate, NULL, false},
    {"EVEN", NULL, &options.aligns_data, false},
    {"EXIT", exit_with_message, NULL, false},
    {"EXTERN", declare_externals, NULL, false},
    {"EXTERNAL", declare_externals, NULL, false},
    {"FCB", put_bytes, NULL, false},
    {"FCC", put_delimited, NULL, false},
    {"FDB", put_words, NULL, false},
    {"FILLCHAR", set_fill, NULL, false},
    {"FLOAT", put_floats, NULL, false},
    {"F_ALIGN", align_section, NULL, false},
    {"GLOBAL", declare_globals, NULL, false},
    {"GLOBALS", NULL, &options.makes_all_global, false},
    {"HEADING", set_title, NULL, false},
    {"IF", if_true, NULL, true},
    {"IFABS", if_absolute, NULL, true},
    {"IFCLEAR", end_if, NULL, false},
    {"IFDEF", if_defined, NULL, true},
    {"IFDIFF", if_different, NULL, true},
    {"IFE", if_zero, NULL, true},
    {"IFEXT", if_external, NULL, true},
    {"IFFALSE", if_zero, NULL, true},
    {"IFMA", if_argument, NULL, true},
    {"IFN", if_true, NULL, true},
    {"IFNABS", if_relative, NULL, true},
    {"IFNDEF", if_not_defined, NULL, true},
    {"IFNDIFF", if_same, NULL, true},
    {"IFNEXT", if_not_external, NULL, true},
    {"IFNFALSE", if_true, NULL, true},
    {"IFNMA", if_no_argument, NULL, true},
    {"IFNREL", if_absolute, NULL, true},
    {"IFNSAME", if_different, NULL, true},
    {"IFNTRUE", if_zero, NULL, true},
    {"IFNZ", if_true, NULL, true},
    {"IFREL", if_relative, NULL, true},
    {"IFSAME", if_same, NULL, true},
    {"IFTRUE", if_true, NULL, true},
    {"IFZ", if_zero, NULL, true},
    {"INCLUDE", include_file, NULL, false},
    {"I_ALIGN", align_section, NULL, false},
    {"LEADZERO", NULL, &options.needs_leading_zero, false},
    {"LINKLIST", let_linker_list, NULL, false},
    {"LIST", set_listing, NULL, false},
    {"LLCHAR", set_local_mark, NULL, false},
    {"LONG", put_longs, NULL, false},
    {"LONGCHK", NULL, &options.checks_longs, false},
    {"LONGW", put_longs, NULL, false},
    {"LWORD", put_longs, NULL, false},
    {"L_ALIGN", align_section, NULL, false},
    {"MACDELIM", set_delimiters, NULL, false},
    {"MACEND", end_macro, NULL, false},
    {"MACEXIT", exit_macro, NULL, false},
    {"MACFIRST", NULL, &options.macros_first, false},
    {"MACLIST", NULL, &options.lists_macros, false},
    {"MACRO", define_macro, NULL, false},
    {"MASK", set_masks, NULL, true},
    {"MESSAGE", show_user_message, NULL, false},
    {"MESSG", show_user_message, NULL, false},
    {"MLIST", list_macros, NULL, false},
    {"MNLIST", hide_macros, NULL, false},
    {"MODULE", start_module, NULL, true},
    {"NAM", set_title, NULL, false},
    {"NLIST", stop_listing, NULL, false},
    {"NOLIST", stop_listing, NULL, false},
    {"OPTIONS", set_link_options, NULL, false},
    {"ORG", set_origin, NULL, false},
    {"ORIGIN", set_origin, NULL, false},
    {"PAG", end_page, NULL, true},
    {"PAGE", end_page, NULL, true},
    {"PASS1", list_pass_1, NULL, false},
    {"PL", set_page_size, NULL, true},
    {"PUBLIC", declare_globals, NULL, false},
    {"PW", set_page_width, NULL, true},
    {"P_ALIGN", align_section, NULL, false},
    {"RADIX", set_radix, NULL, false},
    {"RECSIZE", set_record_size, NULL, false},
    {"RELATIVE", use_relative_labels, NULL, false},
    {"RMB", reserve_bytes, NULL, false},
    {"SECTION", set_section, NULL, false},
    {"SET", set_variable, NULL, false},
    {"SPACES", NULL, &options.allows_blanks, false},
    {"SQUOTE", NULL, &options.allows_open_strings, false},
    {"STRING", put_bytes, NULL, false},
    {"STTL", set_subtitle, NULL, false},
    {"SUBTITLE", set_subtitle, NULL, false},
    {"SUBTTL", set_subtitle, NULL, false},
    {"SYMBOLS", write_all_symbols, NULL, false},
    {"TITLE", set_title, NULL, false},
    {"TOP", set_top_margin, NULL, false},
    {"TTL", set_title, NULL, false},
    {"TWOCHAR", NULL, &options.has_control_names, false},
    {"VAR", set_variable, NULL, false},
    {"WORD", put_words, NULL, false},
    {"XDEF", declare_globals, NULL, false},
    {"XREF", declare_externals, NULL, false},
};

#define DIRECTIVE_COUNT ((int)(sizeof directives / sizeof *directives))

static const struct directive *find_directive(const char *name)
{
    int first = 0;
    int end = DIRECTIVE_COUNT;

    while (first != end) {
        int middle = (first + end) / 2;
        int order = strcmp(name, directives[middle].name);

        if (order == 0) {
            return &directives[middle];
        }
        if (order < 0) {
            end = middle;
        } else {
            first = middle + 1;
        }
    }
    return NULL;
}

// Runs the directive of the line, returns false when it isn't one
bool run_directive(void)
{
    const char *name = operation.name;
    const struct directive *directive = find_directive(*name == '.' ? name + 1 : name);

    if (directive == NULL) {
        return false;
    }
    line.has_no_operands = true;
    if (is_skipping() && !directive->works_when_skipped) {
        return true;
    }
    if (directive->setting != NULL) {
        line.hides_address = true;
        *directive->setting = read_switch();
    } else {
        directive->run();
    }
    return true;
}
