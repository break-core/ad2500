/*
 * The assembly run: source modules, the object file header, table setup.
 *
 * Kept apart from globals.h because the compiler runs out of memory when a
 * large module declares every global.
 */

/* Offset of the flag byte in a symbol reached through a character pointer */
#define SYMF2D 0x2D

/* Sizes of the tables and buffers made at the start */
#define NBUCKETS 64
#define MAXSECT 0x100
#define NMACTAB 27
#define MODNMLEN 32
#define FRAMELEN 0x12C
#define WORDLEN 0x200
#define MACSPLEN 0x4000
#define TEXTLEN 0x2000
#define OBJLEN 0x2000
#define LSTLEN 0x2000

/* Source modules. MODULE and ENDMOD let one file hold several */
extern char modopen;   /* 32B3, MODULE was seen and its ENDMOD wasn't */
extern char modmore;   /* 32B4, another module can follow */
extern char ismodule;  /* 160E, the source has modules */
extern char modname[]; /* 3865 */
extern FILE *memfp;    /* 4128, only used by the disabled memory report */
extern long modbeg;    /* 412C, source position of the module */
extern long modnext;   /* 4130, source position after it */
extern int modnerr;    /* 1620, errors of all modules */

/* File names */
extern char srcname[]; /* 3346 */
extern char pakname[]; /* 33DC, object file name with the extension PAK */
extern char lstdir[];  /* 3378, folder for the disk listing from the command line */
extern char haslsdir;  /* 15F2, the command line has it */
extern char lsdirsep;  /* 32C5, lstdir has a folder separator */
extern FILE *srcfp;    /* 4188, the source on VMS */

/* Object file header. Positions of its parts are filled in at the end */
extern long hdrpos;     /* 1624, start of the module in the object file */
extern long endpos;     /* 4114, its end */
extern long modsize;    /* 4118 */
extern long extpos;     /* 411C, external symbols */
extern long sectpos;    /* 4120, sections */
extern long sympos;     /* 4124, all symbols, for the linker */
extern char symsout;    /* 1605, set by SYMBOLS and some linker options, all symbols are written */
extern int nexts;       /* 4012, number of external symbols */
extern char linkopts[]; /* 331E, linker options from OPTIONS, one letter each */
extern char fillchar;   /* 1619, set by the FILLCHAR directive */
extern char recsize;    /* 161A, set by the RECSIZE directive */
extern char hasentry;   /* 329C, END gave an entry address */
extern char enttype;    /* 329A, 2 when the entry is in a section */
extern char entsect;    /* 329B, that section */
extern char entseg[];   /* 39A9 */
extern char entval[];   /* 399F, the address, low byte first */
extern char lstmode2;   /* 328A, lstmode while pass 1 runs with 0 */
extern char fromcmd;    /* 160F, the file names came from the command line */
extern char nolstopt;   /* 1610, the command line has no listing option */

/* Ends and starts of the tables */
extern char *parmend;   /* 3D4A */
extern char *macfram0;  /* 3D6A, first macro frame */
extern char *macsptop;  /* 3D76, top of the macro frame stack */
extern char *wordlim;   /* 3DD2 */
extern char *locbeg;    /* 3E0E, first block of local labels */
extern char xrefbeg[];  /* 39AB, pointer to the first cross reference block */
extern char *mactab2[]; /* 3F82 */
extern char delimset;   /* 32BA, the MACDELIM directive was used */

/* Widths of the listing */
extern char flag3268; /* 3268, hex digits of a segment, 0 for the 68000 */
extern char flag3269; /* 3269, half of it */
extern char flag326b; /* 326B, half of flag326a */
extern char xrefcols; /* 32AE, references on a line of the cross reference */

/* Number bases */
extern int defradix; /* 4026, base of numbers without a letter, 0 for decimal */
extern int radix;    /* 4028, base set by the RADIX directive */
