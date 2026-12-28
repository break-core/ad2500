/*
 * Line loop and label entry.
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
#define SYMF32 0x32
#define SYMLINE 0x36
#define SYMID 0x38

/* Blocks of a hash bucket */
#define MAXBLK 35

/* Block of local labels, a link to the next block and then the entries */
#define LOCHDR 8
#define LOCPERBL 100
#define LOCEND (LOCHDR + LOCPERBL * sizeof(struct sym))
#define LOCBLKSZ (LOCEND + sizeof(struct sym) + 4)

/* First character of an entry that ends a block or a range of local labels */
#define LOCNEXT 0x7F
#define LOCSTOP '~'

/* State of the line */
extern char *linebeg; /* 3D8E, start of the line */
extern char macexp;   /* 3299, a macro is being expanded */
extern char macdef;   /* 3298, a macro definition is being stored */
extern char macfirst; /* 3297, look for macros before instructions */
extern char absmode;  /* 328D, labels are absolute, set by ABSOLUTE */
extern char flag15f6; /* 15F6, stop at the first error */
extern char tryhex;   /* 327E */
extern char opstart;  /* 32B0 */

/* COMMENT directive */
extern char commch;  /* 326E, character that ends the block */
extern char incomm;  /* 3271, inside the block */
extern char commend; /* 3272, the block ends on this line */

/*
 * Symbol entered by addsym. main.c declares it as a pointer to struct sym.
 * Here it is a character pointer, because the code of alignpc shows that.
 */
extern char *cursym2; /* 3D9E */
#define SYM(p) ((struct sym *)(p))

/* Labels */
extern char isvar;        /* 32C4, set by VAR, SET or a similar directive, so it can change */
extern char haslocal;     /* 32C1, local labels since the last global one */
extern unsigned symcount; /* 415C, number of the next symbol */
extern int cnt1622;       /* 1622 */

/* Local label blocks. Each range of labels starts with an entry named ~ */
extern char *locnew;  /* 3E02, block being filled */
extern char *locend;  /* 3E06, its end */
extern char *locnext; /* 3E0A, next entry */
extern char *loctop;  /* 3E12, block of the current range */

/* Messages of main.c */
extern char msgcond[]; /* 0F59 */
extern char msgendm[]; /* 0FA3 */

/* Flags with unknown meaning, named by address */
extern char opt15d0;  /* 15D0 */
extern char flag1606; /* 1606 */
extern char flag1611; /* 1611 */
extern char flag1613; /* 1613 */
extern char flag1616; /* 1616 */
extern char condlst;  /* 3275 */
extern char flag327a; /* 327A */
extern char flag327f; /* 327F */
extern char flag3282; /* 3282 */
extern char flag329e; /* 329E */
extern char asclst;   /* 32B1 */
extern char flag32b5; /* 32B5 */
extern char flag32b6; /* 32B6 */
extern char flag32c8; /* 32C8 */
extern char flag32cd; /* 32CD */
