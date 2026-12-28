// Stands in for the Lattice Curses Library on a Windows console
// Written from how the original one behaves, the librarian needs only a few functions

#include "lattice.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "console.h"

#define LINES 25
#define COLS 80

struct cell {
    u8 text;
    u8 color;
};

// The librarian reads and changes some of these itself, so the layout is fixed
#pragma pack(push, 1)
struct window {
    i16 top;
    i16 left;
    i16 lines;
    i16 cols;
    i16 y;
    i16 x;
    u8 scrolls;
    u8 unused;
    u8 color; // Of new characters
    u8 back;  // Of cleared ones
    ptr cells;
};
#pragma pack(pop)

DATA u8 x__normal = 7;
DATA u8 x__standou = 0x70;
DATA u8 x__echoit = 1;
DATA ptr x_stdscr;

static HANDLE before = INVALID_HANDLE_VALUE;
static HANDLE screen = INVALID_HANDLE_VALUE;

static struct cell *cellat(struct window *w, int y, int x)
{
    struct cell *c = A(w->cells);
    return &c[(w->top + y) * COLS + w->left + x];
}

static void clearline(struct window *w, int y, int x)
{
    for (; x < w->cols; x++) {
        struct cell *c = cellat(w, y, x);
        c->text = ' ';
        c->color = w->back;
    }
}

ptr x_newwin(i16 lines, i16 cols, i16 y, i16 x)
{
    ptr p = x_malloc(sizeof(struct window) + LINES * COLS * sizeof(struct cell));
    if (p == 0) {
        return 0;
    }
    struct window *w = A(p);
    w->lines = lines > 0 ? lines : (i16)(LINES - y);
    w->cols = cols > 0 ? cols : (i16)(COLS - x);
    w->top = y;
    w->left = x;
    w->scrolls = 1;
    w->color = x__normal;
    w->back = 7;
    w->cells = p + sizeof(struct window);
    x_wclear(p);
    return p;
}

i16 x_savetty(void)
{
    return 1;
}

i16 x_resetty(void)
{
    return 1;
}

// Uses a screen of its own, so the user gets the old one back at the end
ptr x_initscr(void)
{
    CONSOLE_SCREEN_BUFFER_INFO info;

    before = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleScreenBufferInfo(before, &info)) {
        screen = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE,
                                           FILE_SHARE_READ | FILE_SHARE_WRITE, 0,
                                           CONSOLE_TEXTMODE_BUFFER, 0);
    }
    if (screen != INVALID_HANDLE_VALUE) {
        COORD size;
        SMALL_RECT view = info.srWindow;
        int wide = view.Right - view.Left + 1;
        int high = view.Bottom - view.Top + 1;

        // The window can be smaller or bigger than the 80x25 the program expects
        size.X = (SHORT)(wide > COLS ? wide : COLS);
        size.Y = (SHORT)(high > LINES ? high : LINES);
        SetConsoleScreenBufferSize(screen, size);
        view.Left = 0;
        view.Top = 0;
        view.Right = (SHORT)(wide - 1);
        view.Bottom = (SHORT)(high - 1);
        if (wide < COLS || high < LINES) {
            view.Right = COLS - 1;
            view.Bottom = LINES - 1;
        }
        SetConsoleWindowInfo(screen, TRUE, &view);
        SetConsoleActiveScreenBuffer(screen);
    }
    x_stdscr = x_newwin(0, 0, 0, 0);
    if (x_stdscr != 0) {
        x_wrefresh(x_stdscr);
    }
    return x_stdscr;
}

void closecon(void)
{
    if (screen != INVALID_HANDLE_VALUE) {
        SetConsoleActiveScreenBuffer(before);
        CloseHandle(screen);
        screen = INVALID_HANDLE_VALUE;
    }
}

i16 x_endwin(void)
{
    closecon();
    return 1;
}

i16 x_wmove(ptr win, i16 y, i16 x)
{
    struct window *w = A(win);
    if (y >= w->lines || x >= w->cols) {
        return 0;
    }
    w->y = y;
    w->x = x;
    return 1;
}

i16 x_wclrtoeo(ptr win)
{
    struct window *w = A(win);
    clearline(w, w->y, w->x);
    return 1;
}

i16 x_wclrtobo(ptr win)
{
    struct window *w = A(win);
    clearline(w, w->y, w->x);
    for (int y = w->y + 1; y < w->lines; y++) {
        clearline(w, y, 0);
    }
    return 1;
}

i16 x_wclear(ptr win)
{
    x_wmove(win, 0, 0);
    return x_wclrtobo(win);
}

static i16 nextline(struct window *w)
{
    clearline(w, w->y, w->x);
    w->y++;
    if (w->y < w->lines) {
        return 1;
    }
    w->y = (i16)(w->lines - 1);
    if (w->scrolls == 0) {
        return 0;
    }
    for (int y = 0; y < w->lines - 1; y++) {
        for (int x = 0; x < w->cols; x++) {
            *cellat(w, y, x) = *cellat(w, y + 1, x);
        }
    }
    clearline(w, w->lines - 1, 0);
    return 1;
}

i16 x_waddch(ptr win, i16 c)
{
    struct window *w = A(win);

    if (c == '\n') {
        i16 result = nextline(w);
        w->x = 0;
        return result;
    }
    if (c == '\r') {
        w->x = 0;
        return 1;
    }
    if (c == '\t') {
        int n = 8 - (w->left + w->x) % 8;
        if (w->x + n >= w->cols) {
            i16 result = nextline(w);
            w->x = 0;
            if (result == 0) {
                return 0;
            }
            n = 8 - w->left % 8;
            if (n == 8) {
                return 1;
            }
            if (n >= w->cols) {
                return 0;
            }
        }
        for (; n != 0; n--) {
            struct cell *t = cellat(w, w->y, w->x++);
            t->text = ' ';
            t->color = w->back;
        }
        return 1;
    }
    if (c == '\b') {
        if (w->x != 0) {
            struct cell *t = cellat(w, w->y, --w->x);
            t->text = ' ';
            t->color = w->back;
        }
        return 1;
    }
    struct cell *t = cellat(w, w->y, w->x);
    t->text = (u8)c;
    t->color = w->color;
    w->x++;
    if (w->x >= w->cols) {
        i16 result = nextline(w);
        w->x = 0;
        return result;
    }
    return 1;
}

i16 x_waddstr(ptr win, ptr text)
{
    const char *s = A(text);
    i16 result = 1;
    while (*s != 0 && result != 0) {
        result = x_waddch(win, *s++);
    }
    return result;
}

i16 x_box(ptr win, i16 side, i16 top)
{
    struct window *w = A(win);
    for (int y = 0; y < w->lines; y++) {
        cellat(w, y, 0)->text = (u8)side;
        cellat(w, y, 0)->color = w->color;
        cellat(w, y, w->cols - 1)->text = (u8)side;
        cellat(w, y, w->cols - 1)->color = w->color;
    }
    for (int x = 1; x < w->cols - 1; x++) {
        cellat(w, 0, x)->text = (u8)top;
        cellat(w, 0, x)->color = w->color;
        cellat(w, w->lines - 1, x)->text = (u8)top;
        cellat(w, w->lines - 1, x)->color = w->color;
    }
    return 1;
}

i16 x_wrefresh(ptr win)
{
    struct window *w = A(win);
    CHAR_INFO line[COLS];

    if (screen == INVALID_HANDLE_VALUE) {
        return 1;
    }
    for (int y = 0; y < w->lines; y++) {
        COORD size = {w->cols, 1};
        COORD from = {0, 0};
        SMALL_RECT to = {w->left, (SHORT)(w->top + y), (SHORT)(w->left + w->cols - 1),
                         (SHORT)(w->top + y)};
        for (int x = 0; x < w->cols; x++) {
            struct cell *c = cellat(w, y, x);
            line[x].Char.UnicodeChar = 0;
            line[x].Char.AsciiChar = (char)c->text;
            line[x].Attributes = c->color;
        }
        WriteConsoleOutputA(screen, line, size, from, &to);
    }
    COORD cursor = {(SHORT)(w->left + w->x), (SHORT)(w->top + w->y)};
    SetConsoleCursorPosition(screen, cursor);
    return 1;
}

i16 x_wgetch(ptr win)
{
    i16 c = x_getch();
    // The end of a file with commands works like closing the program
    if (c == -1) {
        x_exit(1);
    }
    if (c == '\r') {
        c = '\n';
    }
    if (x__echoit != 0) {
        x_waddch(win, c);
        x_wrefresh(win);
    }
    return c;
}
