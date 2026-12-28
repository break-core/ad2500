/*
 * Globals for writing the code.
 */

/* What to do with a byte of code */
extern char nocode;  /* 1A7E, 1 writes nothing, for sections that only give addresses */
extern char fromrec; /* 1A7F, the byte comes from a code record, so the address moves on */
extern int noout;    /* 9A0E guess, the section has no output */
extern int atorg;    /* 9A0C, an ORG is being handled */
extern int hexend;   /* 9A1E, end the current record */
extern int gapleft;  /* 9A0A */
extern int notzero;  /* 99BE, a difference that isn't 0 */
extern char savcode; /* 1A6D, the byte while a gap is filled */

/* Temporary files of the output sections */
extern int tempfd[];       /* 9A54 */
extern long temppos[];     /* B296, bytes in the file */
extern char *tempbuf[];    /* 9084, buffer of 0x200 bytes */
extern char *tempptr[];    /* 9484, position in it */
extern char codeloc[][10]; /* 75C8, address the next byte belongs to */
extern int firstout;       /* 9A18, the first section in the output file */
extern int lowsect;        /* 9A08, section with the lowest address */
extern char lastadr[];     /* 2079, address after the last byte written */

/* Addresses, low byte first */
extern char entryadr[]; /* 20D1, 10 bytes */
extern char entryseg[]; /* 20DB, 2 bytes */
extern char gapsize[];  /* 1C39, 10 bytes */
extern char orgsize[];  /* 1C43, 10 bytes, from the current address to an ORG */
extern char curadr[];   /* 1C4F, 10 bytes, address with curseg */

/* Checksums */
extern char recsum;  /* 1A66 */
extern char hidigit; /* 1A67, high digit of a byte */
extern int segcnt;   /* 9A1C, sum of a segment record */

extern long ltemp3; /* B6AA */
