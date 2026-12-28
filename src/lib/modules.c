/*
 * List of the modules in the open library, and ADD and REP.
 *
 * Module at 0652:0002 (linear 06522) in the target.
 */

#include "globals.h"
#include "objfile.h"

#define FILELEN 50   /* longest name of an object file */
#define NAMEMAX 32   /* longest name of a module */
#define GLOBLEN 0x3B /* bytes of a global symbol in a file */
#define MAXMODS 256

extern char msgadd[];
extern char msgrep[];

extern char *calloc();
extern long lseek();

/* Get memory for a new module */
struct module *newmod()
{
    g_ptr = calloc(1, sizeof(struct module));
    return g_ptr;
}

/* Find a module by name. Returns 0 when there is none */
struct module *findmod(name)
char *name;
{
    struct module *mod;
    int order;

    order = 0;
    mod = firstmod;
    for (;;) {
        if (mod == 0) {
            break;
        }
        order = strcmp(name, mod->name);
        if (order == 0) {
            break;
        } else {
            mod = mod->next;
        }
    }
    return mod;
}

/* Put a module into the list, which is sorted by name */
insmod(new)
struct module *new;
{
    int order;
    struct module *mod;

    order = 0;
    mod = firstmod;
    if (mod == 0) {
        topmod = firstmod = new;
        curmod = firstmod;
        botmod = firstmod;
    } else {
        for (;;) {
            order = strcmp(new->name, mod->name);
            if (order > 0) {
                if (mod->next != 0) {
                    mod = mod->next;
                } else {
                    mod->next = new;
                    new->prev = mod;
                    break;
                }
            }
            if (order < 0) {
                new->next = mod;
                new->prev = mod->prev;
                mod->prev = new;
                if (new->prev != 0) {
                    mod = new->prev;
                    mod->next = new;
                } else {
                    firstmod = new;
                }
                break;
            }
        }
    }
    showmod(new);
}

/* Take a module out of the list and free it */
unlinkm(old)
struct module *old;
{
    struct module *mod;

    nexterns -= extcount[old->num];
    nglobals -= globcnt[old->num];
    nsects -= sectcnt[old->num];
    if (globcnt[old->num] != 0) {
        delglobs(old);
    }
    if (old == firstmod) {
        if (nmods != 1) {
            mod = old->next;
            mod->prev = 0;
            firstmod = mod;
        } else {
            curmod = firstmod = 0;
            topmod = firstmod;
            botmod = firstmod;
        }
    } else if (old->next == 0) {
        mod = old->prev;
        mod->next = 0;
    } else {
        mod = old->prev;
        mod->next = old->next;
        mod = old->next;
        mod->prev = old->prev;
    }
    free(old);
    if ((nmods -= 1) == 0) {
        redraw = 1;
    }
}

/* Free the whole list */
freemods()
{
    struct module *mod;

    mod = firstmod;
    while (mod != 0) {
        firstmod = mod->next;
        free(mod);
        mod = firstmod;
    }
    topmod = firstmod;
    botmod = firstmod;
    curmod = firstmod;
}

/* Take the global symbols of a module out of the symbol table */
delglobs(mod)
struct module *mod;
{
    int fd;
    int count;
    char *name;

    if (mod->infile != 0) {
        fd = openfile(filetab[mod->num], 0);
        name = filetab[mod->num];
    } else {
        fd = openfile(libname, 0);
        name = libname;
    }
    ltemp = globpos[mod->num];
    count = globcnt[mod->num];
    ltemp = lseek(fd, ltemp, 0);
    g_index2 = 0;
    while (g_index2 != count) {
        g_count = read(fd, symbuf, GLOBLEN);
        if (g_count != GLOBLEN) {
            errread(name);
        } else {
            delsym(symbuf);
        }
        g_index2++;
    }
    close(fd);
}

/* Take the name of an object file from the command line and look for it. Returns 0 when it isn't
 * there */
openobj()
{
    int num;
    int ok;

    ok = 1;
    num = 0;
    while (*cmdptr != 0) {
        objname[num] = *cmdptr++;
        num++;
    }
    objname[num] = 0;
    setext(objname, 'o', 'b', 'j');
    if (strlen(objname) > FILELEN) {
        errfname();
        ok = 0;
    } else {
        g_index = access(objname, 4);
        if (g_index < 0) {
            g_ptr = objname;
            while (*g_ptr != '.') {
                g_ptr++;
            }
            *g_ptr = 0;
            setext(objname, 'p', 'a', 'k');
            g_index = access(objname, 4);
            if (g_index < 0) {
                erropen(objname);
                ok = 0;
            }
        }
    }
    return ok;
}

/* Take the name of a module from the command line */
getname()
{
    int num;

    num = 0;
    while (*cmdptr != 0) {
        if (num != NAMEMAX) {
            modname[num] = *cmdptr;
            num++;
        }
        cmdptr++;
    }
    modname[num] = 0;
}

/* Add one module or all modules of the object file */
addmods()
{
    int fd;

    ispacked = 0;
    fd = openfile(objname, 0);
    if (fd == -1) {
        erropen(objname);
    } else {
        g_count2 = read(fd, &recbyte, 1);
        if (g_count2 != 1) {
            errread(objname);
        } else {
            if (recbyte != OBJFILE && recbyte != PACKFILE) {
                errobj(objname);
            } else {
                if (isall != 0 && recbyte != PACKFILE) {
                    errpack();
                } else {
                    if (recbyte == PACKFILE) {
                        ispacked = 1;
                    }
                    addobjs(fd);
                }
            }
        }
    }
    close(fd);
}

/* Add modules from the open object file. A module the library has is updated */
addobjs(fd)
int fd;
{
    int num;
    int ok;
    struct module *mod;

    ok = 1;
    exists = 0;
    mod = 0;
    if (ispacked) {
        if (isall) {
            ok = firstobj(fd);
        } else {
            ok = findobj(fd);
            if (ok == 0) {
                badname = modname;
                strcpy(argname, modname);
                strcat(argname, " in file ");
                strcat(argname, objname);
                errfind();
            }
        }
    }
    mod = findmod(modname);
    while (ok != 0) {
        if (mod == 0) {
            mod = newmod();
            if (mod == 0) {
                errmem();
                break;
            }
            exists = 0;
        } else {
            exists = 1;
        }
        if (mod != 0) {
            mod->infile = 1;
            mod->flags = 0;
            if (exists == 0) {
                mod->num = nextnum;
                mod->next = 0;
                mod->prev = 0;
            }
            strcpy(mod->date, datestr);
            if (nused != MAXMODS) {
                g_index = 0;
                while (objname[g_index] != 0) {
                    filetab[mod->num][g_index] = objname[g_index];
                    g_index++;
                }
                filetab[mod->num][g_index] = 0;
                readobj(fd, mod->num);
                if (prefixed != 0) {
                    mod->flags |= 1;
                }
                num = 0;
                while (modname[num] != 0) {
                    mod->name[num] = modname[num];
                    num++;
                }
                mod->name[num] = 0;
                badname = modname;
                ask(msgadd, 5);
                if (exists == 0) {
                    nmods++;
                    nused++;
                    nextnum++;
                    insmod(mod);
                }
                if (isdup != 0) {
                    isdup = 0;
                    unshow(mod);
                    unlinkm(mod);
                }
                if (isall) {
                    showlist();
                    ok = showerr();
                }
            }
        } else if (exists == 0) {
            errmax();
            break;
        }
        if (isall == 0) {
            ok = 0;
        } else if (ok != 0) {
            ok = nextobj(fd, mod->num);
            mod = findmod(modname);
        }
    }
}

/* Copy the name of a file to argname, without its folder and extension */
basename(name)
char *name;
{
    char *start;
    int num;

    start = name;
    while (*name != '.') {
        name++;
    }
    while (*name != '/' && name != start) {
        name--;
    }
    num = 0;
    if (*name == '/') {
        name++;
    }
    while (*name != '.') {
        argname[num] = *name++;
        num++;
    }
    argname[num] = 0;
}

/* Replace one module or all modules from the object file */
repmods()
{
    int fd;

    ispacked = 0;
    fd = openfile(objname, 0);
    if (fd == -1) {
        erropen(objname);
    } else {
        g_count2 = read(fd, &recbyte, 1);
        if (g_count2 != 1) {
            errread(objname);
        } else {
            if (recbyte != OBJFILE && recbyte != PACKFILE) {
                errobj(objname);
            } else {
                if (isall && recbyte != PACKFILE) {
                    errpack();
                } else {
                    if (recbyte == PACKFILE) {
                        ispacked = 1;
                    }
                    repobjs(fd);
                }
            }
        }
    }
    close(fd);
}

/* Replace modules from the open object file */
repobjs(fd)
int fd;
{
    int num;
    int ok;
    struct module *mod;

    exists = 1;
    mod = 0;
    ok = 1;
    if (ispacked) {
        if (isall) {
            ok = firstobj(fd);
        } else {
            ok = findobj(fd);
            if (ok == 0) {
                badname = modname;
                strcpy(argname, modname);
                strcat(argname, " in file ");
                strcat(argname, objname);
                errfind();
            }
        }
    }
    mod = findmod(modname);
    while (ok != 0) {
        if (mod == 0) {
            if (isall == 0) {
                badname = modname;
                errundef();
            }
        } else {
            mod->infile = 1;
            mod->flags = 0;
            strcpy(mod->date, datestr);
            g_index = 0;
            while (objname[g_index] != 0) {
                filetab[mod->num][g_index] = objname[g_index];
                g_index++;
            }
            filetab[mod->num][g_index] = 0;
            readobj(fd, mod->num);
            if (prefixed != 0) {
                mod->flags |= 1;
            }
            num = 0;
            while (modname[num] != 0) {
                mod->name[num] = modname[num];
                num++;
            }
            badname = modname;
            ask(msgrep, 5);
            mod->name[num] = 0;
            if (isdup != 0) {
                isdup = 0;
                unshow(mod);
                unlinkm(mod);
            } else {
                showmod(mod);
            }
            if (isall) {
                showlist();
                ok = showerr();
            }
        }
        if (isall == 0) {
            ok = 0;
        } else if (ok != 0) {
            ok = nextobj(fd, mod->num);
            mod = findmod(modname);
        }
    }
}
