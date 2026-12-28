// macros.c
// Stores macros and replaces their parameters

#include "assembler.h"

#define MAX_PARAMETERS 128
#define PARAMETER_MARK 1 // In the stored text, the number of a parameter follows
#define STACK_SIZE 0x4000
#define CALL_SIZE 0x30 // What a call takes on the stack besides its arguments

struct macro {
    char name[NAME_SIZE + 1];
    char parameters[MAX_PARAMETERS][NAME_SIZE + 1];
    int parameter_count;
    struct buffer text;
    struct macro *next;
};

struct call {
    const struct macro *macro;
    size_t at; // In the text of the macro
    uint16_t id;
    struct conditionals conditionals;
    char *arguments;
    struct call *outer;
};

bool is_defining_macro;

static struct macro *macros;
static struct macro *last_macro;
static struct call *call; // The one we are in
static int stack_used;
static uint16_t call_count;

// From MACDELIM, 0 when it wasn't used
static char open_bracket;
static char close_bracket;

static void end_call(void)
{
    struct call *outer = call->outer;

    stack_used -= CALL_SIZE + (int)strlen(call->arguments);
    free(call->arguments);
    free(call);
    call = outer;
}

// For the start of each pass
void reset_macros(void)
{
    while (call != NULL) {
        end_call();
    }
    is_defining_macro = false;
    call_count = 0;
    open_bracket = 0;
    close_bracket = 0;
}

void clear_macros(void)
{
    while (macros != NULL) {
        struct macro *next = macros->next;

        free(macros->text.data);
        free(macros);
        macros = next;
    }
    last_macro = NULL;
}

bool is_in_macro(void)
{
    return call != NULL;
}

// Reading arguments

// Never goes past the end of the line
static char take(const char **text)
{
    return **text == '\n' ? '\n' : *(*text)++;
}

static bool is_open_bracket(char letter)
{
    return open_bracket != 0 && letter == open_bracket;
}

static bool ends_argument(char letter)
{
    return ends_word(letter) || letter == ',';
}

static void report_missing_argument(void)
{
    if (!is_skipping() && options.checks_arguments) {
        report("NOT ENOUGH PARAMETERS");
    }
}

// Moves behind a string, two quotes in a row belong to it
static void skip_quoted(const char **text)
{
    char quote = take(text);

    for (;;) {
        char letter = take(text);

        if (letter == '\n') {
            return;
        }
        if (letter == quote) {
            if (**text != quote) {
                return;
            }
            ++*text;
        }
    }
}

// Moves behind the last bracket
static void skip_bracket(const char **text)
{
    char letter;

    take(text);
    do {
        letter = take(text);
    } while (letter != close_bracket && letter != '\n');
    if (letter == '\n') {
        report("MISSING DELIMITER IN MACRO CALL LINE");
    }
}

// Moves to the next argument, returns false when there is none
static bool skip_argument(const char **text)
{
    char letter;

    if (**text == '\'' || **text == '"') {
        skip_quoted(text);
        do {
            letter = take(text);
        } while (!ends_argument(letter));
        // BUG: they don't skip the blanks behind the comma here
        return letter != '\n';
    }
    for (;;) {
        letter = take(text);
        if (letter == '\n') {
            return false;
        }
        if (letter == ',') {
            while (is_blank(**text)) {
                ++*text;
            }
            return true;
        }
        if (is_open_bracket(letter)) {
            // BUG: they already moved past the bracket, so in {} this misses the last one
            skip_bracket(text);
        }
    }
}

// Returns where an argument of the current call starts, NULL when it's missing
static const char *find_call_argument(int number)
{
    const char *text = call->arguments;

    for (int i = 0; i != number; i++) {
        if (!skip_argument(&text)) {
            report_missing_argument();
            return NULL;
        }
    }
    return text;
}

// Size of an argument with everything that should be copied
static size_t argument_size(const char *text)
{
    const char *end = text;

    if (*end == '\'' || *end == '"') {
        skip_quoted(&end);
    }
    while (!ends_argument(*end)) {
        end++;
    }
    return (size_t)(end - text);
}

// Replacing parameters

struct output {
    char text[LINE_SIZE + 1];
    size_t size;
};

static void put(struct output *output, const char *text, size_t size)
{
    if (size > LINE_SIZE - 1 - output->size) {
        size = LINE_SIZE - 1 - output->size;
        report("LINE TOO LONG");
    }
    memcpy(output->text + output->size, text, size);
    output->size += size;
}

// BUG: an empty argument also removes the character in front of it
static void remove_last(struct output *output, bool keeps_separator)
{
    if (output->size == 0) {
        return;
    }
    if (keeps_separator && strchr(" \t,", output->text[output->size - 1]) != NULL) {
        return;
    }
    output->size--;
}

static void put_bracket(struct output *output, const char *text)
{
    const char *end = text;

    skip_bracket(&end);
    end -= end[-1] == close_bracket;
    if (end > text) {
        put(output, text + 1, (size_t)(end - text - 1));
    }
}

// BUG: they take the last character of the list instead of an argument that is missing
// Without any arguments, the character in front of it goes away
static void put_missing_argument(struct output *output)
{
    size_t size = strlen(call->arguments) - 1;
    const char *last;

    if (size == 0) {
        remove_last(output, false);
        return;
    }
    last = call->arguments + size - 1;
    if (is_blank(*last)) {
        remove_last(output, true);
    } else if (options.checks_arguments) {
        put(output, last, 1);
    }
}

static void put_argument(struct output *output, int number)
{
    const char *text = find_call_argument(number);
    size_t size;

    if (text != NULL && *text == '\n' && (text == call->arguments || text[-1] != ',')) {
        report_missing_argument();
        text = NULL;
    }
    if (text == NULL) {
        put_missing_argument(output);
        return;
    }
    if (*text == ',') {
        return;
    }
    if (is_open_bracket(*text)) {
        put_bracket(output, text);
        return;
    }
    size = argument_size(text);
    if (size == 0) {
        remove_last(output, *text == '\n');
    } else {
        put(output, text, size);
    }
}

static char take_text(void)
{
    if (call->at == call->macro->text.size) {
        stop_with("        ***** UNEXPECTED END OF MACRO DETECTED *****\n");
    }
    return (char)call->macro->text.data[call->at++];
}

static char next_text(void)
{
    return call->at == call->macro->text.size ? '\n' : (char)call->macro->text.data[call->at];
}

// |<expression> turns into its value as a decimal number
static void put_expression(struct output *output)
{
    struct output text = {.size = 0};
    char digits[16];

    take_text();
    while (next_text() != '>' && next_text() != '\n') {
        char letter = take_text();

        if (letter == PARAMETER_MARK) {
            const char *argument = find_call_argument((uint8_t)take_text());

            if (argument != NULL) {
                put(&text, argument, strcspn(argument, " \t,;\n"));
            }
        } else {
            put(&text, &letter, 1);
        }
    }
    text.text[text.size] = '\n';
    text.text[text.size + 1] = 0;
    // The code for expressions can look at characters in front of the text
    strcpy(source_line, text.text);
    cursor = source_line;
    quote_start = source_line;
    read_expression();
    snprintf(digits, sizeof digits, "%ld", (long)(int32_t)low_long(&value));
    put(output, digits, strlen(digits));
    if (next_text() == '>') {
        take_text();
    } else {
        report("MISSING RIGHT ANGLE BRACKET");
    }
}

// Words

// Moves to the end of the next word and returns where the character behind it ends
static const char *skip_word(bool ends_at_hash)
{
    skip_blanks();
    quote_start = cursor;
    for (;; cursor++) {
        char letter = *cursor;
        int size;

        if (letter == '\n' || letter == 0) {
            return cursor;
        }
        if (letter == ' ' || letter == '\t' || letter == ',' || letter == ';') {
            return cursor + 1 + strspn(cursor + 1, " \t");
        }
        if (letter == '|' && cursor[1] == '<') {
            cursor++;
            return cursor + 1;
        }
        if (strchr("|:>@", letter) != NULL || is_open_bracket(letter) ||
            (close_bracket != 0 && letter == close_bracket) || (ends_at_hash && letter == '#')) {
            return cursor + 1;
        }
        size = operator_size();
        if (size != 0) {
            return cursor + size;
        }
    }
}

// The # behind a name turns into the number of the call, so every call can have its own labels
static void number_labels(void)
{
    cursor = source_line;
    while (*cursor != '\n' && *cursor != ';') {
        char number[8];
        size_t size;

        skip_word(false);
        if (cursor - source_line < 2 || cursor[-1] != '#' ||
            strchr(" \t,\"#'", cursor[-2]) != NULL) {
            cursor += *cursor != '\n' && *cursor != ';';
            continue;
        }
        size = strlen(cursor) + 1;
        if ((size_t)(cursor - source_line) + size + 3 > LINE_SIZE + 1) {
            report("LINE TOO LONG");
            return;
        }
        snprintf(number, sizeof number, "%04d", call->id % 10000);
        memmove(source_line + (cursor - source_line) + 3, cursor, size);
        memcpy(source_line + (cursor - source_line) - 1, number, 4);
        cursor += 3;
    }
}

// Copies the next line of the macro into source_line
void read_macro_line(void)
{
    struct output output = {.size = 0};
    char letter;

    while ((letter = take_text()) != '\n') {
        if (letter == PARAMETER_MARK) {
            put_argument(&output, (uint8_t)take_text());
        } else if (letter != '|') {
            put(&output, &letter, 1);
        } else if (next_text() == '<') {
            put_expression(&output);
        }
    }
    output.text[output.size] = '\n';
    output.text[output.size + 1] = 0;
    strcpy(source_line, output.text);
    number_labels();
}

// Definitions

static void read_parameters(struct macro *macro)
{
    while (*cursor != '\n' && *cursor != ';' && macro->parameter_count != MAX_PARAMETERS) {
        char *name = macro->parameters[macro->parameter_count];
        int size = 0;

        for (; !ends_argument(*cursor); cursor++) {
            if (size != NAME_SIZE) {
                name[size++] = *cursor;
            }
        }
        macro->parameter_count++;
        cursor += strcspn(cursor, ",;\n");
        if (*cursor == ',') {
            cursor++;
            skip_blanks();
        }
    }
}

// MACRO
void define_macro(void)
{
    struct macro *macro;

    line.hides_address = true;
    is_defining_macro = true;
    if (line.macro_name[0] == 0) {
        report("MACRO NAME MUST APPEAR ON SAME LINE AS MACRO DEFINITION");
    }
    if (pass == 1) {
        macro = get_memory(sizeof *macro);
        strcpy(macro->name, line.macro_name);
        read_parameters(macro);
        if (macros == NULL) {
            macros = macro;
        } else {
            last_macro->next = macro;
        }
        last_macro = macro;
    }
    skip_line();
}

static bool starts_with(const char *text, const char *word)
{
    for (; *word != 0; word++) {
        if (to_upper(*text++) != *word) {
            return false;
        }
    }
    return ends_word(*text);
}

// Looks for ENDM or MACEND, also behind a label with a colon
static bool ends_definition(void)
{
    const char *text = source_line;

    if (!is_blank(*text) && *text != '.') {
        text += strcspn(text, " \t:\n");
        if (*text != ':') {
            return false;
        }
        text++;
    }
    text += strspn(text, " \t");
    text += *text == '.';
    return starts_with(text, "ENDM") || starts_with(text, "MACEND");
}

static void store_text(const char *text, size_t size)
{
    for (size_t i = 0; i != size; i++) {
        if (text[i] != PARAMETER_MARK) {
            add_byte(&last_macro->text, text[i]);
        }
    }
}

static void store_word(const char *word, size_t size)
{
    for (int i = 0; i != last_macro->parameter_count; i++) {
        const char *name = last_macro->parameters[i];

        if (size != 0 && strlen(name) == size && memcmp(name, word, size) == 0) {
            add_byte(&last_macro->text, PARAMETER_MARK);
            add_byte(&last_macro->text, i);
            return;
        }
    }
    store_text(word, size);
}

// Stores a line of a definition, and marks the parameters in it
void store_macro_line(void)
{
    line.hides_address = true;
    if (ends_definition()) {
        is_defining_macro = false;
    }
    while (pass == 1 && *cursor != '\n' && !(cursor[0] == ';' && cursor[1] == ';')) {
        const char *word = cursor;
        const char *next;

        skip_blanks();
        store_text(word, (size_t)(cursor - word));
        word = cursor;
        next = skip_word(true);
        store_word(word, (size_t)(cursor - word));
        store_text(cursor, (size_t)(next - cursor));
        cursor = next;
    }
    if (pass == 1) {
        store_text(cursor, strcspn(cursor, "\n"));
        add_byte(&last_macro->text, '\n');
    }
    skip_line();
}

// Calls

// Copies a string of an argument list, returns false when the last quote is missing
static bool copy_quoted(struct output *arguments)
{
    size_t size = 1 + strcspn(cursor + 1, *cursor == '"' ? "\"\n" : "'\n");
    bool is_closed = cursor[size] != '\n';

    put(arguments, cursor, size + is_closed);
    cursor += size + is_closed;
    return is_closed;
}

static void read_arguments(struct output *arguments)
{
    while (*cursor != '\n' && *cursor != ';') {
        if (*cursor == '\'' || *cursor == '"') {
            if (!copy_quoted(arguments)) {
                report(SYNTAX_ERROR);
            }
        } else if (is_open_bracket(*cursor)) {
            // A comment can't start in here
            const char *start = cursor;

            while (*cursor != close_bracket && *cursor != '\n') {
                cursor++;
            }
            put(arguments, start, (size_t)(cursor - start));
        } else {
            put(arguments, cursor, 1);
            cursor++;
        }
    }
    arguments->text[arguments->size] = '\n';
    arguments->text[arguments->size + 1] = 0;
}

static const struct macro *find_macro(const char *name)
{
    for (const struct macro *macro = macros; macro != NULL; macro = macro->next) {
        if (strcmp(macro->name, name) == 0) {
            return macro;
        }
    }
    return NULL;
}

// Starts a macro when the operation is one, returns false otherwise
bool call_macro(void)
{
    const struct macro *macro = find_macro(operation.text);
    struct output arguments = {.size = 0};
    struct call *new_call;

    if (macro == NULL) {
        return false;
    }
    read_arguments(&arguments);
    stack_used += CALL_SIZE + (int)arguments.size + 1;
    if (stack_used > STACK_SIZE) {
        report("MACRO STACK OVERFLOW");
        line.is_fatal = true;
    }
    new_call = get_memory(sizeof *new_call);
    new_call->macro = macro;
    new_call->id = ++call_count;
    new_call->conditionals = conditionals;
    new_call->arguments = get_memory(arguments.size + 2);
    strcpy(new_call->arguments, arguments.text);
    new_call->outer = call;
    call = new_call;
    return true;
}

// ENDM
void end_macro(void)
{
    if (call == NULL) {
        report("'ENDM' OR 'MACEND' OUTSIDE OF A MACRO");
        return;
    }
    end_call();
    line.moves_address = true;
}

// MACEXIT, also closes the conditionals of the macro
void exit_macro(void)
{
    if (call == NULL) {
        report("'ENDM' OR 'MACEND' OUTSIDE OF A MACRO");
        return;
    }
    leave_conditionals(&call->conditionals);
    end_call();
    line.is_conditional = true;
}

// MACDELIM
void set_delimiters(void)
{
    static const char pairs[][3] = {"{}", "[]", "()"};

    line.hides_address = true;
    for (int i = 0; i != 3; i++) {
        if (*cursor == pairs[i][0]) {
            open_bracket = pairs[i][0];
            close_bracket = pairs[i][1];
            return;
        }
    }
    report(ILLEGAL_ARGUMENT);
}

// Moves to the comma behind an argument, or to the end
static const char *skip_whole_argument(const char *text)
{
    while (*text != '\n' && strchr(",;*", *text) == NULL) {
        if (*text == '\'' || *text == '"') {
            text += 1 + strcspn(text + 1, *text == '"' ? "\"\n" : "'\n");
        } else if (is_open_bracket(*text)) {
            while (*text != close_bracket && *text != '\n') {
                text++;
            }
        }
        text += *text != '\n';
    }
    return text;
}

// Checks if the current call has an argument, 0 asks if it has none at all
bool has_argument(int number)
{
    const char *text = call != NULL ? call->arguments : "\n";

    for (int i = 1;; i++) {
        text += strspn(text, " \t");
        if (*text == ';' || *text == '*' || *text == '\n') {
            return number == 0 && i == 1;
        }
        if (number == 0) {
            return false;
        }
        if (i == number) {
            return *text != ',';
        }
        text = skip_whole_argument(text);
        if (*text != ',') {
            return false;
        }
        text++;
    }
}
