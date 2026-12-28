/*
 * Globals shared between modules.
 *
 * The comments give the address in the data segment of the original. Names marked "guess" are not confirmed yet.
 */

/* Scratch pointer and counters reused by many routines */
extern char *g_ptr; /* 3CD2 */
extern char g_char; /* 3262, last character read */
extern int g_count; /* 3FF6 */

/* Listing output state */
extern char lstflags;     /* 3286, bit 0 terminal, bit 1 printer, bit 2 disk */
extern char lstfcond;     /* 3287 guess, flags used inside false conditionals */
extern char lstmode;      /* 3289 guess */
extern char lineerr;      /* 3277, the line has an error, which forces it into the listing */
extern char lsterror;     /* 328B guess, line has an error */
extern int lstcol;        /* 4164 */
extern unsigned lstlines; /* 4162 */
extern unsigned lstwidth; /* 162C */
extern unsigned pagelen;  /* 162E, lines per page */
extern int lstfd;         /* 4022 */

/* Object file output */
extern int objerror; /* 4018 */
extern char objfmt;  /* 161B, object format, 1 or 2 */

/* Code bytes of the current line */
extern char *codebuf;  /* 3D0A */
extern char *codeptr;  /* 3D82 */
extern unsigned itemp; /* 413C, scratch integer shared by many functions */

/* Parts of an object record, each a begin and end pointer. Meaning not known yet */
extern char *p2beg; /* 3D32 */
extern char *p2end; /* 3D36 */

extern char optflag;   /* 160C guess */
extern char optbyte;   /* 160B guess */
extern char namflag;   /* 1612 guess */
extern char recname[]; /* 3B81 guess */

/* Source reading */
extern char *srcline; /* 3D96, the line being assembled */
extern char incflag;  /* 3295, reading an include file */
extern char eofflag;  /* 32B2, end of file reached, close it on the next read */
extern int incfd;     /* 4020 */
extern char *incbuf;  /* 3D02, 8K read buffer */
extern char *incptr;  /* 3D06 */
extern char srceof;   /* 328C */
extern char *srcbuf;  /* 3CFA, 8K read buffer, also used to copy files */
extern char *srcptr;  /* 3CFE */
extern int srcread;   /* 4048, bytes in the last read */
extern long srcpos;   /* 4134, file position after the last read */

/* Files and run time commands */
extern char objfile[];  /* 33AA, object file name */
extern char kbstop;     /* 32A8, 1 after Esc, FF to stop the assembly */
extern unsigned lineno; /* 4158, number of the current source line */

/* Listing page header */
extern char datestr[]; /* 39BA */
extern char formfeed;  /* 15FF guess, start the next page with a form feed */
extern char topmarg;   /* 15F8, blank lines above the header */
extern char title[];   /* 39EC, ends with '\n' */
extern char subttl[];  /* 3A46, ends with '\n' */

/* Meaning not known yet */
extern int nerrors;   /* 4010, number of errors found */
extern long exitcode; /* 1628, exit code of the program */

/* Operand parsing */
extern char *lineptr; /* 3D7E, scan position in the source line */
extern int opnum;     /* 4016, operand being parsed, 1 or 2 */
extern char
    value[]; /* 376B, mnemonic text, then the value of the last expression (low byte first) */
extern char isext[];  /* 3886, the operand uses an external symbol, by operand number */
extern char undef1[]; /* 38D3 guess, indexed by operand number */
extern char undef2[]; /* 38DA guess, indexed by operand number */

/* Size of a value buffer such as value and val1 */
#define VALSIZE 0x45

/* Entries of the operator stack and of the stack of the operand parser */
#define OPSTKLEN 80
#define STKLEN 50

/* Operand support */
extern char wsflag;   /* 3292 guess, blanks are allowed inside operands */
extern char pass;     /* 3274, 1 or 2 */
extern char *codeptr; /* 3D82, output position in the code buffer */
extern char undefd[]; /* 38B7, the operand uses a symbol not defined yet, by operand number */
extern int opsect[];  /* 4172 guess, section of each operand */
extern int cursect;   /* 4006 guess, current section */

/* Symbol table entry, 0x3B bytes */
#define SYMLEN 32

struct sym {
    char name[SYMLEN]; /* +00, NUL padded */
    char val[10];      /* +20, value, or the number of an external symbol */
    char seg[2];       /* +2A guess, segment of the value */
    char sect;         /* +2C, section number */
    char f2d;          /* +2D, bit 1 external */
    char f2e;          /* +2E */
    char f2f;          /* +2F */
    char f30;          /* +30 */
    char f31;          /* +31 */
    char f32;          /* +32 */
    char f33[3];       /* +33 */
    char line[2];      /* +36, line that defines the symbol, low byte first */
    char id[2];        /* +38, symbol number for the cross reference */
    char f3a;          /* +3A */
};

/* Hash bucket of global symbols, 0x98 bytes */
#define SYMPERBLK 5

struct bucket {
    struct sym *blk[35]; /* +00, blocks of SYMPERBLK symbols */
    struct sym *next;    /* +8C, next entry to fill, or to check in pass 2 */
    int nblk;            /* +90, index of the last block */
    int nblk2;           /* +92, block that pass 2 has reached */
    int last;            /* +94, symbols in the last block */
    int last2;           /* +96, symbols pass 2 has seen in its block */
};

/* Symbol lookup */
extern int symfound;           /* 4004, lookup found the symbol */
extern char symok;             /* 326F guess, symbols may be looked up */
extern char locchar;           /* 32C0, character that marks a local label */
extern long g_long;            /* 4108, scratch, also holds pointers and block sizes */
extern struct bucket *hashtab; /* 4180, 64 hash buckets */

/* Floating point constants */
extern char fpkind;     /* 32BD, 7 single precision, else double */
extern char hostvms;    /* 15EF, the host is VMS: folders in brackets, VAX floats */
extern unsigned itemp2; /* 413E */
extern unsigned fbyte;  /* 4140 */
extern unsigned fshift; /* 4142 */
extern unsigned fcarry; /* 4146 */
extern char *errmsg;    /* 3DA6, message of the line's error */

/* Relocation records of the current object record */
extern char locctr[]; /* 38F6 guess, location counter, low byte first */
extern int g_index;   /* 3FF8 */

/* Operand flags set by the expression parser, indexed by operand number */
extern char symflag[]; /* 389B guess, bit 0 relative to a section */
extern char oplow[];   /* 397C, only the low byte of the value is used */
extern char ophigh[];  /* 3983, the value was shifted right by a byte */

/* Scratch variables shared by many routines */
extern char *g_ptr2; /* 3CD6 */
extern char *g_ptr3; /* 3CDE */
extern char g_char2; /* 3263 */
extern char g_char3; /* 3264 */
extern int g_index2; /* 3FFA */
extern int g_index3; /* 3FFC */
extern long g_long2; /* 410C */

/* Source line state */
extern char label[];    /* 3844, label of the line */
extern char mnemonic[]; /* 37FF guess, mnemonic as written */
extern char noaddr;     /* 3279 guess, no address in the listing */
extern char nolist;     /* 3285, leave the line out of the listing */
extern char macline;    /* 1601 guess, the line is a macro call or end */

/* Conditional assembly */
extern char condstk[];   /* 374C, one bit per level, bit 0 set when the current lines are skipped */
extern unsigned iflevel; /* 4154 */
extern unsigned elslevel; /* 4156 guess */
extern char condflag;     /* 3270 guess */
extern char condline;     /* 3281 guess, the line has a conditional directive */

/* Instruction handlers */
extern char noopnd; /* 327D guess, the instruction has no operands */

/* Section table entry, 0x46 bytes */
struct sect {
    char name[SYMLEN];
    char val[10];   /* +20, offset given in the source */
    char seg[2];    /* +2A */
    char loc[10];   /* +2C, saved location counter */
    char locseg[2]; /* +36 */
    char off[10];   /* +38, saved sectoff */
    char flags;     /* +42, 2 stacked, 4 has an offset, 8 reference only, 0x10 indirect */
    char f43;       /* +43, saved flag3294 */
    char type;      /* +44, 0 normal, 2 LOW32K, 4 HIGH32K */
    char f45;       /* +45 */
};

/* Command line */
extern char **argvec; /* 3FEE */

/* Sections */
extern struct sect *secttab; /* 4184, all sections */
extern char locseg[];        /* 3900 guess, segment of the location counter */
extern char valseg[];        /* 390C guess, segment of an expression value */
extern char sectoff[];       /* 3972, bytes since the start of the section */
extern char secttype;        /* 32A0, type of the current section */
extern char sectflag;        /* 32CC, its flags */
extern unsigned *sectsp;     /* 4100, next free entry of the section stack, grows down */
extern unsigned *secttop;    /* 40FC, first entry of the stack */

/* Symbols entered by the current line */
extern struct sym *labsym; /* 3DA2, label of the line */
extern char haslabel;      /* 329D, the line has a label */

/* Address and code columns of the listing */
extern char lstreloc;  /* 1600, the listing is relocated by the linker */
extern char bytefmt;   /* 327B, code listed as bytes */
extern char wordfmt;   /* 327C, code listed as words */
extern char showequ;   /* 3280, the value of a symbol is listed instead of code */
extern char equval[];  /* 3442, that value */
extern char altaddr[]; /* 3902, address to list when flag32ab is set */

/* Flags with unknown meaning, named by address */
extern char flag15cf; /* 15CF */
extern char flag1604; /* 1604 */
extern char lasthigh; /* 160A */
extern char flag3266; /* 3266 */
extern char flag3267; /* 3267 */
extern char flag326a; /* 326A, hex digits of an address, 8 for the 68000 */
extern char flag3290; /* 3290 */
extern char flag3293; /* 3293 */
extern char flag3294; /* 3294 guess, the section has code */
extern char lowfirst; /* 3296 */
extern char flag329f; /* 329F */
extern char flag32a7; /* 32A7, don't push the section */
extern char flag32aa; /* 32AA, the section has no options */
extern char flag32ab; /* 32AB, list altaddr */
extern char flag32ad; /* 32AD */
extern char flag32c6; /* 32C6 */
extern char autoeven; /* 32C7 */
extern char andmask;  /* 32C9 */
extern char ormask;   /* 32CA */

/* Expression operator, 0x10 bytes */
struct oper {
    char name[6];
    int prec;    /* +06, precedence when read from the source */
    int stkprec; /* +08, precedence when on the operator stack */
    int num;     /* +0A */
    int (*fn)(); /* +0C, routine that applies it */
};

extern struct oper opertab[]; /* 01E4 */

/* Assembler directive, 0x0E bytes */
struct direct {
    char name[8];
    char f08;    /* +08, always 0 */
    char skip;   /* +09, skipped inside a false conditional */
    int (*fn)(); /* +0A */
};

extern struct direct *dirtab[]; /* 0CEE, tables by first letter */
