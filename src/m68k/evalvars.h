/*
 * Symbol lookup and expression readers.
 *
 * Kept apart from globals.h because the compiler runs out of memory when a
 * large module declares every global.
 */

/* Symbol flags of each operand, indexed by operand number */
extern char extlo[];   /* 388D, external symbol number, low byte */
extern char exthi[];   /* 3894, high byte */
extern char symb32[];  /* 38EF */
extern char symbit1[]; /* 38BE */
extern char symbit8[]; /* 38E1 */
extern char symb10[];  /* 38E8 */
extern char symb20[];  /* 38C5 */
extern char symb2d[];  /* 39B3 */
extern char symtype[]; /* 3AAE */
extern char symkind[]; /* 38B0 */
extern char symb31[];  /* 3AA0 */

/* Debug output options, meaning not known yet */
extern char opt15d5; /* 15D5 */
extern char opt15d6; /* 15D6 */
extern char opt15d7; /* 15D7 */
extern char opt15e2; /* 15E2 */
extern char opt15e3; /* 15E3 */
extern char opt15d8; /* 15D8 */

/* Cross reference */
extern char xrefon;    /* 32A1 */
extern char xrefoff;   /* 32A2 guess, cross reference paused */
extern char *xrefptr;  /* 3DE6, next free byte of the cross reference block */
extern int xrefleft;   /* 403C, entries left in the block */
extern char *xreflast; /* 3DEA, last block, which starts with the link to the next */

/* Expression readers */
extern int exprret;   /* 403E, return value of the expression evaluator */
extern char signok;   /* 3273, accept a negative value once */
extern char signchk;  /* 3291 guess, value must be negative */
extern char flag328f; /* 328F, meaning not known yet */
extern char chk32;    /* 1618 guess, check the range of 32-bit values */

/* Symbol search and values */
extern char *symname;     /* 3DDA, name being looked up */
extern char *symp;        /* 3CDA, local label being compared */
extern struct sym *symp2; /* 3DDE, global symbol being compared */
extern char locok;        /* 32C2 guess, local labels are enabled */
extern char lastch;       /* 32C3, last character of the name */
extern char *locblk;      /* 3E16, first block of local labels */
extern char *locfirst;    /* 3E1A, first local label */
extern int nblk;          /* 4036 */
extern int blkidx;        /* 4034 */
extern char keepf30;      /* 1615 guess */
extern char hostbig;      /* 15ED guess, host floats are big-endian IEEE */
extern char hostmbf2;     /* 15F0 guess */
extern char hostle;       /* 15F1 guess, host floats are little-endian IEEE */
extern char oplost1[];    /* 3991, first byte the shift dropped */
extern char oplost2[];    /* 3998, second byte the shift dropped */
extern char opupper[];    /* 398A, the value was shifted right by two bytes */
extern char *linepos;     /* 3DB2, start of the text the quote test looks at */
