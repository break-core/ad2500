// assembler.h
// What the files of the assembler share

#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "buffer.h"
#include "platform.h"

#define NAME_SIZE 32          // Of a symbol, a section or a module
#define PATH_SIZE 260         // Of a file name
#define LINE_SIZE 1024        // Of the source
#define REGISTER_NAME_SIZE 16 // With enough room to see that a name is too long
#define CODE_SIZE 255         // Of a line, the linker can't take more at once
#define OPERAND_COUNT 7

enum size { NO_SIZE, BYTE_SIZE, WORD_SIZE, LONG_SIZE };

// number.c
// Expressions are calculated with 80 bits, the first byte is the lowest one
#define NUMBER_SIZE 10

struct number {
    uint8_t bytes[NUMBER_SIZE];
};

struct number number_from(uint32_t value);
uint32_t low_long(const struct number *number);
struct number truth(bool is_true);
void fill_number(struct number *number, int from, int byte);
bool is_filled(const struct number *number, int from, int byte);
bool is_zero(const struct number *number);
bool is_negative(const struct number *number);
bool add_number(struct number *sum, const struct number *number);
void add_to_number(struct number *sum, uint32_t value);
bool subtract_number(struct number *from, const struct number *number);
void invert_number(struct number *number);
void negate_number(struct number *number);
struct number multiply(const struct number *a, const struct number *b);
struct number divide(const struct number *number, const struct number *by, struct number *rest);
void shift_left(struct number *number, int count);
void shift_right(struct number *number, int count);
void append_digit(struct number *number, int base, int digit);

// options.c
// Most of these can be changed by a directive
struct options {
    bool is_quiet;
    bool has_modules;
    bool has_cross_reference;
    bool has_link_listing; // The linker puts the final addresses into the listing
    bool writes_symbols;   // To the object file

    bool allows_blanks; // In operands
    bool allows_open_strings;
    bool has_control_names; // Strings like 'CR' are control characters
    bool needs_leading_zero;
    bool checks_longs;
    bool checks_arguments; // Of macros
    bool makes_all_global;
    bool is_absolute;
    bool aligns_data;
    bool macros_first; // Before instructions with the same name
    bool lists_conditionals;
    bool lists_macros;
    bool lists_all_bytes;

    char local_mark;  // Local labels start or end with it
    int radix;        // 0 when the last letter of a number decides
    uint8_t and_mask; // For the characters of strings
    uint8_t or_mask;

    int record_size; // The linker uses these for hex files
    int fill;
    char link_options[40];
};

extern struct options options;
extern char source_name[PATH_SIZE];
extern char object_name[PATH_SIZE];
extern char packed_name[PATH_SIZE]; // Instead of the object file when there are modules
extern bool hides_modules;          // The user didn't ask for any listing of them

void read_options(int argc, char **argv);
const char *next_argument(void);

// errors.c
#define SYNTAX_ERROR "SYNTAX ERROR"
#define ILLEGAL_ARGUMENT "ILLEGAL ARGUMENT"
#define ILLEGAL_REGISTER "ILLEGAL REGISTER"
#define ILLEGAL_SIZE "ILLEGAL SIZE SPECIFIER"
#define ILLEGAL_INSTRUCTION_SIZE "ILLEGAL INSTRUCTION SIZE"
#define ILLEGAL_MODE "ILLEGAL ADDRESSING MODE"
#define ILLEGAL_EXTERNAL "ILLEGAL EXTERNAL REFERENCE"
#define ILLEGAL_LABEL "ILLEGAL LABEL 1ST CHARACTER"
#define LABEL_NOT_ALLOWED "A LABEL IS ILLEGAL ON THIS INSTRUCTION"
#define MISSING_LABEL "MISSING LABEL"
#define TOO_LARGE "# TOO LARGE"
#define JUMP_TOO_LARGE "RELATIVE JUMP TOO LARGE"
#define UNDEFINED_SYMBOL "UNDEFINED SYMBOL"

extern int error_count;

void report(const char *message);
void report_late(const char *message);
void report_moved_label(void);
_Noreturn void stop(void);
_Noreturn void stop_with(const char *message);

// text.c
char to_upper(char letter);
bool is_letter(char letter);
bool is_blank(char letter);
bool ends_word(char letter);
bool ends_name(char letter);
void skip_blanks(void);
void skip_allowed_blanks(void);
void skip_comma(void);
void skip_line(void);
void read_word_text(char *word, int size);
char *file_part(char *path);
void add_extension(char *path, const char *extension);

// sections.c
enum {
    SECTION_HAS_CODE = 0x01,
    SECTION_HAS_ADDRESS = 0x02,
    SECTION_IS_OFFSET = 0x04,
    SECTION_IS_REFERENCE = 0x08, // It only gives addresses
    SECTION_IS_INDIRECT = 0x10,
};

struct section {
    char name[NAME_SIZE + 1];
    int number;
    struct number start;
    struct number location;
    struct number size;
    uint8_t type;
    uint8_t flags;
    bool is_used; // Something moved the location already
};

extern struct section sections[];
extern struct section *section; // The current one
extern int section_count;

struct symbol;

void create_sections(void);
void reset_sections(void);
void select_section(struct symbol *symbol);
void move_location(const struct number *count);
void align_location(int size);
void pad_sections(void);

void set_section(void);
void end_section(void);
void align_section(void);
void set_origin(void);
void declare_externals(void);

// symbols.c
// These are the numbers that the object file has
enum {
    IN_SECTION = 0x01,
    IS_EXTERNAL = 0x02,
    IS_EQUATE = 0x04,
    IS_VARIABLE = 0x08,
    IS_GLOBAL = 0x10,
    IS_SECTION = 0x20,
};

enum {
    IN_LOW_32K = 0x02,
    IN_HIGH_32K = 0x04,
    IS_RESERVED = 0x40, // A label of DS
};

enum {
    HAS_BYTES = 0x01,
    HAS_WORDS = 0x02,
    HAS_LONGS = 0x04,
};

enum {
    HAS_FLOATS = 0x02,
    HAS_DOUBLES = 0x04,
};

enum {
    IS_UNUSED = 0x08,
    IS_LISTED = 0x40,
};

#define SYMBOL_RECORD_SIZE 59

struct symbol {
    char name[NAME_SIZE + 1];
    struct number value;
    uint8_t section;
    uint8_t flags;
    uint8_t type;
    uint8_t data_size;
    uint8_t float_size;
    uint8_t state;
    bool has_address; // Or gets its value from something with one
    bool was_aligned; // It moved after we defined it
    uint16_t line;
    uint16_t id;
    struct buffer uses; // Numbers of the lines that use it
    struct symbol *next;
};

extern struct symbol *location_symbol;
extern bool symbol_found;

void clear_symbols(void);
void rewind_symbols(void);
struct symbol *look_up(const char *name);
struct symbol *find_symbol(const char *name);
struct symbol *add_symbol(const char *name);
void for_each_symbol(void (*use)(struct symbol *symbol));
void add_symbol_record(struct buffer *buffer, const struct symbol *symbol);

// lines.c
// What we know about the operands of a line, the first one has the number 1
struct operand {
    bool is_external;
    uint16_t external;
    bool is_relative; // To the start of a section
    int section;
    bool has_address;
    bool is_undefined;
    bool in_low_32k;
    bool in_high_32k;
    bool is_low_byte;
    bool is_high_byte;
    uint8_t lost_byte; // The low byte that the high byte operator removed
};

struct code {
    uint8_t bytes[CODE_SIZE];
    bool is_patched[CODE_SIZE + 8]; // By the linker
    int size;
};

// How the listing shows the code
enum code_format { AS_WORDS, AS_BYTES, AS_DATA_WORDS, AS_VALUE };

struct line {
    const char *error;
    bool is_fatal;

    struct symbol *label;
    char macro_name[NAME_SIZE + 1];

    bool has_no_operands; // Or they have been read already
    bool is_jump;
    bool has_extra_word; // Between the instruction and the address
    bool allows_control;
    bool allows_usp;
    bool accepts_unsigned;
    bool is_byte_list;
    bool is_external_list;
    bool tests_symbol;  // IFDEF
    bool needs_symbols; // Even in pass 1

    // For the listing
    enum code_format format;
    bool hides_address;
    bool has_old_address;
    struct number old_address; // Before the line moved it
    bool moves_address;
    bool is_conditional;
    bool is_hidden;
    bool is_forced;
};

// The word behind the label
struct operation {
    char text[NAME_SIZE + 1]; // As it's written
    char name[NAME_SIZE + 2];
    enum size size;
    bool has_size;
};

extern struct line line;
extern struct code code;
extern struct operand operands[OPERAND_COUNT];
extern int operand; // The one that is being read
extern struct operation operation;
extern const char *cursor;
extern uint16_t line_number;
extern struct number shown_value; // Of the last symbol, for the listing

void emit(int byte);
void clear_operand(int number);
void start_comment(void);
void reset_lines(void);
void assemble_lines(void);

// passes.c
extern int pass;

void assemble(void);
void set_entry(void);

// source.c
extern char *const source_line;
extern bool is_module_open;
extern bool has_more_modules;
extern char module_name[NAME_SIZE + 1];

bool open_source(void);
void start_source(void);
void rewind_source(void);
bool read_source_line(void);
void end_source(void);
void include_file(void);
void start_module(void);
void end_module(void);

// terms.c
struct text {
    uint8_t data[LINE_SIZE * 2];
    int size;
};

extern struct text string;

void start_terms(void);
bool is_local_name(const char *name);
bool read_term(char *token);

// expression.c
struct expression_info {
    bool is_negative;
    bool is_inverted;
    bool has_operators;
};

extern struct number value;
extern struct expression_info expression;
extern const char *quote_start; // Quotes are counted from here

int operator_size(void);
void read_expression(void);

// values.c
void read_any_sign(int size);
void read_signed(int size);
void read_unsigned(int size);
void read_nibble(void);
void read_distance(void);

// floats.c
void read_float(bool is_double);

// relocations.c
enum field {
    INDEX_FIELD,
    WORD_FIELD,
    LONG_FIELD,
    DISPLACEMENT_FIELD,
    SHORT_FIELD,
    LOW_FIELD,
};

extern struct buffer relocations;
extern struct buffer references;

void refer_field(int number, enum field field);
void patch_field(int number, enum field field);
void relocate_byte(int number);
void refer_byte(int number);
void patch_distance(int number, int adjust);
void refuse_external(int number);

// registers.c
enum register_kind {
    DATA_REGISTER = 1,
    ADDRESS_REGISTER,
    CONDITION_REGISTER,
    STATUS_REGISTER,
    FLOAT_REGISTER,
    CONTROL_REGISTER,
    FLOAT_CONTROL_REGISTER,
    PROGRAM_COUNTER,
};

struct found_register {
    enum register_kind kind;
    int number;
    int code_high;
    enum size size; // Behind the name, like in D0.W
    bool has_size;
};

extern struct found_register found;

bool parse_register(const char **text);
bool read_register(void);
uint16_t read_register_list(bool is_last);
uint16_t reverse_list(uint16_t mask);

// addresses.c
enum mode {
    DATA_DIRECT,
    ADDRESS_DIRECT,
    INDIRECT,
    POSTINCREMENT,
    PREDECREMENT,
    DISPLACEMENT,
    INDEX,
    ABSOLUTE_SHORT,
    ABSOLUTE_LONG,
    PC_DISPLACEMENT,
    PC_INDEX,
    STATUS_DIRECT,
    IMMEDIATE,
    CONTROL_DIRECT,
    FLOAT_DIRECT,
};

struct address {
    enum mode mode;
    int field; // Mode and register as the instruction has them
    int base;
    int extension;
    struct number value;

    // The last register of the operand
    int number;
    enum register_kind kind;
    int code_high;
};

void read_address(struct address *address);
void emit_address(const struct address *address, int which);
bool fits_quick_move(void);
enum size data_size(void);

// instructions.c
bool assemble_instruction(void);

// directives.c
bool run_directive(void);

// data.c
void put_bytes(void);
void put_words(void);
void put_longs(void);
void put_floats(void);
void put_doubles(void);
void put_ascii(void);
void put_delimited(void);
void put_date(void);
void fill_bytes(void);
void fill_words(void);
void fill_longs(void);
void reserve_bytes(void);

// conditionals.c
struct conditionals {
    int level;
    int active_level; // The innermost one that isn't inside a skipped one
};

extern struct conditionals conditionals;

void leave_conditionals(const struct conditionals *saved);
void reset_conditionals(void);
bool is_skipping(void);
void if_true(void);
void if_zero(void);
void if_defined(void);
void if_not_defined(void);
void if_external(void);
void if_not_external(void);
void if_relative(void);
void if_absolute(void);
void if_same(void);
void if_different(void);
void if_argument(void);
void if_no_argument(void);
void else_branch(void);
void end_if(void);

// macros.c
extern bool is_defining_macro;

void clear_macros(void);
void reset_macros(void);
bool is_in_macro(void);
void define_macro(void);
void store_macro_line(void);
bool call_macro(void);
void read_macro_line(void);
void end_macro(void);
void exit_macro(void);
void set_delimiters(void);
bool has_argument(int number);

// object.c
// Records for the linker that go in front of or behind the code of a line
extern struct buffer object;
extern struct buffer records_before;
extern struct buffer records_after;

void add_position(struct buffer *buffer, uint32_t position);
void add_location_record(const struct number *location);
void write_record(void);
void add_external(struct symbol *symbol);
void start_object(void);
void write_sections(void);
void write_globals(void);
void finish_object(uint32_t symbols_at);
void finish_module_object(void);
void create_object(void);
void delete_object(void);
void save_object(void);

// listing.c
enum { TO_TERMINAL = 1, TO_PRINTER = 2, TO_DISK = 4 };

enum listing_mode {
    NO_LISTING = 1,
    WHOLE_LISTING,
    ERROR_LISTING,
    SWITCHED_LISTING, // With LIST ON and LIST OFF
};

struct listing {
    enum listing_mode mode;
    enum listing_mode chosen_mode;
    int targets; // Where the listing goes right now
    int chosen_targets;
    bool shows_pass_1;
    int width;
    unsigned page_size;
    unsigned top_margin;
    unsigned lines; // On the current page, without the ones for the terminal
    int page;
    int reference_columns; // Of the cross reference
    char title[LINE_SIZE];
    char subtitle[LINE_SIZE];
    char folder[PATH_SIZE];
    char file_name[PATH_SIZE];
    bool has_file;
};

extern struct listing listing;
extern struct buffer listing_text; // The line we are building
extern struct buffer last_line;    // As we listed it, empty when we didn't

void name_listing(void);
void open_listing(void);
void save_listing(void);
void delete_listing(void);
void add_hex(int byte);
uint32_t listing_position(void);
void show_text(void);
void show_error(void);
void start_page(void);
void list_line(void);

// terminal.c
void read_answer(char *answer);
void show_help(void);
void check_keys(void);

// crossref.c
uint32_t list_symbols(void);

// date.c
extern char date_text[];

void read_date(void);

#endif
