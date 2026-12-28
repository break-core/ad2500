// commands.c
// Reads the command line and runs the commands

#include "help.h"
#include "librarian.h"

#include <string.h>

#define COMMAND_SIZE 8 // Longest name we look at
#define LINE_SIZE 80   // Longest line someone can type

#define ANY_KEY "Press Any Key To Continue : "

bool in_command;
char command_line[1024];
char wanted_module[NAME_SIZE + 1];
bool wants_all;

static char *rest; // What's left of the command line

static char lower(char c)
{
    return c >= 'A' && c <= 'Z' ? (char)(c - 'A' + 'a') : c;
}

static char upper(char c)
{
    return c >= 'a' && c <= 'z' ? (char)(c - 'a' + 'A') : c;
}

// Asks for more, the answer goes behind the rest of the command line
static void ask_more(const char *question)
{
    *rest = ' ';
    if (rest + LINE_SIZE + 2 < command_line + sizeof command_line) {
        rest++;
    }
    ask_line(question, rest);
}

static void ask_until_answered(const char *question)
{
    while (*rest == 0) {
        ask_more(question);
    }
}

static void skip_space(void)
{
    if (*rest == ' ' || *rest == '\t') {
        rest++;
    }
}

// Takes the name of a module, or ALL
static void take_module_name(void)
{
    int size = 0;

    for (; *rest != 0; rest++) {
        if (size != NAME_SIZE) {
            wanted_module[size++] = *rest;
        }
    }
    wanted_module[size] = 0;
}

static bool is_all(void)
{
    return strcmp(wanted_module, "all") == 0 || strcmp(wanted_module, "ALL") == 0;
}

// Asks for an object file and looks for it, first as .obj and then as .pak
// Returns 0 when there is none
static char *ask_object_file(void)
{
    static char path[LINE_SIZE + 5];

    ask_more("Enter Name of Object File : ");
    strcpy(path, rest);
    add_extension(path, "obj");
    if (strlen(path) > 50) {
        report("Filename Too Long : ");
        return 0;
    }
    if (!file_exists(path)) {
        int size = 0;
        while (path[size] != '.') {
            size++;
        }
        path[size] = 0;
        add_extension(path, "pak");
        if (!file_exists(path)) {
            report_name("Cannot Open File : ", path);
            return 0;
        }
    }
    return path;
}

static void add_command(void)
{
    if (!library.is_open) {
        report("Illegal Command : ");
        return;
    }
    ask_until_answered("Enter Name of Module : ");
    skip_space();
    take_module_name();
    wants_all = is_all();

    char *path = ask_object_file();
    if (path != 0) {
        add_modules(path);
    }
}

// BUG: only ADD turns wants_all off again, so after ADD ALL this replaces all modules too
static void replace_command(void)
{
    if (!library.is_open || library.modules <= 0) {
        report("Illegal Command : ");
        return;
    }
    if (*rest == 0) {
        struct module *module = highlighted_module();
        strcpy(wanted_module, module != 0 ? module->name : "");
    } else {
        skip_space();
        take_module_name();
    }
    if (is_all()) {
        wants_all = true;
    }

    char *path = ask_object_file();
    if (path != 0) {
        replace_modules(path);
    }
}

// Deletes the named module, or the highlighted one
static void delete_command(void)
{
    struct module *module = highlighted_module();

    if (!library.is_open || library.modules <= 0 || module == 0) {
        report("Illegal Command : ");
        return;
    }
    if (*rest != 0) {
        skip_space();
        take_module_name();
        module = find_module(wanted_module);
    }
    if (module == 0) {
        // BUG: they forgot to set the name, so this shows an older one
        report_name("Undefined Module : ", error_name);
        return;
    }
    remove_module(module);
}

// BUG: this also replaces the library when saving failed
static void save_and_replace(void)
{
    if (library.is_corrupt) {
        report_name("Cannot Save Corrupt Library : ", library.path);
        show_error();
        ask_key(ANY_KEY);
        return;
    }
    save_library();
    if (!library.is_new && remove(library.path) != 0) {
        report_name("Cannot Delete Old Library : ", library.path);
    }
    if (rename(library.temporary, library.path) != 0) {
        report_name("Cannot Create New Library : ", library.path);
    }
}

// Copies the name of a file without its folder and extension
static void copy_base_name(char *to, const char *path)
{
    int end = 0;
    while (path[end] != '.') {
        end++;
    }
    int start = end;
    while (start != 0 && path[start] != '/') {
        start--;
    }
    if (path[start] == '/') {
        start++;
    }
    memcpy(to, path + start, end - start);
    to[end - start] = 0;
}

// Saves the open library, then opens or starts another one
static void new_command(void)
{
    if (library.is_open && library.modules != 0) {
        save_and_replace();
        library.is_corrupt = false;
        library.is_open = false;
        free_symbols();
    }
    free_modules();
    library.modules = 0;
    library.globals = 0;
    library.externals = 0;
    library.sections = 0;
    library.next_number = 0;
    redraw_later();

    ask_until_answered("Enter Name of New or Existing Library : ");
    skip_space();
    set_library_path(rest);
    copy_base_name(error_name, library.path);
    strcpy(library.temporary, error_name);
    add_extension(library.temporary, "tmp");

    // BUG: is_new never goes back to false. A library we open after a new one can't be saved
    if (file_exists(library.path)) {
        load_library();
    } else {
        library.is_new = true;
    }
    library.is_open = true;
}

static void help_command(void)
{
    int size = 0;

    if (*rest == 0) {
        strcpy(error_name, "HELP");
    } else {
        skip_space();
        for (; *rest != 0; rest++) {
            error_name[size++] = upper(*rest);
        }
        error_name[size] = 0;
    }
    for (size_t i = 0; i < sizeof help_screens / sizeof *help_screens; i++) {
        if (strcmp(error_name, help_screens[i].name) == 0) {
            show_help(help_screens[i].row, help_screens[i].lines);
            return;
        }
    }
    report("Cannot Find Help Text : ");
}

static void quit_command(void)
{
    if (library.is_open && library.modules != 0) {
        ask_line("Do You Want To Save The Library (y/n) : ", rest);
        if (*rest == 'y' || *rest == 'Y') {
            save_and_replace();
        }
    }
    quitting = true;
}

static void exit_command(void)
{
    if (library.is_open && library.modules != 0) {
        save_and_replace();
    }
    quitting = true;
}

static const struct {
    const char *name;
    const char *letter;
    void (*run)(void);
} commands[] = {
    {"add", "a", add_command},      {"del", "d", delete_command}, {"new", "n", new_command},
    {"rep", "r", replace_command},  {"stat", "s", show_status},   {"quit", "q", quit_command},
    {"exit", "exit", exit_command}, {"help", "h", help_command},  {"top", "t", highlight_first},
    {"bot", "b", highlight_last},
};

// Runs the command in command_line
void run_command(void)
{
    char name[COMMAND_SIZE + 1];
    int size = 0;

    rest = command_line;
    while (*rest != ' ' && *rest != '\t' && *rest != 0 && size != COMMAND_SIZE) {
        name[size++] = lower(*rest++);
    }
    name[size] = 0;

    for (size_t i = 0; i < sizeof commands / sizeof *commands; i++) {
        if (strcmp(name, commands[i].name) == 0 || strcmp(name, commands[i].letter) == 0) {
            in_command = true;
            commands[i].run();
            in_command = false;
            return;
        }
    }
    report("Illegal Command : ");
}
