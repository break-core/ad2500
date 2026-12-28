/*
 * Operand parser and instruction handlers.
 *
 * Kept apart from globals.h because the compiler runs out of memory when a
 * large module declares every global.
 */

extern int opsize;     /* 427C, size suffix of the instruction: 1 byte or short, 2 word, 3 long */
extern int regnum;     /* 4250, register number from getreg */
extern int regkind;    /* 4252, 1 Dn, 2 An, 8 PC, others special registers */
extern int regsized;   /* 4264, the register had a size suffix */
extern char *eastart;  /* 4242 */
extern char eafield;   /* 423F, mode and register field of the effective address */
extern int size1;      /* 4254, size class of operand 1's value: 1, 2 or 3 */
extern int size2;      /* 4256 */
extern int basereg;    /* 425C */
extern int basekind;   /* 425E */
extern int ixreg;      /* 4258, index register */
extern int ixkind;     /* 425A */
extern int ixsize;     /* 4260, 3 for a .L index */
extern int ixmode;     /* 427E guess, displacement is a byte */
extern int pcrel;      /* 424A guess, displacement is PC relative */
extern int eaflag;     /* 424C guess */
extern int relflag;    /* 4248 guess */
extern int hassize;    /* 4266, the mnemonic had a size suffix */
extern char ext1[];    /* 422E, index byte of operand 1's extension word */
extern char ext2[];    /* 4230 */
extern char val1[];    /* 4280, saved value of operand 1 */
extern int tokidx;     /* 402A */
extern char opword[];  /* 423C, opcode word being built */
extern char regname[]; /* 4234 */
extern char *regstart; /* 3D86 */
extern int regsize;    /* 4262, 1 byte, 2 word, 3 long */
extern int regval;     /* 424E */
extern char regflg1;   /* 4240 guess */
extern char regflg2;   /* 4241 guess */
extern int *stkptr;    /* 3DBA guess */
extern int stack[];    /* 390E, STKLEN entries, grows down */
extern int mode1;      /* 4276, addressing mode of operand 1 from getea */
extern int mode2;      /* 4278 */
extern char eafld1;    /* 423E, eafield of operand 1 */
extern char regmask[]; /* 4232, register mask of MOVEM, high byte first */
extern int
    extword; /* 4246, the instruction has another word before the address, for PC relative modes */
extern int reg1;  /* 4268, register of operand 1 */
extern int kind1; /* 426A, its kind */
extern int reg2;  /* 426C, register of operand 2 */
