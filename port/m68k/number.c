// number.c
// Numbers of 80 bits, all expressions use these

#include "assembler.h"

struct number number_from(uint32_t value)
{
    struct number number = {{0}};

    for (int i = 0; i != 4; i++) {
        number.bytes[i] = (uint8_t)(value >> 8 * i);
    }
    return number;
}

uint32_t low_long(const struct number *number)
{
    uint32_t value = 0;

    for (int i = 3; i >= 0; i--) {
        value = value << 8 | number->bytes[i];
    }
    return value;
}

// A number with all bits set, it means true in an expression
struct number truth(bool is_true)
{
    struct number number = {{0}};

    if (is_true) {
        fill_number(&number, 0, 0xFF);
    }
    return number;
}

// Sets all bytes from one place on
void fill_number(struct number *number, int from, int byte)
{
    memset(number->bytes + from, byte, (size_t)(NUMBER_SIZE - from));
}

bool is_filled(const struct number *number, int from, int byte)
{
    for (int i = from; i != NUMBER_SIZE; i++) {
        if (number->bytes[i] != byte) {
            return false;
        }
    }
    return true;
}

bool is_zero(const struct number *number)
{
    return is_filled(number, 0, 0);
}

bool is_negative(const struct number *number)
{
    return (number->bytes[NUMBER_SIZE - 1] & 0x80) != 0;
}

// Returns the carry
bool add_number(struct number *sum, const struct number *number)
{
    int carry = 0;

    for (int i = 0; i != NUMBER_SIZE; i++) {
        int byte = sum->bytes[i] + number->bytes[i] + carry;

        sum->bytes[i] = (uint8_t)byte;
        carry = byte >> 8;
    }
    return carry != 0;
}

void add_to_number(struct number *sum, uint32_t value)
{
    struct number number = number_from(value);

    add_number(sum, &number);
}

// Returns true when the second number was the bigger one, without signs
bool subtract_number(struct number *from, const struct number *number)
{
    int borrow = 0;

    for (int i = 0; i != NUMBER_SIZE; i++) {
        int byte = from->bytes[i] - number->bytes[i] - borrow;

        from->bytes[i] = (uint8_t)byte;
        borrow = byte < 0;
    }
    return borrow != 0;
}

void invert_number(struct number *number)
{
    for (int i = 0; i != NUMBER_SIZE; i++) {
        number->bytes[i] = (uint8_t)~number->bytes[i];
    }
}

void negate_number(struct number *number)
{
    invert_number(number);
    add_to_number(number, 1);
}

// Only keeps the low 80 bits
struct number multiply(const struct number *a, const struct number *b)
{
    struct number product = {{0}};

    for (int i = 0; i != NUMBER_SIZE; i++) {
        int carry = 0;

        for (int j = 0; i + j != NUMBER_SIZE; j++) {
            int byte = product.bytes[i + j] + a->bytes[i] * b->bytes[j] + carry;

            product.bytes[i + j] = (uint8_t)byte;
            carry = byte >> 8;
        }
    }
    return product;
}

// Moves the bits up by one and returns the one that falls out
static int double_number(struct number *number, int new_bit)
{
    for (int i = 0; i != NUMBER_SIZE; i++) {
        int byte = number->bytes[i] << 1 | new_bit;

        number->bytes[i] = (uint8_t)byte;
        new_bit = byte >> 8;
    }
    return new_bit;
}

// Doesn't look at signs. Dividing by 0 gives a number with all bits set
struct number divide(const struct number *number, const struct number *by, struct number *rest)
{
    struct number result = *number;

    *rest = (struct number){{0}};
    for (int i = 0; i != NUMBER_SIZE * 8; i++) {
        int overflow = double_number(rest, double_number(&result, 0));
        struct number smaller = *rest;

        if (!subtract_number(&smaller, by) || overflow != 0) {
            *rest = smaller;
            result.bytes[0] |= 1;
        }
    }
    return result;
}

void shift_left(struct number *number, int count)
{
    for (int i = NUMBER_SIZE - 1; i >= 0; i--) {
        int from = i - count / 8;
        int high = from >= 0 ? number->bytes[from] : 0;
        int low = from >= 1 ? number->bytes[from - 1] : 0;

        number->bytes[i] = (uint8_t)((high << 8 | low) >> (8 - count % 8));
    }
}

void shift_right(struct number *number, int count)
{
    for (int i = 0; i != NUMBER_SIZE; i++) {
        int from = i + count / 8;
        int low = from < NUMBER_SIZE ? number->bytes[from] : 0;
        int high = from + 1 < NUMBER_SIZE ? number->bytes[from + 1] : 0;

        number->bytes[i] = (uint8_t)((high << 8 | low) >> count % 8);
    }
}

// Puts another digit behind a number
void append_digit(struct number *number, int base, int digit)
{
    for (int i = 0; i != NUMBER_SIZE; i++) {
        digit += number->bytes[i] * base;
        number->bytes[i] = (uint8_t)digit;
        digit >>= 8;
    }
}
