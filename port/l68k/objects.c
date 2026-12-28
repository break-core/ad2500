// objects.c
// Opens the object files and reads their headers and sections

#include "linker.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define OBJECT_FILE 'Z'
#define SECTION_SIZE 55 // In a file

// Flags of a section in a file
#define ASKS_USER 0x01    // The user says where it goes
#define FROM_SOURCE 0x02  // The source says it with the other flags
#define GETS_ADDRESS 0x04 // Otherwise it follows the section before it
#define GETS_NO_CODE 0x08
#define GETS_SEPARATE 0x10

struct target target;
struct input_file files[MAX_FILES];
int file_count;
char source_options[41]; // From the last file that has some

static bool no_more_offsets; // The user typed a ;

// Takes the lowest 8 bytes, only their floating point processors have use for more
uint64_t get_number(const uint8_t *data, int size)
{
    uint64_t number = 0;

    for (int i = size < 8 ? size : 8; i != 0; i--) {
        number = number << 8 | data[i - 1];
    }
    return number;
}

// Adds an extension to a file name that has none
void add_extension(char *path, const char *extension)
{
    size_t i = strlen(path);

    while (i != 0 && path[i] != '.' && path[i] != '\\' && path[i] != '/') {
        i--;
    }
    if (path[i] != '.') {
        size_t end = strlen(path);

        path[end] = '.';
        strcpy(path + end + 1, extension);
    }
}

// Takes a file name and changes its extension
// BUG: when the rest still has a dot, like a.b.hex, it gets no new extension
void replace_extension(char *path, const char *from, const char *extension)
{
    char *dot;

    strcpy(path, from);
    dot = strrchr(path, '.');
    if (dot != NULL) {
        *dot = 0;
    }
    add_extension(path, extension);
}

FILE *open_input(const struct input_file *input)
{
    const char *path = input->library < 0 ? input->name : library_path(input->library);
    FILE *file = fopen(path, "rb");

    if (file == NULL) {
        printf("Can't Open File : %s \n", path);
        stop();
    }
    return file;
}

struct section *get_section(int file, int number)
{
    if (number >= files[file].section_count) {
        bad_object_file(file);
    }
    return &files[file].sections[number];
}

// These files are none we can link, so say what they are
// BUG: the linker ends without an error code after it
static _Noreturn void reject_file(int kind, const char *path)
{
    switch (kind) {
    case '\\':
        printf("\n'%s' is a Series 4 Packed Object File which can onlyk\n", path);
        printf("be used with the Series 4 Librarian.\n\n");
        break;
    case 'j':
        printf("\n'%s' is a Series 5 Object File.\n", path);
        printf("This file must be reassembled with a Series 4 Assembler\n");
        printf("before it can be used with the Series 4 Linker.\n\n");
        break;
    case 'l':
        printf("\n'%s' is a Series 5 Packed Object File which can only\n", path);
        printf("be used with the Series 5 Librarian.\n\n");
        break;
    case 0x80:
        printf("\n'%s' is in the Microsoft Relocation Format.\n", path);
        printf("Use the Microsoft Linker or Put the '.OUTPUT  2500AD'\n");
        printf("Directive in the Source File.\n\n");
        break;
    default:
        printf("Illegal Object File : %s \n\n", path);
        break;
    }
    exit(0);
}

// Reads the header behind the first byte. docs/FORMATS.md has its layout
static bool read_header(FILE *file, struct input_file *input, int32_t *sections_at)
{
    uint8_t header[0x3A];

    if (!read_all(file, header, sizeof header)) {
        return false;
    }
    target.cpu = header[0];
    target.segment_bytes = header[1] / 2;
    target.address_bytes = header[2] / 2;
    if (target.segment_bytes > 2 || target.address_bytes < 1 || target.address_bytes > 8) {
        return false;
    }
    input->externals_at = 0x13B;
    input->globals_at = get_long(header + 3);
    *sections_at = get_long(header + 7);
    input->symbols_at = get_long(header + 11);

    if (header[15] < EXECUTABLE || header[15] > TEKTRONIX_HEX) {
        return false;
    }
    options.format = header[15];
    if (header[16] != 0x10) {
        options.record_size = header[16];
    }
    if (header[17] != 0xFF) {
        options.fill = header[17];
    }
    if (header[18] != 0) {
        memcpy(source_options, header + 18, 40);
    }
    return true;
}

// Reads all sections of a file or a module, the file is at their count
// What the flags mean is different for both, so they stay in placing
bool read_sections(FILE *file, struct input_file *input)
{
    uint8_t data[SECTION_SIZE];
    int count = fgetc(file);

    if (count == EOF) {
        return false;
    }
    input->sections = get_memory(count * sizeof *input->sections);
    input->section_count = count;
    for (int i = 0; i != count; i++) {
        struct section *section = &input->sections[i];

        if (!read_all(file, data, SECTION_SIZE)) {
            return false;
        }
        memcpy(section->name, data, NAME_SIZE);
        section->offset = get_number(data + 32, 10);
        section->offset_segment = (uint16_t)get_number(data + 42, 2);
        section->size = get_number(data + 44, 10);
        section->placing = data[54];
    }
    return true;
}

// The offset in the file is the address then
static void place_like_source(struct section *section, bool is_first)
{
    int flags = section->placing;

    section->address = section->offset;
    section->address_segment = section->offset_segment;
    section->offset = 0;
    section->offset_segment = 0;
    if (is_first) {
        section->has_address = true;
        section->placing = 0;
        return;
    }
    section->has_address = (flags & GETS_ADDRESS) != 0;
    section->placing = section->has_address ? 0 : FOLLOWS;
    if ((flags & GETS_SEPARATE) != 0) {
        section->placing |= SEPARATE;
    } else {
        section->no_code = (flags & GETS_NO_CODE) != 0;
    }
}

// Reads hex digits up to one of the letters in stops
// Returns what comes after them, or NULL when something else is in between
static const char *read_hex(const char *text, const char *stops, uint64_t *number)
{
    *number = 0;
    for (; *text != 0 && strchr(stops, *text) == NULL; text++) {
        int digit = toupper((unsigned char)*text);

        if (!isxdigit(digit)) {
            return NULL;
        }
        *number = *number << 4 | (unsigned)(digit <= '9' ? digit - '0' : digit - 'A' + 10);
    }
    return *text != 0 ? text + 1 : text;
}

// Reads SEGMENT:ADDRESS or ADDRESS
static bool read_address(const char *text, struct section *section)
{
    uint64_t segment = 0;

    if (strchr(text, ':') != NULL) {
        text = read_hex(text, ":", &segment);
        if (text == NULL) {
            return false;
        }
    }
    section->address_segment = (uint16_t)segment;
    return read_hex(text, "hH", &section->address) != NULL;
}

static bool is_empty(const char *text)
{
    return text[strspn(text, " \t")] == 0;
}

// The answer can be an address, or nothing to go behind the section before it
// With a - in front the section gets no code, with an @ it gets a separate address
static bool place_like_answer(const char *answer, struct section *section,
                              const struct section *previous)
{
    char sign = answer[0];

    section->has_address = false;
    section->placing = 0;
    if (previous == NULL) {
        section->has_address = true;
        section->no_code = false;
    } else if (sign == 0) {
        section->placing = no_more_offsets ? FOLLOWS | SKIPPED : FOLLOWS;
        section->no_code = false;
    } else if (sign == '-') {
        section->no_code = true;
        if (is_empty(answer + 1)) {
            section->placing = FOLLOWS | (previous->placing & SEPARATE);
        } else {
            section->has_address = true;
        }
    } else if (sign == '@') {
        section->has_address = !is_empty(answer + 1);
        section->placing = section->has_address ? SEPARATE : FOLLOWS | SEPARATE;
    } else {
        section->has_address = true;
        section->no_code = false;
    }

    if (sign == '-' || sign == '@') {
        answer++;
    }
    return read_address(answer, section);
}

static void read_offset(char *line)
{
    char *end;

    if (no_more_offsets) {
        line[0] = 0;
        putchar('\n');
        return;
    }
    if (answers_from_arguments()) {
        read_argument(line, "l");
    } else {
        read_answer(line);
    }

    // The sections after a ; get no question
    end = strchr(line, ';');
    if (end != NULL) {
        no_more_offsets = true;
        *end = 0;
    }
}

static void ask_offset(struct section *section, const struct section *previous)
{
    char line[LINE_SIZE];

    for (;;) {
        prompt("        Enter Offset For '%s'%*s : ", section->name,
               strlen(section->name) < 24 ? 24 - (int)strlen(section->name) : 0, "");
        read_offset(line);
        if (place_like_answer(line, section, previous)) {
            return;
        }
        printf("        Illegal Address\n");
        if (!can_ask_again()) {
            stop();
        }
    }
}

static void place_file_sections(struct input_file *input)
{
    for (int i = 0; i != input->section_count; i++) {
        struct section *section = &input->sections[i];
        // The very first section always starts at an address
        bool is_first = file_count == 0 && i == 0;

        if ((section->placing & FROM_SOURCE) != 0) {
            place_like_source(section, is_first);
        } else if ((section->placing & ASKS_USER) != 0) {
            struct section start = {0};

            ask_offset(section, is_first ? NULL : i == 0 ? &start : section - 1);
        } else {
            section->placing = 0;
        }
    }
}

static void read_object_file(FILE *file, const char *path)
{
    struct input_file *input = &files[file_count];
    int32_t sections_at = 0;
    int kind = fgetc(file);

    strcpy(input->name, path);
    input->library = -1;
    if (kind != OBJECT_FILE && kind != EOF) {
        reject_file(kind, path);
    }
    if (kind == EOF || !read_header(file, input, &sections_at)) {
        bad_object_file(file_count);
    }
    go_to(file, sections_at);
    if (!read_sections(file, input)) {
        bad_object_file(file_count);
    }
    input->code_at = (int32_t)ftell(file);
    place_file_sections(input);

    file_count++;
    if (file_count == MAX_FILES) {
        printf("\nMaximum Number of Input Files (%d) Exceeded.  Link Terminated.\n\n", MAX_FILES);
        stop();
    }
}

// Reads object files until an empty answer
void read_object_files(void)
{
    char line[LINE_SIZE];

    for (;;) {
        FILE *file;

        prompt("Input   Filename : ");
        read_answer(line);
        if (line[0] == 0) {
            if (file_count != 0) {
                return;
            }
            if (!more_answers()) {
                stop();
            }
            continue;
        }
        if (strlen(line) > PATH_SIZE - 5) {
            printf("\nInput Filename Exceeds Maximum Number of Characters : %d\n", PATH_SIZE - 5);
            stop();
        }
        add_extension(line, "obj");
        file = fopen(line, "rb");
        if (file == NULL) {
            printf("Can't Find File  : %s \n", line);
            if (!can_ask_again()) {
                stop();
            }
            continue;
        }
        read_object_file(file, line);
        fclose(file);
    }
}

// Reads the next record from the list of all symbols, the type is 0 at the end of the file
void read_symbol_record(FILE *file, struct symbol_record *record)
{
    uint8_t data[NAME_SIZE + 5];
    int value_size = target.segment_bytes + target.address_bytes;
    bool is_good = true;
    int size;

    memset(record, 0, sizeof *record);
    record->type = fgetc(file);
    switch (record->type) {
    case SYMBOL_RECORD:
        size = fgetc(file);
        is_good = size != EOF && read_all(file, record->name, size) &&
                  read_all(file, record->flags, 6) && read_all(file, data, 1);
        record->section = data[0];
        break;
    case LISTED_SYMBOL:
        is_good = read_all(file, data, 5);
        record->listed_at = get_long(data);
        record->section = data[4];
        break;
    case LISTED_EXTERNAL:
        is_good = read_all(file, data, 5) && read_all(file, record->name, NAME_SIZE);
        record->listed_at = get_long(data);
        value_size = 0;
        break;
    default:
        return;
    }
    if (!is_good || !read_all(file, data, value_size)) {
        record->type = 0;
        return;
    }
    if (value_size != 0) {
        record->segment = (uint16_t)get_number(data, target.segment_bytes);
        record->address = get_number(data + target.segment_bytes, target.address_bytes);
    }
}
