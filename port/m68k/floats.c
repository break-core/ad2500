// floats.c
// Turns decimal numbers into the bits of a float or a double
//
// This does the same steps as the C library from 1986 they used. It never rounds a double,
// so the last bit can be lower than what you get today, like in 0.1.

#include "assembler.h"

// A positive number, the top bit of the fraction is always set
struct scaled {
    uint64_t fraction;
    int power;
};

static void normalize(struct scaled *number)
{
    while (number->fraction >> 63 == 0) {
        number->fraction <<= 1;
        number->power--;
    }
}

static void multiply_by_ten(struct scaled *number)
{
    number->fraction = (number->fraction >> 4) * 10;
    number->power += 4;
    normalize(number);
}

static void divide_by_ten(struct scaled *number)
{
    number->fraction /= 10;
    normalize(number);
}

static int read_exponent(const char *text)
{
    bool is_negative = *text == '-';
    int exponent = 0;

    if (*text == '+' || *text == '-') {
        text++;
    }
    for (; *text >= '0' && *text <= '9'; text++) {
        exponent = exponent * 10 + (*text - '0');
        while (exponent >= 0xFFF) {
            exponent >>= 1;
        }
    }
    return is_negative ? -exponent : exponent;
}

static uint64_t pack_double(uint64_t sign, const struct scaled *number)
{
    if (number->power < 0) {
        return sign;
    }
    if (number->power > 0x7FF) {
        return sign | (uint64_t)0x7FF << 52;
    }
    return sign | (uint64_t)number->power << 52 | number->fraction << 1 >> 12;
}

static uint64_t parse_double(const char *text)
{
    struct scaled number = {0, 0x43E};
    uint64_t sign = 0;
    bool has_point = false;
    int tens = 0;

    text += strspn(text, "0");
    if (*text == '-') {
        sign = (uint64_t)1 << 63;
        text++;
    }
    for (;; text++) {
        if (*text >= '0' && *text <= '9') {
            tens -= has_point;
            if (number.fraction >> 60 != 0) {
                tens++; // No room for more digits
            } else {
                number.fraction = number.fraction * 10 + (uint64_t)(*text - '0');
            }
        } else if (*text == '.' && !has_point) {
            has_point = true;
        } else {
            break;
        }
    }
    if (*text == 'e' || *text == 'E') {
        tens += read_exponent(text + 1);
    }
    if (number.fraction == 0) {
        return sign;
    }
    normalize(&number);
    for (; tens > 0; tens--) {
        multiply_by_ten(&number);
    }
    for (; tens < 0; tens++) {
        divide_by_ten(&number);
    }
    return pack_double(sign, &number);
}

// This one does round
static uint32_t double_to_float(uint64_t bits)
{
    uint32_t sign = (uint32_t)(bits >> 63) << 31;
    int power = (int)(bits >> 52 & 0x7FF) - 0x3FF + 0x7F;
    uint32_t fraction = (uint32_t)(bits >> 21) | 0x80000000;

    if (bits << 1 >> 49 == 0) {
        return 0;
    }
    fraction = (fraction >> 8) + (fraction >> 7 & 1);
    if (fraction >> 24 != 0) {
        fraction >>= 1;
        power++;
    }
    if (power <= 0) {
        return 0;
    }
    if (power >= 0xFF) {
        return sign | 0x7F800000;
    }
    return sign | (uint32_t)power << 23 | (fraction & 0x7FFFFF);
}

static bool starts_number(const char *text)
{
    text += *text == '-';
    text += *text == '.';
    return *text >= '0' && *text <= '9';
}

// Reads the operand of FLOAT and DOUBLE into value
void read_float(bool is_double)
{
    static uint64_t bits;

    skip_blanks();
    // BUG: without a number, this uses the last one again
    if (starts_number(cursor)) {
        bits = parse_double(cursor);
    }
    value = number_from(0);
    for (int i = 0; i != (is_double ? 8 : 4); i++) {
        value.bytes[i] = (uint8_t)((is_double ? bits : double_to_float(bits)) >> 8 * i);
    }
    while (!ends_name(*cursor)) {
        cursor++;
    }
}
