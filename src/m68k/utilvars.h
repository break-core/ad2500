/*
 * Command line and symbol listing.
 *
 * Kept apart from globals.h because the compiler runs out of memory when a
 * large module declares every global.
 */

/* Offsets in a symbol table entry that is reached through a character pointer */
#define SYMVAL 0x20
#define SYMSEG 0x2A
#define SYMSECT 0x2C
#define SYMF2D 0x2D
#define SYMF2E 0x2E
#define SYMF2F 0x2F
#define SYMF30 0x30
#define SYMF31 0x31
#define SYMLINE 0x36
#define SYMID 0x38

/* Set in the byte at SYMF30 once the symbol was listed */
#define LISTED 0x40

#define NBUCKETS 64

/* Clears the case bit of a letter */
#define UPPER 0xDF

/* Command line */
extern char *argp;     /* 3DF6, scan position in an argument */
extern char hadopt;    /* 32CB, a listing option was found before the file names */
extern char asknames;  /* 326C, the file names are asked for the first time */
extern char srcname[]; /* 3346 */
extern char lstdir[];  /* 3378, folder for the disk listing */
extern int differs;    /* 4002, the file names are different */
extern int opfound;    /* 4000, also used as a scratch flag */

/*
 * Symbol being listed. The other modules declare it as a pointer to struct sym
 * in symptr.h. Here it is a character pointer, because the code of symlist
 * shows that.
 */
extern char *cursym; /* 3D9A */

/* Symbol listing */
extern long sympos;    /* 4124, position of the symbols in the object file */
extern char xrefcols;  /* 32AE, references on a line */
extern char refcol;    /* 32AF, references on this line so far */
extern char refid1;    /* 32A3, number of the symbol, low byte */
extern char refid2;    /* 32A4 */
extern char reffirst;  /* 32A5, start with the first cross reference block */
extern char refend;    /* 32A6, no blocks left */
extern int refline;    /* 415A, line of the reference found */
extern char xrefbeg[]; /* 39AB, pointer to the first cross reference block */
extern int isabove;    /* 4038, the symbol sorts after the best one so far */
extern int isbelow;    /* 403A, it sorts before it */
extern char flag3268;  /* 3268, hex digits of a segment, 0 for the 68000 */
extern char flag3269;  /* 3269, half of it */
extern char flag326b;  /* 326B, half of flag326a */

extern int olddel; /* 4190, result of the delimiter tests */
