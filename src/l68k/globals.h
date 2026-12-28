/*
 * Globals shared between modules of the linker.
 *
 * The comments give the address in the data segment of the original.
 */

/* Command line */
extern int argcnt;    /* 9A3E */
extern char **argvec; /* 999C */
extern char **envvec; /* 99A0 */

extern int nblocks;   /* 03C0, blocks of memory in use */
extern long exitcode; /* A286, exit code of the program */
extern int nerrors;   /* 99DA */
extern int wrerr;     /* 99BC, an output file could not be written */

/* Input lines */
extern char fromargs; /* 1A78, read them from the command line */
extern char fromfile; /* 1A79, read them from a command file */
extern char *argp;    /* 8C5C, current argument */
extern char *cmdptr;  /* 8C60, position in the command file */
extern char quiet;    /* 1A7D, don't show the lines of the command file */

/* Scratch variables reused by many routines */
extern char g_byte;     /* 1A62, single bytes */
extern char g_byte2;    /* 1A63 */
extern char g_byte3;    /* 1A64 */
extern char g_char;     /* 1A65 */
extern char *g_ptr;     /* 8BC8 */
extern char *g_ptr2;    /* 8BCC */
extern char *text1;     /* 8BD0, texts being compared */
extern char *text2;     /* 8BD4 */
extern int differs;     /* 99E2 */
extern int g_count;     /* 99A4 */
extern int g_index;     /* 99A6 */
extern int g_index2;    /* 99A8 */
extern int g_count2;    /* 99AA */
extern int g_count3;    /* 99AC */
extern int g_index3;    /* 99B2 */
extern int g_index4;    /* 99B4 */
extern unsigned itemp;  /* A254 */
extern unsigned itemp2; /* A256 */
extern unsigned itemp3; /* A258 */
extern unsigned itemp4; /* A25A */
extern unsigned itemp5; /* A25C */
extern unsigned carry;  /* A25E */
extern long ltemp;      /* A27A */
extern long ltemp2;     /* A28E */

/* Listing */
extern char lstflags; /* 1A6C, bit 0 terminal, bit 1 printer, bit 2 disk */
extern int lstfd;     /* 99EC */
extern char *linebuf; /* 8BEC, line being made */
extern char *lineptr; /* 8BF0 */
extern char *lstbuf;  /* 8C0C, buffer of the listing file */
extern char *lstptr;  /* 8C08 */
extern char *lstend;  /* 8C10 */

/* Global symbol, 0x3D bytes. cursym is a character pointer, as in the assembler */
#define SYMLEN 32
#define SYMVAL 0x20   /* offset of the value, 10 bytes, low byte first */
#define SYMSEG 0x2A   /* offset of its segment, 2 bytes */
#define SYMSECT 0x2C  /* offset of the number of its section */
#define SYMF2D 0x2D   /* offset of a flag byte */
#define SYMF30 0x30   /* offset of a flag byte */
#define SYMFILE 0x3A  /* offset of the number of the file that defines it */
#define SYMFILE2 0x3B /* the same in two bytes, only in the hash table */
#define LISTED 0x40   /* set in it once the symbol was listed */
#define SYMFINAL 0x10 /* set in it once the value has the start of its section added */

struct sym {
    char name[SYMLEN];
    char rest[0x1D]; /* not known yet */
};

/* Hash bucket of global symbols, 0x98 bytes. The assembler has the same one */
#define SYMPERBLK 5
#define NBUCKETS 64

struct bucket {
    struct sym *blk[35]; /* +00, blocks of SYMPERBLK symbols */
    struct sym *next;    /* +8C */
    int nblk;            /* +90, index of the last block */
    int f92;             /* +92 */
    int last;            /* +94, symbols in the last block */
    int f96;             /* +96 */
};

extern struct bucket *hashtab; /* B696 */
extern char *symname;          /* 8C00, name being looked up */
extern struct sym *symp;       /* 8C04 */
extern char *cursym;           /* 8BF8, symbol found */
extern int symfound;           /* 99E0 */
extern int nblk;               /* 99E6 */
extern int blkidx;             /* 99E4 */

/* Input files */
#define NAMELEN 50
#define INLEN 0x2000
#define MAXFILES 256

extern int nfiles;     /* 99DE */
extern int filenum;    /* 99D8, file being worked on */
extern int lastfile;   /* 99DC */
extern char *filename; /* 8BE4, MAXFILES names of NAMELEN letters */
extern long extpos[];  /* A296, external symbols of a library module, 0 for an object file */
extern int infd;       /* 99F2 */
extern int inread;     /* 99B0, bytes in the last read */
extern int inlast;     /* 99F4, the buffer holds the end of the file */
extern int ineof;      /* 9A12, read past the end */
extern int ineof2;     /* 9A14 */
extern char *inbuf;    /* 8C1C */
extern char *inend;    /* 8C20 */
extern char *inptr;    /* 8C24 */

/* Sections, see sections.h */
#define TEMPLEN 0x39 /* name of a temporary file */

extern char *sectlist[];         /* 8C84, section list of each file */
extern int sectcnt[];            /* 9E54, sections in each file */
extern char *sectp;              /* 8BD8 */
extern int sectno;               /* 9A02, number of output sections */
extern char sectload[][10];      /* 7FC8, load address of each output section */
extern char sectaddr[][10];      /* 6BC8, address of each output section */
extern char sectseg[][2];        /* 89C8, segment of each output section */
extern char tempname[][TEMPLEN]; /* 32C8, temporary file of each output section */
extern char secdone[];           /* 2E73, the output section is in the output file or empty */
extern char nextaddr[];          /* 2059, end of the section so far */
extern char nextseg[];           /* 2063 */
extern char loadaddr[];          /* 2065, same for the load address */
extern char loadseg[];           /* 206F */

/* Text after the letters of a temporary file name */
extern char tmpext[]; /* 1C30 */

/* Two letters of the next temporary file name, AA and up */
extern char tmpchr[]; /* 1C37 */
