// listing.c
// Puts the final addresses into the listing from the assembler
//
// The assembler doesn't know them yet, but it tells us where they are in the listing

#include "linker.h"

#include <string.h>

static FILE *listing; // NULL when there's none, or after an error
static char listing_name[PATH_SIZE];

static void report_listing(const char *message)
{
    show("%s%s\n", message, listing_name);
    error_count++;
    if (listing != NULL) {
        fclose(listing);
        listing = NULL;
    }
}

void open_listing(const char *path)
{
    snprintf(listing_name, sizeof listing_name, "%s", path);
    listing = fopen(path, "r+b");
    if (listing == NULL) {
        report_listing("Can't Find Assembler Listing File : ");
    }
}

void close_listing(void)
{
    if (listing == NULL) {
        return;
    }
    fclose(listing);
    listing = NULL;
    if (!options.is_quiet) {
        show("Assembler Listing Relocated : %s\n", listing_name);
    }
}

// Writes over the text at a place in the listing
static void write_at(int32_t at, const char *text)
{
    size_t size = strlen(text);

    if (listing == NULL) {
        return;
    }
    if (fseek(listing, at, SEEK_SET) != 0) {
        report_listing("Error Locating Position in Listing File : ");
    } else if (fwrite(text, 1, size, listing) != size) {
        report_listing("Error Updating Listing File : ");
    }
}

// Shows in the title that the addresses are final
void mark_listing(int32_t at)
{
    write_at(at, "                       Listing Has Been Relocated");
}

// Gets the address where the code runs from the one where it's stored
// BUG: a carry of the first addition also counts as a borrow of the subtraction
static uint64_t move_address(uint64_t start, uint64_t offset, uint64_t current, uint64_t stored)
{
    uint64_t moved = 0;
    int carry = 0;

    for (int i = 0; i != 8; i++) {
        int distance = byte_of(current, i) - byte_of(stored, i) - carry;
        int sum = byte_of(start, i) + byte_of(offset, i) + carry;

        carry = sum >> 8;
        moved |= (uint64_t)((sum + distance) & 0xFF) << 8 * i;
    }
    return moved;
}

// Writes the address of the next byte of code in front of a line
void list_address(int32_t at, const struct section *section)
{
    char text[32];
    uint16_t segment;
    uint64_t address;

    get_current_address(&segment, &address);
    if ((section->placing & SEPARATE) != 0) {
        segment = (uint16_t)move_address(section->start_segment, section->offset_segment, segment,
                                         section->address_segment);
        address = move_address(section->start, section->offset, address, section->address);
    }
    put_address(text, segment, address);
    write_at(at, text);
}

void list_byte(int32_t at, int value)
{
    char text[3];

    snprintf(text, sizeof text, "%02X", (unsigned)(value & 0xFF));
    write_at(at, text);
}

// Writes an address from the code, it can have a space after the first two bytes
void list_value(int32_t at, const struct section *section, uint16_t segment, uint64_t address,
                bool in_two_parts)
{
    char text[32];
    char *space;

    put_address(text, segment + section->start_segment, address + section->start);
    if (in_two_parts && target.address_bytes > 2) {
        space = text + strlen(text) - 2 * (target.address_bytes - 2);
        memmove(space + 1, space, strlen(space) + 1);
        *space = ' ';
    }
    write_at(at, text);
}

static void list_symbol(const struct symbol_record *record)
{
    const struct section *section = get_section(current_file, record->section);
    char text[32] = " ";

    // The space is where a segment would have its colon
    put_address(target.segment_bytes == 0 ? text + 1 : text,
                record->segment + section->start_segment, record->address + section->start);
    write_at(record->listed_at, text);
}

static void list_external(const struct symbol_record *record)
{
    struct symbol *symbol = find_symbol(record->name);
    char address[32];
    char text[40];

    if (symbol == NULL) {
        return;
    }
    finish_symbol(symbol);
    put_address(address, symbol->segment, symbol->value);
    snprintf(text, sizeof text, "%-8s", address);
    write_at(record->listed_at, text);
}

// Goes through the list of symbols at the end of the listing
void list_symbols(void)
{
    const struct input_file *input = &files[current_file];
    struct symbol_record record;
    FILE *file;

    if (listing == NULL || input->symbols_at == 0) {
        return;
    }
    file = open_input(input);
    go_to(file, input->symbols_at);
    do {
        read_symbol_record(file, &record);
        if (record.type == LISTED_SYMBOL) {
            list_symbol(&record);
        } else if (record.type == LISTED_EXTERNAL) {
            list_external(&record);
        }
    } while (listing != NULL && (record.type == SYMBOL_RECORD || record.type == LISTED_SYMBOL ||
                                 record.type == LISTED_EXTERNAL));
    fclose(file);
}
