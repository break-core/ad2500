// main.c
// Start of the librarian

#include "librarian.h"

#include <string.h>
#include <time.h>

struct library library;
bool quitting;
char today[9];

// Adds an extension to a file name that has none
// It only knows / as a folder, so ..\name counts as a name with an extension
void add_extension(char *path, const char *extension)
{
    int end = (int)strlen(path);
    int i = end;

    while (path[i] != '.' && path[i] != '/' && i != 0) {
        i--;
    }
    if (path[i] != '.') {
        path[end] = '.';
        strcpy(path + end + 1, extension);
    }
}

// Shows a number from 0 to 99 as two digits
static void put_digits(char *text, int number)
{
    text[0] = (char)(number / 10 + '0');
    text[1] = (char)(number % 10 + '0');
}

// BUG: they put a 19 in front of every year, so 2026 becomes 1926
static void set_date(void)
{
    time_t now = time(NULL);
    const struct tm *date = localtime(&now);

    put_digits(today, date->tm_mon + 1);
    put_digits(today + 2, date->tm_mday);
    put_digits(today + 4, 19);
    put_digits(today + 6, date->tm_year % 100);
}

void set_library_path(const char *path)
{
    strncpy(library.path, path, PATH_SIZE - 5); // Leaves room for .lib
    library.path[PATH_SIZE - 5] = 0;
    add_extension(library.path, "lib");
}

// Opens the library from the command line, a new one gets its file when we save it
static void open_first(const char *path)
{
    int size = 0;

    set_library_path(path);
    while (library.path[size] != '.' && library.path[size] != 0) {
        size++;
    }
    memset(library.temporary, 0, PATH_SIZE);
    memcpy(library.temporary, library.path, size);
    add_extension(library.temporary, "tmp");

    redraw_later();
    if (file_exists(library.path)) {
        load_library();
    } else {
        library.is_new = true;
    }
    library.is_open = true;
}

int main(int argc, char **argv)
{
    library.record_size = 0x10;
    library.fill = 0xFF;

    open_display();
    if (argc == 2) {
        open_first(argv[1]);
    } else if (argc > 2) {
        report("Too Many Command Line Arguments");
    }
    set_date();

    while (!quitting) {
        show_modules();
        ask_command();
        run_command();
    }
    close_display();
    printf("\n");
    return 0;
}
