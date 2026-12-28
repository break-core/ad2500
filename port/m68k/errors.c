// errors.c
// Reports errors and stops the program

#include "assembler.h"

int error_count;

// Only the first error of a line counts
void report(const char *message)
{
    if (line.error == NULL) {
        line.error = message;
    }
}

// For values that pass 1 can't know yet
void report_late(const char *message)
{
    if (pass == 2) {
        report(message);
    }
}

// Every error can move the labels behind it, so this one only says something new at the start
void report_moved_label(void)
{
    if (error_count == 0) {
        report("LABEL VALUE CHANGED BETWEEN PASSES");
    }
}

// Doesn't leave half an object file behind, but the listing shows what went wrong
_Noreturn void stop(void)
{
    delete_object();
    save_listing();
    exit(1);
}

_Noreturn void stop_with(const char *message)
{
    printf("%s", message);
    stop();
}
