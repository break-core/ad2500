// listing.c
// Shows the listing on the terminal, the printer and in a file

#include "assembler.h"

#define CODE_COLUMNS 20
#define WRAP_COLUMN 40 // Where the rest of a long line starts

struct listing listing = {.width = 132, .page_size = 62};
struct buffer listing_text;
struct buffer last_line;

static FILE *listing_file;
static struct buffer saved_listing; // Goes into the file at the end
static FILE *printer;

// Puts the listing next to the object file, or into the folder that the user wants
void name_listing(void)
{
    const char *name = file_part(object_name);
    char *end;

    if (listing.folder[0] != 0) {
        const char *last = listing.folder + strlen(listing.folder) - 1;
        const char *separator = strchr("\\/:", *last) != NULL ? "" : "\\";

        if (strlen(listing.folder) + strlen(name) > PATH_SIZE - 6) {
            stop_with("Can't Create Disk Listing File\n");
        }
        strcpy(listing.file_name, listing.folder);
        strcat(listing.file_name, separator);
        strcat(listing.file_name, name);
    } else {
        strcpy(listing.file_name, object_name);
    }
    end = strchr(file_part(listing.file_name), '.');
    if (end != NULL) {
        *end = 0;
    }
    add_extension(listing.file_name, "lst");
}

void open_listing(void)
{
    if (listing.has_file) {
        return;
    }
    listing_file = fopen(listing.file_name, "wb");
    if (listing_file == NULL) {
        stop_with("Can't Create Disk Listing File\n");
    }
    listing.has_file = true;
}

void save_listing(void)
{
    if (listing.has_file) {
        if (saved_listing.size != 0) {
            fwrite(saved_listing.data, 1, saved_listing.size, listing_file);
        }
        if (ferror(listing_file) | fclose(listing_file)) {
            listing.has_file = false;
            stop_with("\nSystem Error.  Disk May Be Full\n\n");
        }
        listing.has_file = false;
    }
}

void delete_listing(void)
{
    if (listing.has_file) {
        fclose(listing_file);
        remove(listing.file_name);
        listing.has_file = false;
    }
}

// The linker changes addresses at these places in the file
uint32_t listing_position(void)
{
    return (uint32_t)(saved_listing.size + listing_text.size);
}

static void print_byte(int byte)
{
    if (printer == NULL) {
        printer = open_printer();
        if (printer == NULL) {
            stop_with("Can't Open the Printer\n");
        }
    }
    putc(byte, printer);
}

static int columns_to_tab(int column)
{
    return 8 - column % 8;
}

static void show_on_terminal(const char *text, size_t size)
{
    int column = 0;
    char last = '\n';

    for (size_t i = 0; i != size; i++) {
        if (text[i] == '\t') {
            // Two in a row get a blank between them
            int count = last == '\t' ? 1 + columns_to_tab(column + 1) : columns_to_tab(column);

            printf("%*s", count, "");
            column += count;
            last = '\t';
            continue;
        }
        if (text[i] == '\f') {
            putchar('\n'); // Only printers know what a page is
        } else {
            putchar(text[i]);
            column = text[i] == '\n' ? 0 : column + 1;
            last = text[i];
        }
        if (column >= listing.width) {
            printf("\n%*s", WRAP_COLUMN, "");
            column = WRAP_COLUMN;
        }
    }
}

static void write_bytes(int targets, const char *text)
{
    for (; *text != 0; text++) {
        if ((targets & TO_PRINTER) != 0) {
            print_byte(*text);
        }
        if ((targets & TO_DISK) != 0) {
            add_byte(&saved_listing, *text);
        }
    }
}

static void write_byte(int targets, char byte)
{
    char text[] = {byte, 0};

    write_bytes(targets, text);
}

static void show_on_paper(int targets, const char *text, size_t size)
{
    int column = 0;
    char last = '\n';

    for (size_t i = 0; i != size; i++) {
        if (text[i] == '\t') {
            int count = last == '\t' ? 1 + columns_to_tab(column + 1) : columns_to_tab(column);

            for (int blank = 0; blank != count; blank++) {
                write_byte(targets & TO_PRINTER, ' ');
            }
            write_byte(targets & TO_DISK, '\t');
            column += count;
        } else if (text[i] == '\n') {
            write_bytes(targets, "\r\n");
            column = 0;
            listing.lines++;
        } else {
            write_byte(targets, text[i]);
            column++;
        }
        last = text[i];
        if (column >= listing.width) {
            write_bytes(targets, "\r\n");
            listing.lines++;
            for (column = 0; column != WRAP_COLUMN; column++) {
                write_byte(targets, ' ');
            }
        }
    }
}

// Sends the text everywhere it belongs, and starts with an empty one
void show_text(void)
{
    const char *text = (const char *)listing_text.data;
    int targets = listing.targets;
    int files = TO_PRINTER | TO_DISK;
    bool is_partial = listing.mode == ERROR_LISTING || listing.mode == SWITCHED_LISTING;

    // Errors always show up
    if ((targets & TO_TERMINAL) != 0 || line.error != NULL) {
        show_on_terminal(text, listing_text.size);
    }
    if (((targets & files) != 0 && (pass == 2 || listing.shows_pass_1)) ||
        (is_partial && (listing.chosen_targets & files) != 0 && pass == 2)) {
        if (line.error != NULL) {
            targets |= listing.chosen_targets;
        }
        show_on_paper(targets & files, text, listing_text.size);
    }
    listing_text.size = 0;
}

void add_hex(int byte)
{
    char digits[4];

    snprintf(digits, sizeof digits, "%02X", (unsigned)byte & 0xFF);
    add_text(&listing_text, digits);
}

static void add_error(void)
{
    add_text(&listing_text, "        ***** ");
    add_text(&listing_text, line.error);
    add_text(&listing_text, " *****\n");
}

// Shows an error that doesn't belong to a line
// BUG: this also shows the last line again
void show_error(void)
{
    add_bytes(&listing_text, last_line.data, last_line.size);
    add_error();
    show_text();
}

// Starts a new page when this one is full
void start_page(void)
{
    char number[32];
    size_t start;
    int blanks;

    check_keys();
    if (listing.targets == 0 || listing.lines < listing.page_size) {
        return;
    }
    if (listing.page > 1) {
        add_byte(&listing_text, '\f');
    }
    add_fill(&listing_text, '\n', listing.top_margin);
    listing.lines = 0;
    start = listing_text.size;
    add_text(&listing_text, "  ");
    add_text(&listing_text, date_text);
    blanks = listing.width - 11 - (int)(listing_text.size - start);
    add_fill(&listing_text, ' ', blanks > 0 ? (uint64_t)blanks : 0);
    snprintf(number, sizeof number, "Page %4d\n\n", listing.page);
    add_text(&listing_text, number);
    add_text(&listing_text, listing.title);
    add_byte(&listing_text, '\n');
    add_text(&listing_text, listing.subtitle);
    add_text(&listing_text, "\n\n");
    listing.page++;
    show_text();
}

static void add_number_text(const struct number *number)
{
    for (int i = 3; i >= 0; i--) {
        add_hex(number->bytes[i]);
    }
}

// The linker has to know where every address is, so what is in front of it gets written now
static void mark_position(int kind)
{
    add_byte(&records_after, kind);
    add_position(&records_after, listing_position());
}

static void add_address(void)
{
    const struct number *address = line.has_old_address ? &line.old_address : &section->location;

    if (line.hides_address) {
        add_fill(&listing_text, ' ', 11);
        return;
    }
    if (options.has_link_listing) {
        show_text();
        mark_position(line.moves_address ? 0x11 : 0x0C);
        if (line.moves_address) {
            add_byte(&records_after, section->number);
            add_bytes(&records_after, address->bytes, 4);
        }
    }
    add_number_text(address);
    add_text(&listing_text, "   ");
}

static void add_code_byte(int at)
{
    if (options.has_link_listing && code.is_patched[at]) {
        mark_position(0x0B);
        add_byte(&records_after, at);
    }
    add_hex(code.bytes[at]);
}

// Shows as much code as fits, and returns where the next line goes on
static int add_code(int at)
{
    int size = line.format == AS_BYTES ? 6 : 8;

    for (int i = 0; i != size && at != code.size; i++) {
        add_code_byte(at++);
        if (line.format == AS_BYTES || i % 2 != 0) {
            add_byte(&listing_text, ' ');
        }
    }
    return at;
}

static void add_equate(void)
{
    if (options.has_link_listing && operands[1].is_relative) {
        mark_position(0x0E);
        add_byte(&records_after, operands[1].section);
        add_bytes(&records_after, shown_value.bytes, 4);
    }
    add_hex(shown_value.bytes[3]);
    add_hex(shown_value.bytes[2]);
    add_byte(&listing_text, ' ');
    add_hex(shown_value.bytes[1]);
    add_hex(shown_value.bytes[0]);
}

// Shows the code that didn't fit next to the source
static void list_more_code(int at)
{
    struct number shown = number_from((uint32_t)at);

    while (at != code.size) {
        int start = at;

        start_page();
        add_fill(&listing_text, ' ', 8);
        line.hides_address = line.hides_address || options.has_link_listing;
        add_number(&section->location, &shown);
        add_address();
        subtract_number(&section->location, &shown);
        if (options.has_link_listing) {
            show_text();
        }
        at = add_code(at);
        add_to_number(&shown, (uint32_t)(at - start));
        add_byte(&listing_text, '\n');
        show_text();
    }
}

// Shows the line with its code
void list_line(void)
{
    char number[16];
    size_t start;
    int at = 0;

    snprintf(number, sizeof number, "%5u  ", (unsigned)line_number);
    add_text(&listing_text, number);
    add_address();
    if (line.is_conditional) {
        add_byte(&listing_text, '[');
        add_hex(conditionals.level);
        add_byte(&listing_text, ']');
        add_fill(&listing_text, ' ', CODE_COLUMNS - 4);
    }
    if (options.has_link_listing) {
        show_text();
    }
    start = listing_text.size;
    if (line.format == AS_VALUE) {
        add_equate();
    } else {
        at = add_code(0);
    }
    if (!line.is_conditional) {
        add_fill(&listing_text, ' ', CODE_COLUMNS - (listing_text.size - start));
    }
    add_byte(&listing_text, '\t');
    add_bytes(&listing_text, source_line, strcspn(source_line, "\n") + 1);
    if (line.error != NULL) {
        add_error();
    }
    if (line.is_fatal) {
        listing.targets = TO_TERMINAL;
    }
    add_bytes(&last_line, listing_text.data, listing_text.size);
    show_text();
    if (line.format != AS_BYTES || options.lists_all_bytes) {
        list_more_code(at);
    }
}
