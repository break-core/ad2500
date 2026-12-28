/*
 * The library file, and the positions of the parts of each module.
 */

#define LIBFILE 0x5B /* first byte of a library */
#define SYMEND 0x7F  /* ends the list of all symbols of a module */

/* From the header */
extern int cputype;     /* 1A32, the same for all modules */
extern int addrdig;     /* 1A34, hex digits of an address */
extern int segdig;      /* 1A36, hex digits of a segment, 0 for the 68000 */
extern int g_1a38;      /* 1A38 */
extern char linkopts[]; /* 2434, 40 linker options, one letter each */

extern int outfd;    /* 1A3C, the new library */
extern int infd;     /* 1A3E, file of the module being copied */
extern int g_num;    /* 1A5C */
extern int g_index3; /* 1A60 */
extern int itemp;    /* 2064 */
extern int itemp2;   /* 2066 */
extern char g_byte;  /* 2068 */
extern char g_byte2; /* 2069 */
extern char *bufptr; /* 2096, place in iobuf */

extern long nextpos;  /* 56CF, next module of a packed object file */
extern long libglobs; /* 56D3, global symbols in the library */
extern long libsects; /* 56D7, sections */
extern long libsyms;  /* 56DB, all symbols */
extern long libmods;  /* 56DF, list of the modules */

/* Positions by the number of the module, in the library or its object file */
extern long sympos[];  /* 5AE3, all symbols, 0 when it has none */
extern long codepos[]; /* 5EE3, records with the code */
extern long sectpos[]; /* 62E3, sections */
extern long extpos[];  /* 66E3, external symbols */
extern long symlen[];  /* 6AE3, bytes at sympos */
extern long codelen[]; /* 6EE3, bytes at codepos */
