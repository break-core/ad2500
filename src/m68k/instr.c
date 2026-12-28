/*
 * 68000 instructions.
 *
 * Module at 1BCE:0007 (linear 1BCE7) in the target.
 *
 * Each handler parses the operands of one group of instructions and
 * writes the code. The mnemonic tables point to them, and opword holds the
 * two opcode bytes from the table entry. Addressing mode numbers are those
 * of getea.
 */

#include "globals.h"
#include "opvars.h"

extern int brsize();
extern chkext();
extern comma();
extern int datasize();
extern emitea1();
extern emitea2();
extern errbig();
extern errisize();
extern errmode();
extern errreg();
extern errrel();
extern errsize();
extern errsyn();
extern exprbyte();
extern int getea();
extern int getreg();
extern immword();
extern int isrel();
extern pcdisp();
extern rdisp8();
extern rimmw();
extern rlong();
extern rpcrel();
extern skipws();
extern unib();
extern uword();
extern valcopy();
extern int valsize();
extern valswap();
extern xdisp8();
extern ximmw();
extern xlong();
extern xpcrel();

/* NOP, RTS, RTR, RTE, RESET, TRAPV, ILLEGAL */
insnone()
{
    if (hassize == 1) {
        errsize();
    }
    *codeptr++ = opword[0];
    *codeptr++ = opword[1];
    noopnd = 1;
}

/* CLR, NOT, NEG, TST, NEGX */
insclr()
{
    mode1 = getea();
    *codeptr++ = opword[0];
    switch (mode1) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        break;

    default:
        errmode();
    }
    if (opsize == 1 || opsize == 2 || opsize == 3) {
        *codeptr++ = (opsize - 1) << 6 | eafield;
    } else {
        errisize();
        *codeptr++ = (opsize & 3) << 6 | eafield;
    }
    emitea1();
}

/* JMP, JSR, PEA */
insjmp()
{
    if (opsize != 2) {
        errisize();
    }
    if (opword[0] == 0x4E) {
        relflag = 1;
    }
    mode1 = getea();
    *codeptr++ = opword[0];
    switch (mode1) {
    case 3:
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 14:
        break;

    default:
        errmode();
    }
    *codeptr++ = opword[1] | eafield;
    emitea1();
}

/* Scc, NBCD */
insscc()
{
    if (hassize == 1 && opsize != 1) {
        errisize();
    }
    mode1 = getea();
    switch (mode1) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        break;

    default:
        errmode();
    }
    *codeptr++ = opword[0];
    *codeptr++ = opword[1] | eafield;
    emitea1();
}

/* LEA */
inslea()
{
    if (hassize == 1 && opsize != 3) {
        errisize();
    }
    mode1 = getea();
    eafld1 = eafield;
    switch (mode1) {
    case 3:
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 14:
        break;

    default:
        errmode();
    }
    comma();
    opnum++;
    mode2 = getea();
    if (mode2 != 2) {
        errmode();
    }
    *codeptr++ = opword[0] | regnum << 1;
    *codeptr++ = opword[1] | eafld1;
    emitea1();
}

/* ADD, SUB. Small constants use the quick form */
insadd()
{
    mode1 = getea();
    if (mode1 == 2 && opsize == 1) {
        errisize();
    }
    reg1 = regnum;
    eafld1 = eafield;
    comma();
    opnum++;
    mode2 = getea();
    switch (mode2) {
    case 1:
    case 2:
        break;

    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        if (mode1 != 1 && mode1 != 19) {
            errmode();
        }
        break;

    default:
        errmode();
    }
    if (mode2 == 2 && opsize == 1) {
        errisize();
    } else if (opsize != 1 && opsize != 2 && opsize != 3) {
        errisize();
    }

    if (mode1 == 19) {
        if ((val1[1] | val1[2] | val1[3]) == 0 && val1[0] > 0 && val1[0] <= 8 && isrel(1) == 0 &&
            isext[1] == 0 && undefd[1] == 0) {
            /* Use ADDQ or SUBQ */
            if (val1[0] == 8) {
                val1[0] = 0;
            }
            if ((opword[0] & 0xFF) == 0xD0) {
                opword[0] = val1[0] << 1 | 0x50;
            } else {
                opword[0] = val1[0] << 1 | 0x51;
            }
        } else if (mode2 == 2) {
            /* Use ADDA or SUBA */
            eafield = eafld1;
            if (opsize == 3) {
                opword[0] = opword[0] | 1 | regnum << 1;
            } else {
                opword[0] = opword[0] | regnum << 1;
            }
            *codeptr++ = opword[0];
            *codeptr++ = eafield | 0xC0;
            goto extend;
        } else if ((opword[0] & 0xFF) == 0xD0) {
            opword[0] = 6;
        } else {
            opword[0] = 4;
        }
        *codeptr++ = opword[0];
        *codeptr++ = (opsize - 1) << 6 | eafield;
    } else if (mode2 == 2) {
        eafield = eafld1;
        if (opsize == 3) {
            *codeptr++ = opword[0] | 1 | regnum << 1;
        } else {
            *codeptr++ = opword[0] | regnum << 1;
        }
        *codeptr++ = eafield | 0xC0;
    } else if (mode2 == 1) {
        *codeptr++ = opword[0] | regnum << 1;
        *codeptr++ = (opsize - 1) << 6 | eafld1;
    } else {
        *codeptr++ = opword[0] | reg1 << 1 | 1;
        *codeptr++ = (opsize - 1) << 6 | eafield;
    }
extend:
    if ((opword[0] & 0xF0) != 0x50) {
        emitea1();
    }
    emitea2();
}

/* ADDI, SUBI. Small constants use the quick form */
insaddi()
{
    mode1 = getea();
    if (mode1 != 19) {
        errmode();
    }
    comma();
    opnum++;
    mode2 = getea();
    switch (mode2) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        break;

    default:
        errmode();
    }
    if ((val1[1] | val1[2] | val1[3]) == 0 && val1[0] > 0 && val1[0] <= 8 && isrel(1) == 0 &&
        isext[1] == 0 && undefd[1] == 0) {
        if (val1[0] == 8) {
            val1[0] = 0;
        }
        if (opword[0] == 6) {
            opword[0] = val1[0] << 1 | 0x50;
        } else {
            opword[0] = val1[0] << 1 | 0x51;
        }
        *codeptr++ = opword[0];
        *codeptr++ = (opsize - 1) << 6 | eafield;
    } else {
        *codeptr++ = opword[0];
        *codeptr++ = (opsize - 1) << 6 | eafield;
        emitea1();
    }
    emitea2();
}

/* CMP, CMPI, CMPA, CMPM */
inscmp()
{
    if (opsize != 1 && opsize != 2 && opsize != 3) {
        errisize();
    }
    mode1 = getea();
    eafld1 = eafield;
    if (opword[0] == 0x0C && mode1 != 19) {
        errmode();
        mode1 = 19;
    }
    if (mode1 == 2 && opsize == 1) {
        errisize();
    }
    comma();
    opnum++;
    mode2 = getea();
    switch (mode2) {
    case 1:
        if (mode1 == 19) {
            opword[0] = 0x0C;
        } else {
            opword[0] = opword[0] | regnum << 1;
        }
        break;

    case 2:
        if (opword[0] == 0x0C) {
            if (hassize == 1 && opsize == 1) {
                errisize();
            }
            opword[0] = 0xB0;
        }
        if (opsize == 3) {
            opword[0] = opword[0] | (regnum << 1 | 1);
        } else if (opsize != 2) {
            errisize();
            opword[0] = opword[0] | regnum << 1;
        } else {
            opword[0] = opword[0] | regnum << 1;
        }
        break;

    case 4:
        switch (mode1) {
        case 19:
            if ((opword[0] & 0xFF) != 0xB1) {
                opword[0] = 0x0C;
            } else {
                errmode();
            }
            break;

        case 4:
            *codeptr++ = regnum << 1 | 0xB1;
            *codeptr++ = (opsize - 1) << 6 | 8 | (eafld1 & 7);
            return;

        default:
            errmode();
            break;
        }
        break;

    case 3:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        if (mode1 == 19) {
            *codeptr++ = 0x0C;
            *codeptr++ = (opsize - 1) << 6 | eafield;
            emitea1();
            emitea2();
            return;
        }
        errmode();
        break;

    default:
        errmode();
    }
    *codeptr++ = opword[0];
    if (mode1 == 19 && mode2 != 2) {
        *codeptr++ = (opsize - 1) << 6 | eafield;
    } else if (mode2 == 2) {
        *codeptr++ = eafld1 | 0xC0;
    } else {
        *codeptr++ = (opsize - 1) << 6 | eafld1;
    }
    emitea1();
}

/* DBcc */
insdbcc()
{
    if (opsize != 2) {
        errisize();
    }
    mode1 = getea();
    if (mode1 != 1) {
        errmode();
    }
    comma();
    opnum++;
    pcdisp();
    size1 = brsize();
    if (pass == 1) {
        goto emit;
    }
    if (size1 == 3) {
        errrel();
    }
    if (isext[opnum] == 0 && size1 == 2) {
        if (value[3] & 0x80) {
            if (!(value[1] & 0x80)) {
                errrel();
            }
        } else if (value[1] & 0x80) {
            errrel();
        }
    }
    chkext(2);
emit:
    *codeptr++ = opword[0];
    *codeptr++ = opword[1] | regnum;
    *codeptr++ = value[1];
    *codeptr++ = value[0];
}

/* CHK */
inschk()
{
    mode1 = getea();
    eafld1 = eafield;
    switch (mode1) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 14:
    case 19:
        break;

    default:
        errmode();
    }
    comma();
    opnum++;
    mode2 = getea();
    if (mode2 != 1) {
        errmode();
    }
    if (opsize != 2) {
        errisize();
    }
    *codeptr++ = opword[0] | regnum << 1 | 1;
    *codeptr++ = eafld1 | 0x80;
    emitea1();
}

/* RTD */
insrtd()
{
    if (hassize == 1) {
        errsize();
    }
    if (*lineptr == '#') {
        lineptr++;
    }
    immword();
    *codeptr++ = opword[0];
    *codeptr++ = opword[1];
    ximmw(1);
    rimmw(1);
    *codeptr++ = value[1];
    *codeptr++ = value[0];
}

/* EXG */
insexg()
{
    if (hassize == 1) {
        errsize();
    }
    mode1 = getea();
    if (mode1 != 1 && mode1 != 2) {
        errmode();
    }
    reg1 = regnum;
    comma();
    opnum++;
    mode2 = getea();
    if (mode1 == 2 && mode2 != 2) {
        if (mode2 != 1) {
            errmode();
        } else {
            *codeptr++ = opword[0] | regnum << 1;
            *codeptr++ = reg1 | 0x88;
            return;
        }
    }
    if (mode1 == 1 && mode2 != 1 && mode2 != 2) {
        errmode();
    }
    *codeptr++ = opword[0] | reg1 << 1;
    if (mode1 == 2) {
        opword[1] = 0x48;
    } else if (mode2 == 2) {
        opword[1] = 0x88;
    } else {
        opword[1] = 0x40;
    }
    *codeptr++ = opword[1] | regnum;
}

/* TAS */
instas()
{
    if (hassize == 1 && opsize != 1) {
        errisize();
    }
    mode1 = getea();
    switch (mode1) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        break;

    default:
        errmode();
    }
    *codeptr++ = opword[0];
    *codeptr++ = opword[1] | eafield;
    emitea1();
}

/* Bcc, BRA, BSR. The short form is used when it reaches */
insbcc()
{
    pcdisp();
    size1 = brsize();
    if (pass != 1) {
        switch (opsize) {
        case 1:
            if (size1 != 1) {
                errrel();
                size1 = 1;
            }
            break;

        case 2:
            if (size1 == 3 && hassize == 1) {
                errrel();
            }
            if (hassize == 1 && size1 != 3) {
                size1 = opsize;
            }
            break;

        default:
            errisize();
        }
        if (isext[opnum] == 0) {
            if (value[3] & 0x80) {
                if (size1 == 1) {
                    if (!(value[0] & 0x80)) {
                        errrel();
                    }
                } else if (!(value[1] & 0x80)) {
                    errrel();
                }
            } else {
                if (size1 == 1) {
                    if (value[0] & 0x80) {
                        errrel();
                    }
                } else if (value[1] & 0x80) {
                    errrel();
                }
            }
        }
    }
    *codeptr++ = opword[0];
    if (size1 == 1) {
        *codeptr++ = value[0];
        return;
    }
    *codeptr++ = 0;
    xpcrel(1, 0);
    rpcrel(1, 0);
    *codeptr++ = value[1];
    *codeptr++ = value[0];
}

/* EXT */
insext()
{
    mode1 = getea();
    if (mode1 != 1) {
        errmode();
    }
    *codeptr++ = opword[0];
    if (opsize != 2 && opsize != 3) {
        errisize();
        opsize &= 3;
    }
    *codeptr++ = opword[1] | opsize << 6 | regnum;
}

/* ABCD, SBCD */
insabcd()
{
    if (hassize == 1) {
        errsize();
    }
    mode1 = getea();
    switch (mode1) {
    case 1:
    case 5:
        break;

    case 3:
        mode1 = 5;
        break;

    default:
        errmode();
    }
    reg1 = regnum;
    kind1 = regkind;
    comma();
    opnum++;
    mode2 = getea();
    if (mode1 == 5) {
        if (mode2 != 5 && mode2 != 3) {
            errmode();
        } else {
            *codeptr++ = opword[0] | regnum << 1;
            *codeptr++ = opword[1] | reg1 | 8;
            return;
        }
    } else if (mode1 == 1 && mode2 != 1) {
        errmode();
    }
    *codeptr++ = opword[0] | regnum << 1;
    *codeptr++ = opword[1] | reg1;
}

/* ADDX, SUBX */
insaddx()
{
    mode1 = getea();
    if (mode1 != 1 && mode1 != 5) {
        errmode();
    }
    reg1 = regnum;
    kind1 = regkind;
    comma();
    opnum++;
    mode2 = getea();
    if (mode1 == 5) {
        if (mode2 != 5) {
            errmode();
        } else {
            *codeptr++ = opword[0] | regnum << 1;
            goto size;
        }
    }
    if (mode1 == 1 && mode2 != 1) {
        errmode();
    }
    *codeptr++ = opword[0] | regnum << 1;
size:
    if (opsize == 1 || opsize == 2 || opsize == 3) {
        opword[1] = opword[1] | (opsize - 1) << 6;
    } else {
        errisize();
    }
    if (mode1 == 5 && mode2 == 5) {
        *codeptr++ = opword[1] | reg1 | 8;
    } else {
        *codeptr++ = opword[1] | reg1;
    }
}

/* ADDA, SUBA */
insadda()
{
    mode1 = getea();
    eafld1 = eafield;
    comma();
    opnum++;
    mode2 = getea();
    if (mode2 != 2) {
        errmode();
    }
    if (opsize == 1) {
        errisize();
    }
    if (opsize == 3) {
        *codeptr++ = opword[0] | regnum << 1 | 1;
    } else {
        *codeptr++ = opword[0] | regnum << 1;
    }
    *codeptr++ = eafld1 | 0xC0;
    emitea1();
}

/* ADDQ, SUBQ */
insaddq()
{
    mode1 = getea();
    if (mode1 != 19) {
        errmode();
    }
    comma();
    opnum++;
    mode2 = getea();
    switch (mode2) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        break;

    case 2:
        if (opsize == 1) {
            errisize();
        }
        break;

    default:
        errmode();
    }
    if ((val1[3] | val1[2] | val1[1]) != 0 || val1[0] < 1 || val1[0] > 8) {
        errbig();
    }
    if (val1[0] == 8) {
        val1[0] = 0;
    }
    *codeptr++ = opword[0] | (val1[0] & 7) << 1;
    switch (opsize) {
    case 1:
        *codeptr++ = eafield;
        break;

    case 2:
        *codeptr++ = eafield | 0x40;
        break;

    case 3:
        *codeptr++ = eafield | 0x80;
        break;

    default:
        errisize();
        *codeptr++ = eafield | 0x80;
    }
    emitea2();
}

/* BTST, BSET, BCLR, BCHG */
insbit()
{
    mode1 = getea();
    if (mode1 == 1) {
        reg1 = regnum;
    }
    if (mode1 != 19 && mode1 != 1) {
        errmode();
    }
    comma();
    opnum++;
    if (opword[0] == 8) {
        extword = 1;
    }
    mode2 = getea();
    switch (mode2) {
    case 1:
        if (mode1 == 19 && ((val1[3] | val1[2] | val1[1]) != 0 || (val1[0] & 0xFF) > 31)) {
            errbig();
        }
        if (hassize == 1 && opsize != 3) {
            errisize();
        }
        break;

    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        if (mode1 == 19 && ((val1[3] | val1[2] | val1[1]) != 0 || (val1[0] & 0xFF) > 7)) {
            errbig();
        }
        if (hassize == 1 && opsize != 1) {
            errisize();
        }
        break;

    case 13:
    case 14:
        if (opword[0] != 8) {
            errmode();
        }
        if (hassize != 0 && opsize != 1) {
            errisize();
        }
        break;

    default:
        errmode();
    }
    if (mode1 == 1 && opword[0] == 8) {
        opword[0] = 1;
    }
    if (mode1 == 1) {
        *codeptr++ = opword[0] | reg1 << 1;
    } else {
        *codeptr++ = 8;
    }
    *codeptr++ = opword[1] | eafield;
    if (mode1 == 19) {
        ximmw(1);
        *codeptr++ = 0;
        *codeptr++ = val1[0];
    }
    emitea2();
}

/* LINK */
inslink()
{
    mode1 = getea();
    if (mode1 != 2) {
        errmode();
    }
    reg1 = regnum;
    comma();
    opnum++;
    mode2 = getea();
    if (mode2 != 19) {
        errmode();
    }
    if (opsize == 2) {
        *codeptr++ = opword[0];
        *codeptr++ = opword[1] | reg1;
        ximmw(2);
        rimmw(2);
        *codeptr++ = value[1];
        *codeptr++ = value[0];
        return;
    }
    if (opsize != 3) {
        errisize();
    }
    *codeptr++ = 0x48;
    *codeptr++ = ((opword[1] | reg1) & 0x0F) | 8;
    xlong(2);
    rlong(2);
    *codeptr++ = value[3];
    *codeptr++ = value[2];
    *codeptr++ = value[1];
    *codeptr++ = value[0];
}

/* STOP */
insstop()
{
    if (hassize == 1) {
        errsize();
    }
    if (*lineptr != '#') {
        errmode();
    } else {
        lineptr++;
    }
    uword();
    *codeptr++ = opword[0];
    *codeptr++ = opword[1];
    ximmw(1);
    rimmw(1);
    *codeptr++ = value[1];
    *codeptr++ = value[0];
}

/* TRAP */
instrap()
{
    if (hassize == 1) {
        errsize();
    }
    if (*lineptr != '#') {
        errmode();
    } else {
        lineptr++;
    }
    unib();
    if (value[0] > 15) {
        errbig();
    }
    chkext(1);
    *codeptr++ = opword[0];
    *codeptr++ = opword[1] | (value[0] & 0x0F);
}

/* SWAP */
insswap()
{
    if (hassize == 1) {
        errsize();
    }
    mode1 = getea();
    if (mode1 != 1) {
        errmode();
    }
    *codeptr++ = opword[0];
    *codeptr++ = opword[1] | regnum;
}

/* UNLK */
insunlk()
{
    if (hassize == 1) {
        errsize();
    }
    mode1 = getea();
    if (mode1 != 2) {
        errmode();
    }
    *codeptr++ = opword[0];
    *codeptr++ = opword[1] | regnum;
}

/* MOVEP. (An) is the same as 0(An) */
insmovep()
{
    if (opsize != 2 && opsize != 3) {
        errisize();
    }
    mode1 = getea();
    eafld1 = eafield;
    if (mode1 != 1 && mode1 != 6) {
        if (mode1 == 3) {
            mode1 = 6;
            for (g_count = 0; g_count <= 3; g_count++) {
                val1[g_count] = 0;
            }
        } else {
            errmode();
        }
    }
    comma();
    opnum++;
    reg1 = regnum;
    mode2 = getea();
    if (mode1 == 1) {
        if (mode2 != 6) {
            if (mode2 == 3) {
                mode2 = 6;
                for (g_count = 0; g_count <= 3; g_count++) {
                    value[g_count] = 0;
                }
            } else {
                errmode();
            }
        }
        *codeptr++ = opword[0] | reg1 << 1 | 1;
        if (opsize == 2) {
            *codeptr++ = opword[1] | basereg | 0x80;
        } else {
            *codeptr++ = opword[1] | basereg | 0xC0;
        }
    } else {
        if (mode2 != 1) {
            errmode();
        }
        basereg = eafld1 & 7;
        *codeptr++ = opword[0] | regnum << 1 | 1;
        if (opsize == 2) {
            *codeptr++ = opword[1] | basereg;
        } else {
            *codeptr++ = opword[1] | basereg | 0x40;
        }
    }
    if (mode1 != 1) {
        emitea1();
    } else {
        emitea2();
    }
}

/* MOVEC */
insmovec()
{
    regflg1 = 1;
    if (hassize == 1) {
        errsize();
    }
    *codeptr++ = opword[0];
    mode1 = getea();
    if (mode1 != 20) {
        if (mode1 != 1 && mode1 != 2) {
            errmode();
        }
        *codeptr++ = opword[1] | 1;
        reg1 = regnum;
        kind1 = regkind;
    } else {
        *codeptr++ = opword[1];
        reg1 = regval;
        kind1 = regnum;
    }
    comma();
    opnum++;
    mode2 = getea();
    if (mode1 == 20) {
        if (mode2 == 2) {
            *codeptr++ = regnum << 4 | 0x80 | reg1;
        } else if (mode2 != 1) {
            errreg();
            *codeptr++ = regnum << 4 | reg1;
        } else {
            *codeptr++ = regnum << 4 | reg1;
        }
        *codeptr++ = kind1;
        return;
    }
    if (mode2 != 20) {
        errmode();
    }
    if (kind1 == 2) {
        *codeptr++ = reg1 << 4 | 0x80 | regval;
    } else {
        *codeptr++ = reg1 << 4 | regval;
    }
    *codeptr++ = regnum;
}

/* AND, OR, ANDI, ORI */
insand()
{
    mode1 = getea();
    eafld1 = eafield;
    if (mode1 == 2) {
        errmode();
    }
    if ((opword[0] == 2 || opword[0] == 0) && mode1 != 19) {
        errmode();
    }
    if (mode1 == 1) {
        reg1 = regnum;
    }
    if (mode1 == 19) {
        if ((opword[0] & 0xFF) == 0xC0) {
            opword[0] = 2;
        } else if ((opword[0] & 0xFF) == 0x80) {
            opword[0] = 0;
        }
    }
    comma();
    opnum++;
    mode2 = getea();
    switch (mode2) {
    case 1:
        break;

    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        if (mode1 != 1 && opword[0] != 0 && opword[0] != 2) {
            errmode();
        }
        break;

    case 18:
        /* CCR or SR */
        size1 = datasize();
        if (mode1 != 19) {
            errmode();
        }
        if (regkind == 3) {
            if (hassize == 1 && opsize != 1) {
                errisize();
            }
            *codeptr++ = opword[0];
            *codeptr++ = 0x3C;
            *codeptr++ = 0;
            chkext(1);
            if (size1 != 1) {
                errbig();
            }
            *codeptr++ = value[0];
        } else {
            if (opsize != 2) {
                errisize();
            }
            *codeptr++ = opword[0];
            *codeptr++ = 0x7C;
            ximmw(1);
            if (size1 == 3) {
                errbig();
            }
            *codeptr++ = value[1];
            *codeptr++ = value[0];
        }
        goto done;

    default:
        errmode();
    }
    if (opsize != 1 && opsize != 2 && opsize != 3) {
        errisize();
    }
    if (mode1 == 19) {
        *codeptr++ = opword[0];
        *codeptr++ = (opsize - 1) << 6 | eafield;
        emitea1();
    } else {
        if (mode2 == 1) {
            *codeptr++ = opword[0] | regnum << 1;
            *codeptr++ = opword[1] | (opsize - 1) << 6 | eafld1;
        } else {
            *codeptr++ = opword[0] | reg1 << 1 | 1;
            *codeptr++ = opword[1] | (opsize - 1) << 6 | eafield;
        }
        emitea1();
    }
    emitea2();
done:;
}

/* EOR, EORI */
inseor()
{
    mode1 = getea();
    switch (mode1) {
    case 19:
        opword[0] = 0x0A;
        break;

    default:
        errmode();
        reg1 = regnum;
        break;

    case 1:
        reg1 = regnum;
        break;
    }
    comma();
    opnum++;
    mode2 = getea();
    switch (mode2) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        break;

    case 18:
        /* CCR or SR */
        if (mode1 != 19) {
            errmode();
            break;
        }
        g_count = datasize();
        if (regkind == 3) {
            if (hassize == 1 && opsize != 1) {
                errisize();
            }
            chkext(opnum);
            if (g_count != 1) {
                errbig();
            }
            *codeptr++ = 0x0A;
            *codeptr++ = 0x3C;
            *codeptr++ = 0;
            *codeptr++ = value[0];
            return;
        }
        if (g_count == 3) {
            errbig();
        }
        if (opsize != 2) {
            errisize();
        }
        *codeptr++ = 0x0A;
        *codeptr++ = 0x7C;
        ximmw(opnum);
        *codeptr++ = value[1];
        *codeptr++ = value[0];
        return;

    default:
        errmode();
    }
    if (opsize != 1 && opsize != 2 && opsize != 3) {
        errisize();
    }
    if (mode1 == 19) {
        *codeptr++ = opword[0];
        *codeptr++ = (opsize - 1) << 6 | eafield;
        emitea1();
    } else {
        *codeptr++ = opword[0] | reg1 << 1 | 1;
        *codeptr++ = (opsize - 1) << 6 | eafield;
    }
    emitea2();
}

/* ASL, ASR, LSL, LSR, ROL, ROR, ROXL, ROXR */
insshift()
{
    char *start;

    mode1 = getea();
    switch (mode1) {
    case 1:
    case 19:
        if (mode1 == 1) {
            reg1 = regnum;

            /* With one operand the count is 1 */
            start = lineptr;
            if (wsflag) {
                skipws();
            }
            if (*lineptr != ',') {
                if (wsflag == 0) {
                    skipws();
                    if (*lineptr == ',') {
                        errsyn();
                    } else {
                        lineptr = start;
                        mode2 = 1;
                        mode1 = 19;
                        for (g_count = 0; g_count <= 3; g_count++) {
                            value[g_count] = 0;
                        }
                        value[0] = 1;
                        break;
                    }
                } else {
                    lineptr = start;
                    mode2 = 1;
                    mode1 = 19;
                    for (g_count = 0; g_count <= 3; g_count++) {
                        value[g_count] = 0;
                    }
                    value[0] = 1;
                    break;
                }
            }
            lineptr++;
            opnum++;
            if (wsflag) {
                skipws();
            }
            mode2 = getea();
            if (mode2 != 1) {
                errmode();
            }
        } else {
            valcopy(value, val1);
            comma();
            opnum++;
            mode2 = getea();
            if (mode2 != 1) {
                errmode();
            }
            valswap(val1, value);
        }
        break;

    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        break;

    default:
        errmode();
    }
    if (opsize != 1 && opsize != 2 && opsize != 3) {
        errisize();
    }
    switch (mode1) {
    case 1:
        *codeptr++ = (opword[0] & 0xF1) | reg1 << 1;
        *codeptr++ = opword[1] | (opsize - 1) << 6 | regnum | 0x20;
        return;

    case 19:
        if ((value[3] | value[2] | value[1]) != 0 || value[0] < 1 || value[0] > 8) {
            errbig();
        }
        if (value[0] == 8) {
            value[0] = 0;
        }
        *codeptr++ = (opword[0] & 0xF1) | (value[0] & 7) << 1;
        *codeptr++ = opword[1] | (opsize - 1) << 6 | regnum;
        return;
    }
    if (opsize != 2) {
        errisize();
    }
    *codeptr++ = opword[0];
    *codeptr++ = eafield | 0xC0;
    emitea1();
}

/* MOVES */
insmoves()
{
    int store; /* register to memory */

    mode1 = getea();
    if (mode1 == 1 || mode1 == 2) {
        store = 1;
        reg1 = regnum;
        kind1 = regkind;
    } else {
        store = 0;
    }
    comma();
    if (store == 0) {
        g_count = getreg();
        if (g_count != 1 && regkind != 1 && regkind != 2) {
            errmode();
            reg1 = 0;
            kind1 = 1;
        } else {
            reg1 = regnum;
            kind1 = regkind;
        }
    } else {
        mode1 = getea();
    }
    switch (mode1) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        break;

    default:
        errmode();
    }
    if (opsize != 1 && opsize != 2 && opsize != 3) {
        errisize();
    }
    *codeptr++ = opword[0];
    *codeptr++ = (opsize - 1) << 6 | eafield;
    if (kind1 == 2) {
        *codeptr++ = reg1 << 4 | 0x80 | store << 3;
    } else {
        *codeptr++ = reg1 << 4 | store << 3;
    }
    *codeptr++ = 0;
    emitea1();
}

/*
 * Unfinished 68881 support. The mnemonics and these empty handlers exist, but
 * the letter tables have no entry for F, so they are never reached.
 */

/* FBcc */
insfbcc()
{
}

/* FADD, FMOVE and the other arithmetic instructions */
insfpu()
{
}

/* FScc */
insfscc()
{
}

/* MOVEM */
insmovem()
{
    int load; /* memory to registers */
    char *start;

    extword = 1;

    /* Two characters are enough to tell a register list from an address */
    start = lineptr;
    lineptr += 2;
    if (*lineptr != ',' && *lineptr != '-' && *lineptr != '/') {
        load = 1;
        lineptr = start;
        mode1 = getea();
        comma();
    } else {
        lineptr = start;
        for (g_count = 0; g_count <= 1; g_count++) {
            value[g_count] = *lineptr;
            lineptr++;
        }
        value[2] = ' ';
        lineptr = value;
        g_count = getreg();
        if (g_count != 1) {
            load = 1;
            lineptr = start;
            mode1 = getea();
            comma();
        } else {
            load = 0;
            lineptr = start;
        }
    }
    reglist(load);
    if (load == 0) {
        comma();
        mode1 = getea();
    }
    switch (mode1) {
    case 3:
    case 6:
    case 7:
    case 11:
    case 12:
        break;

    case 4:
        if (load != 1) {
            errmode();
        }
        break;

    case 5:
        if (load != 0) {
            errmode();
        } else {
            revmask();
        }
        break;

    case 13:
    case 14:
        if (load != 1) {
            errmode();
        }
        break;

    default:
        errmode();
    }
    if (opsize != 2 && opsize != 3) {
        errisize();
    }
    *codeptr++ = opword[0] | load << 2;
    if (opsize == 2) {
        *codeptr++ = opword[1] | eafield;
    } else {
        *codeptr++ = opword[1] | 0x40 | eafield;
    }
    *codeptr++ = regmask[0];
    *codeptr++ = regmask[1];
    emitea1();
}

/* Read a register list such as D0-D3/A2 into regmask */
reglist(load)
int load;
{
    char *save;
    char *p;
    char c;

    regmask[0] = regmask[1] = 0;
    p = value;
again:
    switch (*lineptr) {
    case ',':
        *p++ = ' ';
        save = lineptr;
        lineptr = value;
        listreg();
        goto restore;

    case '-':
        *p++ = ' ';
        save = lineptr;
        lineptr = value;
        regrange(save);
        if (*lineptr != '/') {
            break;
        } else {
            lineptr++;
            p = value;
            goto again;
        }

    case '/':
        *p = ' ';
        lineptr++;
        save = lineptr;
        lineptr = value;
        listreg();
        lineptr = save;
        p = value;
        goto again;

    default:
        break;
    }
    c = *lineptr;
    if (c == ' ' || c == '\t' || c == ',' || c == ';' || c == '\n') {
        if (load == 1) {
            *p = ' ';
            lineptr = value;
            listreg();
        }
        goto done;
    } else {
        lineptr++;
        *p++ = c;
        goto again;
    }
restore:
    lineptr = save;
done:;
}

/* Add one register to regmask */
listreg()
{
    g_index = getreg();
    if (g_index != 1) {
        errreg();
    }
    reg1 = regnum;
    if (regkind != 1 && regkind != 2) {
        errreg();
    }
    if (regsized == 1) {
        errsize();
    }
    if (regkind == 2) {
        reg1 |= 8;
    }
    maskreg();
}

/* Add a range of registers to regmask. The first is in value, s points to the - */
regrange(s)
char *s;
{
    char c;
    char *p;

    g_index = getreg();
    if (g_index != 1) {
        errreg();
    }
    if (regkind != 2 && regkind != 1) {
        errreg();
    }
    if (regsized == 1) {
        errsize();
    }
    reg1 = regnum;
    if (regkind == 2) {
        reg1 |= 8;
    }
    if (*s == '-') {
        s++;
    } else {
        errsyn();
    }
    c = *s++;
    p = value;
    while (c != ',' && c != ' ' && c != '\t' && c != '\n' && c != ';' && c != '/') {
        *p++ = c;
        c = *s++;
        if (c == '-') {
            errsyn();
        }
    }
    *p = ' ';
    lineptr = value;
    g_index = getreg();
    if (g_index != 1) {
        errreg();
    }
    if (regkind != 2 && regkind != 1) {
        errreg();
    }
    if (regsized == 1) {
        errsize();
    }
    reg2 = regnum;
    if (regkind == 2) {
        reg2 |= 8;
    }
    if (reg1 > reg2) {
        regnum = reg2;
        reg2 = reg1;
        reg1 = regnum;
    }
    while (reg1 <= reg2) {
        maskreg();
        reg1++;
    }
    s--;
    lineptr = s;
}

/* Set the bit of register reg1, D0 to D7 in the low byte and A0 to A7 in the high byte */
maskreg()
{
    int mask;

    switch (reg1 & 7) {
    case 0:
        mask = 0x1;
        break;

    case 1:
        mask = 0x2;
        break;

    case 2:
        mask = 0x4;
        break;

    case 3:
        mask = 0x8;
        break;

    case 4:
        mask = 0x10;
        break;

    case 5:
        mask = 0x20;
        break;

    case 6:
        mask = 0x40;
        break;

    default:
        mask = 0x80;
    }
    if (!(reg1 & 8)) {
        regmask[1] |= mask;
    } else {
        regmask[0] |= mask;
    }
}

/* Reverse regmask, for the predecrement mode */
revmask()
{
    char rev;
    char bit;

    bit = 1;
    rev = 0;
    for (g_count = 0; g_count <= 7; g_count++) {
        if (regmask[0] & bit & 0xFF) {
            rev |= 1;
            if (g_count != 7) {
                rev <<= 1;
            }
        } else if (g_count != 7) {
            rev <<= 1;
        }
        bit <<= 1;
    }
    bit = 1;
    regmask[0] = rev;
    rev = 0;
    for (g_count = 0; g_count <= 7; g_count++) {
        if (regmask[1] & bit & 0xFF) {
            rev |= 1;
            if (g_count != 7) {
                rev <<= 1;
            }
        } else if (g_count != 7) {
            rev <<= 1;
        }
        bit <<= 1;
    }
    regmask[1] = regmask[0];
    regmask[0] = rev;
}

/* FDBcc */
insfdbcc()
{
}

/* FTRAPcc */
insftrap()
{
}

/* FRESTORE */
insfrest()
{
}

/* FNOP */
insfnop()
{
}

/* FSAVE */
insfsave()
{
}

/* MOVEQ */
insmoveq()
{
    if (hassize == 1 && opsize != 3) {
        errisize();
    }
    if (*lineptr == '#') {
        lineptr++;
    }
    exprbyte();
    valcopy(value, val1);
    comma();
    opnum++;
    mode2 = getea();
    if (mode2 != 1) {
        errmode();
    }
    *codeptr++ = opword[0] | regnum << 1;
    valcopy(val1, value);
    xdisp8(1);
    rdisp8(1);
    *codeptr++ = value[0];
}

/* FMOVECR */
insfmovr()
{
}

/* MOVE, MOVEA. MOVE.L of a small constant to Dn uses MOVEQ */
insmove()
{
    int quick; /* the value fits MOVEQ */

    regflg2 = 1;
    if (opsize != 1 && opsize != 2 && opsize != 3) {
        errisize();
    }
    mode1 = getea();
    eafld1 = eafield;
    switch (mode1) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 14:
        break;

    case 2:
        if (opsize == 1) {
            errisize();
        }
        break;

    case 19:
        eaflag = 1;
        g_count = valsize();
        eaflag = 0;
        if (g_count > 1 || opsize != 3) {
            quick = 0;
        } else if (value[3] & 0x80) {
            if (value[0] & 0x80) {
                quick = 1;
            } else {
                quick = 0;
            }
        } else if (!(value[0] & 0x80)) {
            quick = 1;
        } else {
            quick = 0;
        }
        break;

    case 18:
        kind1 = regkind;
        reg1 = regnum;
        break;

    case 20:
        if (regval != 8 && regnum != 0) {
            errmode();
        }
        if (hassize == 1 && opsize != 3) {
            errisize();
        }
        break;

    default:
        errmode();
    }
    opnum++;
    comma();
    mode2 = getea();
    switch (mode2) {
    case 1:
        if (mode1 == 19 && (hassize != 1 || opsize == 3) && quick == 1) {
            *codeptr++ = regnum << 1 | 0x70;
            *codeptr++ = val1[0];
            return;
        }
        if (mode1 == 20) {
            errmode();
        }
        if (mode1 == 18) {
            goto fromsr;
        }
        break;

    case 2:
        if (mode1 == 18) {
            errmode();
        }
        if (mode1 == 20) {
            *codeptr++ = 0x4E;
            *codeptr++ = regnum | 0x68;
            return;
        }
        switch (opsize) {
        case 1:
            errisize();
            goto extend;

        case 2:
            *codeptr++ = regnum << 1 | 0x30;
            *codeptr++ = eafld1 | 0x40;
            goto extend;

        default:
            *codeptr++ = regnum << 1 | 0x20;
            *codeptr++ = eafld1 | 0x40;
            goto extend;
        }

    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        if (mode1 == 20) {
            errmode();
        }
        if (mode1 == 18) {
        fromsr:
            if (kind1 == 3) {
                if (hassize == 1 && opsize != 2 && opsize != 1) {
                    errisize();
                }
                *codeptr++ = 0x42;
                *codeptr++ = eafield | 0xC0;
            } else {
                if (opsize != 2) {
                    errisize();
                }
                *codeptr++ = 0x40;
                *codeptr++ = eafield | 0xC0;
            }
            emitea2();
            return;
        }
        break;

    case 18:
        if (mode1 == 2 || mode1 == 20 || mode1 == 18) {
            errmode();
        }
        if (regkind == 3) {
            if (hassize == 1 && opsize != 2 && opsize != 1) {
                errisize();
            }
            *codeptr++ = 0x44;
            *codeptr++ = eafld1 | 0xC0;
        } else {
            if (opsize != 2) {
                errisize();
            }
            *codeptr++ = 0x46;
            *codeptr++ = eafld1 | 0xC0;
        }
        emitea1();
        return;

    case 20:
        if (regval != 8 && regnum != 0) {
            errmode();
        }
        if (hassize == 1 && opsize != 3) {
            errisize();
        }
        if (mode1 != 2) {
            errmode();
        }
        *codeptr++ = 0x4E;
        *codeptr++ = (eafld1 & 7) | 0x60;
        return;

    default:
        errmode();
    }
    switch (opsize) {
    case 1:
        opword[0] = 0x10;
        break;

    case 2:
        opword[0] = 0x30;
        break;

    default:
        opword[0] = 0x20;
    }

    /* The destination has its mode and register fields swapped */
    eafield = (eafield & 7) << 3 | (eafield & 0x38) >> 3;
    *codeptr++ = opword[0] | (eafield & 0x3C) >> 2;
    *codeptr++ = (eafield & 3) << 6 | eafld1;
extend:
    emitea1();
    emitea2();
}

/* MULS, MULU, DIVS, DIVU */
insmul()
{
    mode1 = getea();
    switch (mode1) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 14:
    case 19:
        break;

    default:
        errmode();
    }
    eafld1 = eafield;
    comma();
    opnum++;
    mode2 = getea();
    if (mode2 != 1) {
        errmode();
    }
    reg2 = regnum;
    if (opsize != 2) {
        errisize();
    }
    *codeptr++ = opword[0] | reg2 << 1;
    *codeptr++ = opword[1] | eafld1;
    emitea1();
}
