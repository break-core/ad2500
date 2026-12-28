// librarian.h
// What the files of the librarian share

#ifndef LIBRARIAN_H
#define LIBRARIAN_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

// First byte of each kind of file
#define OBJECT_FILE 0x5A
#define LIBRARY_FILE 0x5B
#define PACKED_FILE 0x5C

#define NAME_SIZE 32    // Of a module or a symbol
#define PATH_SIZE 1024  // Of a file name
#define SYMBOL_SIZE 59  // Of a global or external symbol in a file
#define SECTION_SIZE 55 // Of a section in a file
#define MAX_MODULES 256

// The counts are 16 bits because the files have them that way

struct module {
    char name[NAME_SIZE + 1];
    char date[9]; // MMDDYYYY
    int number;
    int flags;

    char path[PATH_SIZE]; // The file it is in, an object file or the library
    bool from_object;

    int16_t externals;
    int16_t globals;
    int16_t sections;

    // Places in that file
    int32_t externals_at;
    int32_t globals_at;
    int32_t sections_at;
    int32_t code_at;
    int32_t code_size;
    int32_t symbols_at; // 0 when it has none
    int32_t symbols_size;

    struct module *next;
    struct module *previous;
};

struct library {
    char path[PATH_SIZE];
    char temporary[PATH_SIZE]; // Gets written first, then takes the place of the library
    bool is_open;
    bool is_new;     // There's no file yet
    bool is_corrupt; // Can't be saved

    int16_t externals;
    int16_t globals;
    int16_t sections;
    int16_t modules;
    int next_number; // Of the next module, deleted ones keep theirs

    // From the header, the linker needs these
    uint8_t cpu;
    uint8_t segment_digits; // Always 0 for the 68000
    uint8_t address_digits;
    uint8_t unknown;
    uint8_t record_size;
    uint8_t fill;
    char options[40];
};

extern struct library library;

// main.c
extern bool quitting;
extern char today[9]; // MMDDYYYY
void set_library_path(const char *path);

// commands.c
extern bool in_command;
extern char command_line[1024];
extern char wanted_module[NAME_SIZE + 1];
extern bool wants_all;
void run_command(void);

// errors.c, only the first error counts until it was on the screen
extern const char *error;     // 0 when there is none
extern bool error_shows_name; // It shows error_name after it, not the command line
extern char error_name[PATH_SIZE + 64];
void report(const char *message);
void report_name(const char *message, const char *name);
void report_double(const char *symbol, const char *path);

// display.c
void open_display(void);
void close_display(void);
void show_modules(void);
void redraw_later(void);
void show_help(int row, const char *const *lines);
void show_status(void);
void show_error(void);
void show_progress(const char *message, const char *name);
void ask_command(void);
void ask_line(const char *question, char *answer);
char ask_key(const char *question);
void highlight(struct module *module);
void highlight_first(void);
void highlight_last(void);
void forget_module(struct module *module);
struct module *highlighted_module(void);

// modules.c
extern struct module *first_module;
struct module *new_module(void);
struct module *find_module(const char *name);
void insert_module(struct module *module);
void remove_module(struct module *module);
void free_modules(void);

// symbols.c
struct symbol {
    char record[SYMBOL_SIZE]; // As the file has it, the name comes first
    int module;               // Its number
    struct symbol *next;
};

struct symbol *find_symbol(const char *record);
void add_symbol(const char *record, int module);
void remove_symbol(const char *record);
void free_symbols(void);

// files.c
bool file_exists(const char *path);
bool read_all(FILE *file, void *data, int size);
bool read_word(FILE *file, int16_t *value);
void go_to(FILE *file, int32_t at);
int32_t get_long(const uint8_t *data);
void add_extension(char *path, const char *extension);

// load.c
void load_library(void);

// save.c
void save_library(void);

// objects.c
void add_modules(const char *path);
void replace_modules(const char *path);

#endif
