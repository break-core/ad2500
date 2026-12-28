// map.c
// The load map, a list of all sections with their addresses

#include "linker.h"

#include <stdlib.h>
#include <string.h>

// Code without a gap, an address change starts a new part
struct part {
    int file;
    const struct section *section;
    uint16_t segment;
    uint64_t start;
    uint64_t next; // Address behind it
};

// Only the hex formats use these, an executable shows its sections as they are
static struct part *parts;
static int part_count;
static int part_room;
static bool is_open;

void start_map_file(void)
{
    is_open = false;
}

void add_map_part(const struct section *section, uint16_t segment, uint64_t address)
{
    struct part *part;

    if (part_count == part_room) {
        struct part *bigger;

        part_room = part_room * 2 + 64;
        bigger = get_memory(part_room * sizeof *parts);
        if (part_count != 0) {
            memcpy(bigger, parts, part_count * sizeof *parts);
        }
        free(parts);
        parts = bigger;
    }
    part = &parts[part_count++];
    part->file = current_file;
    part->section = section;
    part->segment = segment;
    part->start = address;
    part->next = address;
    is_open = true;
}

void end_map_part(uint64_t next_address)
{
    if (is_open) {
        parts[part_count - 1].next = next_address;
        is_open = false;
    }
}

static void show_stars(void)
{
    for (int i = 0; i != 78; i++) {
        show("*");
    }
    show("\n");
}

static uint64_t cut_address(uint64_t address)
{
    int bits = 8 * options.address_bytes;

    return bits < 64 ? address & ((UINT64_C(1) << bits) - 1) : address;
}

// Writes an address in the size of the output format
static void put_map_address(char *text, uint16_t segment, uint64_t address)
{
    int size = 0;

    if (options.format == EXTENDED_HEX) {
        size = sprintf(text, "%04X:", segment);
    }
    for (int i = options.address_bytes - 1; i >= 0; i--) {
        size += sprintf(text + size, "%02X", (unsigned)byte_of(address, i));
    }
}

// The name is only in the first line of a section
static void show_part(const struct section *section, uint16_t segment, uint64_t start,
                      uint64_t next, bool is_first)
{
    bool has_segment = options.format == EXTENDED_HEX;
    int digits = 2 * options.address_bytes;
    int name_width = 34 - options.address_bytes - (has_segment ? 2 : 0);
    char first[24];
    char last[24];

    put_map_address(first, segment, start);
    put_map_address(last, segment, next - 1);
    show("*   %c%-*s", is_first && section->no_code ? '-' : ' ', name_width,
         is_first ? section->name : "");
    show("%-*s", has_segment ? 18 : 19, first);
    show("%-*s", has_segment ? 16 : 13, last);
    show("%0*llX%-*s*\n", digits, (unsigned long long)cut_address(next - start),
         options.address_bytes < 6 ? 6 - options.address_bytes : 0, "");
}

static void show_sections(const struct input_file *input)
{
    show("* %-75s*\n", input->name);
    for (int i = 0; i != input->section_count; i++) {
        const struct section *section = &input->sections[i];

        if (section->size != 0) {
            show_part(section, 0, section->address, section->address + section->size, true);
        }
    }
}

static bool continues(const struct part *part, const struct part *next)
{
    return cut_address(part->next) == cut_address(next->start) &&
           (options.format != EXTENDED_HEX || part->segment == next->segment);
}

// Shows the parts that went into one section of the output
static void show_parts(int file, int output)
{
    struct part shown;
    bool is_first = true;
    bool is_empty = true;

    for (int i = 0; i != part_count; i++) {
        const struct part *part = &parts[i];

        if (part->file != file || part->section->output != output) {
            continue;
        }
        if (is_empty) {
            shown = *part;
            is_empty = false;
        } else if (continues(&shown, part)) {
            shown.next = part->next;
        } else {
            show_part(shown.section, shown.segment, shown.start, shown.next, is_first);
            shown = *part;
            is_first = false;
        }
    }
    if (!is_empty) {
        show_part(shown.section, shown.segment, shown.start, shown.next, is_first);
    }
}

void show_map(void)
{
    show("\n");
    show_stars();
    show("*                             L O A D      M A P                             *\n");
    show_stars();
    show("*    Section Name              Starting Address    Ending Address    Size    *\n");
    show_stars();
    for (int file = 0; file != file_count; file++) {
        if (options.format == EXECUTABLE) {
            show_sections(&files[file]);
            continue;
        }
        show("* %-75.32s*\n", files[file].name); // They cut the name here, but not above
        for (int output = 0; output != output_count; output++) {
            show_parts(file, output);
        }
    }
    show_stars();
    show("\n");
}
