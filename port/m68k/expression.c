// expression.c
// Calculates expressions
//
// Values and operators wait on two stacks. An operator is used as soon as the next
// one doesn't bind tighter.

#include "assembler.h"

#define MAX_OPERATORS 64
#define MAX_VALUES 80
#define USABLE_VALUES 16

struct number value; // Of the last expression or term
struct expression_info expression;

struct operator
{
    const char *name;
    int binding;       // In the source
    int stack_binding; // While it waits on the stack
    bool (*apply)(void);
};

static const struct operator* operators[MAX_OPERATORS];
static int operator_count;

// Broken expressions like (1+)2 take values from below the stack, so it has some room there
static struct number stack[MAX_OPERATORS + MAX_VALUES];
static struct number *values; // The next free place

static int open_count;
static bool needs_value;

// Goes back to the last value
// BUG: this fails without a message when 16 values are waiting
static bool pop_value(void)
{
    if (values == stack + MAX_OPERATORS + USABLE_VALUES) {
        return false;
    }
    values--;
    return true;
}

// Leaves the first value at values[0] and the second one at values[1]
static bool pop_two(void)
{
    return pop_value() && pop_value();
}

static bool push_value(const struct number *number)
{
    if (values == stack + MAX_OPERATORS + MAX_VALUES) {
        report(SYNTAX_ERROR);
        return false;
    }
    *values++ = *number;
    return true;
}

// Most operators can't work with a value that only the linker knows
static void refuse_unknown(void)
{
    if (operands[operand].is_external) {
        report("LINKER WILL ONLY 'ADD' TO AN EXTERNAL");
    }
}

static bool apply_open(void)
{
    open_count++;
    return true;
}

static bool apply_add(void)
{
    if (!pop_two()) {
        return false;
    }
    add_number(&values[0], &values[1]);
    values++;
    return true;
}

static bool apply_subtract(void)
{
    if (!pop_two()) {
        return false;
    }
    subtract_number(&values[0], &values[1]);
    values++;
    return true;
}

static bool apply_multiply(void)
{
    refuse_unknown();
    value = number_from(0);
    if (!pop_two()) {
        return false;
    }
    value = values[0] = multiply(&values[0], &values[1]);
    values++;
    return true;
}

// Returns the rest too, the modulo operator needs it
static bool divide_values(struct number *rest)
{
    refuse_unknown();
    value = number_from(0);
    if (!pop_two()) {
        return false;
    }
    if (pass == 2 && is_zero(&values[1])) {
        value = values[0];
        report("ATTEMPTED DIVISION BY 0");
        return false;
    }
    values[0] = divide(&values[0], &values[1], rest);
    values++;
    return true;
}

static bool apply_divide(void)
{
    struct number rest;

    return divide_values(&rest);
}

static bool apply_modulo(void)
{
    struct number rest;

    if (!divide_values(&rest)) {
        return false;
    }
    values[-1] = rest;
    return true;
}

// Only looks at the low byte of the exponent
static bool apply_power(void)
{
    struct number result = number_from(1);

    refuse_unknown();
    if (!pop_two()) {
        return false;
    }
    for (int i = 0; i != values[1].bytes[0]; i++) {
        result = multiply(&result, &values[0]);
    }
    if (values[1].bytes[0] > 1) {
        value = result;
    }
    *values++ = result;
    return true;
}

static bool apply_plus(void)
{
    return true;
}

static bool apply_negate(void)
{
    refuse_unknown();
    if (!pop_value()) {
        return false;
    }
    negate_number(values++);
    return true;
}

static bool apply_not(void)
{
    refuse_unknown();
    if (!pop_value()) {
        return false;
    }
    invert_number(values++);
    expression.is_inverted = true;
    return true;
}

static bool apply_and(void)
{
    refuse_unknown();
    if (!pop_two()) {
        return false;
    }
    for (int i = 0; i != NUMBER_SIZE; i++) {
        values[0].bytes[i] &= values[1].bytes[i];
    }
    values++;
    return true;
}

static bool apply_or(void)
{
    refuse_unknown();
    if (!pop_two()) {
        return false;
    }
    for (int i = 0; i != NUMBER_SIZE; i++) {
        values[0].bytes[i] |= values[1].bytes[i];
    }
    values++;
    return true;
}

static bool apply_xor(void)
{
    refuse_unknown();
    if (!pop_two()) {
        return false;
    }
    for (int i = 0; i != NUMBER_SIZE; i++) {
        values[0].bytes[i] ^= values[1].bytes[i];
    }
    values++;
    return true;
}

// What we get when we take the second value from the first one
struct difference {
    bool is_zero;
    bool is_negative;
    bool is_below; // Without signs
};

static bool compare_values(struct difference *difference)
{
    refuse_unknown();
    if (!pop_two()) {
        return false;
    }
    difference->is_below = subtract_number(&values[0], &values[1]);
    difference->is_zero = is_zero(&values[0]);
    difference->is_negative = is_negative(&values[0]);
    return true;
}

static bool push_truth(bool is_true)
{
    *values++ = truth(is_true);
    return true;
}

static bool apply_equal(void)
{
    struct difference difference;

    return compare_values(&difference) && push_truth(difference.is_zero);
}

static bool apply_greater(void)
{
    struct difference difference;

    return compare_values(&difference) &&
           push_truth(!difference.is_zero && !difference.is_negative);
}

static bool apply_less(void)
{
    struct difference difference;

    return compare_values(&difference) && push_truth(difference.is_negative);
}

static bool apply_above(void)
{
    struct difference difference;

    return compare_values(&difference) && push_truth(!difference.is_zero && !difference.is_below);
}

static bool apply_below(void)
{
    struct difference difference;

    return compare_values(&difference) && push_truth(difference.is_below);
}

static bool apply_shift_right(void)
{
    refuse_unknown();
    if (!pop_two()) {
        return false;
    }
    shift_right(&values[0], values[1].bytes[0]);
    values++;
    return true;
}

static bool apply_shift_left(void)
{
    refuse_unknown();
    if (!pop_two()) {
        return false;
    }
    shift_left(&values[0], values[1].bytes[0]);
    values++;
    return true;
}

// The linker needs the low byte too, it can carry into the high one
static bool apply_high_byte(void)
{
    if (!pop_value()) {
        return false;
    }
    operands[operand].is_high_byte = true;
    operands[operand].lost_byte = values->bytes[0];
    *values = number_from(values->bytes[1]);
    values++;
    return true;
}

static bool apply_low_byte(void)
{
    if (!pop_value()) {
        return false;
    }
    operands[operand].is_low_byte = true;
    *values = number_from(values->bytes[0]);
    values++;
    return true;
}

static const struct operator open_operator = { "(", 7, 0, apply_open };

static const struct operator binary_operators[] = {
    {"+", 4, 4, apply_add},
    {"-", 4, 4, apply_subtract},
    {"*", 5, 5, apply_multiply},
    {"/", 5, 5, apply_divide},
    {"**", 6, 5, apply_power},
    {"\\", 7, 6, apply_not},
    {"!", 7, 6, apply_not},
    {"~", 7, 6, apply_not},
    {".NOT.", 7, 6, apply_not},
    {"&", 3, 3, apply_and},
    {".AND.", 3, 3, apply_and},
    {"^", 2, 2, apply_or},
    {".OR.", 2, 2, apply_or},
    {".XOR.", 2, 2, apply_xor},
    {"=", 1, 1, apply_equal},
    {".EQ.", 1, 1, apply_equal},
    {">", 1, 1, apply_greater},
    {".GT.", 1, 1, apply_greater},
    {"<", 1, 1, apply_less},
    {".LT.", 1, 1, apply_less},
    {".UGT.", 1, 1, apply_above},
    {".ULT.", 1, 1, apply_below},
    {".SHR.", 5, 4, apply_shift_right},
    {".SHL.", 5, 4, apply_shift_left},
    {".MOD.", 5, 5, apply_modulo},
    {".HIGH.", 7, 1, apply_high_byte},
    {".LOW.", 7, 1, apply_low_byte},
    {"", 0, 0, NULL},
};

// These have no value in front of them
static const struct operator unary_operators[] = {
    {"+", 7, 6, apply_plus},
    {"-", 7, 6, apply_negate},
    {"\\", 7, 6, apply_not},
    {"!", 7, 6, apply_not},
    {"~", 7, 6, apply_not},
    {"^", 7, 6, apply_not},
    {".NOT.", 7, 6, apply_not},
    {">", 7, 1, apply_high_byte},
    {".HIGH.", 7, 1, apply_high_byte},
    {"<", 7, 1, apply_low_byte},
    {".LOW.", 7, 1, apply_low_byte},
    {"", 0, 0, NULL},
};

// Checks if a character at the cursor, or right in front of it, is outside of quotes
static bool is_unquoted(char letter)
{
    const char *at = cursor;
    int quotes = 0;
    int in_a_row = 0;

    if (at[-1] == letter) {
        at--;
    }
    if (*at == letter && !(at[1] == '"' && at[-1] == '"') && !(at[1] == '\'' && at[-1] == '\'')) {
        return true;
    }
    for (const char *text = quote_start; text < at; text++) {
        if (*text == '"' || *text == '\'') {
            quotes++;
            in_a_row++;
        } else {
            // Three in a row are a quote inside of quotes
            quotes -= in_a_row == 3;
            in_a_row = 0;
        }
    }
    return quotes % 2 == 0;
}

static const struct operator* find_operator(const struct operator* table, const char *name)
{
    for (; *table->name != 0; table++) {
        if (strcmp(table->name, name) == 0) {
            return table;
        }
    }
    return NULL;
}

// Copies a word like .AND. that is an operator
static int read_word_operator(char *name)
{
    for (int size = 4; size <= 6; size++) {
        if (memchr(cursor, 0, (size_t)size) != NULL) {
            return 0;
        }
        if (cursor[size - 1] == '.') {
            for (int i = 0; i != size; i++) {
                name[i] = to_upper(cursor[i]);
            }
            name[size] = 0;
            return find_operator(binary_operators, name) != NULL ? size : 0;
        }
    }
    return 0;
}

// Copies the operator at the cursor and returns its size, 0 when there is none
static int read_operator(char *name, bool starts_term)
{
    if (*cursor == '.') {
        return read_word_operator(name);
    }
    if (*cursor == 0 || strchr("(+-*/\\!&^=><~)", *cursor) == NULL || !is_unquoted(*cursor)) {
        return 0;
    }
    name[0] = *cursor;
    name[1] = 0;
    if (*cursor == '*' && cursor[1] == '*') {
        strcpy(name, "**");
        return 2;
    }
    if ((*cursor == '<' || *cursor == '>') && cursor[1] == *cursor) {
        return 0;
    }
    // Where we need a value, this is the address of the line
    if (*cursor == '*' && starts_term && (needs_value || values == stack + MAX_OPERATORS)) {
        return 0;
    }
    return 1;
}

// Size of the operator at the cursor, for text that isn't an expression
int operator_size(void)
{
    char name[8];

    return read_operator(name, false);
}

static bool push_operator(const struct operator* operator)
{
    if (operator_count == MAX_OPERATORS) {
        report(SYNTAX_ERROR);
        return false;
    }
    operators[operator_count++] = operator;
    needs_value = true;
    return true;
}

static bool apply_last_operator(void)
{
    bool is_ok = operators[--operator_count]->apply();

    expression.has_operators = true;
    return is_ok;
}

// Applies everything back to the last (
static bool close_parenthesis(void)
{
    while (operator_count != 0) {
        if (operators[operator_count - 1] == &open_operator) {
            operator_count--;
            open_count--;
            return true;
        }
        if (!apply_last_operator()) {
            return false;
        }
    }
    report(SYNTAX_ERROR);
    return false;
}

static bool take_operator(const char *name)
{
    const struct operator* operator;

    if (*name == '(') {
        open_count++;
        operator= & open_operator;
    } else if (needs_value) {
        operator= find_operator(unary_operators, name);
        if (operator== NULL) {
            report(SYNTAX_ERROR);
            return false;
        }
        return push_operator(operator);
    } else {
        operator= find_operator(binary_operators, name);
    }
    while (
        operator_count != 0 && operator->binding <= operators[operator_count - 1]->stack_binding) {
        if (!apply_last_operator()) {
            return false;
        }
    }
    return push_operator(operator);
}

// Copies a string and leaves out one of two quotes in a row
static bool read_string_token(char *token)
{
    const char quote = *cursor++;
    int size = 0;

    token[size++] = quote;
    for (;;) {
        while (*cursor != quote && *cursor != '\n' && *cursor != 0) {
            token[size++] = *cursor++;
        }
        if (*cursor != quote) {
            // With SQUOTE ON a string can end with the line
            if (quote == '"' || !options.allows_open_strings) {
                string.size = 0;
                report(SYNTAX_ERROR);
                return false;
            }
            break;
        }
        cursor++;
        if (*cursor != quote) {
            break;
        }
        token[size++] = *cursor++;
    }
    token[size++] = quote;
    token[size] = 0;
    return true;
}

// Copies a string, number or symbol
static bool read_token(char *token)
{
    char name[8];
    int size = 0;

    if (*cursor == '\'' || *cursor == '"') {
        return read_string_token(token);
    }
    do {
        token[size++] = *cursor++;
    } while (*cursor != 0 && strchr("\n, \t;", *cursor) == NULL && read_operator(name, false) == 0);
    token[size] = 0;
    return true;
}

static bool is_register(const char *token)
{
    const char *text = token;

    return parse_register(&text);
}

// A register can only follow with a ( in front, like the (A0) of an address
static bool end_at_register(const char *start)
{
    if (operator_count == 0) {
        cursor = start;
        return true;
    }
    operator_count--;
    cursor = start - 1;
    if ((*cursor != '(' && *cursor != '[') || !is_unquoted(*cursor)) {
        report("CAN'T RESOLVE OPERAND");
        return false;
    }
    open_count--;
    return true;
}

static bool ends_expression(void)
{
    if (*cursor == 0 || strchr("\n,\t;", *cursor) != NULL) {
        return true;
    }
    return *cursor == ' ' && is_unquoted(' ');
}

// Reads values and operators until the end, returns false after an error
static bool read_parts(void)
{
    char token[LINE_SIZE + 3];
    char name[8];

    for (;;) {
        const char *start;
        int size;

        skip_allowed_blanks();
        start = cursor;
        if (ends_expression()) {
            return true;
        }
        size = read_operator(name, true);
        if (*name == ')' && size != 0) {
            if (open_count == 0) {
                return true;
            }
            cursor++;
            if (!close_parenthesis()) {
                return false;
            }
        } else if (size != 0) {
            cursor += size;
            if (!take_operator(name)) {
                return false;
            }
        } else {
            if (!read_token(token)) {
                return false;
            }
            if (is_register(token)) {
                return end_at_register(start);
            }
            if (!read_term(token) || !push_value(&value)) {
                return false;
            }
            needs_value = false;
        }
    }
}

// Reads an expression at the cursor into value, which keeps old values after errors
void read_expression(void)
{
    expression = (struct expression_info){0};
    operator_count = 0;
    values = stack + MAX_OPERATORS;
    open_count = 0;
    needs_value = true;
    start_terms();
    if (!read_parts()) {
        return;
    }
    while (operator_count != 0) {
        if (!apply_last_operator()) {
            return;
        }
    }
    if (values != stack + MAX_OPERATORS + 1 || open_count != 0) {
        report(SYNTAX_ERROR);
        return;
    }
    value = values[-1];
    expression.is_negative = is_negative(&value);
}
