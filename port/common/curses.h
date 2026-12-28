// curses.h
// The few curses functions the librarian draws with

#ifndef CURSES_H
#define CURSES_H

#include "platform.h"

typedef struct {
    int top;
    int left;
    int lines;
    int columns;
    int y;
    int x;
    bool standout; // New characters are highlighted
    struct cell cells[SCREEN_LINES][SCREEN_COLUMNS];
} WINDOW;

extern WINDOW stdscr;

// Windows only show up on the screen after a refresh
void initscr(void);
void endwin(void);
void newwin(WINDOW *window, int lines, int columns, int y, int x);
void wrefresh(WINDOW *window);

bool wmove(WINDOW *window, int y, int x);
void waddch(WINDOW *window, char c);
void waddstr(WINDOW *window, const char *text);
void wprintw(WINDOW *window, const char *format, ...);
void wstandout(WINDOW *window);
void wstandend(WINDOW *window);

void wclear(WINDOW *window);
void wclrtobot(WINDOW *window);
void wclrtoeol(WINDOW *window);
void box(WINDOW *window, char side, char top);

char wgetch(void);

#endif
