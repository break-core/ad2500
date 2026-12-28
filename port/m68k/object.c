// object.c
// Writes the object file, the linker has the other side of this
//
// We build it in memory, because the start has numbers that we only know at the end.

#include "assembler.h"

// Places in the header
#define GLOBALS_AT 4
#define SECTIONS_AT 8
#define SYMBOLS_AT 12
#define SETTINGS_AT 16
#define MODULE_AT 0x3F
#define EXTERNAL_COUNT_AT 0x13B
#define HEADER_SIZE 0x13D

#define MAX_EXTERNALS 0xFFFC

struct buffer object;
struct buffer records_before;
struct buffer records_after;

static struct buffer location_record; // Waits for the next code
static size_t module_at;
static size_t sections_at;
static size_t globals_at;
static struct symbol **externals;
static int external_total;
static int external_room;
static int global_count;
static FILE *object_file;

void add_position(struct buffer *buffer, uint32_t position)
{
    for (int i = 0; i != 4; i++) {
        add_byte(buffer, (int)(position >> 8 * i & 0xFF));
    }
}

static void patch_position(size_t at, size_t position)
{
    for (int i = 0; i != 4; i++) {
        object.data[module_at + at + (size_t)i] = (uint8_t)(position >> 8 * i);
    }
}

// Tells the linker where the next code goes
void add_location_record(const struct number *location)
{
    location_record.size = 0;
    add_byte(&location_record, 5);
    add_fill(&location_record, 0, 2); // Segment
    add_bytes(&location_record, location->bytes, NUMBER_SIZE);
}

static void move_records(struct buffer *records)
{
    add_bytes(&object, records->data, records->size);
    records->size = 0;
}

// Writes the code of a line with everything that belongs to it
void write_record(void)
{
    move_records(&records_before);
    if (code.size != 0) {
        move_records(&location_record);
        add_byte(&object, 1);
        add_byte(&object, code.size);
        add_bytes(&object, code.bytes, (size_t)code.size);
        move_records(&relocations);
        move_records(&references);
    }
    move_records(&records_after);
}

void add_external(struct symbol *symbol)
{
    if (external_total == external_room) {
        external_room = external_room * 2 + 64;
        externals = realloc(externals, (size_t)external_room * sizeof *externals);
        if (externals == NULL) {
            stop_with("\n\nNot Enough Memory\n\n");
        }
    }
    symbol->value.bytes[0] = (uint8_t)external_total;
    symbol->value.bytes[1] = (uint8_t)(external_total >> 8);
    symbol->flags = (uint8_t)((symbol->flags | IS_EXTERNAL) & ~IN_SECTION);
    symbol->state |= IS_UNUSED;
    externals[external_total++] = symbol;
    if (external_total == MAX_EXTERNALS) {
        report("MAXIMUM EXTERNAL SYMBOL COUNT EXCEEDED");
    }
    add_symbol_record(&object, symbol);
}

void start_object(void)
{
    static const uint8_t start[] = {'Z', 3, 0, 8}; // For the 68000, with 32-bit addresses

    module_at = object.size;
    external_total = 0;
    add_bytes(&object, start, sizeof start);
    add_fill(&object, 0, HEADER_SIZE - sizeof start);
}

static bool has_size(const struct section *part)
{
    return !is_zero(&part->size);
}

// Writes the size of all sections, pass 1 knows them
void write_sections(void)
{
    struct number one = number_from(1);
    struct number zero = number_from(0);

    sections_at = object.size;
    add_byte(&object, section_count);
    for (int i = 0; i != section_count; i++) {
        struct section *part = &sections[i];
        char name[NAME_SIZE] = {0};

        if (part->size.bytes[0] % 2 != 0) {
            add_number(&part->location, &one);
            add_number(&part->size, &one);
        }
        if (has_size(part)) {
            part->flags |= SECTION_HAS_CODE;
        }
        memcpy(name, part->name, strlen(part->name));
        add_bytes(&object, name, sizeof name);
        add_bytes(&object, part->start.bytes, NUMBER_SIZE);
        add_fill(&object, 0, 2); // Segment
        add_bytes(&object, part->size.bytes, NUMBER_SIZE);
        add_byte(&object, part->flags);
    }
    add_byte(&object, 4);
    add_byte(&object, 0);
    add_location_record(&zero);
}

static void write_global(struct symbol *symbol)
{
    if ((symbol->flags & IS_GLOBAL) != 0) {
        add_symbol_record(&object, symbol);
        global_count++;
    }
}

// Writes the symbols that other files can use
void write_globals(void)
{
    global_count = 0;
    globals_at = object.size;
    add_fill(&object, 0, 2);
    for_each_symbol(write_global);
    object.data[globals_at] = (uint8_t)global_count;
    object.data[globals_at + 1] = (uint8_t)(global_count >> 8);
}

// The linker skips externals that nobody uses, and only now we know which ones
static void rewrite_externals(void)
{
    struct buffer record = {0};

    for (int i = 0; i != external_total; i++) {
        const struct symbol *symbol = look_up(externals[i]->name);

        record.size = 0;
        add_symbol_record(&record, symbol != NULL ? symbol : externals[i]);
        memcpy(object.data + module_at + HEADER_SIZE + (size_t)i * SYMBOL_RECORD_SIZE, record.data,
               record.size);
    }
    free(record.data);
}

void finish_object(uint32_t symbols_at)
{
    uint8_t *settings;

    add_byte(&object, 0x7F);
    patch_position(GLOBALS_AT, globals_at);
    patch_position(SECTIONS_AT, sections_at);
    patch_position(SYMBOLS_AT, options.writes_symbols ? symbols_at : 0);
    settings = object.data + module_at + SETTINGS_AT;
    settings[0] = 5;
    settings[1] = (uint8_t)options.record_size;
    settings[2] = (uint8_t)options.fill;
    memcpy(settings + 3, options.link_options, sizeof options.link_options);
    object.data[module_at + EXTERNAL_COUNT_AT] = (uint8_t)external_total;
    object.data[module_at + EXTERNAL_COUNT_AT + 1] = (uint8_t)(external_total >> 8);
    rewrite_externals();
}

// When there are more modules, each one has its name and size in the header
void finish_module_object(void)
{
    object.data[module_at] = '\\';
    patch_position(MODULE_AT, object.size);
    patch_position(MODULE_AT + 4, object.size - module_at);
    memcpy(object.data + module_at + MODULE_AT + 8, module_name, strlen(module_name));
}

void create_object(void)
{
    object_file = fopen(object_name, "wb");
    if (object_file == NULL) {
        printf("Can't Create Object File\n");
        exit(1);
    }
}

void delete_object(void)
{
    if (object_file != NULL) {
        fclose(object_file);
        remove(object_name);
    }
}

static void write_object(void)
{
    bool is_ok = fwrite(object.data, 1, object.size, object_file) == object.size;

    if (fclose(object_file) != 0 || !is_ok) {
        object_file = NULL;
        printf("\nSystem Error.  Disk May Be Full\n\n");
        delete_listing();
        exit(1);
    }
    object_file = NULL;
}

void save_object(void)
{
    if (options.has_modules) {
        fclose(object_file);
        remove(object_name);
        object_file = fopen(packed_name, "wb");
        if (object_file == NULL) {
            printf("Rename File Error\n");
            delete_listing();
            exit(1);
        }
    }
    write_object();
}
