// external.c
// Changes fields in the code that use a symbol of another file
//
// Like in relocate.c, most of the types aren't for the 68000

#include "linker.h"

static const char not_8_bits[] = "External Data Value Larger Than 8 Bits.";
static const char not_page_0[] = "External Data Value Relocated Out of Page 0.";

// Stands in for symbols that nobody defines
static const struct symbol no_symbol;

static struct external *external; // Of the record we are in

static void report_unresolved(const char *name)
{
    show("Unresolved External Reference : %s\n                      In File : %s\n\n", name,
         files[current_file].name);
    error_count++;
    external->was_reported = true;
}

// The value of the symbol doesn't fit, a file says that only once for each symbol
// BUG: without a message it shows a piece of the wrong text in front of the name
static void report_value(const struct symbol *symbol, const char *message)
{
    if (external->was_reported) {
        return;
    }
    show("%s\n   Global Symbol Filename : %s\n", message != NULL ? message : not_8_bits,
         files[symbol->file].name);
    show("%s%s\n",
         message != NULL ? "   Global Symbol Name     : " : "External Data Value Larger T",
         symbol->name);
    error_count++;
    external->was_reported = true;
}

// This one says it every time
static void report_jump(const struct symbol *symbol, const char *message, int line)
{
    show("%s\n   Global Symbol Filename   : %s\n", message, files[symbol->file].name);
    show("   External Symbol Filename : %s\n", files[current_file].name);
    show("   Global Symbol Name       : %s\n", symbol->name);
    show("   Line Number              : %d\n", line);
    error_count++;
}

static const struct symbol *find_external(void)
{
    struct symbol *symbol;

    if (external->found != NULL) {
        return external->found;
    }
    if (external->was_reported) {
        return &no_symbol;
    }
    symbol = find_symbol(external->symbol.name);
    if (symbol == NULL) {
        report_unresolved(external->symbol.name);
        return &no_symbol;
    }
    finish_symbol(symbol);
    external->found = symbol;
    return symbol;
}

// The bytes above the lowest ones have to be all 0, or all FF for a negative value
static bool has_only_sign(uint64_t value, int bytes)
{
    uint64_t rest = value >> 8 * bytes;

    return rest == 0 || rest == UINT64_MAX >> 8 * bytes;
}

// Adds a value of 8 bits
// A negative offset in the code can't carry
static void add_byte_value(int at, const struct symbol *symbol, bool allows_negative,
                           const char *message)
{
    bool is_negative = allows_negative && (code.bytes[at] & 0x80) != 0;
    int carry = add_to_code(at, 1, LOW_FIRST, symbol->value);

    if ((carry != 0 && !is_negative) || !has_only_sign(symbol->value, 1)) {
        report_value(symbol, message);
    }
}

// An address of 8 bits, the processor knows the high byte from its direct page
static void add_direct(int at, const struct symbol *symbol)
{
    int carry = add_to_code(at, 1, LOW_FIRST, symbol->value);

    if (target.cpu == 15) {
        return;
    }
    if (byte_of(symbol->value, 1) + carry != direct_page || !has_only_sign(symbol->value, 2)) {
        report_value(symbol, not_page_0);
    }
}

// An absolute short address like $8000.w, the processor extends its sign
static void add_short(int at, const struct symbol *symbol, bool is_high)
{
    uint64_t carry = (uint64_t)add_to_code(at, 2, HIGH_FIRST, symbol->value);
    bool is_negative = (code.bytes[at] & 0x80) != 0;
    uint64_t rest = (symbol->value >> 16) + carry;

    if (is_high) {
        // Only the bytes that an address has count
        int bits = target.address_bytes > 2 ? 8 * (target.address_bytes - 2) : 0;
        uint64_t mask = (UINT64_C(1) << bits) - 1;

        if (!is_negative || (rest & mask) != mask) {
            report_value(symbol, "External Data Value Relocated Out of High 32k.");
        }
    } else if (is_negative || rest != 0) {
        report_value(symbol, "External Data Value Relocated Out of Low 32k.");
    }
}

// Reads the address of the field and returns how far away the symbol is
// For a constant that's just its value
static uint32_t read_distance(int at, const struct symbol *symbol, const struct section *current)
{
    uint32_t field = (uint32_t)read_code_word();

    field |= (uint32_t)read_code_word() << 16;
    field += (uint32_t)at + (uint32_t)(int8_t)read_code_byte();
    if ((symbol->flags[0] & IN_SECTION) == 0) {
        return (uint32_t)symbol->value;
    }
    return (uint32_t)symbol->value - field - (uint32_t)current->start;
}

static void report_segment(const struct symbol *symbol)
{
    show("Relative Call/Jump To a Global Symbol In a Different Segment\n"
         "  Global Symbol Name : %s\nExternal Filename : %s\n\n",
         symbol->name, files[current_file].name);
    error_count++;
}

// BUG: the message has the name of the wrong file
static void report_distance(const struct symbol *symbol)
{
    show("Relative Reference To a Global Symbol Too Far Away\n   Global Symbol Filename : %s\n",
         files[current_file].name);
    show("   Global Symbol Name     : %s\n\n", symbol->name);
    error_count++;
    external->was_reported = true;
}

static void add_distance_16(int at, enum order order, const struct symbol *symbol, uint16_t segment,
                            const struct section *current)
{
    uint32_t distance = read_distance(at, symbol, current);
    uint32_t high = distance >> 16;
    bool is_negative;

    // The code can have an offset, like the 4 in label+4
    // BUG: a carry out of these 16 bits doesn't count for the check
    add_to_code(at, 2, order, distance);
    is_negative = (code.bytes[order == LOW_FIRST ? at + 1 : at] & 0x80) != 0;
    if (external->was_reported) {
        return;
    }
    if (target.cpu >= 7 && target.cpu <= 9 && segment != symbol->segment) {
        report_segment(symbol);
    }
    if (target.cpu == CPU_68000 && high != (is_negative ? 0xFFFFu : 0)) {
        report_distance(symbol);
    }
}

// BUG: a constant changes the code three bytes too late
static void add_distance_32(int at, const struct symbol *symbol, const struct section *current)
{
    uint32_t distance = read_distance(at, symbol, current);

    if ((symbol->flags[0] & IN_SECTION) == 0) {
        at += 3;
    }
    add_to_code(at, 4, HIGH_FIRST, distance);
}

// An address of 11 bits, the top three are in bits 5 to 7 of the first byte
static void add_call(int at, const struct symbol *symbol, const struct section *current)
{
    uint16_t instruction = (uint16_t)(read_code_word() + 2 + current->start);
    int line = read_line_number();
    uint16_t address = (code.bytes[at] >> 5) << 8 | code.bytes[at + 1];
    uint16_t page = target.cpu == 5 ? 0xF000 : 0xF800;

    address += (uint16_t)symbol->value;
    set_code(at, (address >> 3 & 0xE0) | (code.bytes[at] & 0x1F));
    set_code(at + 1, address);
    if ((instruction & page) != (address & page)) {
        report_jump(symbol, "External Call/Jump Relocated Out of Bounds.", line);
    }
}

// BUG: these take the offset from the wrong bits, so only an offset of 0 works
static uint16_t get_jump_address(int at, const struct symbol *symbol)
{
    uint16_t offset = code.bytes[at] << 8 | (code.bytes[at + 1] & 0x0F);

    return offset + (uint16_t)symbol->value;
}

// An address of 12 bits, the top four are in the low half of the first byte
static void add_jump(int at, const struct symbol *symbol)
{
    int line = read_line_number();
    uint16_t address = get_jump_address(at, symbol);

    set_code(at, (address >> 8 & 0x0F) | (code.bytes[at] & 0x90));
    set_code(at + 1, address);
    if ((address & 0x6000) != 0) {
        report_jump(symbol, "External Jump Relocated Out of Bounds.", line);
    }
}

// The low byte of an address that has to be in one page
static void add_jump_to_page(int at, const struct symbol *symbol, int page, const char *message)
{
    int line = read_line_number();
    uint16_t address = get_jump_address(at, symbol);

    set_code(at, address);
    if (address >> 8 != page) {
        report_jump(symbol, message, line);
    }
}

// Adds up the low bytes of a value that aren't in the code, only their carry counts
static int read_carry(int size, uint64_t value)
{
    int carry = 0;

    for (int i = 0; i != size; i++) {
        carry = (read_code_byte() + byte_of(value, i) + carry) >> 8;
    }
    return carry;
}

// Reads a record with an external symbol and changes the field in the code
void relocate_external(const struct section *current)
{
    int number = read_code_word();
    const struct symbol *symbol;
    uint64_t value;
    uint16_t segment;
    int at;
    int type;
    int carry;

    if (number >= external_count) {
        bad_object_file(current_file);
    }
    external = &externals[number];
    symbol = find_external();
    value = symbol->value;
    segment = symbol->segment;
    at = read_code_byte();
    type = read_code_byte();

    switch (type) {
    // Whole values
    case 0x01:
        add_to_code(at, 2, LOW_FIRST, value);
        break;
    case 0x02:
    case 0x0F:
        add_to_code(at, 2, HIGH_FIRST, value);
        break;
    case 0x03:
        add_byte_value(at, symbol, true, not_8_bits);
        break;
    case 0x0E:
        add_byte_value(at, symbol, false, NULL);
        break;
    case 0x07:
        add_direct(at, symbol);
        break;
    case 0x08:
    case 0x22:
        add_to_code(at, 4, LOW_FIRST, value);
        break;
    case 0x09:
    case 0x0D:
        add_to_code(at, 4, HIGH_FIRST, value);
        break;
    case 0x0A:
        add_short(at, symbol, false);
        break;
    case 0x0B:
        add_short(at, symbol, true);
        break;
    case 0x1C:
        add_to_code(at, 3, LOW_FIRST, value);
        break;
    case 0x20:
        add_to_code(at, 8, HIGH_FIRST, value);
        break;
    case 0x21:
        add_to_code(at, 8, LOW_FIRST, value);
        break;
    case 0x23:
        add_to_code(at, 10, LOW_FIRST, value);
        break;

    // Distances
    case 0x05:
        add_distance_16(at, LOW_FIRST, symbol, code_segment, current);
        break;
    case 0x11:
        add_distance_16(at, HIGH_FIRST, symbol, current->start_segment, current);
        break;
    case 0x0C:
    case 0x27:
        add_distance_32(at, symbol, current);
        break;

    // Values with a segment
    case 0x04:
        add_to_code(at, 2, LOW_FIRST, segment);
        break;
    case 0x06:
        add_to_code(at, 2, LOW_FIRST, value);
        add_to_code(at + 2, 2, LOW_FIRST, segment);
        break;
    case 0x26:
        add_to_code(at, 4, LOW_FIRST, value);
        add_to_code(at + 4, 2, LOW_FIRST, segment);
        break;
    case 0x13:
        set_code(at, (code.bytes[at] + segment) & 0x7F);
        add_byte_value(at + 1, symbol, false, not_page_0);
        break;
    case 0x14:
        set_code(at, (code.bytes[at] + segment) | 0x80);
        carry = add_to_code(at + 2, 2, HIGH_FIRST, value);
        if (target.cpu == 16 && (value >> 16) + (uint64_t)carry != 0) {
            report_value(symbol, "External Data Value Relocated Out of Low 64k.");
        }
        break;
    case 0x15:
        add_to_code(at, 1, LOW_FIRST, segment);
        add_to_code(at + 1, 3, HIGH_FIRST, value);
        break;
    case 0x16:
        add_to_code(at + 1, 1, LOW_FIRST, segment >> 8);
        if ((segment & 0xFF) != 0) {
            report_value(symbol, "Low 8 Bits of External Data Value Segment Not = 0");
        }
        add_byte_value(at + 4, symbol, false, not_page_0);
        break;
    case 0x17:
        // BUG: the value goes one byte too early, over the end of the segment
        add_to_code(at, 2, HIGH_FIRST, segment);
        add_to_code(at + 1, 2, HIGH_FIRST, value);
        break;
    case 0x25:
        add_to_code(at + 2, 1, LOW_FIRST, segment);
        add_to_code(at, 2, LOW_FIRST, value);
        break;

    // Parts of a value
    case 0x12:
        carry = code.bytes[at] + byte_of(value, 0);
        set_code(at + 1, carry);
        add_byte_value(at, symbol, false, not_8_bits);
        break;
    case 0x18:
        carry = add_to_code(at, 1, LOW_FIRST, value);
        if (carry != 0 || code.bytes[at] > 127 || value >> 8 != 0) {
            report_value(symbol, "External Addressable Bit Relocated Above 127.");
        }
        break;
    case 0x1A:
        add_to_code(at, 1, LOW_FIRST, value);
        break;
    case 0x1B:
        carry = read_carry(1, value);
        add_to_code(at, 1, LOW_FIRST, (value >> 8) + (uint64_t)carry);
        break;
    case 0x1D:
        carry = read_carry(2, value);
        add_to_code(at, 1, LOW_FIRST, (uint64_t)(segment + carry));
        break;
    case 0x1E:
        carry = read_carry(2, value);
        add_to_code(at, 2, LOW_FIRST, (value >> 16) + (uint64_t)carry);
        break;
    case 0x1F:
        // BUG: the second byte gets no carry, and the listing shows the first one twice
        carry = read_carry(1, value);
        add_to_code(at, 1, LOW_FIRST, (value >> 8) + (uint64_t)carry);
        add_to_code(at + 1, 1, LOW_FIRST, value >> 16);
        code.listed[at + 1] = code.listed[at];
        break;

    // Addresses with less bits
    case 0x19:
        add_call(at, symbol, current);
        break;
    case 0x24:
        add_jump(at, symbol);
        break;
    case 0x28:
        add_jump_to_page(at, symbol, 0x1F, "High Byte of External Jump Must Be 1F Hexadecimal. ");
        break;
    case 0x29:
        add_jump_to_page(at, symbol, 0xFF, "High Byte of External Jump Must Be FF Hexadecimal. ");
        break;

    default:
        printf("Unknown External Record Type : %d\n", type);
        bad_object_file(current_file);
    }
}
