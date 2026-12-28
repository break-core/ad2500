// curses.c
// Draws windows, works like the Lattice Curses Library did

#include "curses.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

WINDOW stdscr;

void initscr(void)
{
    open_screen();
    newwin(&stdscr, SCREEN_LINES, SCREEN_COLUMNS, 0, 0);
}

void endwin(void)
{
    close_screen();
}

void newwin(WINDOW *window, int lines, int columns, int y, int x)
{
    window->top = y;
    window->left = x;
    window->lines = lines;
    window->columns = columns;
    window->standout = false;
    wclear(window);
}

void wrefresh(WINDOW *window)
{
    for (int y = 0; y < window->lines; y++) {
        draw_cells(window->top + y, window->left, window->cells[y], window->columns);
    }
    place_cursor(window->top + window->y, window->left + window->x);
}

bool wmove(WINDOW *window, int y, int x)
{
    if (y >= window->lines || x >= window->columns) {
        return false;
    }
    window->y = y;
    window->x = x;
    return true;
}

static void put_cell(WINDOW *window, int y, int x, char c, bool standout)
{
    window->cells[y][x].text = c;
    window->cells[y][x].standout = standout;
}

static void clear_line(WINDOW *window, int y, int x)
{
    for (; x < window->columns; x++) {
        put_cell(window, y, x, ' ', false);
    }
}

// Goes to the start of the next line, and scrolls at the bottom
static void next_line(WINDOW *window)
{
    clear_line(window, window->y, window->x);
    window->x = 0;
    if (window->y < window->lines - 1) {
        window->y++;
        return;
    }
    for (int y = 0; y < window->lines - 1; y++) {
        memcpy(window->cells[y], window->cells[y + 1], sizeof window->cells[y]);
    }
    clear_line(window, window->lines - 1, 0);
}

void waddch(WINDOW *window, char c)
{
    switch (c) {
    case '\n':
        next_line(window);
        break;
    case '\r':
        window->x = 0;
        break;
    case '\t':
        do {
            put_cell(window, window->y, window->x++, ' ', false);
        } while (window->x % 8 != 0 && window->x < window->columns);
        if (window->x == window->columns) {
            next_line(window);
        }
        break;
    case '\b':
        if (window->x != 0) {
            window->x--;
            put_cell(window, window->y, window->x, ' ', false);
        }
        break;
    default:
        put_cell(window, window->y, window->x++, c, window->standout);
        if (window->x == window->columns) {
            next_line(window);
        }
        break;
    }
}

void waddstr(WINDOW *window, const char *text)
{
    while (*text != 0) {
        waddch(window, *text++);
    }
}

void wprintw(WINDOW *window, const char *format, ...)
{
    char text[SCREEN_LINES * SCREEN_COLUMNS];
    va_list values;

    va_start(values, format);
    vsnprintf(text, sizeof text, format, values);
    va_end(values);
    waddstr(window, text);
}

void wstandout(WINDOW *window)
{
    window->standout = true;
}

void wstandend(WINDOW *window)
{
    window->standout = false;
}

void wclear(WINDOW *window)
{
    wmove(window, 0, 0);
    wclrtobot(window);
}

void wclrtobot(WINDOW *window)
{
    wclrtoeol(window);
    for (int y = window->y + 1; y < window->lines; y++) {
        clear_line(window, y, 0);
    }
}

void wclrtoeol(WINDOW *window)
{
    clear_line(window, window->y, window->x);
}

void box(WINDOW *window, char side, char top)
{
    int bottom = window->lines - 1;
    int right = window->columns - 1;

    for (int x = 0; x <= right; x++) {
        put_cell(window, 0, x, top, window->standout);
        put_cell(window, bottom, x, top, window->standout);
    }
    for (int y = 0; y <= bottom; y++) {
        put_cell(window, y, 0, side, window->standout);
        put_cell(window, y, right, side, window->standout);
    }
}

char wgetch(void)
{
    int c = read_key();

    // The end of a file with commands works like closing the program
    if (c == -1) {
        close_screen();
        exit(1);
    }
    return c == '\r' ? '\n' : (char)c;
}
