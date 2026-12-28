// platform_posix.c
// Keyboard and screen on Linux, macOS and other Unix systems

#define _POSIX_C_SOURCE 200809L

#include "platform.h"

#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

static struct termios old_settings;
static bool has_keys; // The keyboard sends us every key right away
static bool has_screen;

// The terminal only sends us a line at a time here, so it needs Enter after the key
bool has_key(void)
{
    struct pollfd input = {.fd = STDIN_FILENO, .events = POLLIN};

    return isatty(STDIN_FILENO) && poll(&input, 1, 0) == 1;
}

FILE *open_printer(void)
{
    return popen("lp", "w");
}

int read_key(void)
{
    unsigned char c;

    fflush(stdout);
    if (read(STDIN_FILENO, &c, 1) != 1) {
        return -1;
    }
    // Most terminals send this for Backspace
    return c == 0x7F ? '\b' : c;
}

// Ctrl C shouldn't leave a broken terminal behind
static void stop(int signal)
{
    static const char restore[] = "\033[0m\033[?1049l";

    if (has_screen && write(STDOUT_FILENO, restore, sizeof restore - 1) < 0) {
        _exit(1);
    }
    if (has_keys) {
        tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);
    }
    _exit(128 + signal);
}

void open_screen(void)
{
    if (tcgetattr(STDIN_FILENO, &old_settings) == 0) {
        struct termios settings = old_settings;
        settings.c_lflag &= ~(tcflag_t)(ICANON | ECHO);
        settings.c_cc[VMIN] = 1;
        settings.c_cc[VTIME] = 0;
        has_keys = tcsetattr(STDIN_FILENO, TCSANOW, &settings) == 0;
    }
    has_screen = isatty(STDOUT_FILENO);
    if (has_screen) {
        fputs("\033[?1049h\033[2J", stdout);
    }
    atexit(close_screen);
    signal(SIGINT, stop);
    signal(SIGTERM, stop);
}

void close_screen(void)
{
    if (has_screen) {
        fputs("\033[0m\033[?1049l", stdout);
        fflush(stdout);
        has_screen = false;
    }
    if (has_keys) {
        tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);
        has_keys = false;
    }
}

void draw_cells(int y, int x, const struct cell *cells, int count)
{
    if (!has_screen) {
        return;
    }
    place_cursor(y, x);
    for (int i = 0; i < count; i++) {
        char c = cells[i].text;
        if (i == 0 || cells[i].standout != cells[i - 1].standout) {
            fputs(cells[i].standout ? "\033[7m" : "\033[0m", stdout);
        }
        putchar(c >= ' ' && c <= '~' ? c : ' ');
    }
    fputs("\033[0m", stdout);
}

void place_cursor(int y, int x)
{
    if (has_screen) {
        printf("\033[%d;%dH", y + 1, x + 1);
        fflush(stdout);
    }
}
