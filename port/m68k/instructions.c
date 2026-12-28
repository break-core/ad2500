// instructions.c
// The 68000 instructions, each function here handles the ones with the same operands

#include "assembler.h"

#define MODE(mode) (1u << (mode))
#define MEMORY_MODES                                                                               \
    (MODE(INDIRECT) | MODE(POSTINCREMENT) | MODE(PREDECREMENT) | MODE(DISPLACEMENT) |              \
     MODE(INDEX) | MODE(ABSOLUTE_SHORT) | MODE(ABSOLUTE_LONG))
#define PC_MODES (MODE(PC_DISPLACEMENT) | MODE(PC_INDEX))
#define DATA_MODES (MODE(DATA_DIRECT) | MEMORY_MODES)
#define CONTROL_MODES (PC_MODES | (MEMORY_MODES & ~(MODE(POSTINCREMENT) | MODE(PREDECREMENT))))
#define REGISTER_MODES (MODE(DATA_DIRECT) | MODE(ADDRESS_DIRECT))

static struct address first;
static struct address second;

static void emit_word(int word)
{
    emit(word >> 8);
    emit(word);
}

static void emit_low_word(const struct number *number)
{
    emit(number->bytes[1]);
    emit(number->bytes[0]);
}

// Where most instructions have their size
static int size_field(void)
{
    return (operation.size - 1) << 6;
}

static bool has_mode(const struct address *address, unsigned modes)
{
    return (MODE(address->mode) & modes) != 0;
}

static void check_mode(const struct address *address, unsigned modes)
{
    if (!has_mode(address, modes)) {
        report(ILLEGAL_MODE);
    }
}

static void read_first(void)
{
    read_address(&first);
}

static void read_second(void)
{
    skip_comma();
    operand++;
    read_address(&second);
}

static void emit_first(void)
{
    emit_address(&first, 1);
}

static void emit_second(void)
{
    emit_address(&second, 2);
}

static void require_size(enum size size)
{
    if (operation.size != size) {
        report(ILLEGAL_INSTRUCTION_SIZE);
    }
}

// These only have one size, but you can write it
static void allow_size(enum size size)
{
    if (operation.has_size) {
        require_size(size);
    }
}

static void refuse_size(enum size size)
{
    if (operation.size == size) {
        report(ILLEGAL_INSTRUCTION_SIZE);
    }
}

static void refuse_any_size(void)
{
    if (operation.has_size) {
        report(ILLEGAL_SIZE);
    }
}

static void skip_number_sign(void)
{
    if (*cursor != '#') {
        report(ILLEGAL_MODE);
    } else {
        cursor++;
    }
}

// NOP, RTS, RTR, RTE, RESET, TRAPV, ILLEGAL
static void no_operands(int opcode)
{
    refuse_any_size();
    emit_word(opcode);
    line.has_no_operands = true;
}

// CLR, NOT, NEG, TST, NEGX
static void clear(int opcode)
{
    read_first();
    check_mode(&first, DATA_MODES);
    emit_word(opcode | size_field() | first.field);
    emit_first();
}

// JMP, JSR, PEA
static void jump(int opcode)
{
    require_size(WORD_SIZE);
    line.is_jump = opcode != 0x4840;
    read_first();
    check_mode(&first, CONTROL_MODES);
    emit_word(opcode | first.field);
    emit_first();
}

// Scc, NBCD, TAS
static void set_byte(int opcode)
{
    allow_size(BYTE_SIZE);
    read_first();
    check_mode(&first, DATA_MODES);
    emit_word(opcode | first.field);
    emit_first();
}

// LEA
static void load_address(int opcode)
{
    allow_size(LONG_SIZE);
    read_first();
    check_mode(&first, CONTROL_MODES);
    read_second();
    check_mode(&second, MODE(ADDRESS_DIRECT));
    emit_word(opcode | second.number << 9 | first.field);
    emit_first();
}

// The quick forms take 1 to 8, but only when the linker won't change it
static bool is_quick(void)
{
    uint32_t number = low_long(&first.value);
    const struct operand *info = &operands[1];

    return number >= 1 && number <= 8 && !info->is_relative && !info->is_external &&
           !info->is_undefined;
}

// Turns an ADD or SUB into an ADDQ or SUBQ
static void emit_quick(bool is_add)
{
    int number = first.value.bytes[0] & 7;

    emit_word((is_add ? 0x5000 : 0x5100) | number << 9 | size_field() | second.field);
    emit_second();
}

static void emit_to_address_register(int opcode)
{
    int size = operation.size == LONG_SIZE ? 0x100 : 0;

    emit_word(opcode | second.number << 9 | size | 0xC0 | first.field);
}

// ADD, SUB
static void add(int opcode)
{
    bool is_add = opcode == 0xD000;

    read_first();
    if (first.mode == ADDRESS_DIRECT) {
        refuse_size(BYTE_SIZE);
    }
    read_second();
    check_mode(&second, REGISTER_MODES | MEMORY_MODES);
    if (has_mode(&second, MEMORY_MODES)) {
        check_mode(&first, MODE(DATA_DIRECT) | MODE(IMMEDIATE));
    }
    if (second.mode == ADDRESS_DIRECT) {
        refuse_size(BYTE_SIZE);
    }
    if (first.mode == IMMEDIATE && is_quick()) {
        emit_quick(is_add);
        return;
    }
    if (second.mode == ADDRESS_DIRECT) {
        emit_to_address_register(opcode);
    } else if (first.mode == IMMEDIATE) {
        emit_word((is_add ? 0x0600 : 0x0400) | size_field() | second.field);
    } else if (second.mode == DATA_DIRECT) {
        emit_word(opcode | second.number << 9 | size_field() | first.field);
    } else {
        emit_word(opcode | first.number << 9 | 0x100 | size_field() | second.field);
    }
    emit_first();
    emit_second();
}

// ADDI, SUBI
static void add_immediate(int opcode)
{
    read_first();
    check_mode(&first, MODE(IMMEDIATE));
    read_second();
    check_mode(&second, DATA_MODES);
    if (is_quick()) {
        emit_quick(opcode == 0x0600);
        return;
    }
    emit_word(opcode | size_field() | second.field);
    emit_first();
    emit_second();
}

// ADDA, SUBA
static void add_address(int opcode)
{
    read_first();
    read_second();
    check_mode(&second, MODE(ADDRESS_DIRECT));
    refuse_size(BYTE_SIZE);
    emit_to_address_register(opcode);
    emit_first();
}

// ADDQ, SUBQ
static void add_quick(int opcode)
{
    uint32_t number;

    read_first();
    check_mode(&first, MODE(IMMEDIATE));
    read_second();
    check_mode(&second, REGISTER_MODES | MEMORY_MODES);
    if (second.mode == ADDRESS_DIRECT) {
        refuse_size(BYTE_SIZE);
    }
    number = low_long(&first.value);
    if (number < 1 || number > 8) {
        report_late(TOO_LARGE);
    }
    emit_word(opcode | (int)(number & 7) << 9 | size_field() | second.field);
    emit_second();
}

// ADDX, SUBX
static void add_extended(int opcode)
{
    int mode = 0;

    read_first();
    check_mode(&first, MODE(DATA_DIRECT) | MODE(PREDECREMENT));
    read_second();
    if (has_mode(&first, MODE(DATA_DIRECT) | MODE(PREDECREMENT))) {
        check_mode(&second, MODE(first.mode));
    }
    if (first.mode == PREDECREMENT && second.mode == PREDECREMENT) {
        mode = 8;
    }
    emit_word((opcode & 0xFF00) | second.number << 9 | size_field() | mode | first.number);
}

// ABCD, SBCD
// BUG: (An) works too, but it gives the code of -(An)
static void add_decimal(int opcode)
{
    const unsigned memory = MODE(PREDECREMENT) | MODE(INDIRECT);
    int mode = 0;

    refuse_any_size();
    read_first();
    check_mode(&first, MODE(DATA_DIRECT) | memory);
    read_second();
    if (has_mode(&first, memory)) {
        check_mode(&second, memory);
        mode = has_mode(&second, memory) ? 8 : 0;
    } else if (first.mode == DATA_DIRECT) {
        check_mode(&second, MODE(DATA_DIRECT));
    }
    emit_word(opcode | second.number << 9 | mode | first.number);
}

static void compare_memory(void)
{
    emit_word(0xB108 | second.number << 9 | size_field() | (first.field & 7));
}

// CMP, CMPI, CMPA, CMPM
static void compare(int opcode)
{
    bool is_immediate = opcode == 0x0C00;
    bool is_memory = opcode == 0xB108;

    opcode &= 0xFF00;
    read_first();
    if (is_immediate && first.mode != IMMEDIATE) {
        report(ILLEGAL_MODE);
        first.mode = IMMEDIATE;
    }
    if (first.mode == ADDRESS_DIRECT) {
        refuse_size(BYTE_SIZE);
    }
    read_second();
    if (second.mode == ADDRESS_DIRECT) {
        refuse_size(BYTE_SIZE);
        emit_to_address_register(is_immediate ? 0xB000 : opcode);
        emit_first();
        return;
    }
    if (second.mode == POSTINCREMENT && first.mode == POSTINCREMENT) {
        compare_memory();
        return;
    }
    if (second.mode == DATA_DIRECT) {
        opcode = first.mode == IMMEDIATE ? 0x0C00 : opcode | second.number << 9;
    } else if (!has_mode(&second, MEMORY_MODES) || first.mode != IMMEDIATE ||
               (is_memory && second.mode == POSTINCREMENT)) {
        report(ILLEGAL_MODE);
    } else {
        opcode = 0x0C00;
    }
    if (first.mode == IMMEDIATE) {
        emit_word(opcode | size_field() | second.field);
    } else {
        emit_word(opcode | size_field() | first.field);
    }
    emit_first();
    if (first.mode == IMMEDIATE && has_mode(&second, MEMORY_MODES)) {
        emit_second();
    }
}

// Returns how much space the distance of a branch needs
static enum size branch_size(bool has_fixed_size)
{
    const struct operand *info = &operands[operand];
    uint32_t number = low_long(&value);

    if (info->is_undefined) {
        if (!operation.has_size && !has_fixed_size) {
            return WORD_SIZE;
        }
        if (pass == 1) {
            return operation.size;
        }
    }
    if (info->is_external) {
        if (operation.size == BYTE_SIZE) {
            report("MUST USE LONG OFFSET");
        }
        return WORD_SIZE;
    }
    if (info->is_relative && info->section != section->number) {
        return WORD_SIZE;
    }
    if (pass == 1 && operation.has_size) {
        return operation.size;
    }
    if (is_negative(&value)) {
        if (value.bytes[4] != 0xFF || number < 0xFFFF8000) {
            return LONG_SIZE;
        }
        return number >= 0xFFFFFF80 ? BYTE_SIZE : WORD_SIZE;
    }
    // BUG: a distance like $10000 is too far, but they only look at bit 15
    if (value.bytes[4] != 0 || (number >= 0x10000 && (number & 0x8000) != 0)) {
        return LONG_SIZE;
    }
    number &= 0xFFFF;
    return number != 0 && number < 0x80 ? BYTE_SIZE : WORD_SIZE;
}

// The sign has to be the same after the processor extends it
static void check_distance(enum size size)
{
    bool is_backwards = (value.bytes[3] & 0x80) != 0;
    int highest = value.bytes[size == BYTE_SIZE ? 0 : 1];

    if (((highest & 0x80) != 0) != is_backwards) {
        report_late(JUMP_TOO_LARGE);
    }
}

// DBcc
static void branch_and_count(int opcode)
{
    enum size size;

    require_size(WORD_SIZE);
    read_first();
    check_mode(&first, MODE(DATA_DIRECT));
    skip_comma();
    operand++;
    read_distance();
    size = branch_size(true);
    if (pass == 2) {
        if (size == LONG_SIZE) {
            report_late(JUMP_TOO_LARGE);
        }
        if (!operands[operand].is_external && size == WORD_SIZE) {
            check_distance(WORD_SIZE);
        }
        refuse_external(operand);
    }
    emit_word(opcode | first.number);
    emit_low_word(&value);
}

// Bcc, BRA, BSR
// Uses the short form when it can, but only when we already know the address in pass 1
static void branch(int opcode)
{
    enum size size;

    read_distance();
    size = branch_size(false);
    if (pass == 2) {
        if (operation.size == LONG_SIZE) {
            report(ILLEGAL_INSTRUCTION_SIZE);
        } else if (operation.size == BYTE_SIZE) {
            if (size != BYTE_SIZE) {
                report_late(JUMP_TOO_LARGE);
                size = BYTE_SIZE;
            }
        } else if (operation.has_size) {
            if (size == LONG_SIZE) {
                report_late(JUMP_TOO_LARGE);
            }
            size = WORD_SIZE;
        }
        if (!operands[operand].is_external) {
            check_distance(size);
        }
    }
    if (size == BYTE_SIZE) {
        emit_word(opcode | value.bytes[0]);
        return;
    }
    emit_word(opcode);
    patch_distance(operand, 0);
    emit_low_word(&value);
}

// CHK
static void check_bounds(int opcode)
{
    read_first();
    check_mode(&first, DATA_MODES | PC_MODES | MODE(IMMEDIATE));
    read_second();
    check_mode(&second, MODE(DATA_DIRECT));
    require_size(WORD_SIZE);
    emit_word(opcode | second.number << 9 | first.field);
    emit_first();
}

// MULS, MULU, DIVS, DIVU
static void multiply_word(int opcode)
{
    check_bounds(opcode);
}

// RTD, the # is optional
static void return_and_free(int opcode)
{
    refuse_any_size();
    if (*cursor == '#') {
        cursor++;
    }
    read_any_sign(2);
    emit_word(opcode);
    patch_field(1, WORD_FIELD);
    emit_low_word(&value);
}

// STOP
static void stop_processor(int opcode)
{
    refuse_any_size();
    skip_number_sign();
    read_unsigned(2);
    emit_word(opcode);
    patch_field(1, WORD_FIELD);
    emit_low_word(&value);
}

// TRAP
static void trap(int opcode)
{
    refuse_any_size();
    skip_number_sign();
    read_nibble();
    // BUG: the byte has a sign here, so they let $80 to $FF through
    if (value.bytes[0] > 15 && value.bytes[0] < 0x80) {
        report_late(TOO_LARGE);
    }
    refuse_external(1);
    emit_word(opcode | (value.bytes[0] & 0x0F));
}

// EXG
static void exchange(int opcode)
{
    refuse_any_size();
    read_first();
    check_mode(&first, REGISTER_MODES);
    read_second();
    if (first.mode == ADDRESS_DIRECT && second.mode == DATA_DIRECT) {
        emit_word(opcode | second.number << 9 | 0x88 | first.number);
        return;
    }
    if (has_mode(&first, REGISTER_MODES)) {
        check_mode(&second, REGISTER_MODES);
    }
    if (first.mode == ADDRESS_DIRECT) {
        opcode |= 0x48;
    } else {
        opcode |= second.mode == ADDRESS_DIRECT ? 0x88 : 0x40;
    }
    emit_word(opcode | first.number << 9 | second.number);
}

// EXT
static void extend_sign(int opcode)
{
    read_first();
    check_mode(&first, MODE(DATA_DIRECT));
    refuse_size(BYTE_SIZE);
    emit_word(opcode | operation.size << 6 | first.number);
}

// SWAP
static void swap(int opcode)
{
    refuse_any_size();
    read_first();
    check_mode(&first, MODE(DATA_DIRECT));
    emit_word(opcode | first.number);
}

// UNLK
static void unlink_frame(int opcode)
{
    refuse_any_size();
    read_first();
    check_mode(&first, MODE(ADDRESS_DIRECT));
    emit_word(opcode | first.number);
}

// LINK, the long form is from the 68020
static void link_frame(int opcode)
{
    read_first();
    check_mode(&first, MODE(ADDRESS_DIRECT));
    read_second();
    check_mode(&second, MODE(IMMEDIATE));
    if (operation.size == WORD_SIZE) {
        emit_word(opcode | first.number);
        patch_field(2, WORD_FIELD);
        emit_low_word(&value);
        return;
    }
    refuse_size(BYTE_SIZE);
    emit_word(0x4808 | first.number);
    patch_field(2, LONG_FIELD);
    emit(value.bytes[3]);
    emit(value.bytes[2]);
    emit_low_word(&value);
}

// BTST, BSET, BCLR, BCHG
static void change_bit(int opcode)
{
    bool is_test = opcode == 0x0800;
    uint32_t highest;

    read_first();
    check_mode(&first, MODE(DATA_DIRECT) | MODE(IMMEDIATE));
    // BUG: BTST with a register has no extra word, so label(PC) is off by 2 there
    line.has_extra_word = is_test;
    read_second();
    check_mode(&second, is_test ? DATA_MODES | PC_MODES : DATA_MODES);
    highest = second.mode == DATA_DIRECT ? 31 : 7;
    if (has_mode(&second, DATA_MODES) && first.mode == IMMEDIATE &&
        low_long(&first.value) > highest) {
        report_late(TOO_LARGE);
    }
    if (has_mode(&second, DATA_MODES | PC_MODES)) {
        allow_size(second.mode == DATA_DIRECT ? LONG_SIZE : BYTE_SIZE);
    }
    if (first.mode == DATA_DIRECT) {
        emit_word(0x0100 | first.number << 9 | (opcode & 0xFF) | second.field);
    } else {
        emit_word(0x0800 | (opcode & 0xFF) | second.field);
    }
    if (first.mode == IMMEDIATE) {
        refer_field(1, WORD_FIELD);
        emit(0);
        emit(first.value.bytes[0]);
    }
    emit_second();
}

// Turns (An) into 0(An), MOVEP only has the second one
static void add_displacement(struct address *address)
{
    if (address->mode == INDIRECT) {
        address->mode = DISPLACEMENT;
        address->value = number_from(0);
    } else {
        check_mode(address, MODE(DISPLACEMENT));
    }
}

// MOVEP
static void move_peripheral(int opcode)
{
    int size = operation.size == WORD_SIZE ? 0 : 0x40;

    refuse_size(BYTE_SIZE);
    read_first();
    if (first.mode != DATA_DIRECT) {
        add_displacement(&first);
    }
    read_second();
    if (first.mode == DATA_DIRECT) {
        add_displacement(&second);
        emit_word(opcode | first.number << 9 | 0x180 | size | second.base);
        emit_second();
    } else {
        check_mode(&second, MODE(DATA_DIRECT));
        emit_word(opcode | second.number << 9 | 0x100 | size | (first.field & 7));
        emit_first();
    }
}

// The word behind MOVEC and MOVES starts with a register
static int register_field(enum register_kind kind, int number)
{
    return (kind == ADDRESS_REGISTER ? 0x8000 : 0) | number << 12;
}

// MOVEC
static void move_control(int opcode)
{
    refuse_any_size();
    line.allows_control = true;
    read_first();
    if (first.mode != CONTROL_DIRECT) {
        check_mode(&first, REGISTER_MODES);
        opcode |= 1;
    }
    read_second();
    emit_word(opcode);
    if (first.mode == CONTROL_DIRECT) {
        if (!has_mode(&second, REGISTER_MODES)) {
            report(ILLEGAL_REGISTER);
        }
        emit_word(register_field(second.mode == ADDRESS_DIRECT ? ADDRESS_REGISTER : DATA_REGISTER,
                                 second.number) |
                  first.code_high << 8 | first.number);
    } else {
        check_mode(&second, MODE(CONTROL_DIRECT));
        emit_word(register_field(first.kind, first.number) | second.code_high << 8 | second.number);
    }
}

// MOVES
static void move_space(int opcode)
{
    enum register_kind kind;
    int number;
    bool is_store;

    read_first();
    is_store = has_mode(&first, REGISTER_MODES);
    kind = first.kind;
    number = first.number;
    skip_comma();
    if (is_store) {
        read_first();
    } else {
        bool is_register = read_register();

        kind = found.kind;
        number = found.number;
        // BUG: this SHOULD say "or", so it only finds some of the wrong operands
        if (!is_register && kind != DATA_REGISTER && kind != ADDRESS_REGISTER) {
            report(ILLEGAL_MODE);
            kind = DATA_REGISTER;
            number = 0;
        }
    }
    check_mode(&first, MEMORY_MODES);
    emit_word(opcode | size_field() | first.field);
    emit_word(register_field(kind, number) | is_store << 11);
    emit_first();
}

// AND and OR with CCR or SR, only takes immediate values
static void change_status(int opcode, int which)
{
    enum size size = data_size();
    bool is_condition = second.kind == CONDITION_REGISTER;

    if (is_condition) {
        allow_size(BYTE_SIZE);
        emit_word(opcode | 0x3C);
        emit(0);
        refuse_external(which);
        if (size != BYTE_SIZE) {
            report_late(TOO_LARGE);
        }
        emit(value.bytes[0]);
        return;
    }
    require_size(WORD_SIZE);
    if (size == LONG_SIZE) {
        report_late(TOO_LARGE);
    }
    emit_word(opcode | 0x7C);
    refer_field(which, WORD_FIELD);
    emit_low_word(&value);
}

// AND, OR, ANDI, ORI
static void and_or(int opcode)
{
    bool is_immediate = opcode == 0x0200 || opcode == 0x0000;

    read_first();
    if (first.mode == ADDRESS_DIRECT || (is_immediate && first.mode != IMMEDIATE)) {
        report(ILLEGAL_MODE);
    }
    if (first.mode == IMMEDIATE && !is_immediate) {
        opcode = opcode == 0xC000 ? 0x0200 : 0x0000;
        is_immediate = true;
    }
    read_second();
    if (second.mode == STATUS_DIRECT) {
        check_mode(&first, MODE(IMMEDIATE));
        change_status(opcode, 1);
        return;
    }
    check_mode(&second, DATA_MODES);
    if (has_mode(&second, MEMORY_MODES) && !is_immediate) {
        check_mode(&first, MODE(DATA_DIRECT));
    }
    if (first.mode == IMMEDIATE) {
        emit_word(opcode | size_field() | second.field);
    } else if (second.mode == DATA_DIRECT) {
        emit_word(opcode | second.number << 9 | size_field() | first.field);
    } else {
        emit_word(opcode | first.number << 9 | 0x100 | size_field() | second.field);
    }
    emit_first();
    emit_second();
}

// EOR, EORI
static void exclusive_or(int opcode)
{
    read_first();
    check_mode(&first, MODE(DATA_DIRECT) | MODE(IMMEDIATE));
    if (first.mode == IMMEDIATE) {
        opcode = 0x0A00;
    }
    read_second();
    if (second.mode == STATUS_DIRECT && first.mode == IMMEDIATE) {
        // BUG: the value is in operand 1, so external symbols don't work here
        change_status(opcode, 2);
        return;
    }
    check_mode(&second, DATA_MODES);
    if (first.mode == IMMEDIATE) {
        emit_word(opcode | size_field() | second.field);
        emit_first();
    } else {
        emit_word(opcode | first.number << 9 | 0x100 | size_field() | second.field);
    }
    emit_second();
}

// Reads the operand of a shift behind the comma
// Returns false when there's no comma, like in ASL D0
static bool read_shifted_register(void)
{
    const char *start = cursor;

    skip_blanks();
    if (*cursor != ',') {
        cursor = start;
        return false;
    }
    if (cursor != start && !options.allows_blanks) {
        report(SYNTAX_ERROR);
    }
    cursor++;
    operand++;
    skip_allowed_blanks();
    read_address(&second);
    check_mode(&second, MODE(DATA_DIRECT));
    return true;
}

static void emit_register_shift(int opcode, int count, int number, bool in_register)
{
    emit_word((opcode & 0xF1FF) | (count & 7) << 9 | size_field() | number |
              (in_register ? 0x20 : 0));
}

// ASL, ASR, LSL, LSR, ROL, ROR, ROXL, ROXR
static void shift(int opcode)
{
    uint32_t count;

    read_first();
    if (first.mode == DATA_DIRECT) {
        if (read_shifted_register()) {
            emit_register_shift(opcode, first.number, second.number, true);
        } else {
            emit_register_shift(opcode, 1, first.number, false);
        }
        return;
    }
    if (first.mode == IMMEDIATE) {
        read_second();
        check_mode(&second, MODE(DATA_DIRECT));
        count = low_long(&first.value);
        if (count < 1 || count > 8) {
            report_late(TOO_LARGE);
        }
        emit_register_shift(opcode, (int)(count & 7), second.number, false);
        return;
    }
    check_mode(&first, MEMORY_MODES);
    require_size(WORD_SIZE);
    emit_word((opcode & 0xFF00) | 0xC0 | first.field);
    emit_first();
}

// Checks if the operand starts with a register and not an address
static bool is_register_list(void)
{
    char name[3] = {0};
    const char *text = name;

    if (!is_letter(cursor[0]) || cursor[1] == '\n' || strchr(",-/", cursor[2]) == NULL) {
        return false;
    }
    memcpy(name, cursor, 2);
    return parse_register(&text);
}

// MOVEM
static void move_multiple(int opcode)
{
    uint16_t list;
    bool is_load;

    line.has_extra_word = true;
    is_load = !is_register_list();
    if (is_load) {
        read_first();
        skip_comma();
        list = read_register_list(true);
        check_mode(&first, CONTROL_MODES | MODE(POSTINCREMENT));
        opcode |= 0x0400;
    } else {
        list = read_register_list(false);
        skip_comma();
        read_first();
        check_mode(&first, (CONTROL_MODES & ~PC_MODES) | MODE(PREDECREMENT));
        if (first.mode == PREDECREMENT) {
            list = reverse_list(list);
        }
    }
    refuse_size(BYTE_SIZE);
    emit_word(opcode | (operation.size == WORD_SIZE ? 0 : 0x40) | first.field);
    emit_word(list);
    emit_first();
}

// MOVEQ, the # is optional
static void move_quick(int opcode)
{
    allow_size(LONG_SIZE);
    if (*cursor == '#') {
        cursor++;
    }
    read_signed(1);
    first.value = value;
    read_second();
    check_mode(&second, MODE(DATA_DIRECT));
    emit(opcode >> 8 | second.number << 1);
    refer_field(1, INDEX_FIELD);
    relocate_byte(1);
    emit(first.value.bytes[0]);
}

// MOVE from CCR or SR
static void move_from_status(void)
{
    if (first.kind == CONDITION_REGISTER) {
        if (operation.has_size) {
            refuse_size(LONG_SIZE);
        }
        emit_word(0x42C0 | second.field);
    } else {
        require_size(WORD_SIZE);
        emit_word(0x40C0 | second.field);
    }
    emit_second();
}

// MOVE to CCR or SR
static void move_to_status(void)
{
    if (has_mode(&first, MODE(ADDRESS_DIRECT) | MODE(CONTROL_DIRECT) | MODE(STATUS_DIRECT))) {
        report(ILLEGAL_MODE);
    }
    if (second.kind == CONDITION_REGISTER) {
        if (operation.has_size) {
            refuse_size(LONG_SIZE);
        }
        emit_word(0x44C0 | first.field);
    } else {
        require_size(WORD_SIZE);
        emit_word(0x46C0 | first.field);
    }
    emit_first();
}

static void move_to_address_register(void)
{
    if (first.mode == STATUS_DIRECT) {
        report(ILLEGAL_MODE);
    }
    if (first.mode == CONTROL_DIRECT) {
        emit_word(0x4E68 | second.number);
        return;
    }
    refuse_size(BYTE_SIZE);
    if (operation.size != BYTE_SIZE) {
        emit_word((operation.size == WORD_SIZE ? 0x3040 : 0x2040) | second.number << 9 |
                  first.field);
    }
    emit_first();
}

// MOVE, MOVEA
static void move(int opcode)
{
    static const int sizes[] = {[BYTE_SIZE] = 0x1000, [WORD_SIZE] = 0x3000, [LONG_SIZE] = 0x2000};
    bool is_quick_move;

    (void)opcode;
    line.allows_usp = true;
    read_first();
    if (first.mode == ADDRESS_DIRECT) {
        refuse_size(BYTE_SIZE);
    } else if (first.mode == CONTROL_DIRECT) {
        allow_size(LONG_SIZE);
    }
    if (first.mode == FLOAT_DIRECT) {
        report(ILLEGAL_MODE);
    }
    is_quick_move = first.mode == IMMEDIATE && operation.size == LONG_SIZE && fits_quick_move();
    read_second();
    if (second.mode == DATA_DIRECT && is_quick_move) {
        emit_word(0x7000 | second.number << 9 | first.value.bytes[0]);
        return;
    }
    if (second.mode == ADDRESS_DIRECT) {
        move_to_address_register();
        return;
    }
    if (second.mode == STATUS_DIRECT) {
        move_to_status();
        return;
    }
    if (second.mode == CONTROL_DIRECT) {
        allow_size(LONG_SIZE);
        check_mode(&first, MODE(ADDRESS_DIRECT));
        emit_word(0x4E60 | (first.field & 7));
        return;
    }
    check_mode(&second, DATA_MODES);
    if (first.mode == CONTROL_DIRECT) {
        report(ILLEGAL_MODE);
    }
    if (first.mode == STATUS_DIRECT && has_mode(&second, DATA_MODES)) {
        move_from_status();
        return;
    }
    // The register comes before the mode here
    emit_word(sizes[operation.size] | (second.field & 7) << 9 | second.field >> 3 << 6 |
              first.field);
    emit_first();
    emit_second();
}

static const struct {
    const char *name;
    int opcode;
    void (*assemble)(int opcode);
} instructions[] = {
    {"ABCD", 0xC100, add_decimal},
    {"ADD", 0xD000, add},
    {"ADDA", 0xD000, add_address},
    {"ADDI", 0x0600, add_immediate},
    {"ADDQ", 0x5000, add_quick},
    {"ADDX", 0xD100, add_extended},
    {"AND", 0xC000, and_or},
    {"ANDI", 0x0200, and_or},
    {"ASL", 0xE100, shift},
    {"ASR", 0xE000, shift},
    {"BCC", 0x6400, branch},
    {"BCHG", 0x0140, change_bit},
    {"BCLR", 0x0180, change_bit},
    {"BCS", 0x6500, branch},
    {"BEQ", 0x6700, branch},
    {"BGE", 0x6C00, branch},
    {"BGT", 0x6E00, branch},
    {"BHI", 0x6200, branch},
    {"BHS", 0x6400, branch},
    {"BLE", 0x6F00, branch},
    {"BLO", 0x6500, branch},
    {"BLS", 0x6300, branch},
    {"BLT", 0x6D00, branch},
    {"BMI", 0x6B00, branch},
    {"BNE", 0x6600, branch},
    {"BPL", 0x6A00, branch},
    {"BRA", 0x6000, branch},
    {"BSET", 0x01C0, change_bit},
    {"BSR", 0x6100, branch},
    {"BTST", 0x0800, change_bit},
    {"BVC", 0x6800, branch},
    {"BVS", 0x6900, branch},
    {"CHK", 0x4180, check_bounds},
    {"CLR", 0x4200, clear},
    {"CMP", 0xB000, compare},
    {"CMPA", 0xB000, compare},
    {"CMPI", 0x0C00, compare},
    {"CMPM", 0xB108, compare},
    {"DBCC", 0x54C8, branch_and_count},
    {"DBCS", 0x55C8, branch_and_count},
    {"DBEQ", 0x57C8, branch_and_count},
    {"DBF", 0x51C8, branch_and_count},
    {"DBGE", 0x5CC8, branch_and_count},
    {"DBGT", 0x5EC8, branch_and_count},
    {"DBHI", 0x52C8, branch_and_count},
    {"DBLE", 0x5FC8, branch_and_count},
    {"DBLS", 0x53C8, branch_and_count},
    {"DBLT", 0x5DC8, branch_and_count},
    {"DBMI", 0x5BC8, branch_and_count},
    {"DBNE", 0x56C8, branch_and_count},
    {"DBPL", 0x5AC8, branch_and_count},
    {"DBRA", 0x51C8, branch_and_count},
    {"DBT", 0x50C8, branch_and_count},
    {"DBVC", 0x58C8, branch_and_count},
    {"DBVS", 0x59C8, branch_and_count},
    {"DIVS", 0x81C0, multiply_word},
    {"DIVU", 0x80C0, multiply_word},
    {"EOR", 0xB000, exclusive_or},
    {"EORI", 0x0A00, exclusive_or},
    {"EXG", 0xC100, exchange},
    {"EXT", 0x4800, extend_sign},
    {"ILLEGAL", 0x4AFC, no_operands},
    {"JMP", 0x4EC0, jump},
    {"JSR", 0x4E80, jump},
    {"LEA", 0x41C0, load_address},
    {"LINK", 0x4E50, link_frame},
    {"LSL", 0xE308, shift},
    {"LSR", 0xE208, shift},
    {"MOVE", 0x0000, move},
    {"MOVEA", 0x0000, move},
    {"MOVEC", 0x4E7A, move_control},
    {"MOVEM", 0x4880, move_multiple},
    {"MOVEP", 0x0008, move_peripheral},
    {"MOVEQ", 0x7000, move_quick},
    {"MOVES", 0x0E00, move_space},
    {"MULS", 0xC1C0, multiply_word},
    {"MULU", 0xC0C0, multiply_word},
    {"NBCD", 0x4800, set_byte},
    {"NEG", 0x4400, clear},
    {"NEGX", 0x4000, clear},
    {"NOP", 0x4E71, no_operands},
    {"NOT", 0x4600, clear},
    {"OR", 0x8000, and_or},
    {"ORI", 0x0000, and_or},
    {"PEA", 0x4840, jump},
    {"RESET", 0x4E70, no_operands},
    {"ROL", 0xE718, shift},
    {"ROR", 0xE618, shift},
    {"ROXL", 0xE510, shift},
    {"ROXR", 0xE410, shift},
    {"RTD", 0x4E74, return_and_free},
    {"RTE", 0x4E73, no_operands},
    {"RTR", 0x4E77, no_operands},
    {"RTS", 0x4E75, no_operands},
    {"SBCD", 0x8100, add_decimal},
    {"SCC", 0x54C0, set_byte},
    {"SCS", 0x55C0, set_byte},
    {"SEQ", 0x57C0, set_byte},
    {"SF", 0x51C0, set_byte},
    {"SGE", 0x5CC0, set_byte},
    {"SGT", 0x5EC0, set_byte},
    {"SHI", 0x52C0, set_byte},
    {"SLE", 0x5FC0, set_byte},
    {"SLS", 0x53C0, set_byte},
    {"SLT", 0x5DC0, set_byte},
    {"SMI", 0x5BC0, set_byte},
    {"SNE", 0x56C0, set_byte},
    {"SPL", 0x5AC0, set_byte},
    {"ST", 0x50C0, set_byte},
    {"STOP", 0x4E72, stop_processor},
    {"SUB", 0x9000, add},
    {"SUBA", 0x9000, add_address},
    {"SUBI", 0x0400, add_immediate},
    {"SUBQ", 0x5100, add_quick},
    {"SUBX", 0x9100, add_extended},
    {"SVC", 0x58C0, set_byte},
    {"SVS", 0x59C0, set_byte},
    {"SWAP", 0x4840, swap},
    {"TAS", 0x4AC0, set_byte},
    {"TRAP", 0x4E40, trap},
    {"TRAPV", 0x4E76, no_operands},
    {"TST", 0x4A00, clear},
    {"UNLK", 0x4E58, unlink_frame},
};

#define INSTRUCTION_COUNT ((int)(sizeof instructions / sizeof *instructions))

// Reads the size behind the mnemonic, returns false when it isn't one
static bool read_size(const char *suffix)
{
    operation.has_size = *suffix == '.';
    operation.size = WORD_SIZE;
    if (!operation.has_size) {
        return true;
    }
    // Anything behind the letter gets ignored
    switch (suffix[1]) {
    case 'B':
    case 'S':
        operation.size = BYTE_SIZE;
        return true;
    case 'W':
        return true;
    case 'L':
        operation.size = LONG_SIZE;
        return true;
    default:
        return false;
    }
}

// Looks for the mnemonic and writes the code of the instruction
bool assemble_instruction(void)
{
    size_t size = strcspn(operation.name, ".");

    if (!read_size(operation.name + size)) {
        return false;
    }
    for (int i = 0; i != INSTRUCTION_COUNT; i++) {
        if (strlen(instructions[i].name) == size &&
            memcmp(instructions[i].name, operation.name, size) == 0) {
            align_location(2);
            instructions[i].assemble(instructions[i].opcode);
            return true;
        }
    }
    return false;
}
