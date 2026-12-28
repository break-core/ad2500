/*
 * Instruction and register tables.
 *
 * Kept apart from globals.h because the compiler runs out of memory when a
 * large module declares every global.
 */

/* Instruction and register tables */
struct op2 {
    char name[2];
    char op[2];  /* first two bytes of the opcode word */
    int (*fn)(); /* handler that parses the operands */
};

struct op3 {
    char name[3];
    char op[2];
    int (*fn)();
};

struct op4 {
    char name[4];
    char op[2];
    int (*fn)();
};

struct op5 {
    char name[5];
    char op[2];
    int (*fn)();
};

struct op6 {
    char name[6];
    char op[2];
    int (*fn)();
};

struct op7 {
    char name[7];
    char op[2];
    int (*fn)();
};

struct op8 {
    char name[8];
    char op[2];
    int (*fn)();
};

struct op9 {
    char name[9];
    char op[2];
    int (*fn)();
};

struct reg {
    char name[6];
    int val;
    int num;  /* register number */
    int kind; /* 1 Dn, 2 An, 8 PC, others special registers */
};

/* Mnemonics by length, each indexed by first letter */
extern struct op2 *optab2[]; /* 1EF6 */
extern struct op3 *optab3[]; /* 2288 */
extern struct op4 *optab4[]; /* 26D8 */
extern struct op5 *optab5[]; /* 2A88 */
extern struct op6 *optab6[]; /* 2C40 */
extern struct op7 *optab7[]; /* 2DF8 */
extern struct op8 *optab8[]; /* 2F78 */
extern struct op9 *optab9[]; /* 3000 */
extern struct reg *regtab[]; /* 1E66, registers indexed by first letter */
