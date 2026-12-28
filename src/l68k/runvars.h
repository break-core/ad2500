/*
 * Globals of the link run. The names marked guess belong to modules that aren't
 * decompiled yet.
 */

#define OUTLEN 0x2000 /* output, input and listing buffers */
#define RECLEN 0x500  /* block of records for the line numbers and symbols */
#define MAXOPEN 10    /* with more input files than this they are not kept open */

extern int curfd;       /* 99BA, input file being read */
extern int cmdfd;       /* 9A40, command file */
extern FILE *cmdfp;     /* B69E, the same under VMS */
extern char cmdfile[];  /* 3009, its name */
extern char linkopts[]; /* 1A93, options from OPTIONS in the source, 40 letters */
extern char lstname[];  /* 2D0F, map file */
extern char dbgname[];  /* 2D41, symbol file */
extern char outname[];  /* 2CDD */
extern int outfd;       /* 99F0 */
extern int extres;      /* 9A10, result of setext for outname */
extern char ext1;       /* 1A6E, letters of a file extension */
extern char ext2;       /* 1A6F */
extern char ext3;       /* 1A70 */

/* Offsets asked from the user */
extern char asking;   /* 1A6A, ask again */
extern char hascolon; /* 1A6B, a segment comes before the address */
extern char skipofs;  /* 1A80, a ';' was typed, no more offsets */
extern char gotfirst; /* 1A82, the first section has its address */
extern int g_count4;  /* 99AE */

/* Options */
extern int outfmt;    /* 99C4, output format, FMTEXE and so on */
extern char optmic;   /* 1A7A, M, symbols for Microtek */
extern char optext;   /* 1A7B, N, extended Microtek */
extern char optzax;   /* 1A7C, Z */
extern int optabbr;   /* 9A36, A, abbreviated 2500 A.D. */
extern int optsym;    /* 9A34, write a symbol file */
extern int optlist;   /* 9A32, go through the symbols at the end */
extern char recsize;  /* 1A87, bytes in an output record */
extern char fillchar; /* 1A68, fills the gaps */

#define FMTEXE 1
#define FMTHEX 2 /* Intel Hex */
#define FMTXHEX 3
#define FMTS19 4
#define FMTS28 5
#define FMTS37 6
#define FMTTEK 7

/* Digits and bytes of a segment and an address, in the input and the output */
extern int segdigs;   /* 99C6 */
extern int adrdigs;   /* 99C8 */
extern int segbytes;  /* 99CE, addrlen is the one for addresses */
extern int outsdigs;  /* 99CA */
extern int outadigs;  /* 99CC */
extern int outsbyte;  /* 99D2 */
extern int outabyte;  /* 99D4 */
extern char *fmtname; /* 8C4C */

/* Output buffers */
extern char *codeend;  /* 8C38, end of the code in codebuf */
extern char *outbuf;   /* 8C28 */
extern char *outend;   /* 8C2C */
extern char *outptr;   /* 8C30 */
extern char *hexbuf;   /* 8C44 guess, one output line */
extern char *hexptr;   /* 8C48 */
extern int hexcnt;     /* 9A1A guess, bytes in it */
extern char hexfull;   /* 1A86 guess */
extern char hexaddr[]; /* 2083 guess, 10 bytes */
extern char hexseg[];  /* 208D, 2 bytes */
extern char newaddr[]; /* 208F guess, 10 bytes */
extern char newseg[];  /* 2099, 2 bytes */
extern int outerr;     /* 9A16, 2 no memory, 3 stop, otherwise the disk is full */

/* Records of file names and symbols, kept in memory in blocks of RECLEN */
extern char *recptr;   /* 8C3C */
extern char *recblk[]; /* 9884 */
extern int recleft;    /* 9A22 */
extern int recnum;     /* 9A26, index of the current block */

/* State of the object reader and the output. The meaning is not known */
extern int cursec;      /* 99F8, number of the output section */
extern int prevsec;     /* 99FA, the one before */
extern int secchg;      /* 99FC, another section starts */
extern int secnew;      /* 99FE, it has no temporary file and buffer yet */
extern int secfirst;    /* 9A00, no temporary file was opened before */
extern int nstarted;    /* 9A04, output sections with code so far */
extern int hasentry;    /* 9A20, the program has an entry address */
extern int atend;       /* 9A38, the output of the file ends */
extern char isfirst;    /* 1A81, no section was started before */
extern char ishead;     /* 1A8B, the record is the S0 header */
extern int codedone;    /* 9A06, the code of the file has been read */
extern char filemark[]; /* 2D73 guess, a flag for each of 256 files or sections */

/* Listing of the assembler that gets final addresses */
extern char lstreloc;  /* 1A8C, there is one */
extern int relfd;      /* 9A50 */
extern char relname[]; /* 3193 */
