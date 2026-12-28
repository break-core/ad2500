/*
 * Data of the 68000 side: operand variables, register and mnemonic tables.
 *
 * Mnemonics are split by length and then by first letter. Each list ends
 * with an empty name. The empty entry of a mnemonic list names DIRNONE, which
 * is never called.
 */

#include "globals.h"
#include "opvars.h"
#include "optables.h"

/*
 * Variables of the operand parser and the instruction handlers. opvars.h
 * describes them. The gap ones aren't used by any code.
 */
char ext1[2];
char ext2[2];
char regmask[2];
char regname[8];
char opword[2];
char eafld1;
char eafield;
char regflg1;
char regflg2;
char *eastart;
int extword;
int relflag;
int pcrel;
int eaflag;
int regval;
int regnum;
int regkind;
int size1;
int size2;
int ixreg;
int ixkind;
int basereg;
int basekind;
int ixsize;
int regsize;
int regsized;
int hassize;
int reg1;
int kind1;
int reg2;
int gap426e[4];
int mode1;
int mode2;
int gap427a;
int opsize;
int ixmode;
char val1[VALSIZE];

extern int dirnone();
extern int insabcd();
extern int insadd();
extern int insadda();
extern int insaddi();
extern int insaddq();
extern int insaddx();
extern int insand();
extern int insbcc();
extern int insbit();
extern int inschk();
extern int insclr();
extern int inscmp();
extern int insdbcc();
extern int inseor();
extern int insexg();
extern int insext();
extern int insfbcc();
extern int insfdbcc();
extern int insfmovr();
extern int insfnop();
extern int insfpu();
extern int insfrest();
extern int insfsave();
extern int insfscc();
extern int insftrap();
extern int insjmp();
extern int inslea();
extern int inslink();
extern int insmove();
extern int insmovec();
extern int insmovem();
extern int insmovep();
extern int insmoveq();
extern int insmoves();
extern int insmul();
extern int insnone();
extern int insrtd();
extern int insscc();
extern int insshift();
extern int insstop();
extern int insswap();
extern int instas();
extern int instrap();
extern int insunlk();

/* clang-format off */
/* Registers by first letter: name, val, number, kind */

struct reg reg_a[] = {
    {"A0", 0, 0, 2},
    {"A1", 0, 1, 2},
    {"A2", 0, 2, 2},
    {"A3", 0, 3, 2},
    {"A4", 0, 4, 2},
    {"A5", 0, 5, 2},
    {"A6", 0, 6, 2},
    {"A7", 0, 7, 2},
    {"", 0, 0, 0},
};

struct reg reg_c[] = {
    {"CCR", 0, 0, 3},
    {"", 0, 0, 0},
};

struct reg reg_d[] = {
    {"D0", 0, 0, 1},
    {"D1", 0, 1, 1},
    {"D2", 0, 2, 1},
    {"D3", 0, 3, 1},
    {"D4", 0, 4, 1},
    {"D5", 0, 5, 1},
    {"D6", 0, 6, 1},
    {"D7", 0, 7, 1},
    {"DFC", 0, 1, 6},
    {"", 0, 0, 0},
};

struct reg reg_f[] = {
    {"FP0", 0, 0, 5},
    {"FP1", 0, 1, 5},
    {"FP2", 0, 2, 5},
    {"FP3", 0, 3, 5},
    {"FP4", 0, 4, 5},
    {"FP5", 0, 5, 5},
    {"FP6", 0, 6, 5},
    {"FP7", 0, 7, 5},
    {"FPIAR", 0, 1, 7},
    {"FPSR", 0, 2, 7},
    {"FPCR", 0, 4, 7},
    {"", 0, 0, 0},
};

struct reg reg_p[] = {
    {"PC", 0, 2, 8},
    {"", 0, 0, 0},
};

struct reg reg_s[] = {
    {"SP", 0, 7, 2},
    {"SR", 0, 0, 4},
    {"SFC", 0, 0, 6},
    {"", 0, 0, 0},
};

struct reg reg_u[] = {
    {"USP", 8, 0, 6},
    {"", 0, 0, 0},
};

struct reg reg_v[] = {
    {"VBR", 8, 1, 6},
    {"", 0, 0, 0},
};

struct reg *regtab[] = {
    reg_a, /* A */
    0, /* B */
    reg_c, /* C */
    reg_d, /* D */
    0, /* E */
    reg_f, /* F */
    0, /* G */
    0, /* H */
    0, /* I */
    0, /* J */
    0, /* K */
    0, /* L */
    0, /* M */
    0, /* N */
    0, /* O */
    reg_p, /* P */
    0, /* Q */
    0, /* R */
    reg_s, /* S */
    0, /* T */
    reg_u, /* U */
    reg_v, /* V */
    0, /* W */
    0, /* X */
    0, /* Y */
    0, /* Z */
};

/* Mnemonics of 2 letters */

struct op2 op2_o[] = {
    {"OR", {0x80, 0x00}, insand},
    {"", {0x00, 0x00}, dirnone},
};

struct op2 op2_s[] = {
    {"ST", {0x50, 0xC0}, insscc},
    {"SF", {0x51, 0xC0}, insscc},
    {"", {0x00, 0x00}, dirnone},
};

struct op2 *optab2[] = {
    0, /* A */
    0, /* B */
    0, /* C */
    0, /* D */
    0, /* E */
    0, /* F */
    0, /* G */
    0, /* H */
    0, /* I */
    0, /* J */
    0, /* K */
    0, /* L */
    0, /* M */
    0, /* N */
    op2_o, /* O */
    0, /* P */
    0, /* Q */
    0, /* R */
    op2_s, /* S */
    0, /* T */
    0, /* U */
    0, /* V */
    0, /* W */
    0, /* X */
    0, /* Y */
    0, /* Z */
};

/* Mnemonics of 3 letters */

struct op3 op3_a[] = {
    {"ADD", {0xD0, 0x00}, insadd},
    {"AND", {0xC0, 0x00}, insand},
    {"ASL", {0xE1, 0x00}, insshift},
    {"ASR", {0xE0, 0x00}, insshift},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_b[] = {
    {"BSR", {0x61, 0x00}, insbcc},
    {"BRA", {0x60, 0x00}, insbcc},
    {"BEQ", {0x67, 0x00}, insbcc},
    {"BNE", {0x66, 0x00}, insbcc},
    {"BCC", {0x64, 0x00}, insbcc},
    {"BCS", {0x65, 0x00}, insbcc},
    {"BVC", {0x68, 0x00}, insbcc},
    {"BVS", {0x69, 0x00}, insbcc},
    {"BGE", {0x6C, 0x00}, insbcc},
    {"BGT", {0x6E, 0x00}, insbcc},
    {"BHI", {0x62, 0x00}, insbcc},
    {"BLE", {0x6F, 0x00}, insbcc},
    {"BLS", {0x63, 0x00}, insbcc},
    {"BLT", {0x6D, 0x00}, insbcc},
    {"BMI", {0x6B, 0x00}, insbcc},
    {"BPL", {0x6A, 0x00}, insbcc},
    {"BHS", {0x64, 0x00}, insbcc},
    {"BLO", {0x65, 0x00}, insbcc},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_c[] = {
    {"CMP", {0xB0, 0x00}, inscmp},
    {"CLR", {0x42, 0x00}, insclr},
    {"CHK", {0x41, 0x80}, inschk},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_d[] = {
    {"DBF", {0x51, 0xC8}, insdbcc},
    {"DBT", {0x50, 0xC8}, insdbcc},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_e[] = {
    {"EOR", {0xB0, 0x00}, inseor},
    {"EXG", {0xC1, 0x00}, insexg},
    {"EXT", {0x48, 0x00}, insext},
    {"", {0x00, 0x00}, dirnone},
};

/* No index entry points to this list, so its mnemonics are unknown */
struct op3 op3_f[] = {
    {"FBF", {0xF2, 0x80}, insfbcc},
    {"FBT", {0xF2, 0x8F}, insfbcc},
    {"FSF", {0x00, 0x00}, insfscc},
    {"FST", {0x00, 0x0F}, insfscc},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_j[] = {
    {"JMP", {0x4E, 0xC0}, insjmp},
    {"JSR", {0x4E, 0x80}, insjmp},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_l[] = {
    {"LSR", {0xE2, 0x08}, insshift},
    {"LSL", {0xE3, 0x08}, insshift},
    {"LEA", {0x41, 0xC0}, inslea},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_n[] = {
    {"NOT", {0x46, 0x00}, insclr},
    {"NEG", {0x44, 0x00}, insclr},
    {"NOP", {0x4E, 0x71}, insnone},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_o[] = {
    {"ORI", {0x00, 0x00}, insand},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_p[] = {
    {"PEA", {0x48, 0x40}, insjmp},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_r[] = {
    {"ROL", {0xE7, 0x18}, insshift},
    {"ROR", {0xE6, 0x18}, insshift},
    {"RTS", {0x4E, 0x75}, insnone},
    {"RTR", {0x4E, 0x77}, insnone},
    {"RTD", {0x4E, 0x74}, insrtd},
    {"RTE", {0x4E, 0x73}, insnone},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_s[] = {
    {"SUB", {0x90, 0x00}, insadd},
    {"SEQ", {0x57, 0xC0}, insscc},
    {"SNE", {0x56, 0xC0}, insscc},
    {"SCC", {0x54, 0xC0}, insscc},
    {"SCS", {0x55, 0xC0}, insscc},
    {"SGE", {0x5C, 0xC0}, insscc},
    {"SGT", {0x5E, 0xC0}, insscc},
    {"SHI", {0x52, 0xC0}, insscc},
    {"SLE", {0x5F, 0xC0}, insscc},
    {"SLS", {0x53, 0xC0}, insscc},
    {"SLT", {0x5D, 0xC0}, insscc},
    {"SMI", {0x5B, 0xC0}, insscc},
    {"SPL", {0x5A, 0xC0}, insscc},
    {"SVC", {0x58, 0xC0}, insscc},
    {"SVS", {0x59, 0xC0}, insscc},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 op3_t[] = {
    {"TAS", {0x4A, 0xC0}, instas},
    {"TST", {0x4A, 0x00}, insclr},
    {"", {0x00, 0x00}, dirnone},
};

struct op3 *optab3[] = {
    op3_a, /* A */
    op3_b, /* B */
    op3_c, /* C */
    op3_d, /* D */
    op3_e, /* E */
    0, /* F */
    0, /* G */
    0, /* H */
    0, /* I */
    op3_j, /* J */
    0, /* K */
    op3_l, /* L */
    0, /* M */
    op3_n, /* N */
    op3_o, /* O */
    op3_p, /* P */
    0, /* Q */
    op3_r, /* R */
    op3_s, /* S */
    op3_t, /* T */
    0, /* U */
    0, /* V */
    0, /* W */
    0, /* X */
    0, /* Y */
    0, /* Z */
};

/* Mnemonics of 4 letters */

struct op4 op4_a[] = {
    {"ANDI", {0x02, 0x00}, insand},
    {"ADDI", {0x06, 0x00}, insaddi},
    {"ADDQ", {0x50, 0x00}, insaddq},
    {"ADDX", {0xD1, 0x00}, insaddx},
    {"ADDA", {0xD0, 0x00}, insadda},
    {"ABCD", {0xC1, 0x00}, insabcd},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 op4_b[] = {
    {"BSET", {0x01, 0xC0}, insbit},
    {"BTST", {0x08, 0x00}, insbit},
    {"BCLR", {0x01, 0x80}, insbit},
    {"BCHG", {0x01, 0x40}, insbit},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 op4_c[] = {
    {"CMPI", {0x0C, 0x00}, inscmp},
    {"CMPA", {0xB0, 0x00}, inscmp},
    {"CMPM", {0xB1, 0x08}, inscmp},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 op4_d[] = {
    {"DBRA", {0x51, 0xC8}, insdbcc},
    {"DBEQ", {0x57, 0xC8}, insdbcc},
    {"DBNE", {0x56, 0xC8}, insdbcc},
    {"DBCC", {0x54, 0xC8}, insdbcc},
    {"DBCS", {0x55, 0xC8}, insdbcc},
    {"DBVC", {0x58, 0xC8}, insdbcc},
    {"DBVS", {0x59, 0xC8}, insdbcc},
    {"DBGE", {0x5C, 0xC8}, insdbcc},
    {"DBGT", {0x5E, 0xC8}, insdbcc},
    {"DBHI", {0x52, 0xC8}, insdbcc},
    {"DBLE", {0x5F, 0xC8}, insdbcc},
    {"DBLS", {0x53, 0xC8}, insdbcc},
    {"DBLT", {0x5D, 0xC8}, insdbcc},
    {"DBMI", {0x5B, 0xC8}, insdbcc},
    {"DBPL", {0x5A, 0xC8}, insdbcc},
    {"DIVS", {0x81, 0xC0}, insmul},
    {"DIVU", {0x80, 0xC0}, insmul},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 op4_e[] = {
    {"EORI", {0x0A, 0x00}, inseor},
    {"", {0x00, 0x00}, dirnone},
};

/* No index entry points to this list, so its mnemonics are unknown */
struct op4 op4_f[] = {
    {"FADD", {0x00, 0x22}, insfpu},
    {"FSUB", {0x00, 0x28}, insfpu},
    {"FMUL", {0x00, 0x23}, insfpu},
    {"FDIV", {0x00, 0x20}, insfpu},
    {"FDBT", {0x00, 0x0F}, insfdbcc},
    {"FDBF", {0x00, 0x00}, insfdbcc},
    {"FINT", {0x00, 0x01}, insfpu},
    {"FNEG", {0x00, 0x1A}, insfpu},
    {"FMOD", {0x00, 0x21}, insfpu},
    {"FREM", {0x00, 0x25}, insfpu},
    {"FCMP", {0x00, 0x38}, insfpu},
    {"FTST", {0x00, 0x3A}, insfpu},
    {"FNOP", {0x00, 0x00}, insfnop},
    {"FBEQ", {0xF2, 0x81}, insfbcc},
    {"FBNE", {0xF2, 0x8E}, insfbcc},
    {"FBOR", {0xF2, 0x87}, insfbcc},
    {"FBUN", {0xF2, 0x88}, insfbcc},
    {"FBSF", {0xF2, 0x90}, insfbcc},
    {"FBGT", {0xF2, 0x92}, insfbcc},
    {"FBGE", {0xF2, 0x93}, insfbcc},
    {"FBLT", {0xF2, 0x94}, insfbcc},
    {"FBLE", {0xF2, 0x95}, insfbcc},
    {"FBGL", {0xF2, 0x96}, insfbcc},
    {"FBST", {0xF2, 0x9F}, insfbcc},
    {"FABS", {0x00, 0x18}, insfpu},
    {"FSIN", {0x00, 0x0E}, insfpu},
    {"FCOS", {0x00, 0x1D}, insfpu},
    {"FTAN", {0x00, 0x0F}, insfpu},
    {"FSEQ", {0x00, 0x01}, insfscc},
    {"FSNE", {0x00, 0x0E}, insfscc},
    {"FSOR", {0x00, 0x07}, insfscc},
    {"FSUN", {0x00, 0x08}, insfscc},
    {"FSSF", {0x00, 0x10}, insfscc},
    {"FSST", {0x00, 0x1F}, insfscc},
    {"FSGT", {0x00, 0x12}, insfscc},
    {"FSGE", {0x00, 0x13}, insfscc},
    {"FSLT", {0x00, 0x14}, insfscc},
    {"FSLE", {0x00, 0x15}, insfscc},
    {"FSGL", {0x00, 0x16}, insfscc},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 op4_l[] = {
    {"LINK", {0x4E, 0x50}, inslink},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 op4_m[] = {
    {"MOVE", {0x00, 0x00}, insmove},
    {"MULS", {0xC1, 0xC0}, insmul},
    {"MULU", {0xC0, 0xC0}, insmul},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 op4_n[] = {
    {"NEGX", {0x40, 0x00}, insclr},
    {"NBCD", {0x48, 0x00}, insscc},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 op4_r[] = {
    {"ROXR", {0xE4, 0x10}, insshift},
    {"ROXL", {0xE5, 0x10}, insshift},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 op4_s[] = {
    {"SUBI", {0x04, 0x00}, insaddi},
    {"SUBQ", {0x51, 0x00}, insaddq},
    {"SUBA", {0x90, 0x00}, insadda},
    {"SUBX", {0x91, 0x00}, insaddx},
    {"SWAP", {0x48, 0x40}, insswap},
    {"SBCD", {0x81, 0x00}, insabcd},
    {"STOP", {0x4E, 0x72}, insstop},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 op4_t[] = {
    {"TRAP", {0x4E, 0x40}, instrap},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 op4_u[] = {
    {"UNLK", {0x4E, 0x58}, insunlk},
    {"", {0x00, 0x00}, dirnone},
};

struct op4 *optab4[] = {
    op4_a, /* A */
    op4_b, /* B */
    op4_c, /* C */
    op4_d, /* D */
    op4_e, /* E */
    0, /* F */
    0, /* G */
    0, /* H */
    0, /* I */
    0, /* J */
    0, /* K */
    op4_l, /* L */
    op4_m, /* M */
    op4_n, /* N */
    0, /* O */
    0, /* P */
    0, /* Q */
    op4_r, /* R */
    op4_s, /* S */
    op4_t, /* T */
    op4_u, /* U */
    0, /* V */
    0, /* W */
    0, /* X */
    0, /* Y */
    0, /* Z */
};

/* Mnemonics of 5 letters */

/* No index entry points to this list, so its mnemonics are unknown */
struct op5 op5_f[] = {
    {"FMOVE", {0xF2, 0x00}, insfpu},
    {"FSAVE", {0xF3, 0x00}, insfsave},
    {"FBUEQ", {0xF2, 0x89}, insfbcc},
    {"FBSNE", {0xF2, 0x9E}, insfbcc},
    {"FBOGT", {0xF2, 0x82}, insfbcc},
    {"FBOGE", {0xF2, 0x83}, insfbcc},
    {"FBOLT", {0xF2, 0x84}, insfbcc},
    {"FBOLE", {0xF2, 0x85}, insfbcc},
    {"FBOGL", {0xF2, 0x86}, insfbcc},
    {"FBUGT", {0xF2, 0x8A}, insfbcc},
    {"FBUGE", {0xF2, 0x8B}, insfbcc},
    {"FBULT", {0xF2, 0x8C}, insfbcc},
    {"FBULE", {0xF2, 0x8D}, insfbcc},
    {"FBGLE", {0xF2, 0x97}, insfbcc},
    {"FBNGL", {0xF2, 0x99}, insfbcc},
    {"FBNLE", {0xF2, 0x9A}, insfbcc},
    {"FBNLT", {0xF2, 0x9B}, insfbcc},
    {"FBNGE", {0xF2, 0x9C}, insfbcc},
    {"FBNGT", {0xF2, 0x9D}, insfbcc},
    {"FDBEQ", {0x00, 0x01}, insfdbcc},
    {"FDBNE", {0x00, 0x0E}, insfdbcc},
    {"FDBSF", {0x00, 0x10}, insfdbcc},
    {"FDBST", {0x00, 0x1F}, insfdbcc},
    {"FDBOR", {0x00, 0x07}, insfdbcc},
    {"FDBUN", {0x00, 0x08}, insfdbcc},
    {"FDBGT", {0x00, 0x12}, insfdbcc},
    {"FDBGE", {0x00, 0x13}, insfdbcc},
    {"FDBLT", {0x00, 0x14}, insfdbcc},
    {"FDBLE", {0x00, 0x15}, insfdbcc},
    {"FDBGL", {0x00, 0x16}, insfdbcc},
    {"FSUEQ", {0x00, 0x09}, insfscc},
    {"FSSNE", {0x00, 0x1E}, insfscc},
    {"FSOGT", {0x00, 0x02}, insfscc},
    {"FSOGE", {0x00, 0x03}, insfscc},
    {"FSOLT", {0x00, 0x04}, insfscc},
    {"FSOLE", {0x00, 0x05}, insfscc},
    {"FSOGL", {0x00, 0x06}, insfscc},
    {"FSUGT", {0x00, 0x0A}, insfscc},
    {"FSUGE", {0x00, 0x0B}, insfscc},
    {"FSULT", {0x00, 0x0C}, insfscc},
    {"FSULE", {0x00, 0x0D}, insfscc},
    {"FSSEQ", {0x00, 0x11}, insfscc},
    {"FSGLE", {0x00, 0x17}, insfscc},
    {"FSNGL", {0x00, 0x19}, insfscc},
    {"FSNLE", {0x00, 0x1A}, insfscc},
    {"FSNLT", {0x00, 0x1B}, insfscc},
    {"FSNGE", {0x00, 0x1C}, insfscc},
    {"FSNGT", {0x00, 0x1D}, insfscc},
    {"FSQRT", {0x00, 0x04}, insfpu},
    {"FCOSH", {0x00, 0x19}, insfpu},
    {"FACOS", {0x00, 0x1C}, insfpu},
    {"FASIN", {0x00, 0x0C}, insfpu},
    {"FATAN", {0x00, 0x0A}, insfpu},
    {"FETOX", {0x00, 0x10}, insfpu},
    {"FLOG2", {0x00, 0x16}, insfpu},
    {"FLOGN", {0x00, 0x14}, insfpu},
    {"FSINH", {0x00, 0x02}, insfpu},
    {"FTANH", {0x00, 0x09}, insfpu},
    {"", {0x00, 0x00}, dirnone},
};

struct op5 op5_m[] = {
    {"MOVEQ", {0x70, 0x00}, insmoveq},
    {"MOVEP", {0x00, 0x08}, insmovep},
    {"MOVEA", {0x00, 0x40}, insmove},
    {"MOVEM", {0x48, 0x80}, insmovem},
    {"MOVES", {0x0E, 0x00}, insmoves},
    {"MOVEC", {0x4E, 0x7A}, insmovec},
    {"", {0x00, 0x00}, dirnone},
};

struct op5 op5_r[] = {
    {"RESET", {0x4E, 0x70}, insnone},
    {"", {0x00, 0x00}, dirnone},
};

struct op5 op5_t[] = {
    {"TRAPV", {0x4E, 0x76}, insnone},
    {"", {0x00, 0x00}, dirnone},
};

struct op5 *optab5[] = {
    0, /* A */
    0, /* B */
    0, /* C */
    0, /* D */
    0, /* E */
    0, /* F */
    0, /* G */
    0, /* H */
    0, /* I */
    0, /* J */
    0, /* K */
    0, /* L */
    op5_m, /* M */
    0, /* N */
    0, /* O */
    0, /* P */
    0, /* Q */
    op5_r, /* R */
    0, /* S */
    op5_t, /* T */
    0, /* U */
    0, /* V */
    0, /* W */
    0, /* X */
    0, /* Y */
    0, /* Z */
};

/* Mnemonics of 6 letters */

/* No index entry points to this list, so its mnemonics are unknown */
struct op6 op6_f[] = {
    {"FMOVEM", {0xC0, 0x00}, insfpu},
    {"FBNGLE", {0xF2, 0x98}, insfbcc},
    {"FSNGLE", {0x00, 0x18}, insfscc},
    {"FDBUEQ", {0x00, 0x09}, insfdbcc},
    {"FDBSEQ", {0x00, 0x11}, insfdbcc},
    {"FDBSNE", {0x00, 0x1E}, insfdbcc},
    {"FDBOGT", {0x00, 0x02}, insfdbcc},
    {"FDBOGE", {0x00, 0x03}, insfdbcc},
    {"FDBOLT", {0x00, 0x04}, insfdbcc},
    {"FDBOLE", {0x00, 0x05}, insfdbcc},
    {"FDBOGL", {0x00, 0x06}, insfdbcc},
    {"FDBUGT", {0x00, 0x0A}, insfdbcc},
    {"FDBUGE", {0x00, 0x0B}, insfdbcc},
    {"FDBULT", {0x00, 0x0C}, insfdbcc},
    {"FDBULE", {0x00, 0x0D}, insfdbcc},
    {"FDBGLE", {0x00, 0x17}, insfdbcc},
    {"FDBNGL", {0x00, 0x19}, insfdbcc},
    {"FDBNLT", {0x00, 0x1B}, insfdbcc},
    {"FDBNLE", {0x00, 0x1A}, insfdbcc},
    {"FDBNGE", {0x00, 0x1C}, insfdbcc},
    {"FDBNGT", {0x00, 0x1D}, insfdbcc},
    {"FATANH", {0x00, 0x0D}, insfpu},
    {"FINTRZ", {0x00, 0x03}, insfpu},
    {"FLOG10", {0x00, 0x15}, insfpu},
    {"FSCALE", {0x00, 0x26}, insfpu},
    {"FTRAPF", {0x00, 0x00}, insftrap},
    {"FTRAPT", {0x00, 0x0F}, insftrap},
    {"", {0x00, 0x00}, dirnone},
};

struct op6 *optab6[] = {
    0, /* A */
    0, /* B */
    0, /* C */
    0, /* D */
    0, /* E */
    0, /* F */
    0, /* G */
    0, /* H */
    0, /* I */
    0, /* J */
    0, /* K */
    0, /* L */
    0, /* M */
    0, /* N */
    0, /* O */
    0, /* P */
    0, /* Q */
    0, /* R */
    0, /* S */
    0, /* T */
    0, /* U */
    0, /* V */
    0, /* W */
    0, /* X */
    0, /* Y */
    0, /* Z */
};

/* Mnemonics of 7 letters */

/* No index entry points to this list, so its mnemonics are unknown */
struct op7 op7_f[] = {
    {"FMOVECR", {0xF2, 0x00}, insfmovr},
    {"FTRAPEQ", {0x00, 0x01}, insftrap},
    {"FTRAPNE", {0x00, 0x0E}, insftrap},
    {"FTRAPOR", {0x00, 0x07}, insftrap},
    {"FTRAPUN", {0x00, 0x08}, insftrap},
    {"FTRAPSF", {0x00, 0x10}, insftrap},
    {"FTRAPST", {0x00, 0x1F}, insftrap},
    {"FTRAPGT", {0x00, 0x12}, insftrap},
    {"FTRAPGE", {0x00, 0x13}, insftrap},
    {"FTRAPLT", {0x00, 0x14}, insftrap},
    {"FTRAPLE", {0x00, 0x15}, insftrap},
    {"FTRAPGL", {0x00, 0x16}, insftrap},
    {"FETOXM1", {0x00, 0x08}, insfpu},
    {"FGETEXP", {0x00, 0x1E}, insfpu},
    {"FGETMAN", {0x00, 0x1F}, insfpu},
    {"FLOGNP1", {0x00, 0x06}, insfpu},
    {"FSGLDIV", {0x00, 0x24}, insfpu},
    {"FSGLMUL", {0x00, 0x27}, insfpu},
    {"FSINCOS", {0x00, 0x30}, insfpu},
    {"FTENTOX", {0x00, 0x12}, insfpu},
    {"FTWOTOX", {0x00, 0x11}, insfpu},
    {"", {0x00, 0x00}, dirnone},
};

struct op7 op7_i[] = {
    {"ILLEGAL", {0x4A, 0xFC}, insnone},
    {"", {0x00, 0x00}, dirnone},
};

struct op7 *optab7[] = {
    0, /* A */
    0, /* B */
    0, /* C */
    0, /* D */
    0, /* E */
    0, /* F */
    0, /* G */
    0, /* H */
    op7_i, /* I */
    0, /* J */
    0, /* K */
    0, /* L */
    0, /* M */
    0, /* N */
    0, /* O */
    0, /* P */
    0, /* Q */
    0, /* R */
    0, /* S */
    0, /* T */
    0, /* U */
    0, /* V */
    0, /* W */
    0, /* X */
    0, /* Y */
    0, /* Z */
};

/* Mnemonics of 8 letters */

/* No index entry points to this list, so its mnemonics are unknown */
struct op8 op8_f[] = {
    {"FRESTORE", {0xF3, 0x40}, insfrest},
    {"FTRAPUEQ", {0x00, 0x09}, insftrap},
    {"FTRAPSEQ", {0x00, 0x11}, insftrap},
    {"FTRAPSNE", {0x00, 0x1E}, insftrap},
    {"FTRAPOGT", {0x00, 0x02}, insftrap},
    {"FTRAPOGE", {0x00, 0x03}, insftrap},
    {"FTRAPOLT", {0x00, 0x04}, insftrap},
    {"FTRAPOLE", {0x00, 0x05}, insftrap},
    {"FTRAPOGL", {0x00, 0x06}, insftrap},
    {"FTRAPUGT", {0x00, 0x0A}, insftrap},
    {"FTRAPUGE", {0x00, 0x0B}, insftrap},
    {"FTRAPULT", {0x00, 0x0C}, insftrap},
    {"FTRAPULE", {0x00, 0x0D}, insftrap},
    {"FTRAPGLE", {0x00, 0x17}, insftrap},
    {"FTRAPNGL", {0x00, 0x19}, insftrap},
    {"FTRAPNLE", {0x00, 0x1A}, insftrap},
    {"FTRAPNLT", {0x00, 0x1B}, insftrap},
    {"FTRAPNGE", {0x00, 0x1C}, insftrap},
    {"FTRAPNGT", {0x00, 0x1D}, insftrap},
    {"", {0x00, 0x00}, dirnone},
};

struct op8 *optab8[] = {
    0, /* A */
    0, /* B */
    0, /* C */
    0, /* D */
    0, /* E */
    0, /* F */
    0, /* G */
    0, /* H */
    0, /* I */
    0, /* J */
    0, /* K */
    0, /* L */
    0, /* M */
    0, /* N */
    0, /* O */
    0, /* P */
    0, /* Q */
    0, /* R */
    0, /* S */
    0, /* T */
    0, /* U */
    0, /* V */
    0, /* W */
    0, /* X */
    0, /* Y */
    0, /* Z */
};

/* Mnemonics of 9 letters */

/* No index entry points to this list, so its mnemonics are unknown */
struct op9 op9_f[] = {
    {"FTRAPNGLE", {0x00, 0x18}, insftrap},
    {"", {0x00, 0x00}, dirnone},
};

struct op9 *optab9[] = {
    0, /* A */
    0, /* B */
    0, /* C */
    0, /* D */
    0, /* E */
    0, /* F */
    0, /* G */
    0, /* H */
    0, /* I */
    0, /* J */
    0, /* K */
    0, /* L */
    0, /* M */
    0, /* N */
    0, /* O */
    0, /* P */
    0, /* Q */
    0, /* R */
    0, /* S */
    0, /* T */
    0, /* U */
    0, /* V */
    0, /* W */
    0, /* X */
    0, /* Y */
    0, /* Z */
};
/* clang-format on */
