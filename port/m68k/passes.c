// passes.c
// Goes over each module twice. Pass 1 finds the symbols, pass 2 writes the code.

#include "assembler.h"

int pass;

static int total_error_count; // Of all modules

// Where the program starts, from END
static struct {
    bool is_set;
    bool is_relative;
    int section;
    struct number value;
} entry;

// END
void set_entry(void)
{
    if (options.has_link_listing) {
        line.hides_address = true;
    }
    if (*cursor != '\n' && *cursor != ';' && *cursor != '*') {
        read_expression();
        entry.is_set = true;
        entry.value = value;
        refuse_external(1);
        entry.is_relative = operands[1].is_relative;
        entry.section = operands[1].section;
    }
    end_source();
}

static void write_entry(void)
{
    if (!entry.is_set) {
        return;
    }
    add_byte(&object, 6);
    add_fill(&object, 0, 2); // Segment
    add_bytes(&object, entry.value.bytes, NUMBER_SIZE);
    add_byte(&object, entry.is_relative ? 2 : 1);
    if (entry.is_relative) {
        add_byte(&object, entry.section);
    }
}

// Other settings stay as they are, even for the next module
static void reset_options(void)
{
    options.allows_blanks = false;
    options.allows_open_strings = false;
    options.has_control_names = true;
    options.is_absolute = false;
    options.aligns_data = true;
    options.macros_first = false;
    options.lists_conditionals = true;
    options.lists_macros = true;
    options.lists_all_bytes = true;
    options.radix = 0;
    options.and_mask = 0xFF;
    options.or_mask = 0;
}

static void start_pass(int number)
{
    pass = number;
    error_count = 0;
    entry.is_set = false;
    rewind_symbols();
    location_symbol->flags |= IN_SECTION;
    reset_options();
    reset_lines();
    reset_conditionals();
    reset_macros();
    reset_sections();
    create_sections();
    listing.title[0] = 0;
    listing.subtitle[0] = 0;
    listing.lines = 0;
}

static void run_pass_1(void)
{
    listing.targets = 0;
    listing.mode = listing.chosen_mode;
    listing.page = 1;
    memset(options.link_options, 0, sizeof options.link_options);
    clear_symbols();
    clear_macros();
    read_date();
    start_object();
    start_source();
    start_pass(1);
    assemble_lines();

    if (is_module_open) {
        stop_with(
            "\nMissing 'ENDMOD' directive detected at end of file.  Assembly Terminated.\n\n");
    }
    if (options.has_modules) {
        // What is behind the last module counts as one more, but nobody wants to see it
        if (!has_more_modules) {
            options.is_quiet = true;
            listing.mode = NO_LISTING;
        }
        if (hides_modules) {
            listing.chosen_mode = NO_LISTING;
            listing.mode = NO_LISTING;
        }
    }
    write_sections();
    if (options.has_link_listing) {
        add_byte(&records_after, 0x0A);
        add_bytes(&records_after, listing.file_name, strlen(listing.file_name) + 1);
        write_record();
    }
}

static void hide_from_terminal(void)
{
    if (options.is_quiet) {
        listing.targets &= ~TO_TERMINAL;
    }
}

static void add_heading_line(const char *label, const char *text)
{
    add_text(&listing_text, label);
    add_text(&listing_text, text);
    add_byte(&listing_text, '\n');
}

static void show_heading(void)
{
    listing.targets = listing.mode == NO_LISTING ? 0 : listing.chosen_targets & ~TO_TERMINAL;
    listing.lines = listing.page_size + 1;
    listing.page = 1;
    pass = 2;
    start_page();

    listing.targets = listing.chosen_targets | TO_TERMINAL;
    hide_from_terminal();
    add_text(&listing_text, "\n\n\n               2500 A.D. 68000 Macro Assembler - Version 4.05a\n"
                            "               -----------------------------------------------\n\n");
    add_heading_line("                       Input  Filename : ", source_name);
    add_heading_line("                       Output Filename : ",
                     options.has_modules ? packed_name : object_name);
    if (options.has_modules) {
        add_heading_line("                       Module Name     : ", module_name);
    }
    if (options.has_link_listing) {
        // The linker writes the name of its output here
        show_text();
        add_byte(&records_after, 0x0D);
        add_position(&records_after, listing_position());
        write_record();
        add_fill(&listing_text, ' ', 80);
        add_byte(&listing_text, '\n');
    }
    add_text(&listing_text, "\n\n");
    show_text();
    listing.targets = listing.mode == WHOLE_LISTING ? listing.chosen_targets : 0;
}

static void run_pass_2(void)
{
    show_heading();
    rewind_source();
    start_pass(2);
    listing.reference_columns = (listing.width - 55) / 7;
    listing.lines = listing.top_margin + (options.has_link_listing ? 16 : 15);
    assemble_lines();

    pad_sections();
    write_entry();
    if (options.has_link_listing && options.has_cross_reference) {
        add_byte(&object, 0x0F);
    }
    add_byte(&object, 0x7E);
    write_globals();
    finish_object(list_symbols());
}

static void show_summary(void)
{
    char text[128];

    listing.mode = WHOLE_LISTING;
    listing.targets |= TO_TERMINAL | (listing.chosen_targets & TO_PRINTER);
    if (listing.has_file) {
        listing.targets |= TO_DISK;
    }
    hide_from_terminal();
    if (listing.lines >= listing.page_size) {
        add_text(&listing_text, "\f\n\n");
        listing.page++;
    }
    snprintf(text, sizeof text,
             "\n\n\n           Lines Assembled :  %u             Assembly Errors :  %d\n\n\n",
             (unsigned)line_number, error_count);
    add_text(&listing_text, text);
    show_text();
    if (options.has_modules) {
        total_error_count += error_count;
        snprintf(text, sizeof text, "           Total Assembly Error Count :  %d\n\n\n",
                 total_error_count);
        add_text(&listing_text, text);
        show_text();
    }

    // With an even number of pages, the next listing starts on the front of a sheet
    add_byte(&listing_text, '\f');
    if ((listing.targets & (TO_PRINTER | TO_DISK)) != 0 && listing.page % 2 == 0) {
        add_byte(&listing_text, '\f');
    }
    show_text();
}

void assemble(void)
{
    create_object();
    name_listing();
    if ((listing.chosen_targets & TO_DISK) != 0) {
        open_listing();
    }
    strcpy(packed_name, object_name);
    *strrchr(packed_name, '.') = 0;
    add_extension(packed_name, "pak");

    show_help();
    for (;;) {
        run_pass_1();
        run_pass_2();
        show_summary();
        if (!has_more_modules) {
            break;
        }
        finish_module_object();
    }
    save_object();
    save_listing();
}
