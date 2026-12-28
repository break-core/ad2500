// relocations.c
// Writes down which parts of the code the linker has to change
//
// Fields that depend on a section go into one list, and fields that depend on an
// external symbol into another. The listing marks both.

#include "assembler.h"

struct buffer relocations; // Of the current line
struct buffer references;

// The linker's numbers for each kind of field
static const struct {
    uint8_t section_type;
    uint8_t external_type;
    uint8_t size;
    bool has_line; // So the linker can say where a value doesn't fit
} fields[] = {
    [INDEX_FIELD] = {0, 0x0E, 1, false},   [WORD_FIELD] = {0x02, 0x02, 2, false},
    [LONG_FIELD] = {0x0A, 0x09, 4, false}, [DISPLACEMENT_FIELD] = {0x10, 0x0F, 2, false},
    [SHORT_FIELD] = {0x0C, 0x0B, 2, true}, [LOW_FIELD] = {0x0B, 0x0A, 2, true},
};

static void mark_field(int size)
{
    for (int i = 0; i != size; i++) {
        code.is_patched[code.size + i] = true;
    }
}

static void add_word(struct buffer *records, unsigned word)
{
    add_byte(records, (int)(word & 0xFF));
    add_byte(records, (int)(word >> 8 & 0xFF));
}

static void add_location(struct buffer *records)
{
    add_bytes(records, section->location.bytes, 4);
}

static bool needs_relocation(int number)
{
    return pass == 2 && operands[number].is_relative;
}

static bool needs_reference(int number)
{
    return pass == 2 && operands[number].is_external;
}

static void start_relocation(int number, int type, int size)
{
    add_byte(&relocations, 2);
    add_byte(&relocations, type);
    add_byte(&relocations, code.size);
    add_byte(&relocations, operands[number].section);
    mark_field(size);
}

static void start_reference(int number, int type, int size)
{
    add_byte(&references, 3);
    add_word(&references, operands[number].external);
    add_byte(&references, code.size);
    add_byte(&references, type);
    mark_field(size);
}

// For a field at the end of the code that depends on a section
static void relocate_field(int number, enum field field)
{
    if (!needs_relocation(number)) {
        return;
    }
    start_relocation(number, fields[field].section_type, fields[field].size);
    if (fields[field].has_line) {
        add_word(&relocations, line_number);
    }
}

// For a field at the end of the code that depends on an external symbol
void refer_field(int number, enum field field)
{
    if (needs_reference(number)) {
        start_reference(number, fields[field].external_type, fields[field].size);
    }
}

void patch_field(int number, enum field field)
{
    relocate_field(number, field);
    refer_field(number, field);
}

// An address can't fit in a byte, so only a part of one is allowed
void relocate_byte(int number)
{
    if (!needs_relocation(number)) {
        return;
    }
    if (operands[number].is_low_byte) {
        start_relocation(number, 0x03, 1);
    } else if (operands[number].is_high_byte) {
        start_relocation(number, 0x04, 1);
        add_byte(&relocations, operands[number].lost_byte);
    } else {
        report("OPERAND MUST BE DEFINED AS AN 8 BIT RELOCATABLE VALUE");
    }
}

void refer_byte(int number)
{
    if (!needs_reference(number)) {
        return;
    }
    if (operands[number].is_low_byte) {
        start_reference(number, 0x1A, 1);
    } else if (operands[number].is_high_byte) {
        start_reference(number, 0x1B, 1);
        add_byte(&references, operands[number].lost_byte);
    } else {
        start_reference(number, 0x03, 1);
    }
}

// The distance from here to an address, adjust is where the field is in the instruction
void patch_distance(int number, int adjust)
{
    if (needs_relocation(number) && operands[number].section != section->number) {
        start_relocation(number, 0x12, 2);
        add_word(&relocations, line_number);
        add_location(&relocations);
        add_byte(&relocations, adjust);
    }
    if (needs_reference(number)) {
        start_reference(number, 0x11, 2);
        add_location(&references);
        add_byte(&references, 0);
    }
}

void refuse_external(int number)
{
    if (operands[number].is_external) {
        report(ILLEGAL_EXTERNAL);
    }
}
