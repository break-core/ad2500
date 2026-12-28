/*
 * Globals for the relocation of code.
 */

/* Code being relocated */
extern char *codebuf;  /* 8C34 */
extern char codelst[]; /* 31C9, copy of the code */
extern int codeoff;    /* A264, offset of the field in both */

/* Current record */
extern char *relsect;  /* 8BDC, section the field depends on */
extern unsigned relno; /* A266, number of relsect in the file */
extern int recline;    /* A262, source line */

/* Section the code itself is in, an index into the list of the file */
extern int cursect;    /* 99F6 */
extern char *codesect; /* 8BE0 */

/* Values being worked out, low byte first */
extern char adjust[];  /* 303B, from the field to where distances count from */
extern char fieldpc[]; /* 3045, address of the field */
extern char field[];   /* 304F */
extern int borrow;     /* A260 */

/* 16-bit addresses for the record types of small processors */
extern unsigned instaddr; /* A272, the instruction with the field */
extern unsigned destaddr; /* A274, what the field points to */
extern unsigned reladdr;  /* A276, start of relsect */
extern unsigned codeaddr; /* A278, start of codesect */

extern char curseg[]; /* 1C4D, segment being written, 2 bytes */
extern int addrlen;   /* 99D0, bytes of an address that count */

extern int cputype; /* 99C2, first byte of the object file. The 68000 is 3 */

/* Error text for a distance that is too long, defined in reloc.c */
extern char msgfar[];
extern char linfar[];
