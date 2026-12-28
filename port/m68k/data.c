// data.c
// Directives that put data into the code

#include "assembler.h"

#define BLOCK_RECORD_SIZE 0xF0

static void start_data(enum code_format format)
{
    line.format = format;
    section->flags |= SECTION_HAS_CODE;
}

static void set_label_size(uint8_t size)
{
    if (line.label != NULL) {
        line.label->data_size |= size;
    }
}

static void align_data(void)
{
    if (options.aligns_data) {
        align_location(2);
    }
}

static void emit_value(int size)
{
    for (int i = size - 1; i >= 0; i--) {
        emit(value.bytes[i]);
    }
}

static void read_byte(void)
{
    bool is_string;

    if (*cursor == '#') {
        cursor++;
    }
    is_string = *cursor == '\'' || *cursor == '"';
    read_any_sign(1);
    if (is_string && !expression.has_operators) {
        for (int i = 0; i != string.size; i++) {
            emit(string.data[i]);
        }
        return;
    }
    refer_byte(1);
    relocate_byte(1);
    emit_value(1);
}

static void read_word(void)
{
    read_any_sign(2);
    patch_field(1, WORD_FIELD);
    emit_value(2);
}

static void read_long(void)
{
    read_any_sign(4);
    patch_field(1, LONG_FIELD);
    emit_value(4);
}

static void read_single(void)
{
    read_float(false);
    emit_value(4);
}

static void read_double(void)
{
    read_float(true);
    emit_value(8);
}

// Reads values with commas between them, without any there's a single 0
static void read_list(int size, const char *ends, void (*read_item)(void))
{
    bool needs_item = false;

    for (;;) {
        if (strchr(ends, *cursor) == NULL) {
            read_item();
            line.accepts_unsigned = false;
            clear_operand(1);
        } else if (needs_item) {
            report(SYNTAX_ERROR);
            return;
        } else {
            for (int i = 0; i != size; i++) {
                emit(0);
            }
        }
        skip_allowed_blanks();
        if (*cursor != ',') {
            return;
        }
        cursor++;
        skip_blanks();
        needs_item = true;
    }
}

// BYTE
void put_bytes(void)
{
    line.is_byte_list = true;
    start_data(AS_BYTES);
    set_label_size(HAS_BYTES);
    read_list(1, "\n;", read_byte);
}

// WORD
void put_words(void)
{
    start_data(AS_DATA_WORDS);
    set_label_size(HAS_WORDS);
    align_data();
    read_list(2, "\n;", read_word);
}

// LONG
void put_longs(void)
{
    start_data(AS_DATA_WORDS);
    set_label_size(HAS_LONGS);
    align_data();
    read_list(4, "\n;", read_long);
}

// FLOAT
void put_floats(void)
{
    start_data(AS_DATA_WORDS);
    if (line.label != NULL) {
        line.label->float_size |= HAS_FLOATS;
    }
    align_data();
    read_list(4, "\n;*", read_single);
}

// DOUBLE
void put_doubles(void)
{
    start_data(AS_DATA_WORDS);
    if (line.label != NULL) {
        line.label->float_size |= HAS_DOUBLES;
    }
    align_data();
    read_list(8, "\n;*", read_double);
}

// ASCII, takes everything up to a | or the end of the line
void put_ascii(void)
{
    start_data(AS_BYTES);
    set_label_size(HAS_BYTES);
    for (; *cursor != '|' && *cursor != '\n'; cursor++) {
        emit((*cursor & options.and_mask) | options.or_mask);
    }
    if (*cursor == '|') {
        cursor++;
    }
}

// FCC, the first character also ends the text
void put_delimited(void)
{
    char end = *cursor;

    start_data(AS_BYTES);
    set_label_size(HAS_BYTES);
    if (end == '\n') {
        return;
    }
    for (cursor++; *cursor != end && *cursor != '\n'; cursor++) {
        emit(*cursor);
    }
    if (*cursor == end) {
        cursor++;
    }
}

// DATE
void put_date(void)
{
    line.format = AS_BYTES;
    set_label_size(HAS_BYTES);
    for (const char *text = date_text; *text != 0; text++) {
        emit(*text);
    }
    emit(0);
}

static void show_old_address(void)
{
    line.moves_address = true;
    line.has_old_address = true;
    line.old_address = section->location;
}

// Reads how many values we need and which one, then writes them
static void fill_block(int size, uint8_t label_size)
{
    struct number count = number_from(0);
    uint32_t left;

    set_label_size(label_size);
    if (size != 1) {
        align_data();
    }
    section->flags |= SECTION_HAS_CODE;
    read_unsigned(2);
    refuse_external(1);
    show_old_address();
    left = (low_long(&value) & 0xFFFF) * (uint32_t)size;
    add_to_number(&count, left);
    skip_blanks();
    value = number_from(0);
    if (*cursor == ',') {
        cursor++;
        operand = 2;
        skip_blanks();
        read_any_sign(size);
        refuse_external(2);
    }
    section->is_used = section->is_used || left != 0;
    for (uint32_t i = 0; pass == 2 && i != left; i += (uint32_t)size) {
        emit_value(size);
        if (code.size == BLOCK_RECORD_SIZE) {
            write_record();
            code.size = 0;
        }
    }
    if (code.size != 0) {
        write_record();
        code.size = 0;
    }
    move_location(&count);
}

// BLKB
void fill_bytes(void)
{
    fill_block(1, HAS_BYTES);
}

// BLKW
void fill_words(void)
{
    fill_block(2, HAS_WORDS);
}

// BLKL
void fill_longs(void)
{
    fill_block(4, HAS_LONGS);
}

// DS, doesn't write anything
void reserve_bytes(void)
{
    if (line.label != NULL) {
        line.label->type |= IS_RESERVED;
    }
    read_expression();
    refuse_external(1);
    section->is_used = true;
    show_old_address();
    move_location(&value);
    add_location_record(&section->location);
}
