// code.c
// Reads the records with the code of a file

#include "linker.h"

#include <stdlib.h>

// docs/FORMATS.md describes them
enum {
    CODE_BYTES = 0x01,
    RELOCATION = 0x02,
    EXTERNAL_RELOCATION = 0x03,
    SECTION_CHANGE = 0x04,
    ADDRESS_CHANGE = 0x05,
    ENTRY_ADDRESS = 0x06,
    DIRECT_PAGE = 0x08,
    TITLE = 0x09,
    LISTING_NAME = 0x0A,
    LISTING_BYTE = 0x0B,
    LISTING_ADDRESS = 0x0C,
    LISTING_MARK = 0x0D,
    LISTING_SPLIT_VALUE = 0x0E,
    LISTING_SYMBOLS = 0x0F,
    LISTING_VALUE = 0x11,
    CODE_END = 0x7E,
};

struct code code;
int current_file;
uint16_t code_segment;
int direct_page; // High byte of it, for processors that have one

static FILE *input;
static struct section *section; // The code is in this one

int read_code_byte(void)
{
    int value = fgetc(input);

    if (value == EOF) {
        bad_object_file(current_file);
    }
    return value;
}

int read_code_word(void)
{
    int low = read_code_byte();

    return low | read_code_byte() << 8;
}

static uint64_t read_code_number(int size)
{
    uint8_t data[10] = {0};

    for (int i = 0; i < size && i < 10; i++) {
        data[i] = (uint8_t)read_code_byte();
    }
    return get_number(data, size);
}

static int32_t read_code_long(void)
{
    return (int32_t)(uint32_t)read_code_number(4);
}

// Reads a text that ends with a 0
static void read_code_text(char *text, int size)
{
    int used = 0;
    int letter;

    while ((letter = read_code_byte()) != 0) {
        if (used != size - 1) {
            text[used++] = (char)letter;
        }
    }
    text[used] = 0;
}

// Relocation can't change this code anymore, so write it
static void flush_code(void)
{
    for (int i = 0; i != code.size; i++) {
        put_code(code.bytes[i]);
    }
    code.size = 0;
}

static void read_code_bytes(void)
{
    int count;

    flush_code();
    count = read_code_byte();
    for (int i = 0; i != count; i++) {
        code.bytes[i] = (uint8_t)read_code_byte();
    }
    code.size = count;
}

// The address in the file counts from the start of the section
static void change_address(void)
{
    uint16_t segment = (uint16_t)read_code_number(2);
    uint64_t address = read_code_number(10);

    segment += section->address_segment - section->offset_segment;
    address += section->address - section->offset;
    code_segment = segment;
    flush_code();
    go_to_address(segment, address);
}

static void read_entry(void)
{
    uint16_t segment = (uint16_t)read_code_number(2);
    uint64_t address = read_code_number(10);

    if (read_code_byte() == 2) {
        const struct section *start = get_section(current_file, read_code_byte());

        segment += start->start_segment;
        address += start->start;
    }
    set_entry(segment, address);
}

// Text for the S0 lines of a Motorola file
static void read_title(void)
{
    struct buffer title = {0};
    int letter;

    while ((letter = read_code_byte()) != 0) {
        add_byte(&title, letter);
    }
    if (options.format == MOTOROLA_S19 || options.format == MOTOROLA_S28 ||
        options.format == MOTOROLA_S37) {
        flush_code();
        put_title(&title);
    }
    free(title.data);
}

static void read_listed_value(bool in_two_parts)
{
    int32_t at = read_code_long();
    int number = read_code_byte();
    uint16_t segment = (uint16_t)read_code_number(target.segment_bytes);
    uint64_t address = read_code_number(target.address_bytes);

    list_value(at, get_section(current_file, number), segment, address, in_two_parts);
}

// Reads one record, returns false after the last one
static bool read_record(void)
{
    char path[PATH_SIZE];
    int type = read_code_byte();
    int32_t at;

    switch (type) {
    case CODE_BYTES:
        read_code_bytes();
        break;
    case RELOCATION:
        relocate(section);
        break;
    case EXTERNAL_RELOCATION:
        relocate_external(section);
        break;
    case SECTION_CHANGE:
        flush_code();
        section = get_section(current_file, read_code_byte());
        enter_section(section);
        break;
    case ADDRESS_CHANGE:
        change_address();
        break;
    case ENTRY_ADDRESS:
        read_entry();
        break;
    case DIRECT_PAGE:
        direct_page = read_code_byte();
        break;
    case TITLE:
        read_title();
        break;
    case LISTING_NAME:
        read_code_text(path, PATH_SIZE);
        open_listing(path);
        break;
    case LISTING_BYTE:
        at = read_code_long();
        list_byte(at, code.listed[read_code_byte()]);
        break;
    case LISTING_ADDRESS:
        list_address(read_code_long(), section);
        break;
    case LISTING_MARK:
        mark_listing(read_code_long());
        break;
    case LISTING_SPLIT_VALUE:
        read_listed_value(true);
        break;
    case LISTING_VALUE:
        read_listed_value(false);
        break;
    case LISTING_SYMBOLS:
        list_symbols();
        break;
    case CODE_END:
        flush_code();
        end_file();
        return false;
    default:
        printf("Unknown object code record type = %d\n", type);
        bad_object_file(current_file);
    }
    return true;
}

void link_file(int number)
{
    current_file = number;
    input = open_input(&files[number]);
    read_externals(input, number);
    go_to(input, files[number].code_at);
    section = get_section(number, 0);
    start_file();
    while (read_record()) {
    }
    fclose(input);
    close_listing();
}
