/*
 * Apply external records to a piece of code, for fields of two bytes and up.
 *
 * Module at 0E08:000D (linear E08D) in the target.
 *
 * Every function handles one type of the records the assembler writes for
 * fields with a symbol of another file, and is named by the type. When one is
 * called the code is in codebuf, codeoff is the offset of the field and cursym
 * the symbol. codelst keeps a copy of the code.
 */

#include "globals.h"
#include "sections.h"
#include "relvars.h"
#include "extvars.h"

extern lstline();
extern int putfname();
extern char readbyte();

/* Record 0x0A, an absolute short address in the low 32k */
ext0a()
{
    itemp = *(codebuf + codeoff + 1);
    itemp &= 0xFF;
    itemp2 = cursym[SYMVAL];
    itemp2 &= 0xFF;
    itemp += itemp2;
    *(codebuf + codeoff + 1) = itemp;
    codelst[codeoff + 1] = itemp;
    if ((itemp & 0x100) == 0x100) {
        carry = 1;
    } else {
        carry = 0;
    }
    itemp = *(codebuf + codeoff);
    itemp &= 0xFF;
    itemp2 = cursym[SYMVAL + 1];
    itemp2 &= 0xFF;
    itemp += itemp2 + carry;
    *(codebuf + codeoff) = itemp;
    codelst[codeoff] = itemp;
    if ((itemp & 0x100) == 0x100) {
        carry = 1;
    } else {
        carry = 0;
    }
    itemp2 = 0;
    for (g_count = 2; g_count != 10; g_count++) {
        itemp3 = *(cursym + SYMVAL + g_count);
        itemp3 &= 0xFF;
        itemp3 += carry;
        itemp2 |= itemp3;
        if ((itemp3 & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }
    if ((itemp & 0x80) == 0x80 || itemp2 != 0) {
        if ((extp[SYMF30] & BADREF) == 0) {
            for (g_index3 = 0; xmsglo[g_index3] != 0; g_index3++) {
                *lineptr++ = xmsglo[g_index3];
            }
            itemp = cursym[SYMFILE];
            putfname(itemp);
            *lineptr++ = '\n';
            for (g_index3 = 0; xname[g_index3] != 0; g_index3++) {
                *lineptr++ = xname[g_index3];
            }
            for (g_index3 = 0; cursym[g_index3] != 0 && g_index3 != SYMLEN; g_index3++) {
                *lineptr++ = cursym[g_index3];
            }
            *lineptr++ = '\n';
            *lineptr = 0;
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
            extp[SYMF30] = extp[SYMF30] | BADREF;
        }
    }
}

/* Record 0x0B, an absolute short address in the high 32k */
ext0b()
{
    itemp = *(codebuf + codeoff + 1);
    itemp &= 0xFF;
    itemp2 = cursym[SYMVAL];
    itemp2 &= 0xFF;
    itemp += itemp2;
    *(codebuf + codeoff + 1) = itemp;
    codelst[codeoff + 1] = itemp;
    if ((itemp & 0x100) == 0x100) {
        carry = 1;
    } else {
        carry = 0;
    }
    itemp = *(codebuf + codeoff);
    itemp &= 0xFF;
    itemp2 = cursym[SYMVAL + 1];
    itemp2 &= 0xFF;
    itemp += itemp2 + carry;
    *(codebuf + codeoff) = itemp;
    codelst[codeoff] = itemp;
    if ((itemp & 0x100) == 0x100) {
        carry = 1;
    } else {
        carry = 0;
    }
    itemp2 = 0xFF;
    for (g_count = 2; g_count != addrlen; g_count++) {
        itemp3 = *(cursym + SYMVAL + g_count);
        itemp3 &= 0xFF;
        itemp3 += carry;
        itemp2 &= itemp3;
        if ((itemp3 & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
    }
    if ((itemp & 0x80) == 0 || itemp2 != 0xFF) {
        if ((extp[SYMF30] & BADREF) == 0) {
            for (g_index3 = 0; xmsghi[g_index3] != 0; g_index3++) {
                *lineptr++ = xmsghi[g_index3];
            }
            itemp = cursym[SYMFILE];
            putfname(itemp);
            *lineptr++ = '\n';
            for (g_index3 = 0; xname[g_index3] != 0; g_index3++) {
                *lineptr++ = xname[g_index3];
            }
            for (g_index3 = 0; cursym[g_index3] != 0 && g_index3 != SYMLEN; g_index3++) {
                *lineptr++ = cursym[g_index3];
            }
            *lineptr++ = '\n';
            *lineptr = 0;
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
            extp[SYMF30] = extp[SYMF30] | BADREF;
        }
    }
}

/* Record 0x01, a 16-bit value with the low byte first */
ext01()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 2; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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

/* Record 0x02, a 16-bit value with the high byte first */
ext02()
{
    carry = 0;
    codeoff++;
    for (g_index3 = 0; g_index3 != 2; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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

/* Record 0x0F, a 16-bit displacement with the high byte first */
ext0f()
{
    carry = 0;
    codeoff++;
    for (g_index3 = 0; g_index3 != 2; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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

/* Record 0x04, a segment with the low byte first */
ext04()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 2; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMSEG + g_index3);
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

/* Record 0x06, a 16-bit value and a segment, low bytes first */
ext06()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 2; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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
        itemp2 = *(cursym + SYMSEG + g_index3);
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

/*
 * Record 0x26, a 32-bit value and a segment, low bytes first. The segment has two
 * bytes, but the original changes four
 */
ext26()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMSEG + g_index3);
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

/* Record 0x05, a 16-bit distance with the low byte first */
ext05()
{
    /* Address of the field, from the location counter of the line */
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        fieldpc[g_index3] = readbyte();
        fieldpc[g_index3] &= 0xFF;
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
    adjust[0] = readbyte();

    if ((cursym[SYMF2D] & 1) == 0) {
        /* The symbol is a constant, so there is no distance */
        for (g_index3 = 0; g_index3 != 4; g_index3++) {
            fieldpc[g_index3] = *(cursym + SYMVAL + g_index3);
        }
    } else {
        /* Add the distance from the field to where the processor counts from */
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

        /* Distance from there to the symbol */
        borrow = 0;
        for (g_index3 = 0; g_index3 != 4; g_index3++) {
            itemp = *(cursym + SYMVAL + g_index3);
            itemp &= 0xFF;
            itemp2 = fieldpc[g_index3];
            itemp2 &= 0xFF;
            itemp = itemp - itemp2 - borrow;
            fieldpc[g_index3] = itemp;
            if (itemp > 0xFF) {
                borrow = 1;
            } else {
                borrow = 0;
            }
        }
    }

    /* Add what the code already has */
    carry = 0;
    for (g_count = 0; g_count != 2; g_count++) {
        itemp = *(codebuf + codeoff + g_count);
        itemp &= 0xFF;
        itemp2 = fieldpc[g_count];
        itemp2 &= 0xFF;
        itemp = itemp + itemp2 + carry;
        if ((itemp & 0x100) != 0) {
            carry = 1;
        } else {
            carry = 0;
        }
        fieldpc[g_count] = itemp;
    }
    *(codebuf + codeoff) = fieldpc[0];
    codelst[codeoff] = fieldpc[0];
    *(codebuf + codeoff + 1) = fieldpc[1];
    codelst[codeoff + 1] = fieldpc[1];

    if ((extp[SYMF30] & BADREF) == 0) {
        if ((cputype == 7 || cputype == 8 || cputype == 9) &&
            (curseg[0] != cursym[SYMSEG] || curseg[1] != cursym[SYMSEG + 1])) {
            for (g_index3 = 0; xmsgseg2[g_index3] != 0; g_index3++) {
                *lineptr++ = xmsgseg2[g_index3];
            }
            for (g_index3 = 0; cursym[g_index3] != 0 && g_index3 != SYMLEN; g_index3++) {
                *lineptr++ = cursym[g_index3];
            }
            *lineptr++ = '\n';
            for (g_index3 = 0; xextfile[g_index3] != 0; g_index3++) {
                *lineptr++ = xextfile[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            *lineptr++ = '\n';
            *lineptr = 0;
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        if (cputype == 3) {
            /* The distance has to fit in 16 bits with a sign */
            if ((fieldpc[1] & 0x80) == 0) {
                if ((fieldpc[2] | fieldpc[3]) == 0) {
                    goto done;
                }
            } else {
                if ((fieldpc[2] & fieldpc[3] & 0xFF) == 0xFF) {
                    goto done;
                }
            }
            for (g_index3 = 0; xmsgfar[g_index3] != 0; g_index3++) {
                *lineptr++ = xmsgfar[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; xname[g_index3] != 0; g_index3++) {
                *lineptr++ = xname[g_index3];
            }
            for (g_index3 = 0; cursym[g_index3] != 0 && g_index3 != SYMLEN; g_index3++) {
                *lineptr++ = cursym[g_index3];
            }
            *lineptr++ = '\n';
            *lineptr++ = '\n';
            *lineptr = 0;
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
            extp[SYMF30] = extp[SYMF30] | BADREF;
        }
    }
done:;
}

/* Record 0x11, a 16-bit distance with the high byte first, as in bra.w and (d16,PC) */
ext11()
{
    /* Address of the field, from the location counter of the line */
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        fieldpc[g_index3] = readbyte();
        fieldpc[g_index3] &= 0xFF;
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
    adjust[0] = readbyte();

    if ((cursym[SYMF2D] & 1) == 0) {
        /* The symbol is a constant, so there is no distance */
        for (g_index3 = 0; g_index3 != 4; g_index3++) {
            fieldpc[g_index3] = *(cursym + SYMVAL + g_index3);
        }
    } else {
        /* Add the distance from the field to where the processor counts from */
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
            itemp = itemp + itemp2 + carry;
            fieldpc[g_index3] = itemp;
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

        /* Distance from there to the symbol */
        borrow = 0;
        for (g_index3 = 0; g_index3 != 4; g_index3++) {
            itemp = *(cursym + SYMVAL + g_index3);
            itemp &= 0xFF;
            itemp2 = fieldpc[g_index3];
            itemp2 &= 0xFF;
            itemp = itemp - itemp2 - borrow;
            fieldpc[g_index3] = itemp;
            if (itemp > 0xFF) {
                borrow = 1;
            } else {
                borrow = 0;
            }
        }
    }

    /* Add what the code already has */
    carry = 0;
    g_index3 = 0;
    for (g_count = 1; g_count != -1; g_count--) {
        itemp = *(codebuf + codeoff + g_count);
        itemp &= 0xFF;
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp = itemp + itemp2 + carry;
        if ((itemp & 0x100) != 0) {
            carry = 1;
        } else {
            carry = 0;
        }
        fieldpc[g_index3] = itemp;
        g_index3++;
    }
    *(codebuf + codeoff) = fieldpc[1];
    codelst[codeoff] = fieldpc[1];
    *(codebuf + codeoff + 1) = fieldpc[0];
    codelst[codeoff + 1] = fieldpc[0];

    if ((extp[SYMF30] & BADREF) == 0) {
        if ((cputype == 7 || cputype == 8 || cputype == 9) &&
            (relsect[LOADSEG0] != cursym[SYMSEG] || relsect[LOADSEG0 + 1] != cursym[SYMSEG + 1])) {
            for (g_index3 = 0; xmsgseg2[g_index3] != 0; g_index3++) {
                *lineptr++ = xmsgseg2[g_index3];
            }
            for (g_index3 = 0; cursym[g_index3] != 0 && g_index3 != SYMLEN; g_index3++) {
                *lineptr++ = cursym[g_index3];
            }
            *lineptr++ = '\n';
            for (g_index3 = 0; xextfile[g_index3] != 0; g_index3++) {
                *lineptr++ = xextfile[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            *lineptr++ = '\n';
            *lineptr = 0;
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        if (cputype == 3) {
            /* The distance has to fit in 16 bits with a sign */
            if ((fieldpc[1] & 0x80) == 0) {
                if ((fieldpc[2] | fieldpc[3]) == 0) {
                    goto done;
                }
            } else {
                if ((fieldpc[2] & fieldpc[3] & 0xFF) == 0xFF) {
                    goto done;
                }
            }
            for (g_index3 = 0; xmsgfar[g_index3] != 0; g_index3++) {
                *lineptr++ = xmsgfar[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; xname[g_index3] != 0; g_index3++) {
                *lineptr++ = xname[g_index3];
            }
            for (g_index3 = 0; cursym[g_index3] != 0 && g_index3 != SYMLEN; g_index3++) {
                *lineptr++ = cursym[g_index3];
            }
            *lineptr++ = '\n';
            *lineptr++ = '\n';
            *lineptr = 0;
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
            extp[SYMF30] = extp[SYMF30] | BADREF;
        }
    }
done:;
}

/* Record 0x1C, a 24-bit value with the low byte first */
ext1c()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 3; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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

/* Record 0x08, a 32-bit value with the low byte first */
ext08()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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

/* Record 0x09, a 32-bit value with the high byte first, as in jsr label.l */
ext09()
{
    carry = 0;
    codeoff += 3;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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

/* Record 0x0D, a 32-bit value with the high byte first */
ext0d()
{
    carry = 0;
    codeoff += 3;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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

/* Record 0x22, a 32-bit value with the low byte first */
ext22()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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

/* Record 0x20, a 64-bit value with the high byte first */
ext20()
{
    carry = 0;
    codeoff += 7;
    for (g_index3 = 0; g_index3 != 8; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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

/* Record 0x21, a 64-bit value with the low byte first */
ext21()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 8; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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

/* Record 0x23, an 80-bit value with the low byte first */
ext23()
{
    carry = 0;
    for (g_index3 = 0; g_index3 != 10; g_index3++) {
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(cursym + SYMVAL + g_index3);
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

/*
 * Record 0x0C, a 32-bit distance with the high byte first. For a constant the original
 * moves codeoff twice, so it changes the wrong bytes
 */
ext0c()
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
    adjust[0] = readbyte();

    if ((cursym[SYMF2D] & 1) == 0) {
        /* The symbol is a constant, so there is no distance */
        for (g_index3 = 0; g_index3 != 4; g_index3++) {
            fieldpc[g_index3] = *(cursym + SYMVAL + g_index3);
        }
        codeoff += 3;
    } else {
        /* Add the distance from the field to where the processor counts from */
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

        /* Distance from there to the symbol */
        borrow = 0;
        for (g_index3 = 0; g_index3 != 4; g_index3++) {
            itemp = *(cursym + SYMVAL + g_index3);
            itemp &= 0xFF;
            itemp2 = fieldpc[g_index3];
            itemp2 &= 0xFF;
            itemp = itemp - itemp2 - borrow;
            fieldpc[g_index3] = itemp;
            if (itemp > 0xFF) {
                borrow = 1;
            } else {
                borrow = 0;
            }
        }
    }

    /* Add what the code already has */
    carry = 0;
    g_index3 = 0;
    for (g_count = 3; g_count != -1; g_count--) {
        itemp = *(codebuf + codeoff + g_count);
        itemp &= 0xFF;
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp = itemp + itemp2 + carry;
        if ((itemp & 0x100) != 0) {
            carry = 1;
        } else {
            carry = 0;
        }
        fieldpc[g_index3] = itemp;
        g_index3++;
    }
    codeoff += 3;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        *(codebuf + codeoff) = fieldpc[g_index3];
        codelst[codeoff] = fieldpc[g_index3];
        codeoff--;
    }
}

/* Record 0x27, the same as 0x0C */
ext27()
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
    adjust[0] = readbyte();

    if ((cursym[SYMF2D] & 1) == 0) {
        /* The symbol is a constant, so there is no distance */
        for (g_index3 = 0; g_index3 != 4; g_index3++) {
            fieldpc[g_index3] = *(cursym + SYMVAL + g_index3);
        }
        codeoff += 3;
    } else {
        /* Add the distance from the field to where the processor counts from */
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

        /* Distance from there to the symbol */
        borrow = 0;
        for (g_index3 = 0; g_index3 != 4; g_index3++) {
            itemp = *(cursym + SYMVAL + g_index3);
            itemp &= 0xFF;
            itemp2 = fieldpc[g_index3];
            itemp2 &= 0xFF;
            itemp = itemp - itemp2 - borrow;
            fieldpc[g_index3] = itemp;
            if (itemp > 0xFF) {
                borrow = 1;
            } else {
                borrow = 0;
            }
        }
    }

    /* Add what the code already has */
    carry = 0;
    g_index3 = 0;
    for (g_count = 3; g_count != -1; g_count--) {
        itemp = *(codebuf + codeoff + g_count);
        itemp &= 0xFF;
        itemp2 = fieldpc[g_index3];
        itemp2 &= 0xFF;
        itemp = itemp + itemp2 + carry;
        if ((itemp & 0x100) != 0) {
            carry = 1;
        } else {
            carry = 0;
        }
        fieldpc[g_index3] = itemp;
        g_index3++;
    }
    codeoff += 3;
    for (g_index3 = 0; g_index3 != 4; g_index3++) {
        *(codebuf + codeoff) = fieldpc[g_index3];
        codelst[codeoff] = fieldpc[g_index3];
        codeoff--;
    }
}
