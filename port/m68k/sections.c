// sections.c
// Sections, and where we are in them

#include "assembler.h"

#define MAX_SECTIONS 256
#define MAX_NESTED_SECTIONS 1000

struct section sections[MAX_SECTIONS];
struct section *section = sections;
int section_count;

// The sections that ENDS goes back to
static int nested[MAX_NESTED_SECTIONS];
static int nested_count;

static const struct {
    const char *name;
    uint8_t type;
} standard_sections[] = {
    {"CODE", 0},
    {"DATA", 0},
    {"LOW32K", IN_LOW_32K},
    {"HIGH32K", IN_HIGH_32K},
};

#define STANDARD_COUNT ((int)(sizeof standard_sections / sizeof *standard_sections))

// Every source has these, and their names are symbols
void create_sections(void)
{
    strcpy(source_line, "\n");
    cursor = source_line;
    for (int i = 0; i != STANDARD_COUNT; i++) {
        struct symbol *symbol = add_symbol(standard_sections[i].name);

        symbol->value = number_from(0);
        if (pass == 1) {
            symbol->flags |= IS_SECTION;
            symbol->section = (uint8_t)i;
        }
    }
}

// Goes back to the start of the CODE section
void reset_sections(void)
{
    for (int i = 0; i != STANDARD_COUNT; i++) {
        sections[i] = (struct section){.number = i, .type = standard_sections[i].type};
        strcpy(sections[i].name, standard_sections[i].name);
    }
    section_count = STANDARD_COUNT;
    section = sections;
    nested[0] = 0;
    nested_count = 1;
}

static void remember_section(void)
{
    if (nested_count == MAX_NESTED_SECTIONS) {
        // Nobody will miss the oldest one
        nested_count--;
        memmove(nested, nested + 1, (size_t)nested_count * sizeof *nested);
    }
    nested[nested_count++] = section->number;
}

static bool ends_operands(void)
{
    return *cursor == ';' || *cursor == '*' || *cursor == '\n';
}

static void read_start(struct section *new_section)
{
    read_expression();
    refuse_external(1);
    new_section->start = value;
}

// Reads one word behind SECTION
// Returns false for anything else, which has to be the end of the line
static bool read_modifier(struct section *new_section)
{
    char word[NAME_SIZE];

    read_word_text(word, sizeof word);
    for (int i = 0; word[i] != 0; i++) {
        word[i] = to_upper(word[i]);
    }
    if (strcmp(word, "LOW32K") == 0) {
        new_section->type = IN_LOW_32K;
    } else if (strcmp(word, "HIGH32K") == 0) {
        new_section->type = IN_HIGH_32K;
    } else if (strcmp(word, "STACKED") == 0) {
        new_section->flags |= SECTION_HAS_ADDRESS;
    } else if (strcmp(word, "REF_ONLY") == 0) {
        new_section->flags |= SECTION_IS_REFERENCE | SECTION_HAS_ADDRESS;
    } else if (strcmp(word, "INDIRECT") == 0) {
        skip_blanks();
        if (*cursor != ',' && !ends_operands()) {
            read_start(new_section);
            new_section->flags |= SECTION_IS_OFFSET;
        }
        new_section->flags |= SECTION_IS_INDIRECT | SECTION_HAS_ADDRESS;
    } else if (strcmp(word, "OFFSET") == 0) {
        skip_blanks();
        read_start(new_section);
        new_section->flags |= SECTION_IS_OFFSET | SECTION_HAS_ADDRESS;
    } else {
        return false;
    }
    return true;
}

static struct section *create_section(const char *name)
{
    struct section *new_section = &sections[section_count];

    if (section_count == MAX_SECTIONS) {
        printf("Maximum Section Count (%d) Exceeded. Assembly Terminated\n", MAX_SECTIONS);
        stop();
    }
    *new_section = (struct section){.number = section_count};
    strcpy(new_section->name, name);
    section_count++;
    while (read_modifier(new_section)) {
        skip_blanks();
        if (*cursor != ',') {
            break;
        }
        cursor++;
    }
    if (!ends_operands()) {
        report(ILLEGAL_ARGUMENT);
    }
    return new_section;
}

static struct section *find_section(const char *name)
{
    for (int i = 0; i != section_count; i++) {
        if (strcmp(sections[i].name, name) == 0) {
            return &sections[i];
        }
    }
    return create_section(name);
}

static void enter_section(struct symbol *symbol)
{
    section = find_section(symbol->name);
    add_byte(&records_before, 4);
    add_byte(&records_before, section->number);
    add_location_record(&section->location);
    if (options.has_link_listing) {
        line.hides_address = true;
    }
    symbol->value = section->start;
    symbol->flags |= IS_SECTION;
    if (line.label != NULL) {
        line.label->section = (uint8_t)section->number;
        line.label->value = section->start;
        line.label->flags |= IS_SECTION;
    }
}

// Goes on in the section that has this symbol, or makes a new one
void select_section(struct symbol *symbol)
{
    remember_section();
    enter_section(symbol);
}

// SECTION
void set_section(void)
{
    if (line.label == NULL) {
        report(MISSING_LABEL);
    } else {
        select_section(line.label);
    }
}

// ENDS
void end_section(void)
{
    struct symbol *symbol;

    line.hides_address = true;
    if (nested_count == 0) {
        report("NESTED SECTION UNBALANCE");
        return;
    }
    symbol = find_symbol(sections[nested[--nested_count]].name);
    if (symbol != NULL) {
        enter_section(symbol);
    }
}

void move_location(const struct number *count)
{
    add_number(&section->location, count);
    add_number(&section->size, count);
}

static void skip_bytes(int count)
{
    struct number number = number_from((uint32_t)count);

    add_text(&listing_text, "        ^\n");
    for (int i = 0; i != count; i++) {
        emit(0);
    }
    if (pass == 2) {
        write_record();
    }
    code.size = 0;
    move_location(&number);
    section->is_used = true;
    add_number(&location_symbol->value, &number);
    if (pass == 1 && line.label != NULL && line.label != location_symbol) {
        add_number(&line.label->value, &number);
        line.label->was_aligned = true;
    }
}

// Moves on to a multiple of size, together with the label of the line
void align_location(int size)
{
    int rest = section->location.bytes[0] % size;

    if (rest != 0) {
        skip_bytes(size - rest);
    }
}

// All of the ALIGN directives do the same on the 68000
void align_section(void)
{
    if (section->location.bytes[0] % 2 != 0) {
        if (line.label != NULL) {
            report(LABEL_NOT_ALLOWED);
            line.label = NULL;
        }
        skip_bytes(1);
    }
}

// The linker wants an even number of bytes
void pad_sections(void)
{
    struct number one = number_from(1);

    for (int i = 0; i != section_count; i++) {
        section = &sections[i];
        if (section->location.bytes[0] % 2 != 0) {
            add_byte(&records_before, 4);
            add_byte(&records_before, i);
            add_location_record(&section->location);
            code.size = 0;
            emit(0);
            move_location(&one);
            write_record();
            code.size = 0;
        }
    }
}

// ORG
void set_origin(void)
{
    struct number distance;
    struct symbol *symbol;

    line.moves_address = true;
    if ((section->flags & SECTION_IS_OFFSET) != 0) {
        report("ORG'S CANNOT BE USED ALONG WITH SECTION OFFSET MODIFIERS");
    }
    if ((section->flags & SECTION_IS_INDIRECT) != 0) {
        report("ORG'S CANNOT BE USED ALONG WITH SECTION INDIRECT MODIFIERS");
    }
    if (line.label != NULL) {
        report(LABEL_NOT_ALLOWED);
    }
    read_expression();
    refuse_external(1);
    if (section->is_used) {
        distance = value;
        subtract_number(&distance, &section->location);
        add_number(&section->size, &distance);
    } else {
        section->start = value;
    }
    section->location = value;
    add_location_record(&section->location);
    symbol = find_symbol(section->name);
    if (symbol != NULL) {
        symbol->value = section->start;
    }
}

// EXTERNAL
void declare_externals(void)
{
    char name[NAME_SIZE + 2];
    char range[NAME_SIZE + 2];

    line.hides_address = true;
    line.is_external_list = true;
    for (;;) {
        struct symbol *symbol;
        uint8_t type = 0;

        read_word_text(name, sizeof name);
        for (int i = 0; i != sizeof range; i++) {
            range[i] = to_upper(name[i]);
        }
        if (strcmp(range, "LOW32K") == 0) {
            type = IN_LOW_32K;
        } else if (strcmp(range, "HIGH32K") == 0) {
            type = IN_HIGH_32K;
        }
        if (type != 0) {
            read_word_text(name, sizeof name);
        }
        symbol = add_symbol(name);
        if (pass == 1 && symbol != NULL) {
            symbol->type |= type;
            add_external(symbol);
        }
        skip_blanks();
        if (*cursor != ',') {
            break;
        }
        cursor++;
    }
}
