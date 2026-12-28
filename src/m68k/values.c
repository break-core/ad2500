/*
 * Symbol lookup, size-checked expression readers and floating point
 * constants.
 *
 * Module at 0C18:000E (linear C18E) in the target.
 */

#include "globals.h"
#include "evalvars.h"
#include "symptr.h"
#include "filevars.h"

extern int sscanf();
extern int expr();
extern char *alloc();
extern errbig();
extern errext();

unknownos();

/* Format of a double for sscanf */
char lffmt[] = "%lf";

/*
 * Look up a symbol by name. A local label, which starts or ends with
 * locchar, is searched in the local label blocks, any other name in its
 * hash bucket. Sets cursym and the operand's symbol flags and returns 1
 * when the symbol is found.
 */
int lookup(name)
char *name;
{
    char c1;
    char c2;
    char nul;
    char *s;
    char *t;
    int n;
    int count;
    int hash;
    char *chain;

    symname = name;
    symfound = 0;
    nul = 0;
    if (symok != 0) {
        /* Find the last character of the name */
        for (n = 0; *symname != 0 && n != SYMLEN; n++) {
            symname++;
        }
        if (n <= SYMLEN) {
            lastch = *(symname - 1);
        } else {
            lastch = locchar - 1;
        }
        symname = name;

        if ((*symname == locchar && symname[1] != 0) || (lastch == locchar && symname[1] != 0)) {
            /* Local label */
            if (locok == 0) {
                goto notfound;
            }
            if (pass == 1 && symok == 0) {
                goto notfound;
            }
            chain = locblk;
            symp = locfirst;
        nextloc:
            if (*symp == '~') {
                goto notfound;
            }
            s = symname;
            t = symp;
            n = SYMLEN;
        cmploc:
            if ((c1 = *s++) != (c2 = *t++)) {
                if (*symp == 0x7F) {
                    /* End of this block, go on in the next one */
                    g_long = *(long *)chain;
                    symp = (char *)g_long;
                    chain = symp;
                    symp += 8;
                    goto nextloc;
                }
                symp += sizeof(struct sym);
                goto nextloc;
            }
            if (c1 == nul && c2 == nul) {
                cursym = (struct sym *)symp;
                goto found;
            }
            if ((n -= 1) != 0) {
                goto cmploc;
            }
            cursym = (struct sym *)symp;
            goto found;
        }

        /* Global symbol */
        hash = (symname[0] + symname[1] + symname[3] + symname[5] + symname[7] + symname[9]) & 0x3F;
        nblk = hashtab[hash].nblk;
        count = 0;
        blkidx = -1;
    nextblk:
        if (count == 0) {
            if (blkidx == nblk) {
                goto notfound;
            }
            blkidx++;
            symp2 = hashtab[hash].blk[blkidx];
            if (blkidx == nblk) {
                count = hashtab[hash].last;
            } else {
                count = SYMPERBLK;
            }
            goto nextsym;
        }
        goto notfound;
    nextsym:
        s = symname;
        t = symp2->name;
        n = SYMLEN;
    cmpsym:
        if ((c1 = *s++) != (c2 = *t++)) {
            symp2++;
            if ((count -= 1) == 0) {
                goto nextblk;
            }
            goto nextsym;
        }
        if (c1 == nul && c2 == nul) {
            goto match;
        }
        if ((n -= 1) == 0) {
            goto match;
        }
        goto cmpsym;
    match:
        cursym = symp2;

    found:
        symfound = 1;
        if (keepf30 == 0) {
            cursym->f30 &= 0xF7;
        }
        if (isext[opnum] != 0 && (cursym->f2d & 2)) {
            errext();
        }
        if (isext[opnum] == 0 && (cursym->f2d & 2)) {
            isext[opnum] = 1;
            extlo[opnum] = cursym->val[0];
            exthi[opnum] = cursym->val[1];
        }
        if (cursym->f32 & 4) {
            symb32[opnum] = 1;
        }
        if (cursym->f2d & 3) {
            itemp = cursym->sect;
            opsect[opnum] = itemp & 0xFF;
        }
        itemp = (cursym->line[1] << 8) | (cursym->line[0] & 0xFF);
        if (itemp > lineno) {
            undefd[opnum] = 1;
        }

        if ((c1 = cursym->f2e) & 1) {
            symbit1[opnum] = 1;
        } else if (c1 & 8) {
            symbit8[opnum] = 1;
        } else if (c1 & 2) {
            undef1[opnum] = 1;
        } else if (c1 & 4) {
            undef2[opnum] = 1;
        } else if (c1 & 0x10) {
            symb10[opnum] = 1;
        } else if (c1 & 0x20) {
            symb20[opnum] = 1;
        }

        if (opt15d5 | opt15d6 | opt15d7 | opt15e2 | opt15e3 | opt15d8) {
            if (cursym->f2d & 0x20) {
                symb2d[opnum] = 1;
            }
            if ((c1 = cursym->f2f) & 0x80) {
                symtype[opnum] = 5;
            } else if (c1 & 0x40) {
                symtype[opnum] = 0;
            }
            if (c1 & 1) {
                symkind[opnum] = 1;
            } else if (c1 & 2) {
                symkind[opnum] = 2;
            } else if (c1 & 4) {
                symkind[opnum] = 3;
            } else if (c1 & 0x20) {
                symkind[opnum] = 9;
            } else if ((c1 = cursym->f31) & 2) {
                symkind[opnum] = 4;
            } else if (c1 & 4) {
                symkind[opnum] = 5;
            } else if (c1 & 8) {
                symkind[opnum] = 6;
            } else if (c1 & 0x10) {
                symkind[opnum] = 7;
            } else if (c1 & 0x20) {
                symkind[opnum] = 8;
            }
        }
        if (opt15e3 != 0 && (cursym->f31 & 0xFE)) {
            symb31[opnum] = 1;
        }

        /* Record a cross reference, the symbol number and the line */
        if (pass == 2 && xrefon == 1 && xrefoff == 0) {
            *xrefptr++ = cursym->id[0];
            *xrefptr++ = cursym->id[1];
            *xrefptr++ = lineno & 0xFF;
            *xrefptr++ = (lineno >> 8) & 0xFF;
            if ((xrefleft -= 1) == 0) {
                xrefptr[3] = 0xFF;
                xrefptr = alloc(g_long = 0x101EL);
                if (memerr == 1) {
                    goto out;
                }
                /* Link a new block */
                g_long = (long)xrefptr;
                *(long *)xreflast = g_long;
                *(char **)xrefptr = 0;
                xreflast = xrefptr;
                xrefptr += 8;
                xrefleft = 0x400;
            }
        }
        goto out;

    notfound:
        undefd[opnum] = 1;
    }
out:
    return symfound;
}

/* Read a 4-bit unsigned value */
int unib()
{
    exprret = expr();
    if (isext[opnum] == 1) {
        value[0] &= 0xF;
        for (g_count = 1; g_count != 10; g_count++) {
            value[g_count] = 0;
        }
    } else {
        itemp = value[0] & 0xF0;
        for (g_count = 1; g_count != 10; g_count++) {
            itemp |= value[g_count];
        }
        if (itemp & 0xF) {
            errbig();
        }
    }
    return exprret;
}

/* Read a 4-bit value, signed or unsigned */
immnib()
{
    signok = 1;
    exprret = exprnib();
}

/* Read a 4-bit value */
int exprnib()
{
    exprret = expr();
    if (isext[opnum] == 1) {
        if (!(value[0] & 8)) {
            value[0] &= 0xF;
            for (g_count = 1; g_count != 10; g_count++) {
                value[g_count] = 0;
            }
        } else {
            value[0] |= 0xF0;
            for (g_count = 1; g_count != 10; g_count++) {
                value[g_count] = 0xFF;
            }
        }
    } else if (signchk == 1) {
        itemp = (value[0] & 0xF0) | 0xF;
        for (g_count = 1; g_count != 10; g_count++) {
            itemp &= value[g_count];
        }
        if ((itemp & 0xFF) != 0xFF) {
            errbig();
        }
        if (flag328f == 1) {
            goto done;
        } else if (!(value[0] & 8)) {
            errbig();
        }
    } else {
        itemp = value[0] & 0xF0;
        for (g_count = 1; g_count != 10; g_count++) {
            itemp |= value[g_count];
        }
        if (itemp & 0xF) {
            errbig();
        }
        if (signok == 0) {
            if (value[0] & 8) {
                errbig();
            }
        } else {
            signok = 0;
        }
    }
done:
    return exprret;
}

/* Read an 8-bit unsigned value */
int ubyte()
{
    exprret = expr();
    if (isext[opnum] == 1) {
        for (g_count = 1; g_count != 10; g_count++) {
            value[g_count] = 0;
        }
    } else {
        itemp = 0;
        for (g_count = 1; g_count != 10; g_count++) {
            itemp |= value[g_count];
        }
        if (itemp & 0xFF) {
            errbig();
        }
    }
    return exprret;
}

/* Read an 8-bit value, signed or unsigned */
immbyte()
{
    signok = 1;
    exprret = exprbyte();
}

/* Read an 8-bit value */
int exprbyte()
{
    exprret = expr();
    if (isext[opnum] == 1) {
        if (!(value[0] & 0x80)) {
            for (g_count = 1; g_count != 10; g_count++) {
                value[g_count] = 0;
            }
        } else {
            for (g_count = 1; g_count != 10; g_count++) {
                value[g_count] = 0xFF;
            }
        }
    } else if (signchk == 1) {
        itemp = 0xFF;
        for (g_count = 1; g_count != 10; g_count++) {
            itemp &= value[g_count];
        }
        if ((itemp & 0xFF) != 0xFF) {
            errbig();
        }
        if (flag328f == 1) {
            goto done;
        } else if (!(value[0] & 0x80)) {
            errbig();
        }
    } else {
        itemp = 0;
        for (g_count = 1; g_count != 10; g_count++) {
            itemp |= value[g_count];
        }
        if (itemp & 0xFF) {
            errbig();
        }
        if (signok == 0) {
            if (value[0] & 0x80) {
                errbig();
            }
        } else {
            signok = 0;
        }
    }
done:
    return exprret;
}

/* Read a 16-bit unsigned value */
int uword()
{
    exprret = expr();
    if (isext[opnum] == 1) {
        for (g_count = 2; g_count != 10; g_count++) {
            value[g_count] = 0;
        }
    } else {
        itemp = 0;
        for (g_count = 2; g_count != 10; g_count++) {
            itemp |= value[g_count];
        }
        if (itemp & 0xFF) {
            errbig();
        }
    }
    return exprret;
}

/* Read a 16-bit value, signed or unsigned */
immword()
{
    signok = 1;
    exprret = exprword();
}

/* Read a 16-bit value */
int exprword()
{
    exprret = expr();
    if (isext[opnum] == 1) {
        if (!(value[1] & 0x80)) {
            for (g_count = 2; g_count != 10; g_count++) {
                value[g_count] = 0;
            }
        } else {
            for (g_count = 2; g_count != 10; g_count++) {
                value[g_count] = 0xFF;
            }
        }
    } else if (signchk == 1) {
        itemp = 0xFF;
        for (g_count = 2; g_count != 10; g_count++) {
            itemp &= value[g_count];
        }
        if ((itemp & 0xFF) != 0xFF) {
            errbig();
        }
        if (flag328f == 1) {
            goto done;
        } else if (!(value[1] & 0x80)) {
            errbig();
        }
    } else {
        itemp = 0;
        for (g_count = 2; g_count != 10; g_count++) {
            itemp |= value[g_count];
        }
        if (itemp & 0xFF) {
            errbig();
        }
        if (signok == 0) {
            if (value[1] & 0x80) {
                errbig();
            }
        } else {
            signok = 0;
        }
    }
done:
    return exprret;
}

/* Read a 24-bit unsigned value */
int uaddr()
{
    exprret = expr();
    if (isext[opnum] == 1) {
        for (g_count = 3; g_count != 10; g_count++) {
            value[g_count] = 0;
        }
    } else {
        itemp = 0;
        for (g_count = 3; g_count != 10; g_count++) {
            itemp |= value[g_count];
        }
        if (itemp & 0xFF) {
            errbig();
        }
    }
    return exprret;
}

/* Read a 24-bit value, signed or unsigned */
immaddr()
{
    signok = 1;
    exprret = expraddr();
}

/* Read a 24-bit value */
int expraddr()
{
    exprret = expr();
    if (isext[opnum] == 1) {
        if (!(value[2] & 0x80)) {
            for (g_count = 3; g_count != 10; g_count++) {
                value[g_count] = 0;
            }
        } else {
            for (g_count = 3; g_count != 10; g_count++) {
                value[g_count] = 0xFF;
            }
        }
    } else if (signchk == 1) {
        itemp = 0xFF;
        for (g_count = 3; g_count != 10; g_count++) {
            itemp &= value[g_count];
        }
        if ((itemp & 0xFF) != 0xFF) {
            errbig();
        }
        if (flag328f == 1) {
            goto done;
        } else if (!(value[2] & 0x80)) {
            errbig();
        }
    } else {
        itemp = 0;
        for (g_count = 3; g_count != 10; g_count++) {
            itemp |= value[g_count];
        }
        if (itemp & 0xFF) {
            errbig();
        }
        if (signok == 0) {
            if (value[2] & 0x80) {
                errbig();
            }
        } else {
            signok = 0;
        }
    }
done:
    return exprret;
}

/* Read a 32-bit unsigned value */
int ulong()
{
    exprret = expr();
    if (isext[opnum] == 1) {
        for (g_count = 4; g_count != 10; g_count++) {
            value[g_count] = 0;
        }
    } else {
        itemp = 0;
        if (chk32 != 0) {
            for (g_count = 4; g_count != 10; g_count++) {
                itemp |= value[g_count];
            }
            if (itemp & 0xFF) {
                errbig();
            }
        }
    }
    return exprret;
}

/* Read a 32-bit value, signed or unsigned */
immlong()
{
    signok = 1;
    exprret = exprlong();
}

/* Read a 32-bit value */
int exprlong()
{
    exprret = expr();
    if (isext[opnum] == 1) {
        if (!(value[3] & 0x80)) {
            for (g_count = 4; g_count != 10; g_count++) {
                value[g_count] = 0;
            }
        } else {
            for (g_count = 4; g_count != 10; g_count++) {
                value[g_count] = 0xFF;
            }
        }
    } else if (chk32 != 0) {
        if (signchk == 1) {
            itemp = 0xFF;
            for (g_count = 4; g_count != 10; g_count++) {
                itemp &= value[g_count];
            }
            if ((itemp & 0xFF) != 0xFF) {
                errbig();
            }
            if (flag328f == 1) {
                goto done;
            } else if (!(value[3] & 0x80)) {
                errbig();
            }
        } else {
            itemp = 0;
            for (g_count = 4; g_count != 10; g_count++) {
                itemp |= value[g_count];
            }
            if (itemp & 0xFF) {
                errbig();
            }
            if (signok == 0) {
                if (value[3] & 0x80) {
                    errbig();
                }
            } else {
                signok = 0;
            }
        }
    }
done:
    return exprret;
}

/* Read an expression with no size check */
exprval()
{
    exprret = expr();
}

/* Read an expression with no size check */
exprval2()
{
    exprret = expr();
}

/* Read an expression with no size check */
exprval3()
{
    exprret = expr();
}

/*
 * Read a floating point constant at lineptr into value, in 68000 byte
 * order. fpkind 7 is single precision, anything else double. The host's
 * float format comes from the fp flags: big-endian IEEE, little-endian
 * IEEE, or Microsoft binary format, which gets converted to IEEE.
 */
getfloat()
{
    char c;
    char *dst;
    char *src;
    char *p;
    char *start;
    float f;
    char *fp;
    double d;
    char *dp;

    start = lineptr;
    for (g_count = 0; g_count != 10; g_count++) {
        value[g_count] = 0;
    }

    if (fpkind == 7) {
        if (hostvms != 0 || hostmbf2 != 0) {
            sscanf(lineptr, lffmt, &d);
            dst = fp = (char *)&f;
            src = dp = (char *)&d;
            for (g_count = 0; g_count != 4; g_count++) {
                *dst++ = *src++;
            }
            p = fp;
        } else {
            sscanf(lineptr, "%f", &f);
            p = fp = (char *)&f;
        }
        if (hostbig != 0) {
            for (g_count = 3; g_count >= 0; g_count--) {
                value[g_count] = *p++;
            }
        } else if (hostle != 0 || hostdos != 0) {
            for (g_count = 0; g_count != 4; g_count++) {
                value[g_count] = *p++;
            }
        } else if (hostvms != 0 || hostmbf2 != 0) {
            /* Microsoft binary format to IEEE single */
            c = 0;
            for (g_count = 0; g_count != 4; g_count++) {
                c |= p[g_count];
            }
            if (!c) {
                value[3] = value[2] = value[1] = value[0] = 0;
            } else {
                itemp = p[1];
                itemp <<= 1;
                itemp2 = p[0];
                itemp2 >>= 7;
                itemp2 &= 1;
                itemp |= itemp2;
                itemp -= 0x81;
                itemp += 0x7F;
                value[3] = (p[1] & 0x80) | ((itemp >> 1) & 0x7F);
                value[2] = (p[0] & 0x7F) | ((itemp << 7) & 0x80);
                value[1] = p[3];
                value[0] = p[2];
            }
        } else {
            unknownos();
        }
        goto skip;
    }

    sscanf(lineptr, lffmt, &d);
    fpnull(d);
    p = dp = (char *)&d;
    if (hostbig != 0) {
        for (g_count = 7; g_count >= 0; g_count--) {
            value[g_count] = *p++;
        }
    } else if (hostle != 0 || hostdos != 0) {
        for (g_count = 0; g_count != 8; g_count++) {
            value[g_count] = *p++;
        }
    } else if (hostvms != 0 || hostmbf2 != 0) {
        /* Microsoft binary format to IEEE double */
        c = 0;
        for (g_count = 0; g_count != 8; g_count++) {
            c |= p[g_count];
        }
        if (!c) {
            for (g_count = 0; g_count != 8; g_count++) {
                value[g_count] = 0;
            }
        } else {
            itemp = p[1];
            itemp <<= 1;
            itemp2 = p[0];
            itemp2 >>= 7;
            itemp2 &= 1;
            itemp |= itemp2;
            itemp -= 0x81;
            itemp += 0x3FF;

            /* Shift the mantissa right by 3 bits */
            for (g_count = 0; g_count != 3; g_count++) {
                fbyte = p[0];
                fbyte &= 0x7F;
                fshift = fbyte >> 1;
                fcarry = fbyte & 1;
                p[0] = fshift;

                fbyte = p[3];
                fbyte &= 0xFF;
                fshift = (fbyte >> 1) | (fcarry << 7);
                fcarry = fbyte & 1;
                p[3] = fshift;

                fbyte = p[2];
                fbyte &= 0xFF;
                fshift = (fbyte >> 1) | (fcarry << 7);
                fcarry = fbyte & 1;
                p[2] = fshift;

                fbyte = p[5];
                fbyte &= 0xFF;
                fshift = (fbyte >> 1) | (fcarry << 7);
                fcarry = fbyte & 1;
                p[5] = fshift;

                fbyte = p[4];
                fbyte &= 0xFF;
                fshift = (fbyte >> 1) | (fcarry << 7);
                fcarry = fbyte & 1;
                p[4] = fshift;

                fbyte = p[7];
                fbyte &= 0xFF;
                fshift = (fbyte >> 1) | (fcarry << 7);
                fcarry = fbyte & 1;
                p[7] = fshift;

                fbyte = p[6];
                fbyte &= 0xFF;
                fshift = (fbyte >> 1) | (fcarry << 7);
                fcarry = fbyte & 1;
                p[6] = fshift;
            }
            value[0] = (fbyte = p[6]) | fcarry;
            value[1] = fbyte = p[7];
            value[2] = fbyte = p[4];
            value[3] = fbyte = p[5];
            value[4] = fbyte = p[2];
            value[5] = fbyte = p[3];
            value[7] = (p[1] & 0x80) | ((itemp >> 4) & 0x7F);
            value[6] = (p[0] & 0xF) | ((itemp << 4) & 0xF0);
        }
    } else {
        unknownos();
    }

skip:
    /* Skip the rest of the constant */
    c = *lineptr;
    while (c != ' ' && c != '\t' && c != ',' && c != '\n' && c != '*' && c != ';') {
        lineptr++;
        c = *lineptr;
    }
}

/* Takes the double by value and does nothing with it */
fpnull(d)
double d;
{
}

/* Report that the host's float format is not known */
unknownos()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "UNKOWN OPERATING SYSTEM FOR FLOATING POINT CONVERSION";
    }
}
