/*
 * Directives.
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
#define SYMF31 0x31
#define SYMF32 0x32

/* Clears the case bit of a letter */
#define UPPER 0xDF

/* Limits */
#define BLKMAX 0xF0   /* bytes in one record of a block */
#define EXITMAX 0x4F  /* text of EXIT */
#define TITLEMAX 0x57 /* title and subtitle */
#define RECMAX 0x50   /* text of COMREC */
#define OPTMAX 0x28   /* linker options */
#define CONDLEN 0x1F  /* bytes of condstk */
#define ASKLEN 100

/* Arguments in a macro frame */
#define ARGS 0x2F

/* Symbols */
extern struct sym *cursym; /* 3D9A, found by lookup */
extern char *cursym2;      /* 3D9E, entered by addsym */
extern char equseg[];      /* 3440, segment of the value to list */
extern char symb32[];      /* 38EF */
extern char symbit1[];     /* 38BE */
extern char symbit8[];     /* 38E1 */
extern char symb10[];      /* 38E8 */
extern char symb20[];      /* 38C5 */
extern char symkind[];     /* 38B0 */
extern int nexts;          /* 4012, number of external symbols */
extern char absmode;       /* 328D, labels are absolute, set by ABSOLUTE */

/* Values */
extern char signok;       /* 3273, accept a negative value once */
extern char chk32;        /* 1618, check the range of 32-bit values */
extern char strbuf[];     /* 3620, characters of a string, ends with FF */
extern unsigned borrow;   /* 414E */
extern int radix;         /* 4028, base set by the RADIX directive */
extern int defradix;      /* 4026, base of numbers without a letter, 0 for decimal */
extern char opt15d0;      /* 15D0 */
extern char opt15d2;      /* 15D2 */
extern char opt15d5;      /* 15D5 */
extern char opt15d6;      /* 15D6 */
extern char opt15d7;      /* 15D7 */
extern char opt15d8;      /* 15D8 */
extern char opt15de;      /* 15DE */
extern char opt15fe;      /* 15FE */
extern char g_char4;      /* 3265 */
extern unsigned blkcount; /* 4168, size of a block */

/* Source modules */
extern char modopen;   /* 32B3, MODULE was seen and its ENDMOD wasn't */
extern char modmore;   /* 32B4, another module can follow */
extern char ismodule;  /* 160E, the source has modules */
extern char modname[]; /* 3865 */
extern long modbeg;    /* 412C, source position of the module */
extern long modnext;   /* 4130, source position after it */

/* Object file */
extern char symsout;    /* 1605, set by SYMBOLS and some linker options, all symbols are written */
extern char linkopts[]; /* 331E, linker options from OPTIONS, one letter each */
extern char hasentry;   /* 329C, END gave an entry address */
extern char enttype;    /* 329A, 2 when the entry is in a section */
extern char entsect;    /* 329B, that section */
extern char entseg[];   /* 39A9 */
extern char entval[];   /* 399F, the address, low byte first */
extern char fillchar;   /* 1619, set by the FILLCHAR directive */
extern char recsize;    /* 161A, set by the RECSIZE directive */

/* Listing */
extern char lstmode2; /* 328A, lstmode while pass 1 runs with 0 */
extern char lstmac;   /* 3276, macro expansions are listed */
extern char condlst;  /* 3275 */
extern char asclst;   /* 32B1 */
extern char xrefcols; /* 32AE, references on a line of the cross reference */
extern char flag3268; /* 3268, hex digits of a segment, 0 for the 68000 */

/* Macros */
extern char macfirst;  /* 3297, look for macros before instructions */
extern char *macframe; /* 3D66, frame of the current call */
extern char *macargp;  /* 3D6E, position in the frame */
extern char fewparms;  /* 1614, missing arguments are allowed */
extern char delimset;  /* 32BA, the MACDELIM directive was used */
extern char delim1;    /* 32B8, character that opens a delimited argument */
extern char delim2;    /* 32B9, character that closes it */

/* COMMENT, ASK and EXIT */
extern char commch; /* 326E, character that ends the block */
extern char incomm; /* 3271, inside the block */
extern char *argp;  /* 3DF6, scan position in an argument */

/* Strings */
extern char highbit; /* 1609 */

/* Flags with unknown meaning, named by address */
extern char flag1602; /* 1602 */
extern char flag15f6; /* 15F6, stop at the first error */
extern char flag1603; /* 1603 */
extern char flag1606; /* 1606 */
extern char flag1611; /* 1611 */
extern char flag1616; /* 1616 */
extern char flag327a; /* 327A */
extern char flag3282; /* 3282 */
extern char flag32b5; /* 32B5 */
extern char flag32b6; /* 32B6 */
extern char flag32b7; /* 32B7 */
extern char flag32c8; /* 32C8 */
extern char flag32cd; /* 32CD */
