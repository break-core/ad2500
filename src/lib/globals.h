/*
 * Shared globals of the librarian, with their DGROUP addresses.
 */

#define NAMELEN 128 /* bytes of a file name or a line */

/* One module of the open library */
struct module {
    char name[33];
    char date[9];        /* 21, see datestr */
    int num;             /* 2A, its place in the tables of files */
    int infile;          /* 2C, it comes from an object file */
    int flags;           /* 2E */
    struct module *next; /* 30 */
    struct module *prev; /* 34 */
};

/* Flags */
extern int scrfail;      /* 1A10, the display could not be set up */
extern int iserror;      /* 1A12, errmsg waits to be shown */
extern int showarg;      /* 1A14, show argname after it, not the command line */
extern int quitting;     /* 1A16, the program ends */
extern int redraw;       /* 1A1A, the module list changed */
extern int isnew;        /* 1A1C, the library file doesn't exist yet */
extern int libopen;      /* 1A24, a library is open */
extern int nmods;        /* 1A26, its modules */
extern int nexterns;     /* 1A28, its external symbols */
extern int nglobals;     /* 1A2A, its global symbols */
extern int nsects;       /* 1A2C, its sections */
extern int nextnum;      /* 1A2E, number for the next module */
extern int nomem;        /* 1A30, getmem found no memory */
extern int nused;        /* 1A3A, numbers in use, at most 256 */
extern int isall;        /* 1A48, the command is for all modules */
extern int corrupt;      /* 1A4E, the library can't be saved */
extern int isdup;        /* 1A50, a global symbol is defined twice */
extern int incmd;        /* 1A52, a command is running */
extern int g_index;      /* 1A54 */
extern unsigned memleft; /* 2062, bytes left in the block of getmem */
extern char recsize;     /* 206B, for the linker, from the object file */
extern char fillchar;    /* 206C, for the linker, from the object file */

/* Texts */
extern char *errmsg;   /* 207E, error to show */
extern char *cmdptr;   /* 2082, place in the command line */
extern char *badname;  /* 2086, name of the module that wasn't found */
extern char *iobuf;    /* 208E */
extern char *iobuf2;   /* 2092 */
extern char argname[]; /* 20A6, name from the command line */
extern char cmdline[]; /* 2126, line the user typed */
extern char libname[]; /* 230A, file of the library */
extern char tmpname[]; /* 238A, file the library is written to */
extern char modname[]; /* 240A, name of a module */
extern char datestr[]; /* 242B, date as MM-DD-YYYY without the dashes */

extern long ltemp; /* 56CB */

/* Module list */
extern struct module *curmod;   /* 72EB, the highlighted one */
extern struct module *topmod;   /* 72EF, first one on the display */
extern struct module *botmod;   /* 72F3, last one on the display */
extern struct module *firstmod; /* 72F7 */
