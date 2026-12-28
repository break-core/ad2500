// addresses.c
// Reads the addressing modes of the 68000

#include "assembler.h"

// What we know about an address before we read its expression
static struct {
    bool has_base;
    bool has_index;
    bool is_pc_relative;
} shape;

// Looks ahead for the (An) or (An,Xn) behind a displacement, the cursor doesn't move
static bool find_base_register(void)
{
    const char *start = cursor;
    const char *end;
    bool has_base = false;

    shape.is_pc_relative = shape.has_base = false;
    while (strchr(", \t\n", *cursor) == NULL) {
        cursor++;
    }
    if (*cursor != ',') {
        cursor--;
        if (*cursor == '+') {
            cursor--;
        }
        if (*cursor != ')') {
            cursor = start;
            return false;
        }
    }
    // The base register is either in front of this place or behind it
    end = cursor;
    for (int i = 0; i != 5 && *cursor != '('; i++) {
        cursor--;
    }
    if (*cursor == '(') {
        cursor++;
    }
    has_base = read_register();
    if (!has_base) {
        cursor = end + 1;
        has_base = read_register() && (*cursor == ')' || *cursor == ',');
    }
    if (has_base) {
        shape.has_base = true;
        shape.has_index = shape.has_index || *cursor == ',';
        shape.is_pc_relative = found.kind == PROGRAM_COUNTER;
    }
    cursor = start;
    return has_base;
}

// Moves to the end of an operand we can't read
static void skip_operand(void)
{
    while (strchr(",)(;\n", *cursor) == NULL) {
        if (!options.allows_blanks && *cursor == '*' && is_blank(cursor[-1])) {
            cursor--; // It starts a comment
            break;
        }
        cursor++;
    }
}

static enum size size_of_long(uint32_t number)
{
    if (number == 0) {
        return NO_SIZE;
    }
    if (number < 0x80 || number >= 0xFFFFFF80) {
        return BYTE_SIZE;
    }
    if (number < 0x10000 || number >= 0xFFFF8000) {
        return WORD_SIZE;
    }
    return LONG_SIZE;
}

// Returns how much space the value of an address needs
static enum size value_size(void)
{
    const struct operand *info = &operands[operand];

    if (info->is_undefined) {
        if (shape.has_base) {
            if (!shape.is_pc_relative || !shape.has_index) {
                return WORD_SIZE;
            }
            if (pass == 1) {
                return BYTE_SIZE;
            }
        } else if (!line.is_jump || !operation.has_size) {
            return LONG_SIZE;
        } else if (pass == 1) {
            return WORD_SIZE;
        }
    }
    if (!shape.has_base && (info->in_low_32k || info->in_high_32k)) {
        return WORD_SIZE;
    }
    if (info->is_external) {
        return shape.has_base ? WORD_SIZE : LONG_SIZE;
    }
    if (info->is_relative && !(shape.is_pc_relative && info->section == section->number)) {
        return shape.is_pc_relative || shape.has_base ? WORD_SIZE : LONG_SIZE;
    }
    return size_of_long(low_long(&value));
}

// Checks if MOVEQ can load the immediate value of a MOVE
bool fits_quick_move(void)
{
    enum size size;
    uint32_t number = low_long(&value);

    shape.has_base = true;
    size = value_size();
    shape.has_base = false;
    return size <= BYTE_SIZE && ((number >> 31) != 0) == ((number & 0x80) != 0);
}

// Returns how much space a value needs as data
enum size data_size(void)
{
    uint32_t number = low_long(&value);

    if (operands[operand].is_relative) {
        return LONG_SIZE;
    }
    if (number < 0x100 || number >= 0xFFFFFF00) {
        return BYTE_SIZE;
    }
    if (number < 0x10000 || number >= 0xFFFF0000) {
        return WORD_SIZE;
    }
    return LONG_SIZE;
}

static void set_mode(struct address *address, enum mode mode, int field)
{
    address->mode = mode;
    address->field = field;
}

static void read_immediate(struct address *address)
{
    switch (operation.size) {
    case BYTE_SIZE:
        read_any_sign(1);
        break;
    case WORD_SIZE:
        read_any_sign(2);
        break;
    default:
        read_any_sign(4);
    }
    address->value = value;
    set_mode(address, IMMEDIATE, 0x3C);
}

static void set_register_mode(struct address *address)
{
    switch (found.kind) {
    case DATA_REGISTER:
        set_mode(address, DATA_DIRECT, found.number);
        break;
    case ADDRESS_REGISTER:
        set_mode(address, ADDRESS_DIRECT, found.number | 0x08);
        break;
    case CONDITION_REGISTER:
    case STATUS_REGISTER:
        set_mode(address, STATUS_DIRECT, 0);
        break;
    case CONTROL_REGISTER:
        set_mode(address, CONTROL_DIRECT, 0);
        break;
    case FLOAT_REGISTER:
    case FLOAT_CONTROL_REGISTER:
        set_mode(address, FLOAT_DIRECT, 0);
        break;
    default:
        report(ILLEGAL_REGISTER);
        set_mode(address, DATA_DIRECT, found.number);
    }
}

// Reads the An) of -(An)
static void read_predecrement(struct address *address)
{
    if (!read_register()) {
        report(ILLEGAL_MODE);
        skip_operand();
    }
    if (found.kind != ADDRESS_REGISTER) {
        report(ILLEGAL_REGISTER);
    }
    if (*cursor != ')') {
        report(SYNTAX_ERROR);
    } else {
        cursor++;
    }
    set_mode(address, PREDECREMENT, found.number | 0x20);
}

static void read_displacement(void)
{
    if (shape.is_pc_relative) {
        read_distance();
    } else if (shape.has_index) {
        read_signed(1);
    } else {
        read_any_sign(4);
    }
}

// Reads the An) behind a displacement, the register was already read
static void finish_displacement(struct address *address)
{
    if (*cursor == ')') {
        cursor++;
        if (value_size() == LONG_SIZE) {
            report_late(TOO_LARGE);
        }
        address->value = value;
        if (found.kind == PROGRAM_COUNTER) {
            set_mode(address, PC_DISPLACEMENT, 0x3A);
            return;
        }
        if (found.kind != ADDRESS_REGISTER) {
            report(ILLEGAL_REGISTER);
        }
    } else {
        report(SYNTAX_ERROR);
        skip_operand();
        if (*cursor == ')') {
            cursor++;
        }
    }
    address->base = found.number;
    set_mode(address, DISPLACEMENT, found.number | 0x28);
}

// Reads the ,Xn) of an index, the base register was already read
static void read_index(struct address *address)
{
    bool is_pc_relative = shape.is_pc_relative;
    enum size size = NO_SIZE;

    if (found.kind == ADDRESS_REGISTER) {
        address->base = found.number;
        if (found.has_size) {
            report("ILLEGAL REGISTER SIZE");
        }
    } else if (found.kind == PROGRAM_COUNTER) {
        is_pc_relative = true;
    } else {
        report(ILLEGAL_REGISTER);
    }
    if (*cursor != ',') {
        report(SYNTAX_ERROR);
    } else {
        cursor++;
    }
    address->extension = 0;
    if (!read_register()) {
        report(ILLEGAL_MODE);
        skip_operand();
    } else if (found.kind != ADDRESS_REGISTER && found.kind != DATA_REGISTER) {
        report(ILLEGAL_REGISTER);
    } else {
        address->extension = found.number << 4;
        if (found.kind == ADDRESS_REGISTER) {
            address->extension |= 0x80;
        }
    }
    if (found.size == LONG_SIZE) {
        address->extension |= 0x08;
    }
    if (*cursor != ')') {
        report(SYNTAX_ERROR);
    } else {
        cursor++;
    }
    if (shape.is_pc_relative) {
        size = value_size();
    }
    if (size == LONG_SIZE || (size == WORD_SIZE && !operands[operand].is_external)) {
        report_late(TOO_LARGE);
    }
    address->value = value;
    if (is_pc_relative) {
        set_mode(address, PC_INDEX, 0x3B);
    } else {
        set_mode(address, INDEX, address->base | 0x30);
    }
}

// Reads what comes behind the displacement
static void read_base(struct address *address)
{
    if (!read_register()) {
        report(ILLEGAL_MODE);
        skip_operand();
    } else if (found.kind != ADDRESS_REGISTER && found.kind != PROGRAM_COUNTER) {
        report(ILLEGAL_REGISTER);
    } else if (found.has_size) {
        report(ILLEGAL_SIZE);
    }
    if (*cursor == ',') {
        read_index(address);
    } else {
        finish_displacement(address);
    }
}

// Reads (An), (An)+, (An,Xn), (d16,An) and (d8,An,Xn)
static void read_indirect(struct address *address)
{
    cursor++;
    if (!read_register()) {
        read_displacement();
        if (*cursor != ',') {
            report(SYNTAX_ERROR);
        } else {
            cursor++;
        }
        read_base(address);
        return;
    }
    if (found.kind != ADDRESS_REGISTER) {
        report(ILLEGAL_REGISTER);
    }
    if (*cursor == ',') {
        value = number_from(0);
        read_index(address);
        return;
    }
    if (*cursor == ')') {
        cursor++;
    } else {
        report(SYNTAX_ERROR);
    }
    if (*cursor == '+') {
        cursor++;
        set_mode(address, POSTINCREMENT, found.number | 0x18);
        return;
    }
    address->base = found.number;
    set_mode(address, INDIRECT, found.number | 0x10);
}

// The short form needs an address that is the same after the processor extends its sign
static void read_absolute(struct address *address)
{
    const struct operand *info = &operands[operand];
    enum size size;
    uint32_t number;

    read_any_sign(4);
    size = value_size();
    if (operand == 1 && line.is_jump && operation.has_size && size != WORD_SIZE) {
        refuse_external(1);
        report_late(JUMP_TOO_LARGE);
        size = WORD_SIZE;
    }
    number = low_long(&value);
    if (!info->in_low_32k && !info->in_high_32k && number >= 0x8000 && number < 0xFFFF8000) {
        size = LONG_SIZE;
    }
    address->value = value;
    if (size == LONG_SIZE) {
        set_mode(address, ABSOLUTE_LONG, 0x39);
    } else {
        set_mode(address, ABSOLUTE_SHORT, 0x38);
    }
}

static void read_any_mode(struct address *address)
{
    shape.has_base = shape.has_index = shape.is_pc_relative = false;
    address->base = 0;
    if (*cursor == '#') {
        cursor++;
        read_immediate(address);
        return;
    }
    if (read_register()) {
        set_register_mode(address);
        return;
    }
    if (*cursor == '-' && cursor[1] == '(') {
        // BUG: when it's only a negative number like -(2+3), these characters are lost
        cursor += 2;
        if (find_base_register()) {
            read_predecrement(address);
            return;
        }
    } else if (*cursor == '(' && find_base_register()) {
        read_indirect(address);
        return;
    }
    if (!find_base_register()) {
        read_absolute(address);
        return;
    }
    read_displacement();
    cursor++;
    read_base(address);
}

// Reads an operand in any addressing mode
void read_address(struct address *address)
{
    read_any_mode(address);
    address->number = found.number;
    address->kind = found.kind;
    address->code_high = found.code_high;
}

static void emit_value(const struct number *number, int size)
{
    for (int i = size - 1; i >= 0; i--) {
        emit(number->bytes[i]);
    }
}

static void emit_long(const struct number *number, int which)
{
    patch_field(which, LONG_FIELD);
    emit_value(number, 4);
}

static void emit_immediate(const struct number *number, int which)
{
    switch (operation.size) {
    case BYTE_SIZE:
        emit(0);
        // BUG: they forgot about values that depend on a section
        refer_byte(which);
        emit_value(number, 1);
        break;
    case WORD_SIZE:
        patch_field(which, WORD_FIELD);
        emit_value(number, 2);
        break;
    default:
        emit_long(number, which);
    }
}

// Writes the words that follow the instruction, which is the number of the operand
void emit_address(const struct address *address, int which)
{
    const struct number *number = &address->value;

    switch (address->mode) {
    case DISPLACEMENT:
        patch_field(which, DISPLACEMENT_FIELD);
        emit_value(number, 2);
        break;
    case PC_DISPLACEMENT:
        patch_distance(which, 2);
        emit_value(number, 2);
        break;
    case INDEX:
        emit(address->extension);
        refer_field(which, INDEX_FIELD);
        emit_value(number, 1);
        break;
    case PC_INDEX:
        emit(address->extension);
        refuse_external(which);
        emit_value(number, 1);
        break;
    case ABSOLUTE_SHORT:
        patch_field(which, operands[which].in_low_32k ? LOW_FIELD : SHORT_FIELD);
        emit_value(number, 2);
        break;
    case ABSOLUTE_LONG:
        emit_long(number, which);
        break;
    case IMMEDIATE:
        emit_immediate(number, which);
        break;
    default:
        break;
    }
}
