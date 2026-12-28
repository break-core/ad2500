// registers.c
// Reads the names of registers and lists of them

#include "assembler.h"

struct found_register found;

static const struct {
    char name[6];
    enum register_kind kind;
    int number;
    int code_high; // First digit of the number that MOVEC uses
} registers[] = {
    {"SP", ADDRESS_REGISTER, 7, 0},          {"CCR", CONDITION_REGISTER, 0, 0},
    {"SR", STATUS_REGISTER, 0, 0},           {"PC", PROGRAM_COUNTER, 2, 0},
    {"SFC", CONTROL_REGISTER, 0, 0},         {"DFC", CONTROL_REGISTER, 1, 0},
    {"USP", CONTROL_REGISTER, 0, 8},         {"VBR", CONTROL_REGISTER, 1, 8},
    {"FPIAR", FLOAT_CONTROL_REGISTER, 1, 0}, {"FPSR", FLOAT_CONTROL_REGISTER, 2, 0},
    {"FPCR", FLOAT_CONTROL_REGISTER, 4, 0},
};

#define REGISTER_COUNT ((int)(sizeof registers / sizeof *registers))

static void set_found(enum register_kind kind, int number, int code_high)
{
    found.kind = kind;
    found.number = number;
    found.code_high = code_high;
}

static bool find_register(const char *name)
{
    int size = (int)strlen(name);
    bool has_digit = size != 0 && name[size - 1] >= '0' && name[size - 1] <= '7';

    if (has_digit && size == 2 && (name[0] == 'D' || name[0] == 'A')) {
        set_found(name[0] == 'D' ? DATA_REGISTER : ADDRESS_REGISTER, name[1] - '0', 0);
        return true;
    }
    if (has_digit && size == 3 && strncmp(name, "FP", 2) == 0) {
        set_found(FLOAT_REGISTER, name[2] - '0', 0);
        return true;
    }
    for (int i = 0; i != REGISTER_COUNT; i++) {
        if (strcmp(registers[i].name, name) != 0) {
            continue;
        }
        // Without this, these names are normal symbols
        if (registers[i].kind == CONTROL_REGISTER && !line.allows_control &&
            !(line.allows_usp && strcmp(name, "USP") == 0)) {
            return false;
        }
        set_found(registers[i].kind, registers[i].number, registers[i].code_high);
        return true;
    }
    return false;
}

static bool ends_register(char letter)
{
    return letter == 0 || strchr(" \t\n,;)]:}{*", letter) != NULL;
}

// Reads a register name with .W or .L behind it, and moves the pointer past it
// When it isn't a register, the old values in found stay
bool parse_register(const char **text)
{
    const char *at = *text;
    char name[6];
    int size = 0;

    found.has_size = false;
    found.size = WORD_SIZE;
    if (!is_letter(*at)) {
        return false;
    }
    while (!ends_register(*at)) {
        if (size == 5) {
            return false;
        }
        name[size++] = to_upper(*at++);
        if (*at == '.') {
            at++;
            found.has_size = true;
            if (to_upper(*at) == 'W') {
                at++;
            } else if (to_upper(*at) == 'L') {
                found.size = LONG_SIZE;
                at++;
            } else {
                found.size = BYTE_SIZE;
            }
            break;
        }
    }
    name[size] = 0;
    if (!find_register(name)) {
        return false;
    }
    if (found.has_size && found.size == BYTE_SIZE) {
        report("ILLEGAL REGISTER SIZE");
    }
    *text = at;
    return true;
}

bool read_register(void)
{
    return parse_register(&cursor);
}

// Takes one register of a list, returns its bit
// D0 to D7 are 0 to 7, A0 to A7 are 8 to 15
static int read_listed(const char *name)
{
    if (!parse_register(&name)) {
        report(ILLEGAL_REGISTER);
    }
    if (found.kind != DATA_REGISTER && found.kind != ADDRESS_REGISTER) {
        report(ILLEGAL_REGISTER);
    }
    if (found.has_size) {
        report(ILLEGAL_SIZE);
    }
    return found.kind == ADDRESS_REGISTER ? found.number | 8 : found.number;
}

static bool ends_list(char letter)
{
    return letter == 0 || strchr(" \t\n,;", letter) != NULL;
}

// Copies the name in front of the next separator
static void copy_name(char *name, bool in_range)
{
    int size = 0;

    while (!ends_list(*cursor) && *cursor != '/' && (in_range || *cursor != '-')) {
        if (*cursor == '-') {
            report(SYNTAX_ERROR);
        }
        if (size != REGISTER_NAME_SIZE - 1) {
            name[size++] = *cursor;
        }
        cursor++;
    }
    name[size] = 0;
}

// Reads a list like D0-D3/A2 for MOVEM
// The list of the registers to load is the last operand, so only that one can end without a comma
uint16_t read_register_list(bool is_last)
{
    char name[REGISTER_NAME_SIZE];
    uint16_t mask = 0;

    for (;;) {
        bool is_range = false;

        copy_name(name, false);
        if (*cursor == '-') {
            int first = read_listed(name);
            int last;

            cursor++;
            copy_name(name, true);
            last = read_listed(name);
            for (int i = first < last ? first : last; i <= (first < last ? last : first); i++) {
                mask |= (uint16_t)(1 << i);
            }
            is_range = true;
        } else if (*cursor == '/' || *cursor == ',' || is_last) {
            mask |= (uint16_t)(1 << read_listed(name));
        }
        if (*cursor != '/') {
            // BUG: they don't see a third operand behind a range
            while (is_last && is_range && *cursor != 0 && strchr(" \t\n;", *cursor) == NULL) {
                cursor++;
            }
            return mask;
        }
        cursor++;
    }
}

// The predecrement mode wants the registers the other way around
uint16_t reverse_list(uint16_t mask)
{
    uint16_t reversed = 0;

    for (int i = 0; i != 16; i++) {
        if (mask >> i & 1) {
            reversed |= (uint16_t)(0x8000 >> i);
        }
    }
    return reversed;
}
