// platform_windows.c
// Keyboard and screen on a Windows console

#include "platform.h"

#include <stdio.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#define NORMAL 0x07
#define STANDOUT 0x70

static HANDLE old_screen = INVALID_HANDLE_VALUE;
static HANDLE screen = INVALID_HANDLE_VALUE;

static bool is_key(const INPUT_RECORD *record)
{
    return record->EventType == KEY_EVENT && record->Event.KeyEvent.bKeyDown &&
           record->Event.KeyEvent.uChar.AsciiChar != 0;
}

bool has_key(void)
{
    HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    INPUT_RECORD record;
    DWORD mode;
    DWORD count = 0;

    if (!GetConsoleMode(input, &mode)) {
        return false;
    }
    // Mouse moves and such are in here too
    while (PeekConsoleInputA(input, &record, 1, &count) && count != 0) {
        if (is_key(&record)) {
            return true;
        }
        ReadConsoleInputA(input, &record, 1, &count);
    }
    return false;
}

FILE *open_printer(void)
{
    return fopen("PRN", "wb");
}

int read_key(void)
{
    HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    DWORD count = 0;

    fflush(stdout);
    if (!GetConsoleMode(input, &mode)) {
        // Someone gave us a file or a pipe with keys
        int c = getchar();
        return c == EOF ? -1 : c;
    }

    INPUT_RECORD record;
    while (ReadConsoleInputA(input, &record, 1, &count) && count != 0) {
        if (is_key(&record)) {
            return (unsigned char)record.Event.KeyEvent.uChar.AsciiChar;
        }
    }
    return -1;
}

void open_screen(void)
{
    CONSOLE_SCREEN_BUFFER_INFO info;

    old_screen = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!GetConsoleScreenBufferInfo(old_screen, &info)) {
        return;
    }
    screen =
        CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                  NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
    if (screen == INVALID_HANDLE_VALUE) {
        return;
    }

    // The console can be smaller or bigger than the 80x25 we draw
    int columns = info.srWindow.Right - info.srWindow.Left + 1;
    int lines = info.srWindow.Bottom - info.srWindow.Top + 1;
    bool too_small = columns < SCREEN_COLUMNS || lines < SCREEN_LINES;
    COORD size = {
        (SHORT)(columns > SCREEN_COLUMNS ? columns : SCREEN_COLUMNS),
        (SHORT)(lines > SCREEN_LINES ? lines : SCREEN_LINES),
    };
    SMALL_RECT view = {
        0,
        0,
        (SHORT)((too_small ? SCREEN_COLUMNS : columns) - 1),
        (SHORT)((too_small ? SCREEN_LINES : lines) - 1),
    };
    SetConsoleScreenBufferSize(screen, size);
    SetConsoleWindowInfo(screen, TRUE, &view);
    SetConsoleActiveScreenBuffer(screen);
}

void close_screen(void)
{
    if (screen != INVALID_HANDLE_VALUE) {
        SetConsoleActiveScreenBuffer(old_screen);
        CloseHandle(screen);
        screen = INVALID_HANDLE_VALUE;
    }
}

void draw_cells(int y, int x, const struct cell *cells, int count)
{
    CHAR_INFO line[SCREEN_COLUMNS] = {0};

    if (screen == INVALID_HANDLE_VALUE) {
        return;
    }
    for (int i = 0; i < count; i++) {
        line[i].Char.AsciiChar = cells[i].text;
        line[i].Attributes = cells[i].standout ? STANDOUT : NORMAL;
    }
    COORD size = {(SHORT)count, 1};
    COORD from = {0, 0};
    SMALL_RECT to = {(SHORT)x, (SHORT)y, (SHORT)(x + count - 1), (SHORT)y};
    WriteConsoleOutputA(screen, line, size, from, &to);
}

void place_cursor(int y, int x)
{
    COORD cursor = {(SHORT)x, (SHORT)y};

    if (screen != INVALID_HANDLE_VALUE) {
        SetConsoleCursorPosition(screen, cursor);
    }
}
