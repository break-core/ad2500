// terminal.c
// Reads answers, and the keys that work while we assemble

#include "assembler.h"

#define ESCAPE 0x1B

// Reads a line without its blanks
void read_answer(char *answer)
{
    int size = 0;
    int letter;

    fflush(stdout);
    while ((letter = getchar()) != '\n') {
        if (letter == EOF || letter == 0x1A) {
            stop();
        }
        if (!is_blank((char)letter) && letter != '\r' && size != LINE_SIZE - 1) {
            answer[size++] = (char)letter;
        }
    }
    answer[size] = 0;
}

void show_help(void)
{
    if (!options.is_quiet) {
        printf("\n                         ***** Active Commands *****\n\n"
               "                           Ctrl S = Stop Output\n"
               "                           Ctrl Q = Start Output\n"
               "                           Esc  C = Stop Assembly\n"
               "                           Esc  T = Terminal Output\n"
               "                           Esc  P = Printer Output\n"
               "                           Esc  D = Disk Output\n"
               "                           Esc  M = Multiple Output\n"
               "                           Esc  N = No Output\n\n");
    }
}

static void send_listing_to(int targets)
{
    if ((targets & TO_DISK) != 0) {
        open_listing();
    }
    listing.mode = targets == 0 ? NO_LISTING : WHOLE_LISTING;
    listing.targets = targets;
    listing.chosen_targets = targets;
    listing.shows_pass_1 = targets != 0;
}

static void ask_command(void)
{
    char answer[LINE_SIZE];

    printf("\n\nEnter Run Time Selection : ");
    read_answer(answer);
    printf("\n");
    switch (to_upper(answer[0])) {
    case 'C':
        delete_listing();
        stop_with("Assembly Terminated By Operator\n\n");
    case 'T':
        send_listing_to(TO_TERMINAL);
        break;
    case 'P':
        send_listing_to(TO_PRINTER);
        break;
    case 'D':
        send_listing_to(TO_DISK);
        show_help();
        break;
    case 'M':
        send_listing_to(TO_TERMINAL | TO_DISK);
        break;
    case 'N':
        send_listing_to(0);
        show_help();
        break;
    default:
        break;
    }
}

// Looks for the Esc key
void check_keys(void)
{
    // Asking for keys takes longer than a line without a listing
    if (listing.targets == 0 && line_number % 32 != 0) {
        return;
    }
    if (has_key() && read_key() == ESCAPE) {
        ask_command();
    }
}
