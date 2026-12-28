// report.c
// Shows lines on the terminal and puts them into the map file

#include "linker.h"

#include <stdarg.h>

bool to_terminal = true;
bool to_map;
struct buffer map_file;

void show(const char *format, ...)
{
    char text[2 * LINE_SIZE];
    va_list values;

    va_start(values, format);
    vsnprintf(text, sizeof text, format, values);
    va_end(values);

    for (const char *letter = text; *letter != 0; letter++) {
        if (to_terminal) {
            putchar(*letter == '\f' ? '\n' : *letter);
        }
        if (to_map) {
            if (*letter == '\n') {
                add_byte(&map_file, '\r');
            }
            add_byte(&map_file, *letter);
        }
    }
}

// Writes SEGMENT:ADDRESS in hex, or only the address when the processor has no segments
int put_address(char *text, uint16_t segment, uint64_t address)
{
    int size = 0;

    for (int i = target.segment_bytes - 1; i >= 0; i--) {
        size += sprintf(text + size, "%02X", (unsigned)byte_of(segment, i));
    }
    if (target.segment_bytes != 0) {
        text[size++] = ':';
    }
    for (int i = target.address_bytes - 1; i >= 0; i--) {
        size += sprintf(text + size, "%02X", (unsigned)byte_of(address, i));
    }
    text[size] = 0;
    return size;
}
