/*
 * 68000 effective address parser.
 *
 * Module at 1B64:0002 (linear 1B642) in the target.
 */

#include "globals.h"
#include "opvars.h"

extern immbyte();
extern exprbyte();
extern immword();
extern immlong();
extern int getreg();
extern int chkdisp();
extern int valsize();
extern valcopy();
extern skipop();
extern chkext();
extern pcdisp();
extern errreg();
extern errsyn();
extern errmode();
extern errbig();
extern errrel();
extern errrsize();
extern errsize();

/*
 * Parse the operand at lineptr as an effective address for operand opnum.
 * Sets eafield to the 6-bit mode and register field and returns the mode
 * number:
 *
 *   1 Dn, 2 An, 3 (An), 4 (An)+, 5 -(An), 6 d16(An), 7 d8(An,Xn),
 *   11 abs.W, 12 abs.L, 13 d16(PC), 14 d8(PC,Xn), 19 #imm,
 *   18, 20, 21, 22 special registers.
 */
int getea()
{
    basereg = basekind = ixsize = ixreg = ixkind = eaflag = pcrel = ixmode = 0;
    eafield = 0;
    eastart = lineptr;

    /* #imm */
    if (*lineptr == '#') {
        lineptr++;
        switch (opsize) {
        case 1:
            immbyte();
            break;

        case 2:
            immword();
            break;

        case 3:
            immlong();
            break;

        default:
            errbig();
            skipop();
        }
        if (opnum == 1) {
            valcopy(value, val1);
        }
        eafield = 0x3C;
        g_count = 19;
        goto done;
    }

    /* Register direct */
    if ((g_count = getreg()) == 1) {
        switch (regkind) {
        case 1:
            g_count = 1;
            eafield = regnum;
            goto done;

        case 2:
            g_count = 2;
            eafield = regnum | 8;
            goto done;

        case 3:
        case 4:
            g_count = 18;
            eafield = 0;
            goto done;

        case 6:
            g_count = 20;
            eafield = 0;
            goto done;

        case 5:
            g_count = 21;
            eafield = 0;
            goto done;

        case 7:
            g_count = 22;
            eafield = 0;
            goto done;

        default:
            errreg();
            g_count = 1;
            eafield = regnum;
            goto done;
        }
    }

    /* -(An) */
    if (*lineptr == '-') {
        lineptr++;
        if (*lineptr != '(') {
            lineptr = eastart;
            goto expr;
        }
        lineptr++;
        if ((g_count = chkdisp()) != 1) {
            goto expr;
        }
        if ((g_count = getreg()) != 1) {
            errmode();
            skipop();
        }
        if (regkind != 2) {
            errreg();
        }
        if (*lineptr != ')') {
            errsyn();
        } else {
            lineptr++;
        }
        g_count = 5;
        eafield = regnum | 0x20;
        goto done;
    }

    /* (An), (An)+, (d8,An,Xn) */
    if (*lineptr != '(') {
        goto expr;
    }
    if ((g_count = chkdisp()) != 1) {
        goto expr;
    }
    lineptr++;
    if ((g_count = getreg()) != 1) {
        if (pcrel == 1) {
            pcdisp();
            eafield = 0x3B;
        } else if (ixmode != 0) {
            exprbyte();
        } else {
            immlong();
        }
        if (*lineptr != ',') {
            errsyn();
            goto index;
        }
        lineptr++;
        goto index;
    }
    if (regkind != 2) {
        errreg();
    }
    if (*lineptr == ')') {
        lineptr++;
    } else if (*lineptr != ',') {
        errsyn();
    } else {
        for (g_count = 0; g_count <= 0x45; g_count++) {
            value[g_count] = 0;
        }
        goto indexed;
    }
    if (*lineptr == '+') {
        lineptr++;
        g_count = 4;
        eafield = regnum | 0x18;
        goto done;
    }
    basereg = regnum;
    basekind = regkind;
    g_count = 3;
    eafield = regnum | 0x10;
    goto done;

    /* d16(An), d16(PC), d8(An,Xn), d8(PC,Xn) */
expr:
    if ((g_count = chkdisp()) != 1) {
        goto absolute;
    }
    if (pcrel == 1) {
        pcdisp();
        eafield = 0x3B;
    } else if (ixmode != 0) {
        exprbyte();
    } else {
        immlong();
        /*
         * The target keeps a jump to the next instruction here, which
         * Lattice only leaves when unreachable code follows a goto.
         */
        goto paren;
        lineptr++;
    }
paren:
    lineptr++;
index:
    if ((g_count = getreg()) != 1) {
        errmode();
        skipop();
    } else if (regkind != 2 && regkind != 8) {
        errreg();
    } else if (regsized == 1) {
        errsize();
    }
    switch (*lineptr) {
    case ')':
        lineptr++;
        if (opnum == 1) {
            if ((size1 = valsize()) == 3) {
                errbig();
            }
            valcopy(value, val1);
        } else {
            if ((size2 = valsize()) == 3) {
                errbig();
            }
        }
        if (regkind == 8) {
            g_count = 13;
            eafield = 0x3A;
            goto done;
        }
        if (regkind != 2) {
            errreg();
        }
    based:
        basereg = regnum;
        basekind = regkind;
        g_count = 6;
        eafield = regnum | 0x28;
        goto done;

    case ',':
        goto indexed;

    default:
        errsyn();
        skipop();
        if (*lineptr == ')') {
            lineptr++;
        }
        goto based;
    }

indexed:
    switch (regkind) {
    case 2:
        basereg = regnum;
        basekind = regkind;
        if (regsized == 1) {
            errrsize();
        }
        break;

    case 8:
        eafield = 0x3B;
        break;

    default:
        errreg();
    }
    if (*lineptr != ',') {
        errsyn();
    } else {
        lineptr++;
    }
    if ((g_count = getreg()) != 1) {
        errmode();
        skipop();
    } else if (regkind != 2 && regkind != 1) {
        errreg();
    } else {
        ixreg = regnum;
        ixkind = regkind;
    }
    if (*lineptr != ')') {
        errsyn();
    } else {
        lineptr++;
    }
    if (opnum == 1) {
        if (pcrel != 0) {
            if ((size1 = valsize()) == 3 || (size1 == 2 && isext[1] != 1)) {
                errbig();
            }
        }
        valcopy(value, val1);
    } else if (pcrel != 0) {
        if ((size2 = valsize()) == 3 || (size2 == 2 && isext[2] != 1)) {
            errbig();
        }
    }
    if (eafield != 0x3B) {
        g_count = 7;
        eafield = basereg | 0x30;
        goto done;
    }
    g_count = 14;
    eafield = 0x3B;
    goto done;

    /* abs.W, abs.L */
absolute:
    immlong();
    if (opnum == 1) {
        size1 = valsize();
        if (relflag != 0 && hassize != 0 && size1 != 2) {
            chkext(1);
            errrel();
            size1 = 2;
        }
        if (size1 != 3 && undef1[1] != 1 && undef2[1] != 1) {
            if (value[1] & 0x80) {
                if (((value[3] & value[2]) & 0xFF) != 0xFF) {
                    size1 = 3;
                }
            } else if (value[3] | value[2]) {
                size1 = 3;
            }
        }
        valcopy(value, val1);
    } else {
        if ((size2 = valsize()) != 3 && undef1[2] != 1 && undef2[2] != 1) {
            if (value[1] & 0x80) {
                if (((value[3] & value[2]) & 0xFF) != 0xFF) {
                    size2 = 3;
                }
            } else if (value[3] | value[2]) {
                size2 = 3;
            }
        }
    }
    if (size1 != 3 && opnum == 1) {
        g_count = 11;
        eafield = 0x38;
        goto done;
    }
    if (size2 != 3 && opnum == 2) {
        g_count = 11;
        eafield = 0x38;
        goto done;
    }
    g_count = 12;
    eafield = 0x39;

done:
    /* Build the index byte of the extension word */
    if (g_count == 14 || g_count == 7) {
        if (opnum == 1) {
            if (ixkind == 2) {
                ext1[0] = (ixreg << 4) | 0x80;
            } else {
                ext1[0] = ixreg << 4;
            }
            if (ixsize == 3) {
                ext1[0] |= 8;
            }
        } else {
            if (ixkind == 2) {
                ext2[0] = (ixreg << 4) | 0x80;
            } else {
                ext2[0] = ixreg << 4;
            }
            if (ixsize == 3) {
                ext2[0] |= 8;
            }
            /* Unreachable code followed this goto as well */
            goto out;
            ext2[0] = 0;
        }
    }
out:
    return g_count;
}
