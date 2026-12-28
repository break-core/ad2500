// text.c
// Reads characters and words of the source, and works with file names

#include "assembler.h"

char to_upper(char letter)
{
    return letter >= 'a' && letter <= 'z' ? (char)(letter - 'a' + 'A') : letter;
}

bool is_letter(char letter)
{
    letter = to_upper(letter);
    return letter >= 'A' && letter <= 'Z';
}

bool is_blank(char letter)
{
    return letter == ' ' || letter == '\t';
}

// A comment ends a word too
bool ends_word(char letter)
{
    return is_blank(letter) || letter == ';' || letter == '\n' || letter == 0;
}

// The same for lists of names
bool ends_name(char letter)
{
    return ends_word(letter) || letter == ',' || letter == '*';
}

void skip_blanks(void)
{
    while (is_blank(*cursor)) {
        cursor++;
    }
}

// Blanks inside of operands only work with SPACES ON
void skip_allowed_blanks(void)
{
    if (options.allows_blanks) {
        skip_blanks();
    }
}

void skip_comma(void)
{
    skip_allowed_blanks();
    if (*cursor == ',') {
        cursor++;
    } else {
        report(SYNTAX_ERROR);
    }
    skip_allowed_blanks();
}

void skip_line(void)
{
    cursor += strcspn(cursor, "\n");
}

// Reads a name from a list, and only keeps what fits
void read_word_text(char *word, int size)
{
    int i = 0;

    skip_blanks();
    for (; !ends_name(*cursor); cursor++) {
        if (i != size - 1) {
            word[i++] = *cursor;
        }
    }
    word[i] = 0;
}

// Returns the part of a path behind the folders
char *file_part(char *path)
{
    char *name = path;

    for (; *path != 0; path++) {
        if (*path == '\\' || *path == '/' || *path == ':') {
            name = path + 1;
        }
    }
    return name;
}

// Adds an extension to a file name that has none
void add_extension(char *path, const char *extension)
{
    size_t size = strlen(path);

    if (strchr(file_part(path), '.') == NULL) {
        snprintf(path + size, PATH_SIZE - size, ".%s", extension);
    }
}
