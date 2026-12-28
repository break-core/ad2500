// values.c
// Reads expressions and checks if they fit

#include "assembler.h"

// We don't know the value of an external symbol yet, so there's nothing to check
static void cut_external(int size, bool is_signed)
{
    bool is_below_zero = is_signed && (value.bytes[size - 1] & 0x80) != 0;

    fill_number(&value, size, is_below_zero ? 0xFF : 0);
}

static void read_sized(int size)
{
    bool has_top_bit;

    read_expression();
    if (operands[operand].is_external) {
        cut_external(size, true);
        return;
    }
    if (size == 4 && !options.checks_longs) {
        return;
    }
    has_top_bit = (value.bytes[size - 1] & 0x80) != 0;
    if (expression.is_negative) {
        if (!is_filled(&value, size, 0xFF) || (!expression.is_inverted && !has_top_bit)) {
            report_late(TOO_LARGE);
        }
        return;
    }
    if (!is_filled(&value, size, 0) || (!line.accepts_unsigned && has_top_bit)) {
        report_late(TOO_LARGE);
    }
    // BUG: they only do this here, so after a negative value the next one can be unsigned too
    line.accepts_unsigned = false;
}

// For a byte this takes -128 to 255
void read_any_sign(int size)
{
    line.accepts_unsigned = true;
    read_sized(size);
}

// For a byte this takes -128 to 127
void read_signed(int size)
{
    read_sized(size);
}

// For a byte this takes 0 to 255
void read_unsigned(int size)
{
    read_expression();
    if (operands[operand].is_external) {
        cut_external(size, false);
    } else if (!is_filled(&value, size, 0)) {
        report_late(TOO_LARGE);
    }
}

// Reads the number of a TRAP
// BUG: they check the low half of the upper bytes, so 16 to 255 are fine
void read_nibble(void)
{
    read_expression();
    if (operands[operand].is_external) {
        value = number_from(value.bytes[0] & 0xF);
        return;
    }
    for (int i = 1; i != NUMBER_SIZE; i++) {
        if ((value.bytes[i] & 0xF) != 0) {
            report_late(TOO_LARGE);
        }
    }
}

// Reads an address and turns it into the distance from the PC
void read_distance(void)
{
    struct number start = section->location;

    read_expression();
    if (operands[operand].is_relative) {
        // The PC is already behind the instruction
        add_to_number(&start, line.has_extra_word ? 4 : 2);
        subtract_number(&value, &start);
    }
}
