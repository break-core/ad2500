/*
 * Expression evaluator.
 *
 * Kept apart from globals.h because the compiler runs out of memory when a
 * large module declares every global.
 */

/* Marks the bottom of the operator stack */
#define OPEND 0xFF

/* Operators without a left operand, by their entry in opertab */
#define OPUHIGH 25
#define OPULOW 27
#define OPUPLUS 30
#define OPUMINUS 31
#define OPUNOT 32

/* Operator numbers, the num field of opertab */
#define NUMOPEN 0
#define NUMMUL 3
#define NUMNOT 8
#define NUMHIGH 20
#define NUMLOW 21
#define NUMUPPER 23

/* Operator stack, grows down */
extern int opstk[];   /* 404C, OPSTKLEN entries */
extern int *opsp;     /* 40F4 */
extern int opidx;     /* 400C, entry of opertab that was found */
extern int opfound;   /* 4000 */
extern char opname[]; /* 3618, operator being looked up */
extern char dblstar;  /* 328E, the operator is ** */
extern int parens;    /* 4024, open parentheses */
extern char opstart;  /* 32B0, nothing read yet for the next value */

/* Values */
extern char valstk[]; /* 344C, stack of 16 values with ten bytes each */
extern char *valsp;   /* 3DAA, next free entry */
extern int nterms;    /* 400A, number of the next term */
extern char firstseg; /* 3283, 1 until a term gave the segment */

/* Text of the value being read */
extern char tokbuf[];  /* 34EC */
extern char *tokp;     /* 3DAE */
extern char *tokstart; /* 3D8A, where it starts in the line */
extern char symbuf[];  /* 37B0, the text as a symbol name */
extern char strbuf[];  /* 3620, characters of a string, ends with FF */
extern char *numptr;   /* 3DB6, scan position in tokbuf */
extern char tryhex;    /* 327E, trying to read a name as a hex number */
extern int defradix;   /* 4026, base of numbers without a letter, 0 for decimal */
extern int radix;      /* 4028, base set by the RADIX directive */

/* Work variables of the operators */
extern unsigned borrow;   /* 414E */
extern unsigned work1;    /* 4150 */
extern unsigned work2;    /* 4152 */
extern unsigned carryx2;  /* 4148 */
extern unsigned carryx8;  /* 414A */
extern unsigned carrysum; /* 414C */

/* Options for other processors and flags, named by address */
extern char opt15d0;    /* 15D0 */
extern char opt15d1;    /* 15D1 */
extern char opt15d2;    /* 15D2 */
extern char opt15d3;    /* 15D3 */
extern char opt15de;    /* 15DE */
extern char opt15df;    /* 15DF */
extern char opt15e1;    /* 15E1 */
extern char opt15e5;    /* 15E5 */
extern char opt15e6;    /* 15E6 */
extern char opt15e9;    /* 15E9 */
extern char opt15ec;    /* 15EC */
extern char opt15f3;    /* 15F3 */
extern char opt15f9;    /* 15F9 */
extern char flag1603;   /* 1603 */
extern char flag1607;   /* 1607 */
extern char highbit;    /* 1609 */
extern char flag160d;   /* 160D */
extern char flag3282;   /* 3282 */
extern char flag32a9;   /* 32A9 */
extern char flag32b5;   /* 32B5 */
extern char flag32b6;   /* 32B6 */
extern char flag32b7;   /* 32B7 */
extern char flag32cd;   /* 32CD */
extern char flag38a2[]; /* 38A2 */
