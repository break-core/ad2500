// platform.h
// The few things standard C can't do, see platform_windows.c and platform_posix.c

#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdbool.h>
#include <stdio.h>

// Reads one key without waiting for Enter, -1 at the end of a file with keys
int read_key(void);

// Checks if the user pressed a key, never for a file or a pipe with keys
bool has_key(void);

// Returns NULL when there is none
FILE *open_printer(void);

// A screen of its own, so the user gets the old one back at the end
// Does nothing when the output isn't a real screen
#define SCREEN_LINES 25
#define SCREEN_COLUMNS 80

struct cell {
    char text;
    bool standout;
};

void open_screen(void);
void close_screen(void);
void draw_cells(int y, int x, const struct cell *cells, int count);
void place_cursor(int y, int x);

#endif
