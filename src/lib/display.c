/*
 * The display, input from the keyboard, the date and small file services.
 *
 * Module at 0195:000A (linear 0195A) in the target.
 */

#include "globals.h"
#include "curses.h"

#define LISTLEN 16    /* modules on the display */
#define LINELEN 80    /* longest line to type */
#define BLOCK 0xFF80  /* bytes getmem takes from the system at once */
#define BINARY 0x8000 /* mode bit of files without translation */
#define BACKSPACE 8

/* Date and time as localtime gives it */
struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
};

extern char banner[];
extern char anykey[];
extern char *hlpadd[], *hlpdel[], *hlpexit[], *hlphelp[], *hlpnew[], *hlpquit[], *hlprep[],
    *hlpstat[], *hlptop[], *hlpbot[];

extern int sectcnt[];  /* 1A62 */
extern int extcount[]; /* 1C62 */
extern int globcnt[];  /* 1E62 */
extern int listrow;    /* 1A20, place on the display while the list is drawn */
extern int listcol;    /* 1A22 */
extern char g_byte;    /* 2068 */
extern char *memptr;   /* 208A, next free byte for getmem */

/* Value showval shows */
extern union {
    char c;
    int i;
    long l;
} dbgval; /* 76FF */

extern WINDOW *mainwin; /* 72E3, list of the modules, help and statistics */
extern WINDOW *cmdwin;  /* 72E7, command line and messages */

extern char *malloc();
extern struct tm *localtime();

/* Set up the display */
opendisp()
{
    mainwin = 0;
    cmdwin = 0;
    savetty();
    initscr();
    noecho();
    mainwin = newwin(18, 80, 3, 0);
    if (mainwin == 0) {
        scrfail = 1;
        return;
    }
    cmdwin = newwin(2, 80, 22, 0);
    if (cmdwin == 0) {
        scrfail = 1;
        return;
    }
    clrlist();
    heading();
}

/* Write the banner and the heading of the module list */
heading()
{
    clear();
    addstr(banner);
    addstr("    Module Name                         ");
    addstr("  ext      glb      sec         date");
    refresh();
}

/* Give the display back */
closdisp()
{
    resetty();
    endwin();
}

/* Show the module list */
showlist()
{
    drawlist();
    redraw = 0;
}

/* Show the waiting error and a text. Mode 1 reads a line into cmdline, any other a key */
prompt(text, mode)
char *text;
int mode;
{
    if (quitting == 0) {
        wmove(cmdwin, 0, 0);
        wrefresh(cmdwin);
        wclrtobot(cmdwin);
        wrefresh(cmdwin);
        waddstr(cmdwin, text);
        if (iserror != 0) {
            wmove(cmdwin, 1, 0);
            wrefresh(cmdwin);
            waddstr(cmdwin, errmsg);
            if (showarg != 0) {
                waddstr(cmdwin, argname);
            } else {
                waddstr(cmdwin, cmdline);
            }
            wrefresh(cmdwin);
            if (quitting == 0) {
                wmove(cmdwin, 0, 16);
            }
            iserror = 0;
            showarg = 0;
        }
        wrefresh(cmdwin);
        if (mode == 1) {
            readline(cmdline);
        } else {
            g_byte = wgetch(cmdwin);
        }
    } else {
        wclear(cmdwin);
    }
    wrefresh(cmdwin);
}

/*
 * Reads a line. As the first key of a command, K moves the bar up and J moves it down
 * BUG: the help screens say it's the other way around
 */
readline(line)
char *line;
{
    char c;
    int len;

    len = 0;
    c = 0;
    line[0] = 0;
    while (line[0] == 0) {
        while (c != '\n' && len < LINELEN) {
            c = wgetch(cmdwin) & 0x7F;
            if (c != '\n') {
                if (len == 0) {
                    if (c != 'j' && c != 'J' && c != 'k' && c != 'K') {
                        echo();
                        waddch(cmdwin, c);
                        noecho();
                        wrefresh(cmdwin);
                    } else {
                        if (incmd != 0) {
                            goto show;
                        }
                    }
                } else {
                show:
                    echo();
                    waddch(cmdwin, c);
                    noecho();
                    wrefresh(cmdwin);
                }
            }
            if (c == BACKSPACE) {
                if (len == 0) {
                    curright();
                } else {
                    waddch(cmdwin, ' ');
                    curleft();
                    wrefresh(cmdwin);
                    len--;
                }
            } else {
                line[len] = c;
                len++;
            }
            if (nmods > 1 && len == 1 && incmd == 0) {
                if (c == 'k' || c == 'K') {
                    barup();
                    len--;
                } else {
                    if (c == 'j' || c == 'J') {
                        bardown();
                        len--;
                    }
                }
            }
        }
    }
    if (c != '\n' && len == LINELEN) {
        errline();
    }
    noecho();
    len--;
    line[len] = 0;
}

/* Move the cursor of the command line to the left */
curleft()
{
    int x;
    int y;

    getyx(cmdwin, y, x);
    wmove(cmdwin, y, x - 1);
    wrefresh(cmdwin);
}

/* Move the cursor of the command line to the right */
curright()
{
    int x;
    int y;

    getyx(cmdwin, y, x);
    wmove(cmdwin, y, x + 1);
    wrefresh(cmdwin);
}

/* Show a text and dbgval, then wait for a key. Nothing calls this, so it's probably left over from
 * testing */
showval(text, type)
char *text;
int type;
{
    wmove(cmdwin, 0, 0);
    wrefresh(cmdwin);
    wclear(cmdwin);
    wrefresh(cmdwin);
    wprintw(cmdwin, "%s", text);
    switch (type) {
    case 0:
        wprintw(cmdwin, " %x\n", dbgval.c);
        break;
    case 1:
        wprintw(cmdwin, " %x\n", dbgval.i);
        break;
    case 2:
        wprintw(cmdwin, " %lx\n", dbgval.l);
        break;
    default:
        waddstr(cmdwin, "\n");
        break;
    }
    waddch(cmdwin, ' ');
    waddstr(cmdwin, anykey);
    wrefresh(cmdwin);
    g_byte = wgetch(cmdwin);
}

/* Show help screen num and wait for a key */
showhelp(num)
int num;
{
    int i;
    int y;
    int x;

    i = 0;
    wclear(mainwin);
    wrefresh(mainwin);
    switch (num) {
    case 0:
        y = 2;
        x = 12;
        while (strlen(hlpadd[i]) != 0) {
            mvwaddstr(mainwin, y, x, hlpadd[i]);
            y++;
            i++;
        }
        break;
    case 1:
        y = 4;
        x = 12;
        while (strlen(hlpdel[i]) != 0) {
            mvwaddstr(mainwin, y, x, hlpdel[i]);
            y++;
            i++;
        }
        break;
    case 2:
        y = 6;
        x = 12;
        while (strlen(hlpexit[i]) != 0) {
            mvwaddstr(mainwin, y, x, hlpexit[i]);
            y++;
            i++;
        }
        break;
    case 3:
        y = 3;
        x = 12;
        while (strlen(hlphelp[i]) != 0) {
            mvwaddstr(mainwin, y, x, hlphelp[i]);
            y++;
            i++;
        }
        break;
    case 4:
        y = 4;
        x = 12;
        while (strlen(hlpnew[i]) != 0) {
            mvwaddstr(mainwin, y, x, hlpnew[i]);
            y++;
            i++;
        }
        break;
    case 5:
        y = 5;
        x = 12;
        while (strlen(hlpquit[i]) != 0) {
            mvwaddstr(mainwin, y, x, hlpquit[i]);
            y++;
            i++;
        }
        break;
    case 6:
        y = 2;
        x = 12;
        while (strlen(hlprep[i]) != 0) {
            mvwaddstr(mainwin, y, x, hlprep[i]);
            y++;
            i++;
        }
        break;
    case 7:
        y = 5;
        x = 12;
        while (strlen(hlpstat[i]) != 0) {
            mvwaddstr(mainwin, y, x, hlpstat[i]);
            y++;
            i++;
        }
        break;
    case 8:
        y = 6;
        x = 12;
        while (strlen(hlptop[i]) != 0) {
            mvwaddstr(mainwin, y, x, hlptop[i]);
            y++;
            i++;
        }
        break;
    default:
        y = 6;
        x = 12;
        while (strlen(hlpbot[i]) != 0) {
            mvwaddstr(mainwin, y, x, hlpbot[i]);
            y++;
            i++;
        }
        break;
    }
    box(mainwin, '*', '*');
    wrefresh(mainwin);
    prompt(anykey, 2);
    redraw = 1;
}

/* Show the counts of the library and wait for a key */
showstat()
{
    wclear(mainwin);
    wrefresh(mainwin);
    wmove(mainwin, 5, 1);
    if (libopen) {
        wprintw(mainwin, "\t\t\tLibrary Name : %s\n", libname);
    } else {
        wprintw(mainwin, "\t\t\tNo Library Open\n");
    }
    wprintw(mainwin, "\n\n");
    wprintw(mainwin, "\t\t\tNumber of Externals : %4d\n", nexterns);
    wprintw(mainwin, "\t\t\tNumber of Globals   : %4d\n", nglobals);
    wprintw(mainwin, "\t\t\tNumber of Modules   : %4d\n", nmods);
    box(mainwin, '*', '*');
    wrefresh(mainwin);
    prompt(anykey, 2);
    wrefresh(mainwin);
    redraw = 1;
}

/* Forget which modules are on the display */
clrlist()
{
    topmod = 0;
    botmod = 0;
    curmod = 0;
}

/* Draw the module list from topmod, with the bar on curmod */
drawlist()
{
    int num;
    int count;
    struct module *mod;

    num = 0;
    if (redraw) {
        wclear(mainwin);
        wrefresh(mainwin);
    }
    if (topmod == 0) {
        if (libopen != 0) {
            wmove(mainwin, 8, 22);
            wrefresh(mainwin);
            waddstr(mainwin, "Library Currently Open : ");
            waddstr(mainwin, libname);
            wmove(mainwin, 9, 22);
            wrefresh(mainwin);
            waddstr(mainwin, "No Modules");
        } else {
            wmove(mainwin, 8, 27);
            wrefresh(mainwin);
            waddstr(mainwin, "No Library Currently Open");
        }
        wrefresh(mainwin);
    } else {
        count = 0;
        wmove(mainwin, 1, 4);
        wrefresh(mainwin);
        getyx(mainwin, listrow, listcol);
        mod = topmod;
        do {
            wmove(mainwin, listrow, listcol);
            wrefresh(mainwin);
            if (count != 0) {
                mod = mod->next;
            }
            if (mod == curmod) {
                wstandout(mainwin);
            }
            wprintw(mainwin, "%-32s", mod->name);
            num = mod->num;
            wprintw(mainwin, "   %6d", extcount[num]);
            wprintw(mainwin, "   %6d", globcnt[num]);
            wprintw(mainwin, "   %6d   ", sectcnt[num]);
            for (num = 0; num <= 7; num++) {
                if (num == 2) {
                    waddch(mainwin, '/');
                    waddch(mainwin, mod->date[num]);
                } else {
                    if (num == 3) {
                        waddch(mainwin, mod->date[num]);
                        waddch(mainwin, '/');
                    } else {
                        waddch(mainwin, mod->date[num]);
                    }
                }
            }
            if (mod == curmod) {
                wstandend(mainwin);
            }
            count++;
            if (count != LISTLEN && mod == botmod) {
                if (mod->next != 0) {
                    botmod = mod->next;
                }
            }
            listrow++;
        } while (botmod != mod && count < LISTLEN);
        if (botmod != mod) {
            botmod = mod;
        }
    }

    /* BUG: they never set count when there are no modules */
    if (count < LISTLEN) {
        wclrtobot(mainwin);
    }
    box(mainwin, '*', '*');
    wrefresh(mainwin);
}

/* Move the bar up */
barup()
{
    int moved;

    moved = 0;
    if (curmod == topmod) {
        if (topmod != firstmod) {
            curmod = curmod->prev;
            topmod = curmod;
            moved = 1;
        }
    } else {
        curmod = curmod->prev;
    }
    if (nmods > LISTLEN && moved != 0) {
        botmod = botmod->prev;
    }
    drawlist();
}

/* Move the bar down */
bardown()
{
    int moved;

    moved = 0;
    if (curmod == botmod) {
        if (botmod->next != 0) {
            curmod = curmod->next;
            botmod = curmod;
            moved = 1;
        }
    } else {
        curmod = curmod->next;
    }
    if (nmods > LISTLEN && moved != 0) {
        topmod = topmod->next;
    }
    drawlist();
}

/* Take a module off the display before it leaves the list */
unshow(mod)
struct module *mod;
{
    if (mod == topmod) {
        if (topmod->next == 0) {
            topmod = topmod->prev;
        } else {
            topmod = topmod->next;
        }
    }
    if (mod == curmod) {
        if (curmod->next == 0) {
            curmod = curmod->prev;
        } else {
            curmod = curmod->next;
        }
    }
    if (mod == botmod) {
        if (botmod->next == 0) {
            botmod = botmod->prev;
        } else {
            botmod = botmod->next;
        }
    }
}

/* Put the bar on a module, and scroll the list when it isn't on the display */
showmod(new)
struct module *new;
{
    int i;
    int shown;
    int pos; /* place after the top of the display */
    struct module *mod;

    pos = -1000;
    shown = 0;
    mod = firstmod;
    while (new != mod) {
        if (mod == topmod) {
            shown = 1;
            pos = 0;
        } else {
            if (mod == botmod) {
                shown = 0;
            }
        }
        pos++;
        mod = mod->next;
    }
    if (shown == 0) {
        if (nmods > LISTLEN) {
            if (pos > 0) {
                pos -= LISTLEN;
                for (i = 0; i <= pos; i++) {
                    topmod = topmod->next;
                }
            } else {
                topmod = new;
            }
        } else {
            if (pos <= 0) {
                topmod = new;
            }
        }
        botmod = new;
    }
    curmod = new;
}

/* Show a text. Mode 1 reads a line to cmdptr, mode 2 a key. Any other shows badname after it */
ask(text, mode)
char *text;
int mode;
{
    if (quitting == 0) {
        if (mode == 1 || mode == 2) {
            wmove(cmdwin, 0, 0);
            wrefresh(cmdwin);
            if (mode == 1) {
                wclrtobot(cmdwin);
            } else {
                wclrtoeol(cmdwin);
            }
            wrefresh(cmdwin);
            waddstr(cmdwin, text);
            wrefresh(cmdwin);
            if (mode == 1) {
                readline(cmdptr);
            } else {
                g_byte = wgetch(cmdwin);
            }
        } else {
            wmove(cmdwin, 1, 0);
            wclrtoeol(cmdwin);
            wrefresh(cmdwin);
            waddstr(cmdwin, text);
            waddstr(cmdwin, badname);
            wrefresh(cmdwin);
        }
    }
}

/* Show the waiting error */
showerr()
{
    if (iserror != 0) {
        mvwaddstr(cmdwin, 1, 0, errmsg);
        wclrtoeol(cmdwin);
        if (showarg != 0) {
            waddstr(cmdwin, argname);
        }
        wrefresh(cmdwin);
        iserror = 0;
        showarg = 0;
    }
    return 1;
}

/* Write a date to datestr as MMDD19YY */
setdate(now)
long now;
{
    int num;
    struct tm *date;

    date = localtime(&now);
    num = date->tm_mon + 1;
    num = tobcd(num);
    datestr[0] = ((num & 0xF0) >> 4) + '0';
    datestr[1] = (num & 15) + '0';
    num = date->tm_mday;
    num = tobcd(num);
    datestr[2] = ((num & 0xF0) >> 4) + '0';
    datestr[3] = (num & 15) + '0';
    num = date->tm_year;
    num = tobcd(num);
    datestr[4] = '1';
    datestr[5] = '9';
    datestr[6] = ((num & 0xF0) >> 4) + '0';
    datestr[7] = (num & 15) + '0';
    datestr[8] = 0;
}

/* Convert a number to four BCD digits */
tobcd(num)
int num;
{
    int left;
    int bcd;

    left = num;
    bcd = 0;
    while (left != 0) {
        bcd++;
        if ((bcd & 0xF) == 0xA) {
            bcd = bcd - 0xA + 0x10;
            if ((bcd & 0xF0) == 0xA0) {
                bcd = bcd - 0xA0 + 0x100;
                if ((bcd & 0xF00) == 0xA00) {
                    bcd = bcd - 0xA00 + 0x1000;
                }
            }
        }
        left--;
    }
    return bcd;
}

/* Create a file */
newfile(name, mode)
char *name;
int mode;
{
    int fd;

    mode = 0;
    fd = creat(name, mode | BINARY);
    return fd;
}

/* Open a file */
openfile(name, mode)
char *name;
int mode;
{
    int fd;

    fd = open(name, mode | BINARY);
    return fd;
}

/* Put the temporary file in the place of the library */
swaplibs()
{
    int res;

    if (isnew == 0) {
        res = remove(libname);
        if (res < 0) {
            errdel();
        }
    }
    res = rename(tmpname, libname);
    if (res < 0) {
        errnew();
    }
}

/* Give a file name the extension abc when it has none. Always returns 0 */
setext(name, a, b, c)
char *name;
char a;
char b;
char c;
{
    int res;
    int i;

    res = 0;
    i = 0;
    while (name[i] != '\n' && name[i] != 0) {
        i++;
    }
    while (name[i] != '.' && name[i] != '/' && i != 0) {
        i--;
    }
    if (name[i] != '.') {
        while (name[i] != '\n' && name[i] != 0) {
            i++;
        }
        name[i] = '.';
        name[i + 1] = a;
        name[i + 2] = b;
        name[i + 3] = c;
        name[i + 4] = 0;
    } else {
        while (name[i] != '\n' && name[i] != 0) {
            i++;
        }
        name[i] = 0;
    }
    return res;
}

/* Get memory from a large block. Sets nomem when there is none left */
char *getmem(size)
int size;
{
    char *ptr;
    unsigned len;

    nomem = 0;
    len = size;
    len = (len | 3) + 1;
    if (memleft >= len + 4) {
        ptr = memptr;
        memptr = memptr + len + 4;
        memleft -= len + 4;
    } else {
        memptr = malloc(BLOCK);
        ptr = memptr;
        if (ptr == 0) {
            nomem = 1;
        }
        memptr = memptr + len + 4;
        memleft = BLOCK - (len + 4);
    }
    return ptr;
}
