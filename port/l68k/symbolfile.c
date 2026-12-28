// symbolfile.c
// Lists the symbols and writes them into a file for a debugger or an emulator

#include "linker.h"

#include <string.h>

#define FILE_NAME_SIZE 32 // What fits into the symbol file

struct buffer symbol_file;
bool missing_symbols;

static bool is_segmented(void)
{
    return target.segment_bytes != 0;
}

// Returns what kind of symbol it is for the symbol file
static int get_symbol_type(const uint8_t *flags)
{
    if ((flags[2] & 0x01) != 0) {
        return 1;
    }
    if ((flags[2] & 0x02) != 0) {
        return 2;
    }
    if ((flags[2] & 0x04) != 0) {
        return 3;
    }
    if ((flags[4] & 0x02) != 0) {
        return 4;
    }
    if ((flags[4] & 0x04) != 0) {
        return 5;
    }
    if ((flags[1] & 0x10) != 0) {
        return 6;
    }
    if ((flags[1] & 0x08) != 0) {
        return 7;
    }
    if ((flags[1] & 0x40) != 0) {
        return 8;
    }
    // A constant, for example from EQU
    if ((flags[0] & 0x0C) != 0 && (flags[0] & IN_SECTION) == 0) {
        return 9;
    }
    return 0;
}

static void add_number(uint64_t value, int size, enum order order)
{
    for (int i = 0; i != size; i++) {
        add_byte(&symbol_file, byte_of(value, order == LOW_FIRST ? i : size - 1 - i));
    }
}

static void add_global(const struct symbol *symbol)
{
    char name[NAME_SIZE] = {0};

    memcpy(name, symbol->name, strlen(symbol->name));
    add_bytes(&symbol_file, name, options.symbols == SHORT_SYMBOLS ? 10 : NAME_SIZE);
    add_number(symbol->segment, target.segment_bytes, HIGH_FIRST);
    add_number(symbol->value, target.address_bytes, HIGH_FIRST);
    add_byte(&symbol_file, 0);
    add_byte(&symbol_file, get_symbol_type(symbol->flags));
}

// Lists the global symbols in alphabetical order
static void show_globals(void)
{
    int value_width = 10 - options.address_bytes - options.segment_bytes;
    int count;
    struct symbol **symbols = sort_symbols(&count);

    if (options.segment_bytes == 0) {
        value_width++;
    }
    if (error_count != 0) {
        show("\f\n");
    }
    show("\nGlobal Symbol Name             Global Value     Global Filename\n\n");
    if (options.symbols == FULL_SYMBOLS) {
        add_byte(&symbol_file, 0xE0);
    }
    for (int i = 0; i != count; i++) {
        struct symbol *symbol = symbols[i];
        char address[32];

        finish_symbol(symbol);
        put_address(address, symbol->segment, symbol->value);
        show("%-*s%s%*s%s\n", 37 - target.address_bytes - target.segment_bytes, symbol->name,
             address, value_width > 0 ? value_width : 0, "", files[symbol->file].name);
        if (options.symbols != NO_SYMBOLS) {
            add_global(symbol);
        }
    }
    if (options.symbols != NO_SYMBOLS) {
        add_byte(&symbol_file, 0xFF);
    }
    show("\n");
}

// The assembler only writes the symbols of a file when its source asks for it
static void report_missing(const struct input_file *input)
{
    to_terminal = true;
    show("No 'SYMBOLS' Directive in File : %s\n", input->name);
    to_terminal = false;
    missing_symbols = true;
}

// Goes to the first symbol of a file, returns false when it has none
static bool find_first_symbol(FILE *file, const struct input_file *input,
                              struct symbol_record *record)
{
    go_to(file, input->symbols_at);
    do {
        read_symbol_record(file, record);
    } while (record->type == LISTED_SYMBOL || record->type == LISTED_EXTERNAL);
    return record->type == SYMBOL_RECORD;
}

static void show_symbol(int file, struct symbol_record *record)
{
    char address[32];

    if ((record->flags[0] & IN_SECTION) != 0) {
        const struct section *section = get_section(file, record->section);

        record->segment += section->start_segment;
        record->address += section->start;
    }
    put_address(address, record->segment, record->address);

    // BUG: this processor has the two halves of its address the wrong way around for Zax
    if (options.symbols == ZAX && target.cpu == 28) {
        snprintf(address, sizeof address, "%04X:%04X%04X", record->segment,
                 (unsigned)(record->address & 0xFFFF), (unsigned)(record->address >> 16 & 0xFFFF));
    }
    show("%-*s%s\n", 37 - options.address_bytes - options.segment_bytes, record->name, address);

    if (options.symbols == ZAX) {
        // They only have room for 24 bits on a 68000
        const char *digits =
            target.cpu == CPU_68000 && target.address_bytes == 4 ? address + 2 : address;

        add_text(&symbol_file, " ");
        add_text(&symbol_file, record->name);
        add_text(&symbol_file, " ");
        add_text(&symbol_file, digits);
        add_text(&symbol_file, "H\r\n");
        return;
    }

    add_byte(&symbol_file, (int)strlen(record->name));
    add_text(&symbol_file, record->name);
    if (is_segmented()) {
        add_number(record->segment, target.segment_bytes, LOW_FIRST);
        add_number(record->address, target.address_bytes, LOW_FIRST);
    } else if (target.cpu == CPU_68000) {
        add_number(record->address, 3, HIGH_FIRST);
    } else {
        add_number(record->address, target.address_bytes,
                   target.address_bytes == 2 ? LOW_FIRST : HIGH_FIRST);
    }
    if (options.symbols == EXTENDED_MICROTEK) {
        add_byte(&symbol_file, get_symbol_type(record->flags));
    }
}

static int get_address_type(void)
{
    if (is_segmented()) {
        return target.segment_bytes + target.address_bytes;
    }
    return target.cpu == CPU_68000 ? 3 : target.address_bytes == 4 ? 5 : 2;
}

static void add_file_line(const char *name, int size)
{
    add_text(&symbol_file, "$$ ");
    add_bytes(&symbol_file, name, size);
    add_text(&symbol_file, "\r\n");
}

// Shows and writes the symbols of one file
// Returns false when its list of symbols turns out to be empty
static bool show_file_symbols(int number)
{
    const struct input_file *input = &files[number];
    bool is_zax = options.symbols == ZAX;
    int end_mark = options.symbols == EXTENDED_MICROTEK ? 0xF0 : 0xFE;
    int name_size = (int)strcspn(input->name, is_zax ? "." : "");
    struct symbol_record record;
    size_t size_at;
    size_t size;
    FILE *file;

    if (name_size > FILE_NAME_SIZE) {
        name_size = FILE_NAME_SIZE;
    }
    show("\n\n\n\n\nFilename : %s\n", input->name);
    show("\nSymbol Name                    Global Value\n\n");
    if (is_zax) {
        add_file_line(input->name, name_size);
    } else {
        add_byte(&symbol_file, name_size);
        add_bytes(&symbol_file, input->name, name_size);
    }

    // The size of the part comes first, we only know it at the end
    size_at = symbol_file.size;
    if (!is_zax) {
        add_fill(&symbol_file, 0, 3);
        add_byte(&symbol_file, get_address_type());
    }

    file = open_input(input);
    if (!find_first_symbol(file, input, &record)) {
        report_missing(input);
        fclose(file);
        return false;
    }
    while (record.type == SYMBOL_RECORD || record.type == LISTED_SYMBOL ||
           record.type == LISTED_EXTERNAL) {
        if (record.type == SYMBOL_RECORD) {
            show_symbol(number, &record);
        }
        read_symbol_record(file, &record);
    }
    fclose(file);

    if (is_zax) {
        add_file_line(input->name, name_size);
        return true;
    }
    add_byte(&symbol_file, end_mark);
    size = symbol_file.size - size_at - 3;
    for (int i = 0; i != 3; i++) {
        symbol_file.data[size_at + i] = (uint8_t)byte_of(size, 2 - i);
    }
    return true;
}

// Lists all symbols of all files
// BUG: a file with an empty list ends all of it, the files after it are missing
static void show_all_symbols(void)
{
    show("\f\n");
    if (options.symbols != ZAX) {
        add_byte(&symbol_file, options.symbols == EXTENDED_MICROTEK ? 0xF0 : 0xFE);
    }
    for (int i = 0; i != file_count; i++) {
        if (files[i].symbols_at == 0) {
            show("\n");
            report_missing(&files[i]);
        } else if (!show_file_symbols(i)) {
            return;
        }
    }
    if (options.symbols != ZAX) {
        add_byte(&symbol_file, 0xFF);
    }
    show("\n");
    to_terminal = true;
}

// The list only goes into the map file, the terminal just gets the errors
void show_symbols(void)
{
    to_terminal = false;
    if (options.symbols == MICROTEK || options.symbols == EXTENDED_MICROTEK ||
        options.symbols == ZAX) {
        show_all_symbols();
    } else {
        show_globals();
        to_terminal = true;
    }
}
