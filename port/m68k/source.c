// source.c
// Reads the source file and its include files

#include "assembler.h"

struct source {
    struct buffer text;
    size_t at;
};

static struct source main_source;
static struct source include;
static bool is_including;
static bool has_ended; // Because of an END

static size_t line_at; // Start of the last line from the main source
static size_t module_at;
static size_t next_module_at;

bool is_module_open;
bool has_more_modules;
char module_name[NAME_SIZE + 1];

// Some code looks at the characters in front of the cursor
#define SPACE_BEFORE 8

static char line_space[SPACE_BEFORE + LINE_SIZE + 2];
char *const source_line = line_space + SPACE_BEFORE;

static FILE *open_text(const char *name)
{
    char path[PATH_SIZE];
    FILE *file = fopen(name, "rb");

    if (file != NULL) {
        return file;
    }
    // Sources from DOS have \ in their paths, and not every system knows them
    snprintf(path, sizeof path, "%s", name);
    for (int i = 0; path[i] != 0; i++) {
        if (path[i] == '\\') {
            path[i] = '/';
        }
    }
    return fopen(path, "rb");
}

static bool load_source(struct source *source, const char *name)
{
    char block[4096];
    size_t size;
    FILE *file = open_text(name);
    const uint8_t *end;

    if (file == NULL) {
        return false;
    }
    source->text.size = 0;
    source->at = 0;
    while ((size = fread(block, 1, sizeof block, file)) != 0) {
        add_bytes(&source->text, block, size);
    }
    fclose(file);
    // Old editors end a file with Ctrl Z
    end = source->text.size != 0 ? memchr(source->text.data, 0x1A, source->text.size) : NULL;
    if (end != NULL) {
        source->text.size = (size_t)(end - source->text.data);
    }
    // A 0 ends a line for the rest of the code, so damaged files can't have any
    for (size_t i = 0; i != source->text.size; i++) {
        if (source->text.data[i] == 0) {
            source->text.data[i] = ' ';
        }
    }
    if (source->text.size != 0) {
        add_byte(&source->text, '\n');
    }
    return true;
}

bool open_source(void)
{
    return load_source(&main_source, source_name);
}

// Returns false at the end of the file
static bool read_line(struct source *source)
{
    const char *text = (const char *)source->text.data + source->at;
    const char *end;
    size_t size;

    if (source->at == source->text.size) {
        return false;
    }
    end = memchr(text, '\n', source->text.size - source->at);
    size = (size_t)(end - text);
    source->at += size + 1;
    if (size != 0 && text[size - 1] == '\r') {
        size--;
    }
    if (size > LINE_SIZE - 1) {
        size = LINE_SIZE - 1;
        report("LINE TOO LONG");
    }
    memcpy(source_line, text, size);
    strcpy(source_line + size, "\n");
    return true;
}

// Copies the next line into source_line, returns false when there are none left
bool read_source_line(void)
{
    if (is_including) {
        if (has_ended || !read_line(&include)) {
            // The end of an include file counts as an empty line
            has_ended = false;
            is_including = false;
            strcpy(source_line, "\n");
        }
        return true;
    }
    line_at = main_source.at;
    return !has_ended && read_line(&main_source);
}

// Inside of an include file, END only ends that file
void end_source(void)
{
    has_ended = true;
}

static void go_to(size_t at)
{
    // The last line end is the one we added, it doesn't count when nothing else is left
    main_source.at = at + 1 == main_source.text.size ? at + 1 : at;
}

// Goes on with the next module, or starts with the first one
void start_source(void)
{
    go_to(next_module_at);
    is_module_open = false;
    has_more_modules = false;
    is_including = false;
    has_ended = false;
    memset(module_name, 0, sizeof module_name);
}

// Goes back for pass 2
void rewind_source(void)
{
    go_to(has_more_modules ? module_at : next_module_at);
    has_more_modules = false;
    is_including = false;
    has_ended = false;
}

// INCLUDE
void include_file(void)
{
    char name[PATH_SIZE];
    int i = 0;

    if (is_including) {
        report("ILLEGAL NESTED INCLUDE");
        return;
    }
    for (; !ends_word(*cursor); cursor++) {
        if (i != PATH_SIZE - 1) {
            name[i++] = *cursor;
        }
    }
    name[i] = 0;
    if (load_source(&include, name)) {
        is_including = true;
    } else {
        report("NON-EXISTENT INCLUDE FILE");
    }
}

static void end_with_error(const char *message)
{
    report(message);
    line.is_fatal = true;
}

// MODULE
void start_module(void)
{
    int i = 0;

    if (line.label != NULL) {
        report(LABEL_NOT_ALLOWED);
    }
    if (is_including) {
        end_with_error("'MODULE' CAN'T BE IN 'INCLUDE' FILE.  ASSEMBLY TERMINATED");
    }
    if (is_module_open) {
        end_with_error("MISSING 'ENDMOD' DIRECTIVE.  ASSEMBLY TERMINATED.");
    }
    line_number = 1;
    is_module_open = true;
    options.has_modules = true;
    has_more_modules = false;
    memset(module_name, 0, sizeof module_name);
    for (; !ends_word(*cursor); cursor++) {
        if (i != NAME_SIZE) {
            module_name[i++] = *cursor;
        }
    }
    module_at = line_at;
    // BUG: pass 2 starts at the end of the line before this one, so there's an extra empty line
    if (module_at != 0) {
        module_at--;
        if (module_at != 0 && main_source.text.data[module_at - 1] == '\r') {
            module_at--;
        }
    }
}

// ENDMOD
void end_module(void)
{
    if (is_including) {
        end_with_error("'ENDMOD' CAN'T BE IN 'INCLUDE' FILE.  ASSEMBLY TERMINATED");
    }
    if (!is_module_open) {
        end_with_error("MISSING 'MODULE' DIRECTIVE.  ASSEMBLY TERMINATED");
    }
    is_module_open = false;
    has_more_modules = true;
    has_ended = true;
    next_module_at = main_source.at;
}
