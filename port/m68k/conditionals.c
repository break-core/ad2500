// conditionals.c
// IF and its many variants

#include "assembler.h"

struct conditionals conditionals;

static int skip_depth; // How many of the open conditionals are false

void reset_conditionals(void)
{
    conditionals = (struct conditionals){0};
    skip_depth = 0;
}

bool is_skipping(void)
{
    return skip_depth != 0;
}

static void end_skipping(void)
{
    if (skip_depth != 0) {
        skip_depth--;
    }
}

// Closes everything that was opened after the saved state
void leave_conditionals(const struct conditionals *saved)
{
    for (; conditionals.level > saved->level; conditionals.level--) {
        end_skipping();
    }
    conditionals.active_level = saved->active_level;
}

// Returns false when the lines around it are skipped already
static bool start_conditional(void)
{
    line.hides_address = true;
    line.is_conditional = true;
    line.needs_symbols = true;
    conditionals.level++;
    if (is_skipping()) {
        line.has_no_operands = true;
        return false;
    }
    conditionals.active_level++;
    return true;
}

static void skip_unless(bool is_true)
{
    if (!is_true) {
        skip_depth++;
    }
}

static void test_value(bool wants_zero)
{
    if (!start_conditional()) {
        return;
    }
    symbol_found = true;
    read_expression();
    if (!symbol_found) {
        report(UNDEFINED_SYMBOL);
        return;
    }
    refuse_external(1);
    skip_unless(is_zero(&value) == wants_zero);
}

void if_true(void)
{
    test_value(false);
}

void if_zero(void)
{
    test_value(true);
}

static void test_defined(bool wants_defined)
{
    bool is_active = start_conditional();

    line.needs_symbols = false;
    line.tests_symbol = true;
    if (!is_active) {
        return;
    }
    operands[operand].is_undefined = false;
    symbol_found = true;
    read_expression();
    skip_unless((symbol_found && !operands[operand].is_undefined) == wants_defined);
}

void if_defined(void)
{
    test_defined(true);
}

void if_not_defined(void)
{
    test_defined(false);
}

static void test_external(bool wants_external)
{
    if (!start_conditional()) {
        return;
    }
    symbol_found = false;
    read_expression();
    skip_unless((symbol_found && operands[1].is_external) == wants_external);
}

void if_external(void)
{
    test_external(true);
}

void if_not_external(void)
{
    test_external(false);
}

static void test_relative(bool wants_relative)
{
    if (!start_conditional()) {
        return;
    }
    read_expression();
    refuse_external(1);
    skip_unless(operands[1].is_relative == wants_relative);
}

void if_relative(void)
{
    test_relative(true);
}

void if_absolute(void)
{
    test_relative(false);
}

static bool ends_text(char letter, bool is_quoted)
{
    return letter == '\n' || (is_quoted ? letter == '\'' : ends_word(letter) || letter == ',');
}

// Reads two texts with a comma between them, both can have quotes
static bool read_same_texts(void)
{
    const char *first = cursor;
    bool is_quoted = *cursor == '\'';

    cursor += strcspn(cursor, ",\n");
    if (*cursor != ',') {
        report(SYNTAX_ERROR);
        return false;
    }
    if (is_quoted) {
        cursor += strcspn(cursor, "'\n");
        if (*cursor != '\'') {
            report(SYNTAX_ERROR);
            return false;
        }
        first++;
    }
    cursor++;
    if (!is_quoted) {
        skip_blanks();
    }
    while (!ends_text(*first, is_quoted) && *first == *cursor) {
        first++;
        cursor++;
    }
    if (!ends_text(*first, is_quoted) || !ends_text(*cursor, is_quoted) ||
        (is_quoted && *cursor == '\n')) {
        skip_line();
        return false;
    }
    cursor += is_quoted;
    return true;
}

void if_same(void)
{
    if (start_conditional()) {
        skip_unless(read_same_texts());
    }
}

void if_different(void)
{
    if (start_conditional()) {
        skip_unless(!read_same_texts());
    }
}

// Checks if the macro call has an argument with this number
static bool read_argument_test(void)
{
    read_unsigned(1);
    return has_argument(value.bytes[0]);
}

void if_argument(void)
{
    if (start_conditional()) {
        skip_unless(read_argument_test());
    }
}

void if_no_argument(void)
{
    if (start_conditional()) {
        skip_unless(!read_argument_test());
    }
}

static void show_as_conditional(void)
{
    line.hides_address = true;
    line.is_conditional = true;
    if (!options.lists_conditionals) {
        line.is_hidden = true;
    }
}

void else_branch(void)
{
    show_as_conditional();
    if (conditionals.active_level == conditionals.level) {
        if (is_skipping()) {
            end_skipping();
        } else {
            skip_unless(false);
        }
    }
}

void end_if(void)
{
    show_as_conditional();
    if (conditionals.active_level == conditionals.level) {
        end_skipping();
        conditionals.active_level--;
    }
    conditionals.level--;
    if (conditionals.level < 0) {
        report("NESTED CONDITIONAL ASSEMBLY UNBALANCE DETECTED");
    }
}
