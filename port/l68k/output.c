// output.c
// Takes the finished code and puts it where the output format needs it
//
// The hex formats write it right away
// An executable needs its sections in the order of their addresses, so they wait until the end

#include "linker.h"

struct buffer output_file;

static const struct section *section; // The code goes into this one
static bool has_no_code;              // The section only counts addresses

static bool has_entry;
static uint16_t entry_segment;
static uint64_t entry_address;

static struct output *get_output(void)
{
    return &outputs[section->output];
}

void start_file(void)
{
    section = get_section(current_file, 0);
    has_no_code = false;
    start_map_file();
}

void enter_section(struct section *next)
{
    section = next;
    has_no_code = next->no_code;
}

void put_code(int value)
{
    if (options.format == EXECUTABLE) {
        if (!has_no_code) {
            add_byte(&get_output()->code, value);
            get_output()->address++;
        }
    } else if (has_no_code) {
        hex_address++;
    } else {
        add_hex_byte(value);
    }
}

// An executable has everything in it, so this fills the space up to the new address
static void fill_to(uint64_t address)
{
    struct output *output = get_output();

    if (address - output->address > INT64_MAX) {
        printf("\n\nDescending Addresses Detected in File : %s", files[current_file].name);
        printf("\nLink Terminated\n\n");
        stop();
    }
    if (!has_no_code) {
        add_fill(&output->code, options.fill, address - output->address);
        output->address = address;
    }
}

void go_to_address(uint16_t segment, uint64_t address)
{
    if (options.format == EXECUTABLE) {
        fill_to(address);
        return;
    }
    end_map_part(hex_address);
    add_map_part(section, segment, address);
    if (has_no_code) {
        hex_segment = segment;
        hex_address = address;
    } else {
        start_hex_part(segment, address);
    }
}

void put_title(const struct buffer *title)
{
    if (!has_no_code) {
        add_hex_title(title);
    }
}

void set_entry(uint16_t segment, uint64_t address)
{
    has_entry = true;
    entry_segment = segment;
    entry_address = address;
}

// BUG: for an executable the segment is a part of the address
void get_current_address(uint16_t *segment, uint64_t *address)
{
    if (options.format == EXECUTABLE) {
        *address = get_output()->address;
        *segment = (uint16_t)*address;
    } else {
        *address = hex_address;
        *segment = hex_segment;
    }
}

void end_file(void)
{
    if (options.format != EXECUTABLE) {
        end_hex_line();
        end_map_part(hex_address);
    }
}

// Finds the section with the lowest address that still has code to write
static struct output *find_lowest(void)
{
    struct output *lowest = NULL;

    for (int i = 0; i != output_count; i++) {
        struct output *output = &outputs[i];

        if (output->code.size == 0) {
            continue;
        }
        if (lowest == NULL || output->segment < lowest->segment ||
            (output->segment == lowest->segment && output->start <= lowest->start)) {
            lowest = output;
        }
    }
    return lowest;
}

// Writes the sections one after the other and fills the gaps between them
static void join_sections(void)
{
    struct output *output;
    uint64_t end = 0;
    bool is_first = true;

    while ((output = find_lowest()) != NULL) {
        uint32_t gap = is_first ? 0 : (uint32_t)(output->start - end);

        if (gap > INT32_MAX) {
            printf("\nOverlapping Addresses.  Link Terminated\n");
            error_count++;
            return;
        }
        add_fill(&output_file, options.fill, gap);
        add_bytes(&output_file, output->code.data, output->code.size);
        end = output->start + output->code.size;
        output->code.size = 0;
        is_first = false;
    }
}

void finish_output(void)
{
    if (options.format == EXECUTABLE) {
        join_sections();
    } else {
        finish_hex(has_entry, entry_segment, entry_address);
    }
}
