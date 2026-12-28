/*
 * Globals for reading object files and libraries.
 */

/* Libraries */
#define MAXLIBS 50
#define LIBENT 0x46 /* bytes of a symbol in the list of a library */

extern char libsdone;            /* 1A69, no more library names to ask for */
extern char (*libname)[NAMELEN]; /* 8BE8 */
extern int libnum;               /* 9A4A, library being worked on */
extern int nlibs;                /* 9A4C */
extern int libfd;                /* 9A4E */
extern int filelib[];            /* A054, library a file comes from */
extern int filefd[];             /* 9C54, open object files */

/* Positions in each input file */
extern long globpos[]; /* A696, symbols it defines for others */
extern long codepos[]; /* AA96 guess, records with the code */
extern long allpos[];  /* AE96, all symbols, 0 when it has none */
extern long sectpos;   /* A282, sections of the current file */

/* Global symbols */
extern struct sym *newsym; /* 8BFC */
extern int nglobs;         /* 99E8, in the file */
extern int nexts;          /* 99EA, external symbols in the file */
extern int hash;           /* 99C0 */

/* Section read from a file, 0x46 bytes. The file has 55 of them, without the unused ones */
struct sect {
    char name[SYMLEN];
    char val[10];   /* +20, offset given in the source */
    char seg[2];    /* +2A */
    char f2c[12];   /* +2C, not used here */
    char size[10];  /* +38 */
    char flags;     /* +42 */
    char unused[3]; /* +43 */
};

extern struct sect *secttab; /* B69A, sections of the current file */

/* More about those sections, copied into the section list */
extern char hasaddr[];      /* 1C59, for HASADDR */
extern char sectf58[];      /* 1D59, for the last byte, meaning not known */
extern char sectf21[];      /* 1E59, for NOCODE */
extern char sectflg[];      /* 1F59, for FLAGS */
extern char startadr[][10]; /* 20DD, for ADDR */
extern char startseg[][2];  /* 2ADD, for ADDRSEG */
extern char *newsect;       /* 8C80, next entry of the section list to fill */
