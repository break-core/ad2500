/*
 * Relocation records for the linker.
 *
 * Module at 156F:0009 (linear 156F9) in the target.
 *
 * A code byte that depends on a section or on an external symbol leaves a
 * record in the object file. Records for sections go to relptr and look
 * like 2, type, code offset, section. Records for externals go to extptr
 * and look like 3, symbol number (2 bytes), code offset, type. Some types
 * add more bytes, such as the location counter and the line number. The
 * bytes the linker will patch are marked in relmark for the listing.
 *
 * Many types are never used by the 68000 assembler. Functions named rel
 * or ext and a number write the record type of that number, in hex, and
 * their use is not known yet.
 */

#include "globals.h"
#include "evalvars.h"
#include "outvars.h"

extern errilext();

/* Return 1 when the operand is relative to a section */
int isrel(n)
int n;
{
    g_count = 0;
    if (symflag[n] & 1) {
        g_count = 1;
    }
    return g_count;
}

/* Relocation record 0x1C, a field of 1 byte */
rel1c(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x1C;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        *relptr++ = locctr[0];
        *relptr++ = locctr[1];
        relmark[g_count] = 1;
    }
}

/* Relocation record 0x1B, a field of 2 bytes */
rel1b(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x1B;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        *relptr++ = locctr[0];
        *relptr++ = locctr[1];
        *relptr++ = value[0];
        *relptr++ = value[1];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* Relocation record 0x24, a field of 1 byte */
rel24(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x24;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        *relptr++ = locctr[0];
        *relptr++ = locctr[1];
        *relptr++ = value[0];
        *relptr++ = value[1];
        relmark[g_count] = 1;
    }
}

/* Relocation record 0x25, a field of 1 byte */
rel25(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x25;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        *relptr++ = locctr[0];
        *relptr++ = locctr[1];
        *relptr++ = value[0];
        *relptr++ = value[1];
        relmark[g_count] = 1;
    }
}

/* Relocation record 0x21, a field of 2 bytes */
rel21(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x21;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        *relptr++ = value[0];
        *relptr++ = value[1];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* Relocation record 0x07, a field of 4 bytes */
rel07(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 7;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* Relocation record 0x23, a field of 6 bytes */
rel23(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x23;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
        relmark[g_count + 4] = 1;
        relmark[g_count + 5] = 1;
    }
}

/* Relocation of a 16-bit field that holds the low or the high part */
rel13(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        if (oplow[n] == 1) {
            *relptr++ = 2;
            *relptr++ = 0x13;
            g_count = codeptr - codebuf;
            *relptr++ = g_count;
            *relptr++ = opsect[n];
            relmark[g_count] = 1;
            relmark[g_count + 1] = 1;
        } else if (ophigh[n] == 1) {
            *relptr++ = 2;
            *relptr++ = 0x14;
            g_count = codeptr - codebuf;
            *relptr++ = g_count;
            *relptr++ = opsect[n];
            *relptr++ = oplost1[n];
            relmark[g_count] = 1;
            relmark[g_count + 1] = 1;
        }
    }
}

/* Relocation record 0x15, a field of 2 bytes */
rel15(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x15;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* Relocation record 0x16, a field of 4 bytes. The second byte is not marked */
rel16(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x16;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        relmark[g_count] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* Relocation record 0x22, a field of 3 bytes */
rel22(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x22;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
    }
}

/* Relocation record 0x17, a field of 4 bytes */
rel17(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x17;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* Relocation record 0x18, a field of 3 bytes */
rel18(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x18;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
    }
}

/* Relocation record 0x19, a field of 4 bytes */
rel19(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x19;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* Relocation of a byte, which has to hold a part of the value */
rimmb(n)
int n;
{
    if ((symbit1[n] != 0 || symbit8[n] != 0) && ophigh[n] == 0) {
        rel08(n);
    } else if (symb10[n] != 0) {
        if (pass == 2 && (g_count = isrel(n)) == 1) {
            *relptr++ = 2;
            *relptr++ = 0x1A;
            g_count = codeptr - codebuf;
            *relptr++ = g_count;
            *relptr++ = opsect[n];
            *relptr++ = lineno;
            *relptr++ = lineno >> 8;
            relmark[g_count] = 1;
        }
    } else if (pass == 2 && (g_count = isrel(n)) == 1) {
        if (oplow[n] == 1) {
            *relptr++ = 2;
            *relptr++ = 3;
            g_count = codeptr - codebuf;
            *relptr++ = g_count;
            *relptr++ = opsect[n];
            relmark[g_count] = 1;
        } else if (ophigh[n] == 1) {
            *relptr++ = 2;
            *relptr++ = 4;
            g_count = codeptr - codebuf;
            *relptr++ = g_count;
            *relptr++ = opsect[n];
            *relptr++ = oplost1[n];
            relmark[g_count] = 1;
        } else if (opupper[n] == 1) {
            *relptr++ = 2;
            *relptr++ = 0x1E;
            g_count = codeptr - codebuf;
            *relptr++ = g_count;
            *relptr++ = opsect[n];
            *relptr++ = oplost1[n];
            *relptr++ = oplost2[n];
            relmark[g_count] = 1;
        } else {
            errreloc();
        }
    }
}

/* Relocation of an 8-bit displacement */
rdisp8(n)
int n;
{
    rimmb(n);
}

/* Relocation record 0x08, a field of 1 byte */
rel08(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 8;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        relmark[g_count] = 1;
    }
}

/* Relocation record 0x0B, a field of 2 bytes */
rabswu(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0xB;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* Relocation record 0x0C, a field of 2 bytes */
rabsw(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0xC;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* Relocation of a 16-bit data value */
rdataw(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        if (ophigh[n] == 1) {
            *relptr++ = 2;
            *relptr++ = 0x20;
            g_count = codeptr - codebuf;
            *relptr++ = g_count;
            *relptr++ = opsect[n];
            *relptr++ = oplost1[n];
            /* Marks the first byte twice, so the second one stays unmarked */
            relmark[g_count] = 1;
            relmark[g_count] = 1;
        } else if (opupper[n] == 1) {
            *relptr++ = 2;
            *relptr++ = 0x1F;
            g_count = codeptr - codebuf;
            *relptr++ = g_count;
            *relptr++ = opsect[n];
            *relptr++ = oplost1[n];
            *relptr++ = oplost2[n];
            relmark[g_count] = 1;
            relmark[g_count + 1] = 1;
        } else {
            *relptr++ = 2;
            if (symb2d[n] == 1 && (opt15d5 == 1 || opt15d6 == 1 || opt15d7 == 1 || opt15d8 == 1)) {
                *relptr++ = 5;
            } else {
                *relptr++ = 1;
            }
            g_count = codeptr - codebuf;
            *relptr++ = g_count;
            relmark[g_count] = 1;
            relmark[g_count + 1] = 1;
            *relptr++ = opsect[n];
        }
    }
}

/* Relocation record 0x02, a field of 2 bytes */
rimmw(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 2;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* Relocation record 0x10, a field of 2 bytes */
rdisp16(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x10;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* Relocation record 0x06, a field of 2 bytes, unless its section is the current one */
rel06(n, adjust)
int n;
int adjust;
{
    if (pass == 2 && (g_count = isrel(n)) == 1 && opsect[n] != cursect) {
        *relptr++ = 2;
        *relptr++ = 6;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        *relptr++ = locctr[0];
        *relptr++ = locctr[1];
        *relptr++ = locctr[2];
        *relptr++ = locctr[3];
        *relptr++ = adjust;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* Relocation record 0x12, a field of 2 bytes, unless its section is the current one */
rpcrel(n, adjust)
int n;
int adjust;
{
    if (pass == 2 && (g_count = isrel(n)) == 1 && opsect[n] != cursect) {
        *relptr++ = 2;
        *relptr++ = 0x12;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = lineno;
        *relptr++ = lineno >> 8;
        *relptr++ = locctr[0];
        *relptr++ = locctr[1];
        *relptr++ = locctr[2];
        *relptr++ = locctr[3];
        *relptr++ = adjust;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* Relocation record 0x1D, a field of 3 bytes */
rel1d(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0x1D;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
    }
}

/* Relocation record 0x09, a field of 4 bytes */
rel09(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 9;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* Relocation record 0x0A, a field of 4 bytes */
rlong(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0xA;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* Relocation record 0x0E, a field of 4 bytes */
rel0e(n)
int n;
{
    if (pass == 2 && (g_count = isrel(n)) == 1) {
        *relptr++ = 2;
        *relptr++ = 0xE;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* Relocation record 0x0D, a field of 4 bytes, unless its section is the current one */
rel0d(n, adjust)
int n;
int adjust;
{
    if (pass == 2 && (g_count = isrel(n)) == 1 && opsect[n] != cursect) {
        *relptr++ = 2;
        *relptr++ = 0xD;
        g_count = codeptr - codebuf;
        *relptr++ = g_count;
        *relptr++ = opsect[n];
        *relptr++ = locctr[0];
        *relptr++ = locctr[1];
        *relptr++ = locctr[2];
        *relptr++ = locctr[3];
        *relptr++ = adjust;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* Report an external symbol where none is allowed. Returns 1 if there was one */
int chkext(n)
int n;
{
    if (isext[n] != 0) {
        errilext();
        return 1;
    }
    return 0;
}

/* External record 0x19, a field of 2 bytes */
ext19(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x19;
        *extptr++ = locctr[0];
        *extptr++ = locctr[1];
        *extptr++ = lineno;
        *extptr++ = lineno >> 8;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External record 0x24, a field of 2 bytes */
ext24(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x24;
        *extptr++ = lineno;
        *extptr++ = lineno >> 8;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External record 0x28, a field of 2 bytes */
ext28(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x28;
        *extptr++ = lineno;
        *extptr++ = lineno >> 8;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External record 0x29, a field of 2 bytes */
ext29(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x29;
        *extptr++ = lineno;
        *extptr++ = lineno >> 8;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External record 0x06, a field of 4 bytes */
ext06(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 6;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* External record 0x26, a field of 6 bytes */
ext26(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x26;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
        relmark[g_count + 4] = 1;
        relmark[g_count + 5] = 1;
    }
}

/* External record 0x12, a field of 2 bytes */
ext12(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x12;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External record 0x13, a field of 2 bytes */
ext13(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x13;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External record 0x14, a field of 4 bytes. The second byte is not marked */
ext14(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x14;
        relmark[g_count] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* External record 0x25, a field of 3 bytes */
ext25(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x25;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
    }
}

/* External record 0x15, a field of 4 bytes */
ext15(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x15;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* External record 0x16, a field of 4 bytes */
ext16(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x16;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* External record 0x17, a field of 4 bytes */
ext17(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x17;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* External reference in a byte */
ximmb(n)
int n;
{
    if (symbit8[n] != 0) {
        ext07(n);
    } else if (symb10[n] != 0) {
        if (pass == 2 && isext[n] != 0) {
            *extptr++ = 3;
            *extptr++ = extlo[n];
            *extptr++ = exthi[n];
            g_count = codeptr - codebuf;
            *extptr++ = g_count;
            *extptr++ = 0x18;
            relmark[g_count] = 1;
        }
    } else if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        if (oplow[n] == 1) {
            *extptr++ = 0x1A;
        } else if (ophigh[n] == 1) {
            *extptr++ = 0x1B;
            *extptr++ = oplost1[n];
        } else if (opupper[n] == 1) {
            *extptr++ = 0x1D;
            *extptr++ = oplost1[n];
            *extptr++ = oplost2[n];
        } else {
            *extptr++ = 3;
        }
        relmark[g_count] = 1;
    }
}

/* External record 0x0E, a field of 1 byte */
xdisp8(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0xE;
        relmark[g_count] = 1;
    }
}

/* External record 0x07, a field of 1 byte */
ext07(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 7;
        relmark[g_count] = 1;
    }
}

/* External record 0x0A, a field of 2 bytes */
xabswu(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0xA;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External record 0x0B, a field of 2 bytes */
xabsw(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0xB;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External reference in a 16-bit data value */
xdataw(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        if (ophigh[n] == 1) {
            *extptr++ = 3;
            *extptr++ = extlo[n];
            *extptr++ = exthi[n];
            g_count = codeptr - codebuf;
            *extptr++ = g_count;
            *extptr++ = 0x1F;
            *extptr++ = oplost1[n];
            relmark[g_count] = 1;
            relmark[g_count + 1] = 1;
        } else if (opupper[n] == 1) {
            *extptr++ = 3;
            *extptr++ = extlo[n];
            *extptr++ = exthi[n];
            g_count = codeptr - codebuf;
            *extptr++ = g_count;
            *extptr++ = 0x1E;
            *extptr++ = oplost1[n];
            *extptr++ = oplost2[n];
            relmark[g_count] = 1;
            relmark[g_count + 1] = 1;
        } else {
            *extptr++ = 3;
            *extptr++ = extlo[n];
            *extptr++ = exthi[n];
            g_count = codeptr - codebuf;
            *extptr++ = g_count;
            if (symb2d[n] == 1 && (opt15d5 == 1 || opt15d6 == 1 || opt15d7 == 1 || opt15d8 == 1)) {
                *extptr++ = 4;
            } else {
                *extptr++ = 1;
            }
            relmark[g_count] = 1;
            relmark[g_count + 1] = 1;
        }
    }
}

/* External record 0x02, a field of 2 bytes */
ximmw(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 2;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External record 0x0F, a field of 2 bytes */
xdisp16(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0xF;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External record 0x05, a field of 2 bytes */
ext05(n, adjust)
int n;
int adjust;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 5;
        *extptr++ = locctr[0];
        *extptr++ = locctr[1];
        *extptr++ = locctr[2];
        *extptr++ = locctr[3];
        *extptr++ = adjust;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External record 0x11, a field of 2 bytes */
xpcrel(n, adjust)
int n;
int adjust;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x11;
        *extptr++ = locctr[0];
        *extptr++ = locctr[1];
        *extptr++ = locctr[2];
        *extptr++ = locctr[3];
        *extptr++ = adjust;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
    }
}

/* External record 0x1C, a field of 3 bytes */
ext1c(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x1C;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
    }
}

/* External record 0x08, a field of 4 bytes */
ext08(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 8;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* External record 0x09, a field of 4 bytes */
xlong(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 9;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* External record 0x22, a field of 4 bytes */
ext22(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x22;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* External record 0x0D, a field of 4 bytes */
ext0d(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0xD;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* External record 0x0C, a field of 4 bytes */
ext0c(n, adjust)
int n;
int adjust;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0xC;
        *extptr++ = locctr[0];
        *extptr++ = locctr[1];
        *extptr++ = locctr[2];
        *extptr++ = locctr[3];
        *extptr++ = adjust;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* External record 0x27, a field of 4 bytes */
ext27(n, adjust)
int n;
int adjust;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x27;
        *extptr++ = locctr[0];
        *extptr++ = locctr[1];
        *extptr++ = locctr[2];
        *extptr++ = locctr[3];
        *extptr++ = adjust;
        relmark[g_count] = 1;
        relmark[g_count + 1] = 1;
        relmark[g_count + 2] = 1;
        relmark[g_count + 3] = 1;
    }
}

/* External record 0x21, a field of 8 bytes */
ext21(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x21;
        for (g_index = 0; g_index != 8; g_index++) {
            relmark[g_count + g_index] = 1;
        }
    }
}

/* External record 0x20, a field of 8 bytes */
ext20(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x20;
        for (g_index = 0; g_index != 8; g_index++) {
            relmark[g_count + g_index] = 1;
        }
    }
}

/* External record 0x23, a field of 10 bytes */
ext23(n)
int n;
{
    if (pass == 2 && isext[n] != 0) {
        *extptr++ = 3;
        *extptr++ = extlo[n];
        *extptr++ = exthi[n];
        g_count = codeptr - codebuf;
        *extptr++ = g_count;
        *extptr++ = 0x23;
        for (g_index = 0; g_index != 10; g_index++) {
            relmark[g_count + g_index] = 1;
        }
    }
}

/* Report a byte operand that can't be relocated */
errreloc()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "OPERAND MUST BE DEFINED AS AN 8 BIT RELOCATABLE VALUE";
    }
}
