/*
 * Apply relocation records to a piece of code, for fields of two bytes and up.
 *
 * Module at 0A64:000C (linear 0A64C) in the target.
 *
 * Every function handles one type of the records the assembler writes for
 * fields that depend on a section, and has the name of the function in the
 * assembler's reloc.c that writes it. When one is called the code is in
 * codebuf, codeoff is the offset of the field and relsect the section the
 * field depends on. codelst keeps a copy of the code.
 */

#include "globals.h"
#include "sections.h"
#include "relvars.h"

extern lstline();
extern int putfname();
extern int readbyte();
extern sprintf();

char fmtdec[] = "%d\n";

/* Record 0x06, a 16-bit distance with the low byte first */
rel06()
{
    /* Source line, for the error message */
    itemp = readbyte();
    itemp &= 0xFF;
    itemp2 = readbyte();
    itemp2 &= 0xFF;
    recline = (itemp2 << 8) | itemp;

    /* Address of the field, from the location counter of the line */
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        fieldpc[g_index3] = readbyte();
    }
    carry = codeoff;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = fieldpc[g_index3];
        itemp &= 0xFF;
        itemp += carry;
        fieldpc[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }

    /* Add the distance from the field to where the processor counts from */
    adjust[0] = readbyte();
    if ((adjust[0] & 0x80) == 0) {
        adjust[3] = adjust[2] = adjust[1] = 0;
    } else {
        adjust[3] = adjust[2] = adjust[1] = 0xFF;
    }
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = fieldpc[g_index3];
        itemp &= 0xFF;
        itemp2 = adjust[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        fieldpc[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }

    /* The code holds the distance inside the sections. Get the target from it */
    carry = 0;
    for (g_index3 = 0; g_index3 != 2; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        if (g_index3 == 1) {
            if ((itemp & 0x80) == 0) {
                field[3] = field[2] = 0;
            } else {
                field[3] = field[2] = 0xFF;
            }
        }
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        field[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff++;
    }
    for (g_index3 = 2; g_index3 != 4; g_index3++) {
        itemp = fieldpc[g_index3];
        itemp &= 0xFF;
        itemp2 = field[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        field[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }
    codeoff -= 2;
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(relsect + LOAD + g_index3);
        itemp &= 0xFF;
        itemp2 = field[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        field[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }

    /* Make the address of the field absolute */
    relsect = sectlist[filenum] + cursect * SECTSIZE;
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(relsect + LOAD + g_index3);
        itemp &= 0xFF;
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        fieldpc[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }

    /* Distance from there to the target */
    borrow = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = field[g_index3];
        itemp &= 0xFF;
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp = itemp - itemp2 - borrow;
        field[g_index3] = itemp;
        if (itemp > 0xFF) {
            borrow = 1;
        } else {
            borrow = 0;
        }
    }

    *(codebuf + codeoff) = field[0];
    codelst[codeoff] = field[0];
    *(codebuf + codeoff + 1) = field[1];
    codelst[codeoff + 1] = field[1];

    if (cputype == 3) {
        /* The distance has to fit in 16 bits with a sign */
        if ((field[1] & 0x80) == 0) {
            if ((field[2] | field[3]) == 0) {
                goto done;
            }
        } else {
            if ((field[2] & field[3] & 0xFF) == 0xFF) {
                goto done;
            }
        }
        for (g_index3 = 0; msgfar[g_index3] != 0; g_index3++) {
            *lineptr++ = msgfar[g_index3];
        }
        putfname(filenum);
        *lineptr++ = '\n';
        for (g_index3 = 0; linfar[g_index3] != 0; g_index3++) {
            *lineptr++ = linfar[g_index3];
        }
        sprintf(lineptr, fmtdec, recline);
        lstline(linebuf);
        lineptr = linebuf;
        nerrors++;
    }
done:;
}

/* Record 0x12, a 16-bit distance with the high byte first, as in bra.w and (d16,PC) */
rpcrel()
{
    /* Source line, for the error message */
    itemp = readbyte();
    itemp &= 0xFF;
    itemp2 = readbyte();
    itemp2 &= 0xFF;
    recline = (itemp2 << 8) | itemp;

    /* Address of the field, from the location counter of the line */
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        fieldpc[g_index3] = readbyte();
    }
    carry = codeoff;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = fieldpc[g_index3];
        itemp &= 0xFF;
        itemp += carry;
        fieldpc[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }

    /* Add the distance from the field to where the processor counts from */
    adjust[0] = readbyte();
    if ((adjust[0] & 0x80) == 0) {
        adjust[3] = adjust[2] = adjust[1] = 0;
    } else {
        adjust[3] = adjust[2] = adjust[1] = 0xFF;
    }
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = fieldpc[g_index3];
        itemp &= 0xFF;
        itemp2 = adjust[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        fieldpc[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }

    /* The code holds the distance inside the sections. Get the target from it */
    carry = 0;
    codeoff++;
    for (g_index3 = 0; g_index3 != 2; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        if (g_index3 == 1) {
            if ((itemp & 0x80) == 0) {
                field[3] = field[2] = 0;
            } else {
                field[3] = field[2] = 0xFF;
            }
        }
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        field[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff--;
    }
    for (g_index3 = 2; g_index3 != 4; g_index3++) {
        itemp = fieldpc[g_index3];
        itemp &= 0xFF;
        itemp2 = field[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        field[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }
    carry = 0;
    codeoff++;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(relsect + LOAD + g_index3);
        itemp &= 0xFF;
        itemp2 = field[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        field[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }

    /* Make the address of the field absolute */
    relsect = sectlist[filenum] + cursect * SECTSIZE;
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(relsect + LOAD + g_index3);
        itemp &= 0xFF;
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        fieldpc[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }

    /* Distance from there to the target */
    borrow = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = field[g_index3];
        itemp &= 0xFF;
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp = itemp - itemp2 - borrow;
        field[g_index3] = itemp;
        if (itemp > 0xFF) {
            borrow = 1;
        } else {
            borrow = 0;
        }
    }

    *(codebuf + codeoff) = field[1];
    codelst[codeoff] = field[1];
    *(codebuf + codeoff + 1) = field[0];
    codelst[codeoff + 1] = field[0];

    if (cputype == 3) {
        /* The distance has to fit in 16 bits with a sign */
        if ((field[1] & 0x80) == 0) {
            if ((field[2] | field[3]) == 0) {
                goto done;
            }
        } else {
            if ((field[2] & field[3] & 0xFF) == 0xFF) {
                goto done;
            }
        }
        for (g_index3 = 0; msgfar[g_index3] != 0; g_index3++) {
            *lineptr++ = msgfar[g_index3];
        }
        putfname(filenum);
        *lineptr++ = '\n';
        for (g_index3 = 0; linfar[g_index3] != 0; g_index3++) {
            *lineptr++ = linfar[g_index3];
        }
        sprintf(lineptr, fmtdec, recline);
        lstline(linebuf);
        lineptr = linebuf;
        nerrors++;
    }
done:;
}

/* Record 0x07, a 16-bit address and a segment, low bytes first */
rel07()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 2; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(relsect + LOAD + g_index3);
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff++;
    }
    carry = 0;
    for (g_index3 = 0; g_index3 != 2; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(relsect + LOADSEG0 + g_index3);
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff++;
    }
}

/* Record 0x23, a 32-bit address and a segment, low bytes first */
rel23()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(relsect + LOAD + g_index3);
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff++;
    }
    carry = 0;
    for (g_index3 = 0; g_index3 != 2; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(relsect + LOADSEG0 + g_index3);
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff++;
    }
}

/* Record 0x05, a segment, low byte first */
rel05()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 2; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(relsect + LOADSEG0 + g_index3);
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff++;
    }
}

/* Record 0x1D, a 24-bit address, low byte first */
rel1d()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 3; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(relsect + LOAD + g_index3);
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff++;
    }
}

/* Record 0x09, a 32-bit address, low byte first */
rel09()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(relsect + LOAD + g_index3);
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff++;
    }
}

/* Record 0x0A, a 32-bit address, high byte first */
rlong()
{
    carry = 0;
    codeoff += 3;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(relsect + LOAD + g_index3);
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff--;
    }
}

/* Record 0x0E, a 32-bit address, high byte first, the same as 0x0A */
rel0e()
{
    carry = 0;
    codeoff += 3;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(relsect + LOAD + g_index3);
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff--;
    }
}

/*
 * Record 0x0D, a 32-bit distance with the high byte first. codeoff goes up by 4
 * and down by 4 around the second loop, which doesn't use it.
 */
rel0d()
{
    /* Address of the field, from the location counter of the line */
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        fieldpc[g_index3] = readbyte();
    }
    carry = codeoff;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = fieldpc[g_index3];
        itemp &= 0xFF;
        itemp += carry;
        fieldpc[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }

    /* Add the distance from the field to where the processor counts from */
    adjust[0] = readbyte();
    if ((adjust[0] & 0x80) == 0) {
        adjust[3] = adjust[2] = adjust[1] = 0;
    } else {
        adjust[3] = adjust[2] = adjust[1] = 0xFF;
    }
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = fieldpc[g_index3];
        itemp &= 0xFF;
        itemp2 = adjust[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        fieldpc[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }

    /* The code holds the distance inside the sections. Get the target from it */
    carry = 0;
    codeoff += 3;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        field[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff--;
    }
    carry = 0;
    codeoff += 4;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(relsect + LOAD + g_index3);
        itemp &= 0xFF;
        itemp2 = field[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        field[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        codeoff--;
    }

    /* Make the address of the field absolute */
    relsect = sectlist[filenum] + cursect * SECTSIZE;
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(relsect + LOAD + g_index3);
        itemp &= 0xFF;
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        fieldpc[g_index3] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }

    /* Distance from there to the target */
    borrow = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = field[g_index3];
        itemp &= 0xFF;
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp = itemp - itemp2 - borrow;
        field[g_index3] = itemp;
        if (itemp > 0xFF) {
            borrow = 1;
        } else {
            borrow = 0;
        }
    }

    codeoff += 4;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        *(codebuf + codeoff) = field[g_index3];
        codelst[codeoff] = field[g_index3];
        codeoff--;
    }
}
