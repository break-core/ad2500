// options.c
// Reads the command line, or asks the user when there is none

#include "assembler.h"

struct options options = {
    .checks_longs = true,
    .checks_arguments = true,
    .local_mark = '?',
    .record_size = 16,
    .fill = 0xFF,
};

char source_name[PATH_SIZE];
char object_name[PATH_SIZE];
char packed_name[PATH_SIZE];
bool hides_modules;

static char **arguments;

// The arguments behind the options are answers for ASK
const char *next_argument(void)
{
    return *arguments == NULL ? NULL : *arguments++;
}

static void copy_path(char *path, const char *text)
{
    size_t size = strlen(text);

    if (size > PATH_SIZE - 5) { // There has to be room for an extension
        printf("File Name Too Long : %s\n", text);
        exit(1);
    }
    memcpy(path, text, size + 1);
}

// Reads the folder for the listing, like in -D,FOLDER
static void read_folder(const char *text)
{
    text += strcspn(text, ",");
    if (*text == ',') {
        copy_path(listing.folder, text + 1);
        listing.folder[strcspn(listing.folder, " ")] = 0;
    }
}

static void show_unknown_option(char letter)
{
    printf("Unknown Command Line Option : %c\n", letter);
}

// An X behind the destination asks for a cross reference
static void read_cross_reference(const char *text)
{
    if (to_upper(*text) == 'X') {
        options.has_cross_reference = true;
    } else if (*text != 0 && *text != ',') {
        show_unknown_option(to_upper(*text));
    }
}

static int read_target(char letter)
{
    switch (letter) {
    case 'T':
        return TO_TERMINAL;
    case 'P':
        return TO_PRINTER;
    case 'D':
        return TO_DISK;
    default:
        return 0;
    }
}

// Reads an option like -T, -DX or -ED,FOLDER without its dash
static void read_listing_option(const char *text)
{
    char letter = to_upper(*text);

    listing.targets = TO_TERMINAL;
    listing.mode = ERROR_LISTING;
    if (letter == 'N') {
        listing.targets = 0;
        listing.mode = NO_LISTING;
        return;
    }
    if (letter == 'E' || letter == 'L') {
        listing.mode = letter == 'L' ? SWITCHED_LISTING : ERROR_LISTING;
        text++;
    } else {
        listing.mode = read_target(letter) != 0 ? WHOLE_LISTING : ERROR_LISTING;
    }
    if (read_target(to_upper(*text)) == 0) {
        show_unknown_option(to_upper(*text));
        return;
    }
    listing.targets = read_target(to_upper(*text));
    if (listing.targets != TO_TERMINAL && listing.mode != ERROR_LISTING) {
        read_cross_reference(text + 1);
    }
    if (listing.targets == TO_DISK) {
        read_folder(text + 1);
    }
}

// Names the object file after the source
static void name_object(void)
{
    char *dot;

    copy_path(object_name, source_name);
    dot = strrchr(file_part(object_name), '.');
    if (dot != NULL) {
        *dot = 0;
    }
    add_extension(object_name, "obj");
}

static void read_arguments(char **argv)
{
    const char *argument;
    bool has_option = false;

    arguments = argv;
    argument = next_argument();
    if (argument != NULL && *argument == '-') {
        has_option = true;
        read_listing_option(argument + 1);
        argument = next_argument();
    }
    if (argument == NULL) {
        printf("No Input Filename\n");
        exit(1);
    }
    copy_path(source_name, argument);
    add_extension(source_name, "asm");
    if (!open_source()) {
        printf("Can't Find File : %s \n", source_name);
        exit(1);
    }

    if (*arguments == NULL || **arguments == '-') {
        name_object();
    } else {
        copy_path(object_name, next_argument());
        add_extension(object_name, "obj");
    }
    if (strcmp(source_name, object_name) == 0) {
        printf("Input and Output Filenames are Indentical\n");
        exit(1);
    }

    if (*arguments != NULL && **arguments == '-') {
        read_listing_option(next_argument() + 1);
    } else if (!has_option) {
        listing.mode = ERROR_LISTING;
        listing.targets = TO_TERMINAL;
        hides_modules = true;
    }
}

// Asks where a part of the listing should go
static int ask_target(const char *question)
{
    char answer[LINE_SIZE];

    for (;;) {
        int target;

        printf("%s", question);
        read_answer(answer);
        target = answer[0] == 0 ? TO_TERMINAL : read_target(to_upper(answer[0]));
        if (target == TO_DISK) {
            read_folder(answer);
        }
        if (target != 0) {
            return target;
        }
        printf("Illegal Listing Destination\n");
    }
}

static void ask_listing(void)
{
    char answer[LINE_SIZE];

    for (;;) {
        char letter;

        printf("Listing Destination  (N, T, D, E, L, P, <CR> = N) : ");
        read_answer(answer);
        letter = to_upper(answer[0]);
        if (letter == 0 || letter == 'N') {
            listing.mode = NO_LISTING;
            listing.targets = 0;
            return;
        }
        if (letter == 'E') {
            listing.mode = ERROR_LISTING;
            listing.targets = ask_target("Error Only Listing Destination  (T, D, P, <CR> = T) : ");
            return;
        }
        if (letter == 'L') {
            listing.mode = SWITCHED_LISTING;
            listing.targets = ask_target("LIST ON/OFF Listing Destination  (T, D, P, <CR> = T) : ");
            return;
        }
        listing.mode = WHOLE_LISTING;
        listing.targets = read_target(letter);
        if (listing.targets == TO_DISK) {
            read_folder(answer);
        }
        if (listing.targets != 0) {
            return;
        }
        printf("Illegal Listing Destination\n");
    }
}

static void ask_cross_reference(void)
{
    char answer[LINE_SIZE];

    for (;;) {
        char letter;

        printf("Generate Cross Reference ? (Y/N  <CR> = No) : ");
        read_answer(answer);
        letter = to_upper(answer[0]);
        if (letter == 'Y' || letter == 'N' || letter == 0) {
            options.has_cross_reference = letter == 'Y';
            return;
        }
        printf("Illegal Response\n\n");
    }
}

static void ask_names(void)
{
    char answer[LINE_SIZE];

    for (;;) {
        printf("\nInput  Filename : ");
        read_answer(answer);
        copy_path(source_name, answer);
        add_extension(source_name, "asm");
        printf("Output Filename : ");
        read_answer(answer);
        if (answer[0] == 0) {
            name_object();
        } else {
            copy_path(object_name, answer);
            add_extension(object_name, "obj");
        }
        if (!open_source()) {
            printf("Can't Find File : %s \n", source_name);
        } else if (strcmp(source_name, object_name) == 0) {
            printf("Input and Output Filename are the Same\n");
        } else {
            return;
        }
    }
}

void read_options(int argc, char **argv)
{
    static char *no_arguments[] = {NULL};

    argv += argc != 0;
    if (argc > 1 && argv[0][0] == '-' && to_upper(argv[0][1]) == 'Q') {
        options.is_quiet = true;
        argv++;
    }
    if (!options.is_quiet) {
        printf("\n                   68000 Macro Assembler  -  Version 4.05a \n"
               "                Copyright (C) 1985 by 2500 A.D. Software, Inc.\n\n");
    }
    if (argc > 1) {
        read_arguments(argv);
    } else {
        arguments = no_arguments;
        ask_listing();
        if (listing.mode != ERROR_LISTING && (listing.targets & (TO_PRINTER | TO_DISK)) != 0) {
            ask_cross_reference();
        }
        ask_names();
    }
    listing.chosen_mode = listing.mode;
    listing.chosen_targets = listing.targets;
}
