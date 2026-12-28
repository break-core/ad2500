// errors.c
// Keeps the first error until the display can show it

#include "librarian.h"

#include <string.h>

const char *error;
bool error_shows_name;
char error_name[PATH_SIZE + 64];

void report(const char *message)
{
    if (error == 0) {
        error = message;
    }
}

void report_name(const char *message, const char *name)
{
    if (error == 0) {
        error = message;
        error_shows_name = true;
        if (name != error_name) {
            strcpy(error_name, name);
        }
    }
}

// The name changes even if another error is already waiting, and that one shows it then
void report_double(const char *symbol, const char *path)
{
    strncpy(error_name, symbol, NAME_SIZE);
    error_name[NAME_SIZE] = 0;
    strcat(error_name, " in file ");
    strcat(error_name, path);
    report_name("Multiple Defined Global Symbol : ", error_name);
}
