// answers.c
// Gets the answers from the keyboard, a command file or the command line

#include "linker.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#define END_OF_FILE 0x1A // Ctrl Z, DOS ends text files with it

static enum { KEYBOARD, COMMAND_FILE, ARGUMENTS } source;
static char **arguments;    // The next one, for ARGUMENTS
static const char *command; // The next letter, for COMMAND_FILE

static bool is_option(const char *argument, char letter)
{
    return argument != NULL && argument[0] == '-' && toupper((unsigned char)argument[1]) == letter;
}

// Reads all of a command file, it stays in memory until the end
static void open_command_file(const char *name)
{
    static struct buffer text;
    char path[PATH_SIZE];
    FILE *file;
    int letter;

    snprintf(path, sizeof path - 4, "%s", name);
    add_extension(path, "lnk");
    file = fopen(path, "rb");
    if (file == NULL) {
        printf("Can't Find Linker Data File : %s\n", path);
        stop();
    }
    while ((letter = fgetc(file)) != EOF && letter != END_OF_FILE && letter != 0) {
        add_byte(&text, letter);
    }
    add_byte(&text, 0);
    fclose(file);
    command = (const char *)text.data;
}

// -Q is quiet, -C takes the answers from the command line
// Otherwise the argument is the name of a command file
void open_answers(int argc, char **argv)
{
    if (argc <= 1) {
        return;
    }
    arguments = argv + 1;
    if (is_option(*arguments, 'Q')) {
        options.is_quiet = true;
        arguments++;
    }
    if (is_option(*arguments, 'C')) {
        source = ARGUMENTS;
        arguments++;
    } else {
        source = COMMAND_FILE;
        open_command_file(*arguments != NULL ? *arguments : "");
    }
}

bool answers_from_arguments(void)
{
    return source == ARGUMENTS;
}

// Only a user can give a better answer
bool can_ask_again(void)
{
    return source == KEYBOARD;
}

bool more_answers(void)
{
    switch (source) {
    case ARGUMENTS:
        return *arguments != NULL && **arguments != '-';
    case COMMAND_FILE:
        return *command != 0;
    default:
        return true;
    }
}

void prompt(const char *format, ...)
{
    va_list values;

    if (source == ARGUMENTS || options.is_quiet) {
        return;
    }
    va_start(values, format);
    vprintf(format, values);
    va_end(values);
    fflush(stdout);
}

static bool ends_line(char letter)
{
    return letter == '\r' || letter == '\n' || letter == 0;
}

static void skip_line_end(void)
{
    if (*command == '\r') {
        command++;
    }
    if (*command == '\n') {
        command++;
    }
}

static void read_command(char *line)
{
    int size = 0;

    // Lines that start with * are comments
    while (*command == '*') {
        while (!ends_line(*command)) {
            command++;
        }
        skip_line_end();
    }
    if (*command == '_') {
        command++;
    }
    for (; !ends_line(*command); command++) {
        if (size != LINE_SIZE - 1) {
            line[size++] = *command;
        }
    }
    line[size] = 0;
    skip_line_end();
    if (!options.is_quiet) {
        printf("%s\n", line);
    }
}

// Blanks don't count here
static void read_keyboard(char *line)
{
    int size = 0;
    int letter;

    while ((letter = getchar()) != '\n') {
        if (letter == EOF) {
            exit(1); // Nobody is there to answer
        }
        if (letter != ' ' && letter != '\t' && letter != '\r' && size != LINE_SIZE - 1) {
            line[size++] = (char)letter;
        }
    }
    line[size] = 0;
}

void read_answer(char *line)
{
    switch (source) {
    case ARGUMENTS:
        line[0] = 0;
        if (more_answers()) {
            snprintf(line, LINE_SIZE, "%s", *arguments++);
        }
        break;
    case COMMAND_FILE:
        read_command(line);
        break;
    default:
        read_keyboard(line);
        break;
    }
}

// Reads the next argument if it has one of these letters behind its -
// The answer is what comes after the letter
// Without letters it takes any argument with a -
void read_argument(char *line, const char *letters)
{
    const char *argument = *arguments;

    line[0] = 0;
    if (argument == NULL || argument[0] != '-') {
        return;
    }
    if (letters == NULL) {
        argument += 1;
    } else if (argument[1] != 0 && strchr(letters, argument[1]) != NULL) {
        argument += 2;
    } else {
        return;
    }
    snprintf(line, LINE_SIZE, "%s", argument);
    arguments++;
}
