// hexfile.c
// Writes the hex formats line by line

#include "linker.h"

#include <string.h>

// Types of the lines in Intel Hex
enum {
    INTEL_DATA = 0,
    INTEL_END = 1,
    INTEL_SEGMENT = 2,
    INTEL_ENTRY = 3,
};

uint16_t hex_segment;
uint64_t hex_address;

// The line we collect bytes for
static struct {
    uint8_t bytes[256];
    int size;
    uint64_t address;
} line;

// Writes a byte as two digits and returns it, so we can add it to a checksum
static int put_hex(int value)
{
    char digits[3];

    value &= 0xFF;
    snprintf(digits, sizeof digits, "%02X", (unsigned)value);
    add_text(&output_file, digits);
    return value;
}

static void write_intel_line(int type, uint64_t address, const uint8_t *data, int size)
{
    int sum = 0;

    add_text(&output_file, ":");
    sum += put_hex(size);
    sum += put_hex(byte_of(address, 1));
    sum += put_hex(byte_of(address, 0));
    sum += put_hex(type);
    for (int i = 0; i != size; i++) {
        sum += put_hex(data[i]);
    }
    put_hex(-sum);
    add_text(&output_file, "\r\n");
}

static void write_intel_word(int type, uint64_t address, uint16_t value)
{
    uint8_t data[2] = {(uint8_t)(value >> 8), (uint8_t)value};

    write_intel_line(type, address, data, 2);
}

static void write_motorola_line(char type, uint64_t address, const uint8_t *data, int size)
{
    char start[3] = {'S', type, 0};
    int sum = 0;

    add_text(&output_file, start);
    sum += put_hex(options.address_bytes + size + 1);
    for (int i = options.address_bytes - 1; i >= 0; i--) {
        sum += put_hex(byte_of(address, i));
    }
    for (int i = 0; i != size; i++) {
        sum += put_hex(data[i]);
    }
    put_hex(~sum);
    add_text(&output_file, "\r\n");
}

static int add_digits(int value)
{
    return (value >> 4 & 15) + (value & 15);
}

// The checksums of this format add up digits
static void write_tektronix_line(uint64_t address, const uint8_t *data, int size)
{
    int sum = 0;

    add_text(&output_file, "/");
    sum += add_digits(put_hex(byte_of(address, 1)));
    sum += add_digits(put_hex(byte_of(address, 0)));
    sum += add_digits(put_hex(size));
    put_hex(sum);
    sum = 0;
    for (int i = 0; i != size; i++) {
        sum += add_digits(put_hex(data[i]));
    }
    put_hex(sum);
    add_text(&output_file, "\r\n");
}

// Writes the bytes that are left, the next ones go into a new line
void end_hex_line(void)
{
    if (line.size != 0) {
        switch (options.format) {
        case MOTOROLA_S19:
            write_motorola_line('1', line.address, line.bytes, line.size);
            break;
        case MOTOROLA_S28:
            write_motorola_line('2', line.address, line.bytes, line.size);
            break;
        case MOTOROLA_S37:
            write_motorola_line('3', line.address, line.bytes, line.size);
            break;
        case TEKTRONIX_HEX:
            write_tektronix_line(line.address, line.bytes, line.size);
            break;
        default:
            write_intel_line(INTEL_DATA, line.address, line.bytes, line.size);
            break;
        }
    }
    line.size = 0;
    line.address = hex_address;
}

static bool is_full(int size)
{
    return size == options.record_size || size == (int)sizeof line.bytes;
}

void add_hex_byte(int value)
{
    line.bytes[line.size++] = (uint8_t)value;
    hex_address++;
    if (is_full(line.size)) {
        end_hex_line();
    }
}

// The code goes on at another address
void start_hex_part(uint16_t segment, uint64_t address)
{
    end_hex_line();
    hex_segment = segment;
    hex_address = address;
    line.address = address;
    if (options.format == EXTENDED_HEX) {
        write_intel_word(INTEL_SEGMENT, 0, segment);
    }
}

// Writes a text into S0 lines
void add_hex_title(const struct buffer *title)
{
    size_t start = 0;

    end_hex_line();
    for (size_t i = 0; i != title->size; i++) {
        if (is_full((int)(i + 1 - start)) || i + 1 == title->size) {
            write_motorola_line('0', 0, title->data + start, (int)(i + 1 - start));
            start = i + 1;
        }
    }
}

// Writes the last lines
// The type 3 of Intel Hex should have a segment and an offset, but they repeat the address
void finish_hex(bool has_entry, uint16_t segment, uint64_t address)
{
    if (!has_entry) {
        address = 0;
    }
    switch (options.format) {
    case MOTOROLA_S19:
        write_motorola_line('9', address, NULL, 0);
        break;
    case MOTOROLA_S28:
        write_motorola_line('8', address, NULL, 0);
        break;
    case MOTOROLA_S37:
        write_motorola_line('7', address, NULL, 0);
        break;
    case TEKTRONIX_HEX:
        write_tektronix_line(address, NULL, 0);
        break;
    default:
        if (has_entry) {
            if (options.format == EXTENDED_HEX) {
                write_intel_word(INTEL_SEGMENT, 0, segment);
            }
            write_intel_word(INTEL_ENTRY, address, (uint16_t)address);
        }
        write_intel_line(INTEL_END, 0, NULL, 0);
        break;
    }
}
