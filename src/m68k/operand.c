/*
 * Operand support: separators, value buffers, register and mnemonic
 * lookup, value size checks and extension word output.
 *
 * Module at 1A2A:000F (linear 1A2AF) in the target.
 */

#include "globals.h"
#include "opvars.h"
#include "optables.h"

extern skipws();
extern alignpc();
extern int isrel();
extern chkext();
extern xdisp16();
extern rdisp16();
extern xpcrel();
extern rpcrel();
extern xdisp8();
extern rabswu();
extern xabswu();
extern rabsw();
extern xabsw();
extern ximmb();
extern rimmw();
extern ximmw();
extern xlong();
extern rlong();
extern errsyn();
extern errrsize();
extern errlong();

int getreg();

/* Expect a comma between two operands */
comma()
{
    if (wsflag) {
        skipws();
    }
    if (*lineptr != ',') {
        errsyn();
    } else {
        lineptr++;
    }
    if (wsflag) {
        skipws();
    }
}

/* Copy a value buffer */
valcopy(src, dst)
char *src;
char *dst;
{
    char *p; /* never used, but the frame has room for these */
    int i;

    g_count = 0;
    while (g_count < VALSIZE) {
        *dst = *src;
        src++;
        dst++;
        g_count++;
    }
}

/* Exchange two value buffers */
valswap(a, b)
char *a;
char *b;
{
    int i; /* never used, but the frame has room for it */
    char c;

    g_count = 0;
    while (g_count < VALSIZE) {
        c = *a;
        *a = *b;
        a++;
        *b = c;
        b++;
        g_count++;
    }
}

/* Skip to the end of the current operand */
skipop()
{
    while (*lineptr != ',' && *lineptr != ')' && *lineptr != '(' && *lineptr != ';' &&
           *lineptr != '\n') {
        if (wsflag) {
            lineptr++;
        } else if (*lineptr == '*') {
            if (*(lineptr - 1) == ' ' || *(lineptr - 1) == '\t') {
                lineptr--;
                break;
            }
            lineptr++;
        } else {
            lineptr++;
        }
    }
}

/*
 * Look ahead for a "(An)" or "(An,Xn)" after a displacement. Returns 1 and
 * sets the displacement flags when one is there. The scan position is
 * always left where it was.
 */
int chkdisp()
{
    char *start;
    char *paren;
    int n;

    pcrel = eaflag = 0;
    start = lineptr;
    while (*lineptr != ',' && *lineptr != ' ' && *lineptr != '\t' && *lineptr != '\n') {
        lineptr++;
    }
    if (*lineptr == ',') {
    again:
        paren = lineptr;
        n = 0;
        while (n != 5 && *lineptr != '(') {
            lineptr--;
            n++;
        }
        if (*lineptr == '(') {
            lineptr++;
        }
        if ((g_count = getreg()) != 1) {
            lineptr = paren;
            lineptr++;
            if ((g_count = getreg()) != 1 || (*lineptr != ')' && *lineptr != ',')) {
                lineptr = start;
                return 0;
            }
        }
        if (*lineptr == ',') {
            ixmode = 1;
        }
        if (regkind == 8) {
            pcrel = 1;
        }
        eaflag = 1;
    } else {
        lineptr--;
        if (*lineptr == '+') {
            lineptr--;
        }
        if (*lineptr == ')') {
            goto again;
        }
        lineptr = start;
        return 0;
    }
    lineptr = start;
    return 1;
}

/*
 * Size class of the value of the current operand: 0 zero, 1 byte,
 * 2 word, 3 long.
 */
int valsize()
{
    if (undefd[opnum] == 1) {
        if (eaflag == 1) {
            if (pcrel != 0 && ixmode != 0) {
                if (pass == 1) {
                    return 1;
                }
            } else {
                return 2;
            }
        } else if (relflag != 0) {
            if (hassize == 1) {
                if (pass == 1) {
                    return 2;
                }
            } else {
                return 3;
            }
        } else {
            return 3;
        }
    }
    if (eaflag == 0) {
        if (undef1[opnum] == 1) {
            return 2;
        }
        if (undef2[opnum] == 1) {
            return 2;
        }
    }
    if (isext[opnum] == 1) {
        if (eaflag == 1) {
            return 2;
        }
        return 3;
    }
    if (isrel(opnum)) {
        if (pcrel == 1) {
            if (opsect[opnum] == cursect) {
                goto range;
            } else {
                return 2;
            }
        } else if (eaflag == 1) {
            return 2;
        } else {
            return 3;
        }
    }
range:
    if (value[3] & 0x80) {
        if (((value[3] & value[2]) & 0xFF) != 0xFF || !(value[1] & 0x80)) {
            return 3;
        }
        if ((value[1] & 0xFF) == 0xFF && (value[0] & 0x80)) {
            return 1;
        }
        return 2;
    }
    if (value[3] | value[2]) {
        return 3;
    }
    if (value[1] == 0 && !(value[0] & 0x80)) {
        if (value[0] == 0) {
            return 0;
        }
        return 1;
    }
    return 2;
}

/* Size class of a value as data: 1 byte, 2 word, 3 long */
int datasize()
{
    if (isrel(opnum)) {
        return 3;
    }
    if (!(value[3] & 0x80)) {
        if (value[3] | value[2]) {
            return 3;
        }
        if (value[1] == 0) {
            return 1;
        }
        return 2;
    }
    if (((value[3] & value[2]) & 0xFF) != 0xFF) {
        return 3;
    }
    if ((value[1] & 0xFF) == 0xFF) {
        return 1;
    }
    return 2;
}

/* Size class of a branch displacement: 1 short, 2 word, 3 too far */
int brsize()
{
    if (undefd[opnum] == 1) {
        if (hassize == 1 || (opword[0] & 0xF0) == 0x50) {
            if (pass == 1) {
                return opsize;
            }
        } else {
            return 2;
        }
    }
    if (isext[opnum] == 1) {
        if (opsize == 1) {
            errlong();
        }
        return 2;
    }
    if (isrel(opnum)) {
        if (opsect[opnum] == cursect) {
            goto range;
        } else {
            return 2;
        }
    }
range:
    if (pass == 1 && hassize == 1) {
        return opsize;
    }
    if (value[9] & 0x80) {
        if ((value[4] & 0xFF) != 0xFF) {
            return 3;
        }
        if (((value[3] & value[2]) & 0xFF) != 0xFF || !(value[1] & 0x80)) {
            return 3;
        }
        if ((value[1] & 0xFF) == 0xFF && (value[0] & 0x80)) {
            return 1;
        }
        return 2;
    }
    if (value[4] != 0) {
        return 3;
    }
    if ((value[3] | value[2]) && (value[1] & 0x80)) {
        return 3;
    }
    if (value[1] == 0 && !(value[0] & 0x80)) {
        if (value[0] == 0) {
            return 2;
        }
        return 1;
    }
    return 2;
}

/*
 * Look up the mnemonic in value, with its size suffix split off, and run
 * the instruction's handler. Returns 1 when the mnemonic is known.
 */
int findop()
{
    int letter;
    int found;
    int len;
    struct op2 *p2;
    struct op3 *p3;
    struct op4 *p4;
    struct op5 *p5;
    struct op6 *p6;
    struct op7 *p7;
    struct op8 *p8;
    struct op9 *p9;
    int (*fn)(); /* never used, but the frame has room for it */

    found = opsize = hassize = 0;
    stkptr = stack + STKLEN - 1;
    if ((letter = value[0] & 0xDF) < 'A' || letter > 'Z') {
        goto out;
    }
    letter -= 'A';

    /* Find the length of the name and the size suffix */
    tokidx = 0;
    while (value[tokidx] != 0 && value[tokidx] != '.') {
        tokidx++;
        if (value[tokidx] == '.') {
            hassize = 1;
            tokidx++;
            switch (value[tokidx] & 0xDF) {
            case 'B':
                opsize = 1;
                break;

            case 'W':
                opsize = 2;
                break;

            case 'L':
                opsize = 3;
                break;

            case 'S':
                opsize = 1;
                break;

            default:
                goto out;
            }
            tokidx++;
            len = tokidx - 2;
            break;
        }
        opsize = 2;
        len = tokidx;
    }

    if (len == 2) {
        if ((p2 = optab2[letter]) == 0) {
            goto out;
        }
        while (p2->name[0] != 0) {
            if (p2->name[0] == value[0] && p2->name[1] == value[1]) {
                found = 1;
                break;
            }
            p2++;
        }
        if (found == 1) {
            alignpc(1);
            opword[0] = p2->op[0];
            opword[1] = p2->op[1];
            (*p2->fn)();
        }
    } else if (len == 3) {
        if ((p3 = optab3[letter]) == 0) {
            goto out;
        }
        while (p3->name[0] != 0) {
            if (p3->name[0] == value[0] && p3->name[1] == value[1] && p3->name[2] == value[2]) {
                found = 1;
                break;
            }
            p3++;
        }
        if (found == 1) {
            alignpc(1);
            opword[0] = p3->op[0];
            opword[1] = p3->op[1];
            (*p3->fn)();
        }
    } else if (len == 4) {
        if ((p4 = optab4[letter]) == 0) {
            goto out;
        }
        while (p4->name[0] != 0) {
            if (p4->name[0] == value[0] && p4->name[1] == value[1] && p4->name[2] == value[2] &&
                p4->name[3] == value[3]) {
                found = 1;
                break;
            }
            p4++;
        }
        if (found == 1) {
            alignpc(1);
            opword[0] = p4->op[0];
            opword[1] = p4->op[1];
            (*p4->fn)();
        }
    } else if (len == 5) {
        if ((p5 = optab5[letter]) == 0) {
            goto out;
        }
        while (p5->name[0] != 0) {
            if (p5->name[0] == value[0] && p5->name[1] == value[1] && p5->name[2] == value[2] &&
                p5->name[3] == value[3] && p5->name[4] == value[4]) {
                found = 1;
                break;
            }
            p5++;
        }
        if (found == 1) {
            alignpc(1);
            opword[0] = p5->op[0];
            opword[1] = p5->op[1];
            (*p5->fn)();
        }
    } else if (len == 6) {
        if ((p6 = optab6[letter]) == 0) {
            goto out;
        }
        while (p6->name[0] != 0) {
            if (p6->name[0] == value[0] && p6->name[1] == value[1] && p6->name[2] == value[2] &&
                p6->name[3] == value[3] && p6->name[4] == value[4] && p6->name[5] == value[5]) {
                found = 1;
                break;
            }
            p6++;
        }
        if (found == 1) {
            alignpc(1);
            opword[0] = p6->op[0];
            opword[1] = p6->op[1];
            (*p6->fn)();
        }
    } else if (len == 7) {
        if ((p7 = optab7[letter]) == 0) {
            goto out;
        }
        while (p7->name[0] != 0) {
            if (p7->name[0] == value[0] && p7->name[1] == value[1] && p7->name[2] == value[2] &&
                p7->name[3] == value[3] && p7->name[4] == value[4] && p7->name[5] == value[5] &&
                p7->name[6] == value[6]) {
                found = 1;
                break;
            }
            p7++;
        }
        if (found == 1) {
            alignpc(1);
            opword[0] = p7->op[0];
            opword[1] = p7->op[1];
            (*p7->fn)();
        }
    } else if (len == 8) {
        if ((p8 = optab8[letter]) == 0) {
            goto out;
        }
        while (p8->name[0] != 0) {
            if (p8->name[0] == value[0] && p8->name[1] == value[1] && p8->name[2] == value[2] &&
                p8->name[3] == value[3] && p8->name[4] == value[4] && p8->name[5] == value[5] &&
                p8->name[6] == value[6] && p8->name[7] == value[7]) {
                found = 1;
                break;
            }
            p8++;
        }
        if (found == 1) {
            alignpc(1);
            opword[0] = p8->op[0];
            opword[1] = p8->op[1];
            (*p8->fn)();
        }
    } else if (len == 9) {
        if ((p9 = optab9[letter]) == 0) {
            goto out;
        }
        while (p9->name[0] != 0) {
            if (p9->name[0] == value[0] && p9->name[1] == value[1] && p9->name[2] == value[2] &&
                p9->name[3] == value[3] && p9->name[4] == value[4] && p9->name[5] == value[5] &&
                p9->name[6] == value[6] && p9->name[7] == value[7] && p9->name[8] == value[8]) {
                found = 1;
                break;
            }
            p9++;
        }
        if (found == 1) {
            alignpc(1);
            opword[0] = p9->op[0];
            opword[1] = p9->op[1];
            (*p9->fn)();
        }
    }
out:
    return found;
}

/*
 * Read a register name at lineptr, with an optional .W or .L suffix.
 * Returns 1 and sets regnum, regkind and regval when it is one. The scan
 * position is left where it was when it is not.
 */
int getreg()
{
    int letter;
    int found;
    struct reg *p;
    int i;
    char c;

    regsize = 2;
    found = i = regsized = 0;
    if ((letter = *lineptr & 0xDF) < 'A' || letter > 'Z') {
        goto out;
    }
    letter -= 'A';
    if ((p = regtab[letter]) == 0) {
        goto out;
    }
    regstart = lineptr;

    /* Copy the name in upper case */
    c = *lineptr;
    while (c != ',' && c != '\n' && c != '\t' && c != ';' && c != ' ' && c != ')' && c != ']' &&
           c != ':' && c != '}' && c != '*' && c != '{') {
        if (c >= '0' && c <= '9') {
            regname[i] = c;
        } else {
            regname[i] = c & 0xDF;
        }
        i++;
        if (i == 6) {
            lineptr = regstart;
            goto out;
        }
        lineptr++;
        if ((c = *lineptr) == '.') {
            lineptr++;
            c = *lineptr & 0xDF;
            regsized = 1;
            if (c == 'W') {
                regsize = 2;
                lineptr++;
            } else if (c == 'L') {
                regsize = 3;
                lineptr++;
            } else {
                regsize = 1;
            }
            break;
        }
    }
    regname[i] = 0;

    /* Search the registers that start with this letter */
    while (p->name[0] != 0) {
        if (p->name[0] == regname[0] && p->name[1] == regname[1]) {
            if (regname[2] == 0 && p->name[2] == 0) {
                found = 1;
                break;
            }
            if (p->name[2] == regname[2]) {
                if (regname[3] == 0 && p->name[3] == 0) {
                    found = 1;
                    break;
                }
                if (p->name[3] == regname[3]) {
                    if (regname[4] == 0 && p->name[4] == 0) {
                        found = 1;
                        break;
                    }
                    if (p->name[4] == regname[4] && regname[5] == 0 && p->name[5] == 0) {
                        found = 1;
                        break;
                    }
                }
            }
        }
        p++;
    }

    if (found == 1) {
        if (p->kind == 6 && regflg1 == 0) {
            if (regflg2) {
                if (p->val == 8 && p->num == 0) {
                    goto accept;
                } else {
                    found = 0;
                    lineptr = regstart;
                    goto out;
                }
            } else {
                found = 0;
                lineptr = regstart;
                goto out;
            }
        }
    accept:
        regval = p->val;
        regnum = p->num;
        regkind = p->kind;
        if (regsized == 1 && regsize == 1) {
            errrsize();
        }
        ixsize = regsize;
    } else {
        lineptr = regstart;
    }
out:
    return found;
}

/* Read a register, skipping an opening parenthesis */
parenreg()
{
    if (*lineptr == '(') {
        lineptr++;
    }
    g_count = getreg();
}

/* Write the extension words of operand 1 */
emitea1()
{
    switch (mode1) {
    case 6:
    case 13:
        valswap(val1, value);
        if (mode1 == 6) {
            xdisp16(1);
            rdisp16(1);
        } else {
            xpcrel(1, 0);
            rpcrel(1, 2);
        }
        *codeptr++ = value[1];
        *codeptr++ = value[0];
        valswap(val1, value);
        break;

    case 7:
    case 14:
        *codeptr++ = ext1[0];
        valswap(val1, value);
        if (mode1 == 7) {
            xdisp8(1);
        } else {
            chkext(1);
        }
        *codeptr++ = value[0];
        valswap(val1, value);
        break;

    case 11:
    case 12:
        valswap(val1, value);
        if (size1 == 3) {
            goto lword;
        }
        if (undef1[1] == 1) {
            rabswu(1);
            xabswu(1);
        } else {
            rabsw(1);
            xabsw(1);
        }
        goto word;

    case 19:
        valswap(val1, value);
        switch (opsize) {
        case 1:
            *codeptr++ = 0;
            ximmb(1);
            *codeptr++ = value[0];
            break;

        case 2:
            rimmw(1);
            ximmw(1);
        word:
            *codeptr++ = value[1];
            *codeptr++ = value[0];
            break;

        case 3:
        lword:
            xlong(1);
            rlong(1);
            *codeptr++ = value[3];
            *codeptr++ = value[2];
            *codeptr++ = value[1];
            *codeptr++ = value[0];
            break;

        default:
            goto lword;
        }
        valswap(val1, value);
        break;

    default:
        break;
    }
}

/* Write the extension words of operand 2 */
emitea2()
{
    switch (mode2) {
    case 6:
    case 13:
        if (mode2 == 6) {
            xdisp16(opnum);
            rdisp16(opnum);
        } else {
            xpcrel(opnum, 0);
            rpcrel(opnum, 2);
        }
        *codeptr++ = value[1];
        *codeptr++ = value[0];
        break;

    case 7:
    case 14:
        *codeptr++ = ext2[0];
        if (mode2 == 7) {
            xdisp8(opnum);
        } else {
            chkext(opnum);
        }
        *codeptr++ = value[0];
        break;

    case 11:
    case 12:
        if (size2 == 3) {
            goto lword;
        }
        if (undef1[opnum] == 1) {
            rabswu(opnum);
            xabswu(opnum);
        } else {
            rabsw(opnum);
            xabsw(opnum);
        }
        goto word;

    case 19:
        switch (opsize) {
        case 1:
            *codeptr++ = 0;
            ximmb(opnum);
            *codeptr++ = value[0];
            break;

        case 2:
            rimmw(opnum);
            ximmw(opnum);
        word:
            *codeptr++ = value[1];
            *codeptr++ = value[0];
            break;

        case 3:
        lword:
            xlong(opnum);
            rlong(opnum);
            *codeptr++ = value[3];
            *codeptr++ = value[2];
            *codeptr++ = value[1];
            *codeptr++ = value[0];
            break;

        default:
            goto lword;
        }
        break;

    default:
        break;
    }
}
