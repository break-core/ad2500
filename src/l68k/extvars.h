/*
 * Globals for fields that use an external symbol.
 */

/* External symbols of the file, entries laid out like a symbol */
#define EXTSIZE 0x3B

extern char *extlist; /* 8C14 */
extern char *extp;    /* 8C18, entry of the current record */
extern char nosym[];  /* 1BF3, stands in for a symbol that wasn't found */

/* Bits of SYMF30 in an entry */
#define RESOLVED 0x20 /* the entry has the value of the symbol */
#define BADREF 0x80   /* not found or out of range, already reported */

extern char isneg;   /* 1A89, the byte in the code was negative */
extern char dirpage; /* 1A8A, high byte of the direct page */

extern char cmdline[]; /* 1ABB, holds the name to look up here */

/* Error messages, defined in extern.c */
extern char xname[];
extern char xmsgseg2[];
extern char xextfile[];
extern char xmsgfar[];
extern char xmsglo[];
extern char xmsghi[];
