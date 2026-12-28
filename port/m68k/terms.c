// terms.c
// Reads the parts of an expression: symbols, numbers and strings

#include "assembler.h"

struct text string; // The last string we read

static int term_count;

void start_terms(void)
{
    term_count = 0;
}

static char last_letter(const char *text)
{
    return *text == 0 ? 0 : text[strlen(text) - 1];
}

// Local labels start or end with a special character
bool is_local_name(const char *name)
{
    return name[0] != 0 && name[1] != 0 &&
           (name[0] == options.local_mark || last_letter(name) == options.local_mark);
}

static void report_bad_digit(void)
{
    // IFDEF is quiet about these
    if (!line.tests_symbol) {
        report(UNDEFINED_SYMBOL);
    }
}

static int digit_value(char digit)
{
    digit = to_upper(digit);
    if (digit >= '0' && digit <= '9') {
        return digit - '0';
    }
    if (digit >= 'A' && digit <= 'F') {
        return digit - 'A' + 10;
    }
    return 16;
}

enum number_result { IS_NUMBER, IS_NO_NUMBER, HAS_ERROR };

// Reads digits up to the letter of their base
// The result only is IS_NO_NUMBER when we just guess that a name could be a hex number
static enum number_result read_digits(const char **text, int base, bool is_guess)
{
    const char *at = *text;
    const char *ends = base == 2 ? "Bb:" : base == 8 ? "QqOo:" : base == 10 ? "Dd:." : "Hh:";
    bool is_name = base == 16 && to_upper(*at) == 'H' && at[1] != 0 && at[1] != ':';
    const char *start = at;

    while (*at != 0 && (is_name || strchr(ends, *at) == NULL)) {
        int digit = digit_value(*at);

        is_name = false;
        append_digit(&value, base, 0);
        if (digit >= base) {
            *text = at;
            if (is_guess && base == 16) {
                return IS_NO_NUMBER;
            }
            report_bad_digit();
            return line.tests_symbol ? IS_NO_NUMBER : HAS_ERROR;
        }
        value.bytes[0] |= base == 10 ? 0 : (uint8_t)digit;
        if (base == 10) {
            add_to_number(&value, (uint32_t)digit);
        }
        at++;
    }
    if (at == start) {
        *text = *at != 0 ? at + 1 : at;
        // BUG: with binary and octal numbers, they forgot that IFDEF doesn't want errors
        if (base == 2 || base == 8 || !line.tests_symbol) {
            report(UNDEFINED_SYMBOL);
            return HAS_ERROR;
        }
        return IS_NUMBER;
    }
    if (*at == '.') {
        // BUG: they skip everything behind the point, so 5.25 is 5
        at += strcspn(at, ":");
    } else if (*at != 0) {
        at++;
    }
    *text = at;
    return IS_NUMBER;
}

// The last letter tells the base, or the RADIX directive
static int find_base(const char *text)
{
    if (options.radix != 0) {
        return options.radix;
    }
    switch (to_upper(last_letter(text))) {
    case 'H':
        return 16;
    case 'B':
        return 2;
    case 'O':
    case 'Q':
        return 8;
    default:
        return 10;
    }
}

static void put_string(const char *text, int size)
{
    memcpy(string.data, text, (size_t)size);
    string.size = size;
}

// With TWOCHAR ON some strings are names of control characters
static bool read_control_name(const char *token)
{
    static const struct {
        const char *name;
        char code;
    } names[] = {{"SP", ' '}, {"HT", '\t'}, {"LF", '\n'}, {"CR", '\r'}, {"NL", 0}};

    if (!options.has_control_names || strlen(token) != 4) {
        return false;
    }
    for (int i = 0; i != 5; i++) {
        if (to_upper(token[1]) == names[i].name[0] && to_upper(token[2]) == names[i].name[1]) {
            put_string(&names[i].code, 1);
            return true;
        }
    }
    return false;
}

// With SQUOTE ON the second quote is optional
// Returns what is behind the string
static const char *read_open_string(const char *text)
{
    const char *start = text;
    int size = 0;

    if (*text == 0) {
        string.size = 0;
        return text;
    }
    string.data[size++] = *text++;
    // A single character ends before a comment
    if ((*text == ' ' && text[1] != 0 && strchr("\t *;", text[1]) != NULL) ||
        (*text != 0 && strchr("\t*;", *text) != NULL)) {
        string.size = 1;
        return start + strlen(start);
    }
    for (;;) {
        while (*text != 0 && *text != '\'') {
            string.data[size++] = *text++;
        }
        if (*text == 0) {
            break;
        }
        text++;
        if (*text != '\'') {
            break;
        }
        string.data[size++] = *text++;
    }
    string.size = size;
    return text;
}

// The last characters of the string are its value, the last one is the low byte
// BYTE and ASCII only take the first one
static void set_string_value(void)
{
    if (line.is_byte_list) {
        // BUG: an empty string is $FF here
        value.bytes[0] = string.size != 0 ? string.data[0] : 0xFF;
        return;
    }
    for (int i = 0; i != NUMBER_SIZE; i++) {
        value.bytes[i] = i < string.size ? string.data[string.size - 1 - i] : 0;
    }
}

static const char *read_string(const char *token)
{
    int size = (int)strlen(token);
    const char *end = token + size;

    if (read_control_name(token)) {
        // Nothing left to do
    } else if (*token == '\'' && options.allows_open_strings) {
        end = read_open_string(token + 1);
    } else {
        put_string(token + 1, size - 2);
    }
    for (int i = 0; i != string.size; i++) {
        string.data[i] = (uint8_t)((string.data[i] & options.and_mask) | options.or_mask);
    }
    set_string_value();
    return end;
}

static enum number_result read_number(const char **text, bool is_guess)
{
    if (line.tests_symbol) {
        symbol_found = false;
    }
    switch (**text) {
    case '\'':
    case '"':
        *text = read_string(*text);
        return IS_NUMBER;
    case '%':
        ++*text;
        return read_digits(text, 2, false);
    case '@':
        ++*text;
        return read_digits(text, 8, false);
    case '$':
        ++*text;
        return read_digits(text, 16, false);
    default:
        return read_digits(text, find_base(*text), is_guess);
    }
}

// Reads a number or a string, returns false after an error
static bool read_constant(const char *token)
{
    enum number_result result;

    value = number_from(0);
    result = read_number(&token, false);
    if (*token != 0 && !line.tests_symbol) {
        report(UNDEFINED_SYMBOL);
    }
    if (result == HAS_ERROR) {
        return false;
    }
    term_count++;
    return true;
}

// Names like FACEH count as hex numbers when they aren't a symbol, except with LEADZERO ON
static enum number_result guess_hex_number(const char *token, const char *name)
{
    enum number_result result;

    if (options.needs_leading_zero || to_upper(last_letter(token)) != 'H' || token[1] == 0 ||
        token[0] == options.local_mark) {
        return IS_NO_NUMBER;
    }
    value = number_from(0);
    result = read_number(&token, true);
    if (result != IS_NUMBER || *token != 0) {
        return result == HAS_ERROR ? HAS_ERROR : IS_NO_NUMBER;
    }
    if (pass == 2) {
        if (find_symbol(name) != NULL) {
            report("HEX # AND SYMBOL ARE IDENTICAL");
            return HAS_ERROR;
        }
        symbol_found = true;
        operands[operand].is_undefined = false;
    }
    term_count++;
    return IS_NUMBER;
}

// Reads the symbol, number or string of a token into value
bool read_term(char *token)
{
    char name[NAME_SIZE + 1];
    const struct symbol *symbol;

    if (*token == '*') {
        *token = '$';
    }
    if (*token == '\'' || *token == '"' || (token[1] != 0 && strchr("%@$", *token) != NULL)) {
        return read_constant(token);
    }
    snprintf(name, sizeof name, "%s", token);
    if (!is_local_name(token) && *token >= '0' && *token <= '9') {
        return read_constant(token);
    }
    switch (guess_hex_number(token, name)) {
    case IS_NUMBER:
        return true;
    case HAS_ERROR:
        return false;
    default:
        break;
    }
    symbol = find_symbol(name);
    if (symbol == NULL) {
        if (pass == 2 || line.needs_symbols) {
            return read_constant(token);
        }
        value = number_from(0);
        term_count++;
        return true;
    }
    value = symbol->flags & IS_EXTERNAL ? number_from(0) : symbol->value;
    // The difference of two addresses doesn't depend on the section anymore
    if (symbol->flags & IN_SECTION) {
        operands[operand].is_relative = term_count == 0 || !operands[operand].is_relative;
    }
    term_count++;
    return true;
}
