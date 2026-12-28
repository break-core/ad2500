// layout.c
// Gives every section its address

#include "linker.h"

#include <string.h>

struct output outputs[MAX_OUTPUTS];
int output_count;

// Where the next section goes when it doesn't have an address of its own
static uint64_t next_address;
static uint16_t next_segment;

// The same for sections that run at another address than the one they are stored at
static uint64_t next_start;
static uint16_t next_start_segment;

// Places a section at its own address
static void place_at_address(struct section *section)
{
    section->start = section->address;
    section->start_segment = section->address_segment;
    section->address += section->offset;
    section->address_segment += section->offset_segment;
}

// Places a section behind the one before it
static void place_behind(struct section *section, bool is_separate)
{
    section->start = is_separate ? next_start : next_address;
    section->start_segment = is_separate ? next_start_segment : next_segment;
    if (is_separate) {
        next_start += section->size;
    }
    section->address = next_address + section->offset;
    section->address_segment = next_segment + section->offset_segment;
}

// Places a section that has an address or follows another one
// Returns false for all others, those are empty
static bool place_section(struct section *section, bool is_separate)
{
    if (section->has_address && (section->placing & SEPARATE) == 0) {
        place_at_address(section);
    } else if (section->placing != 0) {
        place_behind(section, is_separate);
    } else {
        return false;
    }
    section->output = output_count - 1;
    next_address = section->address + section->size;
    next_segment = section->address_segment;
    return true;
}

// Places the sections with the same name in the files after this one
static void place_others(const struct section *first, int file)
{
    bool is_separate = (first->placing & SEPARATE) != 0;

    for (file++; file != file_count; file++) {
        struct input_file *input = &files[file];

        for (int i = 0; i != input->section_count; i++) {
            struct section *section = &input->sections[i];

            if (section->is_placed || strcmp(section->name, first->name) != 0) {
                continue;
            }
            if (first->no_code && ((section->placing & SKIPPED) != 0 || input->library >= 0)) {
                section->no_code = true;
            }
            place_section(section, is_separate);
            section->is_placed = true;
            break;
        }
    }
}

static void add_output(struct section *section)
{
    struct output *output;

    if (output_count == MAX_OUTPUTS) {
        printf("\nMaximum Number of Different Sections (%d) Exceeded.  Link Terminated.\n\n",
               MAX_OUTPUTS);
        stop();
    }
    output = &outputs[output_count++];
    if (section->has_address && (section->placing & SEPARATE) != 0) {
        next_start = section->address;
        next_start_segment = section->address_segment;
    }
    place_section(section, (section->placing & SEPARATE) != 0);
    section->starts_output = true;
    output->segment = section->address_segment;
    output->start = section->address;
    output->address = section->address;
}

// Sections of the same name end up behind each other
void place_sections(void)
{
    for (int file = 0; file != file_count; file++) {
        for (int i = 0; i != files[file].section_count; i++) {
            struct section *section = &files[file].sections[i];

            if (section->is_placed) {
                continue;
            }
            section->is_placed = true;
            if (section->has_address || section->placing != 0) {
                add_output(section);
                place_others(section, file);
            }
        }
    }
}
