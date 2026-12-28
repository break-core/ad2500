// options.c
// The options and the output formats

#include "linker.h"

#include <ctype.h>
#include <string.h>

struct options options = {
    .format = MOTOROLA_S28,
    .record_size = 0x10,
    .fill = 0xFF,
    .symbols_name = "",
};

static const char microtek[] = "Microtek";

// Zero bytes means the same size as in the object files
static const struct {
    const char *name;
    const char *extension;
    int segment_bytes;
    int address_bytes;
} formats[] = {
    [EXECUTABLE] = {"Executable", "tsk", 0, 0},
    [INTEL_HEX] = {"Intel Hex", "hex", 0, 2},
    [EXTENDED_HEX] = {"Extended Intel Hex", "hex", 2, 2},
    [MOTOROLA_S19] = {"Motorola S19", "s19", 0, 2},
    [MOTOROLA_S28] = {"Motorola S28", "s28", 0, 3},
    [MOTOROLA_S37] = {"Motorola S37", "s37", 0, 4},
    [TEKTRONIX_HEX] = {"Tektronix Hex", "tek", 0, 2},
};

static void set_symbols(enum symbol_format format, const char *name)
{
    options.symbols = format;
    options.symbols_name = name;
    options.lists_symbols = true;
}

// Returns false when there's no such option
static bool set_option(char letter, bool from_user)
{
    switch (letter) {
    case 'D':
        options.writes_map = true;
        options.lists_symbols = true;
        break;
    case 'P':
        options.shows_map = true;
        break;
    case 'S':
        set_symbols(FULL_SYMBOLS, "2500 A.D.");
        break;
    case 'A':
        set_symbols(SHORT_SYMBOLS, "Abbreviated 2500 A.D.");
        break;
    case 'M':
        set_symbols(MICROTEK, microtek);
        break;
    case 'N':
        // BUG: an N from the user doesn't take back an M, so the summary still shows that name
        if (from_user && options.symbols_name == microtek) {
            set_symbols(EXTENDED_MICROTEK, microtek);
        } else {
            set_symbols(EXTENDED_MICROTEK, "Extended Microtek");
        }
        break;
    case 'Z':
        set_symbols(ZAX, "Zax");
        break;
    case 'X':
        options.format = EXECUTABLE;
        break;
    case 'H':
        options.format = INTEL_HEX;
        break;
    case 'E':
        options.format = EXTENDED_HEX;
        break;
    case 'T':
        options.format = TEKTRONIX_HEX;
        break;
    case '1':
        options.format = MOTOROLA_S19;
        break;
    case '2':
        options.format = MOTOROLA_S28;
        break;
    case '3':
        options.format = MOTOROLA_S37;
        break;
    default:
        printf("Unknown Linker Option : %c\n", letter);
        return false;
    }
    return true;
}

// Options from the OPTIONS directive
void read_source_options(const char *letters)
{
    while (*letters != 0 && set_option((char)toupper((unsigned char)*letters), false)) {
        letters++;
    }
}

// Letters can have one comma between them, but no blanks
static bool set_options(const char *letters)
{
    while (*letters != 0) {
        if (!set_option((char)toupper((unsigned char)*letters), true)) {
            return false;
        }
        letters++;
        if (*letters == ',') {
            letters++;
        }
    }
    return true;
}

void ask_options(void)
{
    char line[LINE_SIZE];

    for (;;) {
        prompt("Options (D, P, S, A, M, N, Z, X, H, E, T, 1, 2, 3,  <CR> = Default) : ");
        if (answers_from_arguments()) {
            read_argument(line, NULL);
        } else {
            read_answer(line);
        }
        prompt("\n\n");
        if (set_options(line)) {
            return;
        }
        if (!can_ask_again()) {
            stop();
        }
    }
}

void set_format(void)
{
    options.format_name = formats[options.format].name;
    options.segment_bytes = formats[options.format].segment_bytes;
    options.address_bytes = formats[options.format].address_bytes;
    if (options.segment_bytes == 0) {
        options.segment_bytes = target.segment_bytes;
    }
    if (options.address_bytes == 0) {
        options.address_bytes = target.address_bytes;
    }
}

const char *format_extension(void)
{
    return formats[options.format].extension;
}
