// display.c
// Draws the module list and reads what the user types

#include "curses.h"
#include "librarian.h"

#define LIST_SIZE 16 // Modules on the display
#define LINE_SIZE 80 // Longest line someone can type

static WINDOW main_window;    // Module list, help and status
static WINDOW command_window; // Commands and messages

static struct module *top;     // First module on the display
static struct module *bottom;  // Last one
static struct module *current; // The highlighted one
static bool redraw;

void open_display(void)
{
    initscr();
    newwin(&main_window, 18, 80, 3, 0);
    newwin(&command_window, 2, 80, 22, 0);
    waddstr(&stdscr, "2500 A.D. Software Librarian (C) 1986  -  Version 4.01d\n\n");
    waddstr(&stdscr, "    Module Name                         ");
    waddstr(&stdscr, "  ext      glb      sec         date");
    wrefresh(&stdscr);
}

void close_display(void)
{
    endwin();
}

void redraw_later(void)
{
    redraw = true;
}

struct module *highlighted_module(void)
{
    return current;
}

static void draw_module(struct module *module)
{
    if (module == current) {
        wstandout(&main_window);
    }
    wprintw(&main_window, "%-32s   %6d   %6d   %6d   ", module->name, module->externals,
            module->globals, module->sections);
    for (int i = 0; i < 8; i++) {
        if (i == 2 || i == 4) {
            waddch(&main_window, '/');
        }
        waddch(&main_window, module->date[i]);
    }
    wstandend(&main_window);
}

// Draws the modules from the top one, bottom moves down until the display is full
static void draw_modules(void)
{
    struct module *module = top;
    int count = 0;

    for (;;) {
        wmove(&main_window, 1 + count, 4);
        draw_module(module);
        count++;
        if (count == LIST_SIZE || module->next == 0) {
            break;
        }
        module = module->next;
    }
    bottom = module;
    if (count < LIST_SIZE) {
        wclrtobot(&main_window);
    }
}

void show_modules(void)
{
    if (redraw) {
        wclear(&main_window);
        redraw = false;
    }
    if (top != 0) {
        draw_modules();
    } else {
        if (library.is_open) {
            wmove(&main_window, 8, 22);
            wprintw(&main_window, "Library Currently Open : %s", library.path);
            wmove(&main_window, 9, 22);
            waddstr(&main_window, "No Modules");
        } else {
            wmove(&main_window, 8, 27);
            waddstr(&main_window, "No Library Currently Open");
        }
        wclrtobot(&main_window);
    }
    box(&main_window, '*', '*');
    wrefresh(&main_window);
}

// Moving the bar

static void move_up(void)
{
    if (current != 0 && current->previous != 0) {
        if (current == top) {
            top = current->previous;
        }
        current = current->previous;
    }
    show_modules();
}

static void move_down(void)
{
    if (current != 0 && current->next != 0) {
        if (current == bottom) {
            top = top->next;
        }
        current = current->next;
    }
    show_modules();
}

void highlight_first(void)
{
    top = first_module;
    current = first_module;
}

void highlight_last(void)
{
    current = first_module;
    while (current != 0 && current->next != 0) {
        current = current->next;
    }
    top = current;
    for (int i = 1; i < LIST_SIZE && top != 0 && top->previous != 0; i++) {
        top = top->previous;
    }
}

// Highlights a module and scrolls to it if we have to
void highlight(struct module *module)
{
    struct module *m = top;
    int place = 0; // After the top one

    while (m != 0 && m != module) {
        m = m->next;
        place++;
    }
    if (m == 0) {
        top = module;
    }
    for (; m != 0 && place >= LIST_SIZE; place--) {
        top = top->next;
    }
    current = module;
}

// Picks a neighbour before a module leaves the list
static struct module *neighbour(struct module *module)
{
    return module->next != 0 ? module->next : module->previous;
}

void forget_module(struct module *module)
{
    if (module == top) {
        top = neighbour(module);
    }
    if (module == current) {
        current = neighbour(module);
    }
    if (module == bottom) {
        bottom = neighbour(module);
    }
}

// Reading from the user

static void move_cursor(int columns)
{
    wmove(&command_window, command_window.y, command_window.x + columns);
    wrefresh(&command_window);
}

// Reads a line. As the first key of a command, K moves the bar up and J moves it down
// BUG: the help screens say it's the other way around
static void read_line(char *line)
{
    int size = 0;
    char c = 0;

    while (c != '\n' && size < LINE_SIZE) {
        c = wgetch() & 0x7F;
        bool up = c == 'k' || c == 'K';
        bool down = c == 'j' || c == 'J';
        bool moves = (up || down) && size == 0 && !in_command;

        if (c != '\n' && !moves) {
            waddch(&command_window, c);
            wrefresh(&command_window);
        }
        if (moves && library.modules > 1) {
            if (up) {
                move_up();
            } else {
                move_down();
            }
        } else if (c != '\b') {
            line[size++] = c;
        } else if (size == 0) {
            move_cursor(1);
        } else {
            waddch(&command_window, ' ');
            move_cursor(-1);
            size--;
        }
    }
    if (c != '\n') {
        report("Input Line Too Long : ");
    }
    line[size - 1] = 0;
}

static void draw_question(const char *question)
{
    wclear(&command_window);
    waddstr(&command_window, question);
}

// Shows the waiting error below a question
static void draw_error(void)
{
    int x = command_window.x;

    if (error != 0) {
        wmove(&command_window, 1, 0);
        waddstr(&command_window, error);
        waddstr(&command_window, error_shows_name ? error_name : command_line);
        wmove(&command_window, 0, x);
        error = 0;
        error_shows_name = false;
    }
    wrefresh(&command_window);
}

void ask_command(void)
{
    draw_question("Enter Command : ");
    draw_error();
    read_line(command_line);
}

void ask_line(const char *question, char *answer)
{
    draw_question(question);
    wrefresh(&command_window);
    read_line(answer);
}

// Leaves the message in the second line alone
char ask_key(const char *question)
{
    wmove(&command_window, 0, 0);
    wclrtoeol(&command_window);
    waddstr(&command_window, question);
    wrefresh(&command_window);
    return wgetch();
}

// Messages and screens

void show_progress(const char *message, const char *name)
{
    wmove(&command_window, 1, 0);
    wclrtoeol(&command_window);
    waddstr(&command_window, message);
    waddstr(&command_window, name);
    wrefresh(&command_window);
}

void show_error(void)
{
    if (error != 0) {
        show_progress(error, error_shows_name ? error_name : "");
        error = 0;
        error_shows_name = false;
    }
}

// Shows what's in the main window until the user presses a key
static void show_screen(void)
{
    box(&main_window, '*', '*');
    wrefresh(&main_window);
    draw_question("Press Any Key To Continue : ");
    draw_error();
    wgetch();
    redraw = true;
}

void show_help(int row, const char *const *lines)
{
    wclear(&main_window);
    for (; *lines != 0; lines++, row++) {
        if (wmove(&main_window, row, 12)) {
            waddstr(&main_window, *lines);
        }
    }
    show_screen();
}

void show_status(void)
{
    wclear(&main_window);
    wmove(&main_window, 5, 1);
    if (library.is_open) {
        wprintw(&main_window, "\t\t\tLibrary Name : %s\n", library.path);
    } else {
        waddstr(&main_window, "\t\t\tNo Library Open\n");
    }
    wprintw(&main_window, "\n\n");
    wprintw(&main_window, "\t\t\tNumber of Externals : %4d\n", library.externals);
    wprintw(&main_window, "\t\t\tNumber of Globals   : %4d\n", library.globals);
    wprintw(&main_window, "\t\t\tNumber of Modules   : %4d\n", library.modules);
    show_screen();
}
