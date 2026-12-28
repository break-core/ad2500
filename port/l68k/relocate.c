// relocate.c
// Changes fields in the code that depend on the address of a section
//
// The 68000 only needs a few of the types
// The others are for the processors of their other assemblers

#include "linker.h"

#include <string.h>

// Returns one byte of a number, 0 is the lowest
int byte_of(uint64_t value, int number)
{
    if (number >= 8) {
        return value >> 63 != 0 ? 0xFF : 0; // Longer numbers repeat the sign
    }
    return (int)(value >> 8 * number & 0xFF);
}

void set_code(int at, int value)
{
    code.bytes[at] = (uint8_t)value;
    code.listed[at] = (uint8_t)value;
}

// Adds a value to a field and returns the carry
int add_to_code(int at, int size, enum order order, uint64_t value)
{
    int carry = 0;

    for (int i = 0; i != size; i++) {
        int place = order == LOW_FIRST ? at + i : at + size - 1 - i;
        int sum = code.bytes[place] + byte_of(value, i) + carry;

        set_code(place, sum);
        carry = sum >> 8;
    }
    return carry;
}

// Reads the source line for the error message
// BUG: it counts as a number with a sign, so lines above 32767 are negative
int read_line_number(void)
{
    return (int16_t)read_code_word();
}

static void report_range(const char *message, int line)
{
    show("%s%s\n%*s%d\n", message, files[current_file].name, (int)strlen(message),
         "Line Number : ", line);
    error_count++;
}

// The high bytes of an address that can't be more than 16 bits
static bool has_high_bytes(uint64_t address)
{
    return byte_of(address, 2) != 0;
}

// Changes a field that holds the distance to something in another section
// The record has the address of the field too, but that cancels out
static uint32_t move_distance(uint32_t distance, const struct section *section,
                              const struct section *current)
{
    for (int i = 0; i != 5; i++) {
        read_code_byte();
    }
    return distance + (uint32_t)section->start - (uint32_t)current->start;
}

static void relocate_distance_16(int at, enum order order, const struct section *section,
                                 const struct section *current)
{
    int line = read_line_number();
    int low = order == LOW_FIRST ? at : at + 1;
    int high = order == LOW_FIRST ? at + 1 : at;
    int16_t old = (int16_t)(code.bytes[low] | code.bytes[high] << 8);
    int32_t distance = (int32_t)move_distance((uint32_t)old, section, current);

    set_code(low, byte_of((uint32_t)distance, 0));
    set_code(high, byte_of((uint32_t)distance, 1));
    if (target.cpu == CPU_68000 && (distance < INT16_MIN || distance > INT16_MAX)) {
        report_range("Relative Operand Too Far Away in File : ", line);
    }
}

static void relocate_distance_32(int at, const struct section *section,
                                 const struct section *current)
{
    uint32_t old = (uint32_t)code.bytes[at] << 24 | (uint32_t)code.bytes[at + 1] << 16 |
                   (uint32_t)code.bytes[at + 2] << 8 | code.bytes[at + 3];
    uint32_t distance = move_distance(old, section, current);

    for (int i = 0; i != 4; i++) {
        set_code(at + 3 - i, byte_of(distance, i));
    }
}

// An absolute short address like $8000.w, the processor extends its sign
static void relocate_short(int at, const struct section *section, bool is_high)
{
    int line = read_line_number();
    unsigned carry = (unsigned)add_to_code(at, 2, HIGH_FIRST, section->start);
    bool is_negative = (code.bytes[at] & 0x80) != 0;
    uint32_t rest = (uint32_t)section->start >> 16;

    if (!is_high) {
        if (is_negative || rest + carry != 0) {
            report_range("Operand Relocated Out of Low 32k in File : ", line);
        }
        return;
    }
    rest += ((uint32_t)section->offset >> 16) + carry;
    if (!is_negative || (rest & 0xFFFF) != 0xFFFF) {
        report_range("Operand Relocated Out of High 32k in File : ", line);
    }
}

// An address of 8 bits
static void relocate_byte(int at, const struct section *section, int line)
{
    int carry = add_to_code(at, 1, LOW_FIRST, section->start);

    if (byte_of(section->start, 1) + carry != 0) {
        report_range("Operand Relocated Out of 256 Byte Range : ", line);
    }
}

// Adds up some bytes from the record that aren't in the code, only their carry counts
// BUG: it gets lost when the next byte of the address is FF
static int read_carry(int size, uint64_t start)
{
    int carry = 0;

    for (int i = 0; i != size; i++) {
        int added = i == 0 ? byte_of(start, 0) : (byte_of(start, i) + carry) & 0xFF;

        carry = (read_code_byte() + added) >> 8;
    }
    return carry;
}

// Adds one byte of an address and the carry of the bytes below it
static int add_with_carry(int at, int value, int carry)
{
    return add_to_code(at, 1, LOW_FIRST, (uint64_t)((value + carry) & 0xFF));
}

// An address in the same 256 bytes as the next instruction
static void relocate_in_page(int at, const struct section *current)
{
    int line = read_line_number();
    uint16_t instruction = (uint16_t)read_code_word();
    uint16_t start = (uint16_t)current->start;
    uint16_t address = code.bytes[at] + (instruction & 0xFF00) + start;

    set_code(at, address);
    instruction += start + 1;
    if ((instruction & 0xFF) == 0) {
        address += 0x100;
    }
    if ((instruction & 0xFF00) != (address & 0xFF00)) {
        report_range("Operand Relocated Out of Page in File : ", line);
    }
}

// An address of 11 bits, the top three are in bits 5 to 7 of the first byte
static void relocate_call(int at, const struct section *section, const struct section *current)
{
    int line = read_line_number();
    uint16_t instruction = (uint16_t)(read_code_word() + 2);
    uint16_t old = (uint16_t)read_code_word();
    uint16_t address = (code.bytes[at] >> 5) << 8 | code.bytes[at + 1];
    uint16_t page = target.cpu == 5 ? 0xF000 : 0xF800;

    if (target.cpu == 5) {
        address |= old & 0xF800;
    } else {
        address += instruction & 0xF800;
    }
    address += (uint16_t)section->start;
    instruction += (uint16_t)current->start;
    set_code(at, (address >> 3 & 0xE0) | (code.bytes[at] & 0x1F));
    set_code(at + 1, address);
    if ((instruction & page) != (address & page)) {
        report_range("Call/Jump Relocated Out of Bounds in File : ", line);
    }
}

// An address of 12 bits, the top four are in the low half of the first byte
static void relocate_jump(int at, const struct section *section)
{
    int line = read_line_number();
    uint16_t old = (uint16_t)read_code_word();
    uint16_t address = code.bytes[at] << 8 | code.bytes[at + 1];

    if (target.cpu == 14) {
        address |= old & 0xFF00;
    }
    address += (uint16_t)section->start;
    set_code(at, (address >> 8 & 0x0F) | (code.bytes[at] & 0x90));
    set_code(at + 1, address);
    if ((address & 0x6000) != 0) {
        report_range("Jump Relocated Out of Bounds in File : ", line);
    }
}

// The low byte of an address that has to be in one page
static void relocate_to_page(int at, const struct section *section, int page, const char *message)
{
    int line = read_line_number();
    uint16_t address;

    read_code_word();
    address = (uint16_t)(read_code_word() + section->start);
    add_to_code(at, 1, LOW_FIRST, section->start);
    if (address >> 8 != page) {
        report_range(message, line);
    }
}

// Reads a relocation record and changes the field in the code
void relocate(const struct section *current)
{
    int type = read_code_byte();
    int at = read_code_byte();
    const struct section *section = get_section(current_file, read_code_byte());
    uint64_t start = section->start;
    uint16_t segment = section->start_segment;
    int line;
    int carry;

    switch (type) {
    // Whole addresses
    case 0x01:
        add_to_code(at, 2, LOW_FIRST, start);
        break;
    case 0x02:
    case 0x10:
        add_to_code(at, 2, HIGH_FIRST, start);
        break;
    case 0x03:
        add_to_code(at, 1, LOW_FIRST, start);
        break;
    case 0x08:
        line = read_line_number();
        if (target.cpu == 15) {
            add_to_code(at, 1, LOW_FIRST, start);
        } else {
            relocate_byte(at, section, line);
        }
        break;
    case 0x09:
        add_to_code(at, 4, LOW_FIRST, start);
        break;
    case 0x0A:
    case 0x0E:
        add_to_code(at, 4, HIGH_FIRST, start);
        break;
    case 0x0B:
        relocate_short(at, section, false);
        break;
    case 0x0C:
        relocate_short(at, section, true);
        break;
    case 0x1D:
        add_to_code(at, 3, LOW_FIRST, start);
        break;

    // Distances
    case 0x06:
        relocate_distance_16(at, LOW_FIRST, section, current);
        break;
    case 0x12:
        relocate_distance_16(at, HIGH_FIRST, section, current);
        break;
    case 0x0D:
        relocate_distance_32(at, section, current);
        break;

    // Addresses with a segment
    case 0x05:
        add_to_code(at, 2, LOW_FIRST, segment);
        break;
    case 0x07:
        add_to_code(at, 2, LOW_FIRST, start);
        add_to_code(at + 2, 2, LOW_FIRST, segment);
        break;
    case 0x23:
        add_to_code(at, 4, LOW_FIRST, start);
        add_to_code(at + 4, 2, LOW_FIRST, segment);
        break;
    case 0x15:
        line = read_line_number();
        set_code(at, (code.bytes[at] + segment) & 0x7F);
        relocate_byte(at + 1, section, line);
        break;
    case 0x16:
        line = read_line_number();
        set_code(at, (code.bytes[at] + segment) | 0x80);
        add_to_code(at + 2, 2, HIGH_FIRST, start);
        if (has_high_bytes(start)) {
            report_range("Operand Relocated Out of Low 64k in File : ", line);
        }
        break;
    case 0x17:
        add_to_code(at, 1, LOW_FIRST, segment);
        add_to_code(at + 1, 3, HIGH_FIRST, start);
        break;
    case 0x18:
        line = read_line_number();
        add_to_code(at, 1, LOW_FIRST, segment >> 8);
        if ((segment & 0xFF) != 0) {
            report_range("Low Byte of Relocated Segment Must = 0 in File : ", line);
        }
        relocate_byte(at + 1, section, line);
        break;
    case 0x19:
        // BUG: the address goes one byte too early, over the end of the segment
        add_to_code(at, 2, HIGH_FIRST, segment);
        add_to_code(at + 1, 2, HIGH_FIRST, start);
        break;
    case 0x22:
        line = read_line_number();
        add_to_code(at + 2, 1, LOW_FIRST, segment);
        add_to_code(at, 2, LOW_FIRST, start);
        if (has_high_bytes(start)) {
            report_range("Operand Relocated Out of Low 64k in File : ", line);
        }
        break;

    // Parts of an address
    case 0x04:
        carry = read_carry(1, start);
        add_with_carry(at, byte_of(start, 1), carry);
        break;
    case 0x13:
        add_to_code(at, 1, LOW_FIRST, start);
        set_code(at + 1, code.bytes[at]);
        break;
    case 0x14:
        // BUG: the carry is the wrong way around when the low byte is 80 or more
        carry = read_carry(1, start);
        if ((start & 0x80) != 0) {
            carry = !carry;
        }
        add_with_carry(at, byte_of(start, 1), carry);
        set_code(at + 1, code.bytes[at]);
        break;
    case 0x1E:
        carry = read_carry(2, start);
        add_with_carry(at, segment & 0xFF, carry);
        break;
    case 0x1F:
        carry = read_carry(2, start);
        carry = add_with_carry(at, byte_of(start, 2), carry);
        add_with_carry(at + 1, byte_of(start, 3), carry);
        break;
    case 0x20:
        carry = read_carry(1, start);
        carry = add_with_carry(at, byte_of(start, 1), carry);
        add_with_carry(at + 1, byte_of(start, 2), carry);
        break;

    // Addresses with less bits
    case 0x1A:
        line = read_line_number();
        carry = add_to_code(at, 1, LOW_FIRST, start);
        if (byte_of(start, 1) + carry != 0 || code.bytes[at] > 127) {
            report_range("Addressable Bit Relocated Above 127 in File : ", line);
        }
        break;
    case 0x1B:
        relocate_call(at, section, current);
        break;
    case 0x1C:
        relocate_in_page(at, current);
        break;
    case 0x21:
        relocate_jump(at, section);
        break;
    case 0x24:
        relocate_to_page(at, section, 0x1F, "High Byte of Jump Not 1F Hexadecimal in File : ");
        break;
    case 0x25:
        relocate_to_page(at, section, 0xFF, "High Byte of Jump Not FF Hexadecimal in File : ");
        break;

    default:
        printf("Unknown Relocation Record Type : %d\n", type);
        bad_object_file(current_file);
    }
}
