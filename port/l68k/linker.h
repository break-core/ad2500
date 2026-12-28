// linker.h
// What the files of the linker share

#ifndef LINKER_H
#define LINKER_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "buffer.h"
#include "files.h"

#define NAME_SIZE 32   // Of a symbol or a section
#define PATH_SIZE 260  // Of a file name
#define LINE_SIZE 1024 // Of an answer
#define MAX_FILES 256
#define MAX_OUTPUTS 256
#define MAX_LIBRARIES 50

// The first object file has these, and the last one read counts
struct target {
    int cpu; // 3 for the 68000, the others are for their other assemblers
    int segment_bytes;
    int address_bytes;
};

#define CPU_68000 3

extern struct target target;

// How a section gets its address
enum {
    FOLLOWS = 1,  // Goes behind the section before it
    SEPARATE = 2, // Runs at another address than the one it is stored at
    SKIPPED = 4,  // The user stopped answering before it
};

struct section {
    char name[NAME_SIZE + 1];
    bool has_address; // From the user or the source
    bool no_code;     // Only gives addresses, nothing of it gets written
    int placing;

    uint64_t offset; // From the source
    uint16_t offset_segment;
    uint64_t address; // Where it is stored, with the offset
    uint16_t address_segment;
    uint64_t start; // Gets added to everything that points into it
    uint16_t start_segment;
    uint64_t size;

    bool is_placed;
    bool starts_output; // The first one of its name
    int output;         // Sections of the same name share one
};

struct input_file {
    char name[PATH_SIZE]; // Of the file, or the module when it's from a library
    int library;          // -1 for an object file

    // Places in the file
    int32_t externals_at;
    int32_t globals_at;
    int32_t code_at;
    int32_t symbols_at; // 0 when it has none

    struct section *sections;
    int section_count;
};

extern struct input_file files[MAX_FILES];
extern int file_count;

enum format {
    EXECUTABLE = 1,
    INTEL_HEX,
    EXTENDED_HEX,
    MOTOROLA_S19,
    MOTOROLA_S28,
    MOTOROLA_S37,
    TEKTRONIX_HEX,
};

enum symbol_format {
    NO_SYMBOLS,
    FULL_SYMBOLS,
    SHORT_SYMBOLS,
    MICROTEK,
    EXTENDED_MICROTEK,
    ZAX,
};

struct options {
    enum format format;
    const char *format_name;
    int segment_bytes; // Of an address in the output
    int address_bytes;
    int record_size; // Bytes in a line of a hex file
    int fill;        // Goes into the gaps

    enum symbol_format symbols;
    const char *symbols_name;
    bool lists_symbols;
    bool writes_map;
    bool shows_map; // On the terminal
    bool is_quiet;
};

extern struct options options;

// main.c
extern int error_count;
_Noreturn void stop(void);
_Noreturn void bad_object_file(int file);

// answers.c
void open_answers(int argc, char **argv);
bool can_ask_again(void);
bool more_answers(void);
void prompt(const char *format, ...);
void read_answer(char *line);
bool answers_from_arguments(void);
void read_argument(char *line, const char *letters);

// options.c
void read_source_options(const char *letters);
void ask_options(void);
void set_format(void);
const char *format_extension(void);

// objects.c
extern char source_options[41];
void read_object_files(void);
bool read_sections(FILE *file, struct input_file *input);
FILE *open_input(const struct input_file *input);
struct section *get_section(int file, int number);
void replace_extension(char *path, const char *from, const char *extension);
void add_extension(char *path, const char *extension);

// Records in the list of all symbols of a file
enum {
    SYMBOL_RECORD = 0x07,
    LISTED_SYMBOL = 0x0E,
    LISTED_EXTERNAL = 0x10,
};

struct symbol_record {
    int type;
    int32_t listed_at; // Place in the listing
    char name[256];
    uint8_t flags[6];
    int section;
    uint16_t segment;
    uint64_t address;
};

void read_symbol_record(FILE *file, struct symbol_record *record);
uint64_t get_number(const uint8_t *data, int size);

// libraries.c
void ask_libraries(void);
void open_library_modules(void);
const char *library_path(int library);

// symbols.c
#define SYMBOL_SIZE 59 // In a file

// Bits of the flags
#define IN_SECTION 0x01 // In flags[0], the address counts from its section
#define IS_FINAL 0x10   // In flags[3], it has the start of the section in it
#define NOT_LISTED 0x40 // In flags[3]
#define NO_LIBRARY 0x08 // In flags[3], don't look for it in the libraries

struct symbol {
    char name[NAME_SIZE + 1];
    uint64_t value;
    uint16_t segment;
    int section;
    uint8_t flags[6];
    int file;
    struct symbol *next;
};

struct external {
    struct symbol symbol; // Only the name counts
    const struct symbol *found;
    bool was_reported;
};

extern struct external *externals;
extern int external_count;

void read_globals(FILE *file, int number);
void read_externals(FILE *file, int number);
struct symbol *find_symbol(const char *name);
void finish_symbol(struct symbol *symbol);
struct symbol **sort_symbols(int *count);

// layout.c
struct output {
    uint16_t segment;
    uint64_t start;
    uint64_t address; // Of the next byte
    struct buffer code;
};

extern struct output outputs[MAX_OUTPUTS];
extern int output_count;
void place_sections(void);

// code.c
#define CODE_SIZE 512

// Code that can still change, a record has up to 255 bytes
struct code {
    uint8_t bytes[CODE_SIZE];
    uint8_t listed[CODE_SIZE]; // The listing gets its bytes from here
    int size;
};

extern struct code code;
extern int current_file;
extern int direct_page;
extern uint16_t code_segment; // Of the last address change
int read_code_byte(void);
int read_code_word(void);
void link_file(int number);

// relocate.c
enum order { LOW_FIRST, HIGH_FIRST };

int byte_of(uint64_t value, int number);
void set_code(int at, int value);
int add_to_code(int at, int size, enum order order, uint64_t value);
int read_line_number(void);
void relocate(const struct section *current);

// external.c
void relocate_external(const struct section *current);

// output.c
extern struct buffer output_file;
void start_file(void);
void enter_section(struct section *section);
void put_code(int value);
void go_to_address(uint16_t segment, uint64_t address);
void put_title(const struct buffer *title);
void set_entry(uint16_t segment, uint64_t address);
void get_current_address(uint16_t *segment, uint64_t *address);
void end_file(void);
void finish_output(void);

// hexfile.c
extern uint16_t hex_segment;
extern uint64_t hex_address; // Of the next byte
void add_hex_byte(int value);
void end_hex_line(void);
void start_hex_part(uint16_t segment, uint64_t address);
void add_hex_title(const struct buffer *title);
void finish_hex(bool has_entry, uint16_t segment, uint64_t address);

// listing.c
void open_listing(const char *path);
void close_listing(void);
void mark_listing(int32_t at);
void list_address(int32_t at, const struct section *section);
void list_byte(int32_t at, int value);
void list_value(int32_t at, const struct section *section, uint16_t segment, uint64_t address,
                bool in_two_parts);
void list_symbols(void);

// map.c
void add_map_part(const struct section *section, uint16_t segment, uint64_t address);
void end_map_part(uint64_t next_address);
void start_map_file(void);
void show_map(void);

// symbolfile.c
extern struct buffer symbol_file;
extern bool missing_symbols; // Some file has no list of symbols
void show_symbols(void);

// report.c
extern bool to_terminal;
extern bool to_map;
extern struct buffer map_file;
void show(const char *format, ...);
int put_address(char *text, uint16_t segment, uint64_t address);

#endif
