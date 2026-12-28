/*
 * Commands of the librarian.
 *
 * Module at 010F:000D (linear 010FD) in the target.
 */

#include "ctype.h"
#include "globals.h"

#define CMDLEN 8     /* longest command name docmd looks at */
#define LISTLINES 16 /* modules on the display */

extern char anykey[];
extern char asklib[];
extern char askmod[];
extern char asksave[];
extern char askobj[];

extern struct module *findmod();

cmdadd();
cmddel();
cmdnew();
cmdrep();
cmdstat();
cmdquit();
cmdexit();
cmdhelp();
cmdtop();
cmdbot();

/* The commands and the function of each */
struct command {
    char *name;
    int (*func)();
};

struct command commands[] = {
    {"add", cmdadd},   {"del", cmddel},   {"new", cmdnew},   {"rep", cmdrep}, {"stat", cmdstat},
    {"quit", cmdquit}, {"exit", cmdexit}, {"help", cmdhelp}, {"top", cmdtop}, {"bot", cmdbot},
    {"a", cmdadd},     {"r", cmdrep},     {"s", cmdstat},    {"h", cmdhelp},  {"n", cmdnew},
    {"d", cmddel},     {"q", cmdquit},    {"t", cmdtop},     {"b", cmdbot},   {"", 0},
};

/* Run the command in cmdline */
docmd()
{
    char name[CMDLEN + 1];
    char *line;
    int num;
    int found;
    int len;

    found = 0;
    num = 0;
    len = 0;
    line = cmdline;
    while (*line != ' ' && *line != '\t' && *line != 0 && len != CMDLEN) {
        name[len] = tolower(*line);
        line++;
        len++;
    }
    name[len] = 0;
    while (found == 0 && strlen(commands[num].name) != 0) {
        len = strcmp(name, commands[num].name);
        if (len == 0) {
            found = 1;
        } else {
            num++;
        }
    }
    if (found != 0) {
        cmdptr = line;
        incmd = 1;
        (*commands[num].func)();
    } else {
        errcmd();
    }
}

/* ADD, take one module or all modules from an object file */
cmdadd()
{
    int found;

    isall = 0;
    if (libopen) {
        while (*cmdptr == 0) {
            *cmdptr = ' ';
            cmdptr++;
            ask(askmod, 1);
        }
        if (*cmdptr == ' ' || *cmdptr == '\t') {
            cmdptr++;
        }
        getname();
        if (strcmp(modname, "all") == 0 || strcmp(modname, "ALL") == 0) {
            isall = 1;
        }
        *cmdptr = ' ';
        cmdptr++;
        ask(askobj, 1);
        found = openobj();
        if (found) {
            addmods();
        }
    } else {
        errcmd();
    }
}

/* DEL, remove the named module or the highlighted one */
cmddel()
{
    struct module *mod;

    if (libopen != 0 && nmods > 0) {
        if (*cmdptr == 0) {
            strcpy(modname, curmod->name);
            mod = curmod;
            unshow(mod);
        } else {
            if (*cmdptr == ' ' || *cmdptr == '\t') {
                cmdptr++;
            }
            getname();
            mod = findmod(modname);
            if (mod == 0) {
                badname = modname;
                errundef();
                goto done;
            }
            unshow(mod);
        }
        unlinkm(mod);
    } else {
        errcmd();
    }
done:;
}

/* NEW, save the open library and open or start another one */
cmdnew()
{
    int num;

    if (libopen != 0 && nmods != 0) {
        if (corrupt == 0) {
            savelib();
            swaplibs();
        } else {
            corrupt = 0;
            errcorr(libname);
            showerr();
            ask(anykey, 2);
        }
        freemods();
        freesyms();
        libopen = 0;
    }
    nmods = 0;
    redraw = 1;
    nused = 0;
    nextnum = 0;
    nglobals = 0;
    nexterns = 0;
    nsects = 0;
    num = 0;
    while (*cmdptr == 0) {
        *cmdptr = ' ';
        cmdptr++;
        ask(asklib, 1);
    }
    if (*cmdptr == ' ' || *cmdptr == '\t') {
        cmdptr++;
    }
    while (*cmdptr != 0) {
        libname[num] = *cmdptr;
        cmdptr++;
        num++;
    }
    libname[num] = 0;
    setext(libname, 'l', 'i', 'b');
    basename(libname);
    num = 0;
    while (argname[num] != 0) {
        tmpname[num] = argname[num];
        num++;
    }
    tmpname[num] = 0;
    setext(tmpname, 't', 'm', 'p');
    num = access(libname, 4);
    if (num < 0) {
        isnew = 1;
    } else {
        loadlib();
    }
    libopen = 1;
}

/* STAT, show the status of the library */
cmdstat()
{
    showstat();
}

/* Help screens by command name */
struct helptext {
    char *name;
    int num; /* number of the screen, see showhelp */
};

struct helptext helptabs[] = {
    {"ADD", 0},  {"BOT", 9}, {"DEL", 1},  {"EXIT", 2}, {"HELP", 3}, {"NEW", 4},
    {"QUIT", 5}, {"REP", 6}, {"STAT", 7}, {"TOP", 8},  {"", 0},
};

/* HELP, show the text about one command, or about HELP */
cmdhelp()
{
    int num;
    int found;
    char letter;

    if (*cmdptr == 0) {
        strcpy(argname, "HELP");
    } else {
        if (*cmdptr == ' ' || *cmdptr == '\t') {
            cmdptr++;
        }
        num = 0;
        while (*cmdptr != 0) {
            letter = *cmdptr;
            cmdptr++;
            argname[num] = toupper(letter);
            num++;
        }
        argname[num] = 0;
    }
    num = 0;
    found = 0;
    while (strlen(helptabs[num].name) != 0) {
        found = strcmp(argname, helptabs[num].name);
        if (found == 0) {
            found = 1;
            break;
        }
        found = 0;
        num++;
    }
    if (found != 0) {
        showhelp(helptabs[num].num);
    } else {
        errhelp();
    }
}

/* QUIT, leave and ask whether to save */
cmdquit()
{
    if (libopen != 0 && nmods != 0) {
        ask(asksave, 1);
        if (*cmdptr == 'y' || *cmdptr == 'Y') {
            if (corrupt == 0) {
                savelib();
                swaplibs();
            } else {
                errcorr(libname);
                showerr();
                ask(anykey, 2);
            }
        }
    }
    quitting = 1;
}

/* EXIT, save and leave */
cmdexit()
{
    if (libopen != 0 && nmods != 0) {
        if (corrupt == 0) {
            savelib();
            swaplibs();
        } else {
            errcorr(libname);
            showerr();
            ask(anykey, 2);
        }
    }
    quitting = 1;
}

/* REP, replace one module or all modules from an object file */
cmdrep()
{
    int found;

    if (libopen != 0 && nmods > 0) {
        if (*cmdptr == 0) {
            strcpy(modname, curmod->name);
        } else {
            if (*cmdptr == ' ' || *cmdptr == '\t') {
                cmdptr++;
            }
            getname();
        }
        if (strcmp(modname, "all") == 0 || strcmp(modname, "ALL") == 0) {
            isall = 1;
        }
        *cmdptr = ' ';
        cmdptr++;
        ask(askobj, 1);
        found = openobj();
        if (found) {
            repmods();
        }
    } else {
        errcmd();
    }
}

/* TOP, highlight the first module */
cmdtop()
{
    int line;

    line = 1;
    botmod = topmod = firstmod;
    curmod = topmod;
    while (line != LISTLINES && botmod->next != 0) {
        botmod = botmod->next;
        line++;
    }
}

/* BOT, highlight the last module */
cmdbot()
{
    int line;

    line = 1;
    botmod = firstmod;
    while (botmod->next != 0) {
        botmod = botmod->next;
    }
    curmod = botmod;
    topmod = botmod;
    while (line != LISTLINES && topmod->prev != 0) {
        topmod = topmod->prev;
        line++;
    }
}
