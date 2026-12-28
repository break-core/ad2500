/*
 * Assembler directives.
 *
 * Module at 10F8:000D (linear 10F8D) in the target. finddir looks a name up
 * and calls the routine from the tables in main.c.
 */

#include "stdio.h"
#include "globals.h"
#include "dirvars.h"

extern addval();
extern alignpc();
extern chkext();
extern clrval();
extern int endword();
extern errarg();
extern errbig();
extern errcond();
extern errendin();
extern erridch();
extern errilext();
extern errincl();
extern errlabel();
extern errmodin();
extern errnest();
extern errnoend();
extern errnoinc();
extern errnolbl();
extern errnomod();
extern errpage();
extern errphase();
extern errsyn();
extern errundef();
extern exprval();
extern exprval2();
extern exprval3();
extern exprword();
extern ext06();
extern ext08();
extern ext0d();
extern ext14();
extern ext20();
extern ext21();
extern ext22();
extern ext26();
extern getfloat();
extern immbyte();
extern immlong();
extern immword();
extern int isrel();
extern char letter();
extern int lookup();
extern int nullfn3();
extern objdat2();
extern objrec();
extern int olddlm3();
extern int openraw();
extern printf();
extern rdataw();
extern readline();
extern rel07();
extern rel09();
extern rel16();
extern rel23();
extern rimmb();
extern rimmw();
extern rlong();
extern setsect();
extern skipws();
extern ubyte();
extern uword();
extern xdataw();
extern ximmb();
extern ximmw();
extern xlong();

extern condnew();
extern condpop();
extern condpush();
extern dirbyte();
extern direqu();
extern errexit();
extern errmsrel();
extern errorgin();
extern errorgof();
extern int getonoff();
extern int getradix();
extern int hasarg();
extern int samestr();

/* Text of EXIT, printed when the assembly ends */
char exitmsg[EXITMAX + 1];

/* The = directive, which isn't in the tables */
struct direct eqdir = {"=", 0, 1, direqu};

/* Look the word in value up as a directive and run it. Returns 1 when it is one */
int finddir()
{
    char *p;
    struct direct *dir;
    int i;
    int letter;
    int found;
    char *word;

    found = 0;
    word = value;
    if (*word == '.') {
        word++;
    }
    g_char = *word;
    if (g_char == '=' && word[1] == 0) {
        found = 1;
        dir = &eqdir;
    } else {
        if (g_char < 'A' || g_char > 'Z') {
            goto done;
        }
        letter = g_char - 'A';
        dir = dirtab[letter];
        while (dir->name[0] != 0 && found != 1) {
            p = word;
            i = 0;
            while (dir->name[i] != 0 && dir->name[i] == *p) {
                i++;
                p++;
            }
            if (dir->name[i] == 0 && *p == 0) {
                found = 1;
            } else {
                dir++;
            }
        }
    }
    if (found == 1) {
        if ((condstk[0] & 1) && dir->skip != 0) {
            noopnd = 1;
        } else {
            (*dir->fn)();
            noopnd = 1;
        }
    }
done:
    return found;
}

/* INCLUDE */
dirincl()
{
    if (incflag == 1) {
        errincl();
    } else {
        g_count = 0;
        g_index = 0;
        while (g_count != 1) {
            g_count = endword(*lineptr);
            if (g_count == 0) {
                value[g_index] = *lineptr;
                g_index++;
                lineptr++;
            }
        }
        value[g_index] = 0;
        if (hostvms == 0) {
            incfd = openraw(value, 0);
        } else {
            incfd = nullfn3(value, 0);
        }
        if (incfd == -1) {
            errnoinc();
        } else {
            incflag = 1;

            /* The end of file mark makes the next read fill the buffer */
            *incbuf = 0x1A;
            incptr = incbuf;
        }
    }
}

/* Bytes with bit 7 set in the last character of a string. Not in the tables */
dirlsthi()
{
    lasthigh = 1;
    flag32c8 = 1;
    dirbyte();
}

/* BYTE, DB, DC.B, DEFB, FCB */
dirbyte()
{
    int more;

    more = 0;
    flag3282 = 1;
    bytefmt = 1;
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 1;
    }
next:
    if (*lineptr == '#') {
        lineptr++;
    }
    if (*lineptr == '\'' || *lineptr == '"') {
        immbyte();
        if (flag32b7 == 0) {
            /* A string, which the expression reader left in strbuf */
            g_count = 0;
            while ((strbuf[g_count] & 0xFF) != 0xFF) {
                *codeptr++ = strbuf[g_count];
                g_count++;
            }
            if (lasthigh != 0) {
                *(codeptr - 1) = *(codeptr - 1) | 0x80;
            }
        } else {
            ximmb(1);
            rimmb(1);
            *codeptr++ = value[0];
            signok = 0;
            isext[1] = 0;
            symflag[1] = 0;
            oplow[1] = 0;
            ophigh[1] = 0;
        }
    } else if (*lineptr == '\n' || *lineptr == ';') {
        if (more != 0) {
            errsyn();
            return;
        }
        *codeptr++ = 0;
    } else {
        immbyte();
        ximmb(1);
        rimmb(1);
        *codeptr++ = value[0];
        signok = 0;
        isext[1] = 0;
        symflag[1] = 0;
        oplow[1] = 0;
        ophigh[1] = 0;
    }
    if (wsflag != 0) {
        skipws();
    }
    if (*lineptr == ',') {
        more = 1;
        lineptr++;
        skipws();
        goto next;
    }
}

/* WORD, DW, DC.W, DEFW, FDB */
dirword()
{
    int more;

    more = 0;
    wordfmt = 1;
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 2;
    }
    if (autoeven != 0) {
        alignpc(1);
    }
next:
    if (*lineptr == '\n' || *lineptr == ';') {
        if (more != 0) {
            errsyn();
            return;
        }
        *codeptr++ = 0;
        *codeptr++ = 0;
    } else {
        immword();
        if (lowfirst != 0) {
            xdataw(1);
            rdataw(1);
            *codeptr++ = value[0];
            *codeptr++ = value[1];
        } else {
            rimmw(1);
            ximmw(1);
            *codeptr++ = value[1];
            *codeptr++ = value[0];
        }
        signok = 0;
        isext[1] = 0;
        symflag[1] = 0;
        oplow[1] = 0;
        ophigh[1] = 0;
    }
    if (wsflag != 0) {
        skipws();
    }
    if (*lineptr == ',') {
        more = 1;
        lineptr++;
        skipws();
        goto next;
    }
}

/* Words in the other byte order. Not in the tables */
dirwswap()
{
    int more;

    more = 0;
    wordfmt = 1;
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 2;
    }
    if (autoeven != 0) {
        alignpc(1);
    }
next:
    if (*lineptr == '\n' || *lineptr == ';') {
        if (more != 0) {
            errsyn();
            return;
        }
        *codeptr++ = 0;
        *codeptr++ = 0;
    } else {
        immword();
        if (lowfirst == 0) {
            xdataw(1);
            rdataw(1);
            *codeptr++ = value[0];
            *codeptr++ = value[1];
        } else {
            rimmw(1);
            ximmw(1);
            *codeptr++ = value[1];
            *codeptr++ = value[0];
        }
        signok = 0;
        isext[1] = 0;
        symflag[1] = 0;
        oplow[1] = 0;
        ophigh[1] = 0;
    }
    if (wsflag != 0) {
        skipws();
    }
    if (*lineptr == ',') {
        more = 1;
        lineptr++;
        skipws();
        goto next;
    }
}

/* Turn bit 7 of characters in strings on or off. Not in the tables */
dirhibit()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        highbit = 1;
    } else {
        highbit = 0;
    }
}

/* LONG, LWORD, LONGW, DL, DC.L */
dirlong()
{
    int more;

    more = 0;
    wordfmt = 1;
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 4;
    }
    if (autoeven != 0) {
        if (opt15d0 != 0) {
            alignpc(3);
        } else {
            alignpc(1);
        }
    }
next:
    if (*lineptr == '\n' || *lineptr == ';') {
        if (more != 0) {
            errsyn();
            return;
        }
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
    } else {
        immlong();
        if (lowfirst != 0) {
            if (opt15d5 | opt15d6 | opt15d7 | opt15d8) {
                rel07(1);
                ext06(1);
                *codeptr++ = value[0];
                *codeptr++ = value[1];
                *codeptr++ = valseg[0];
                *codeptr++ = valseg[1];
            } else if (objfmt == 2) {
                objdat2();
            } else {
                ext08(1);
                rel09(1);
                *codeptr++ = value[0];
                *codeptr++ = value[1];
                *codeptr++ = value[2];
                *codeptr++ = value[3];
            }
        } else {
            if (opt15d2 != 0 && opt15fe != 0) {
                if (isrel(1) != 0) {
                    rel16(1);
                    ext14(1);
                    *codeptr++ = valseg[0];
                    *codeptr++ = 0;
                    *codeptr++ = value[1];
                    *codeptr++ = value[0];
                } else {
                    rlong(1);
                    xlong(1);
                    *codeptr++ = value[3];
                    *codeptr++ = value[2];
                    *codeptr++ = value[1];
                    *codeptr++ = value[0];
                }
            } else {
                rlong(1);
                xlong(1);
                *codeptr++ = value[3];
                *codeptr++ = value[2];
                *codeptr++ = value[1];
                *codeptr++ = value[0];
            }
        }
        signok = 0;
        isext[1] = 0;
        symflag[1] = 0;
        oplow[1] = 0;
        ophigh[1] = 0;
    }
    if (wsflag != 0) {
        skipws();
    }
    if (*lineptr == ',') {
        more = 1;
        lineptr++;
        skipws();
        goto next;
    }
}

/* Six byte values for other processors. Not in the tables */
dirsix()
{
    int more;

    more = 0;
    wordfmt = 1;
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 0x20;
    }
    if (autoeven != 0) {
        if (opt15d0 != 0) {
            alignpc(3);
        } else {
            alignpc(1);
        }
    }
next:
    if (*lineptr == '\n' || *lineptr == ';' || *lineptr == '*') {
        if (more != 0) {
            errsyn();
            return;
        }
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
    } else {
        exprval2();
        if (lowfirst != 0) {
            if (opt15d5 | opt15d6 | opt15d7 | opt15d8) {
                rel23(1);
                ext26(1);
                *codeptr++ = value[0];
                *codeptr++ = value[1];
                *codeptr++ = value[2];
                *codeptr++ = value[3];
                *codeptr++ = valseg[0];
                *codeptr++ = valseg[1];
            } else if (objfmt == 2) {
                objdat2();
            } else {
                ext08(1);
                rel09(1);
                *codeptr++ = value[0];
                *codeptr++ = value[1];
                *codeptr++ = value[2];
                *codeptr++ = value[3];
            }
        } else {
            if (opt15d2 != 0 && opt15fe != 0) {
                if (isrel(1) != 0) {
                    rel16(1);
                    ext14(1);
                    *codeptr++ = valseg[0];
                    *codeptr++ = 0;
                    *codeptr++ = value[1];
                    *codeptr++ = value[0];
                } else {
                    rlong(1);
                    xlong(1);
                    *codeptr++ = value[3];
                    *codeptr++ = value[2];
                    *codeptr++ = value[1];
                    *codeptr++ = value[0];
                }
            } else {
                rlong(1);
                xlong(1);
                *codeptr++ = value[3];
                *codeptr++ = value[2];
                *codeptr++ = value[1];
                *codeptr++ = value[0];
            }
        }
        signok = 0;
        isext[1] = 0;
        symflag[1] = 0;
        oplow[1] = 0;
        ophigh[1] = 0;
    }
    if (wsflag != 0) {
        skipws();
    }
    if (*lineptr == ',') {
        more = 1;
        lineptr++;
        skipws();
        goto next;
    }
}

/* Long words with other relocation records. Not in the tables */
dirlong2()
{
    int more;

    more = 0;
    wordfmt = 1;
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 4;
    }
    if (autoeven != 0) {
        alignpc(1);
    }
next:
    if (*lineptr == '\n' || *lineptr == ';' || *lineptr == '*') {
        if (more != 0) {
            errsyn();
            return;
        }
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
    } else {
        immlong();
        if (lowfirst != 0) {
            if (objfmt == 2 && isrel(1) != 0) {
                objdat2();
            } else {
                ext22(1);
                *codeptr++ = value[0];
                *codeptr++ = value[1];
                *codeptr++ = value[2];
                *codeptr++ = value[3];
            }
        } else {
            ext0d(1);
            *codeptr++ = value[3];
            *codeptr++ = value[2];
            *codeptr++ = value[1];
            *codeptr++ = value[0];
        }
        signok = 0;
        isext[1] = 0;
        symflag[1] = 0;
        oplow[1] = 0;
        ophigh[1] = 0;
    }
    if (wsflag != 0) {
        skipws();
    }
    if (*lineptr == ',') {
        more = 1;
        lineptr++;
        skipws();
        goto next;
    }
}

/* Eight byte values. Not in the tables */
dirquad()
{
    int more;

    more = 0;
    wordfmt = 1;
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel == 1) {
        cursym2[SYMF31] = cursym2[SYMF31] | 0x20;
    }
    if (autoeven != 0) {
        alignpc(1);
    }
next:
    if (*lineptr == '\n' || *lineptr == ';' || *lineptr == '*') {
        if (more != 0) {
            errsyn();
            return;
        }
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
        *codeptr++ = 0;
    } else {
        exprval2();
        if (isrel(1) != 0) {
            objdat2();
        }
        if (lowfirst != 0) {
            if (objfmt == 2 && isrel(1) != 0) {
                objdat2();
            } else {
                ext21(1);
                *codeptr++ = value[0];
                *codeptr++ = value[1];
                *codeptr++ = value[2];
                *codeptr++ = value[3];
                *codeptr++ = value[4];
                *codeptr++ = value[5];
                *codeptr++ = value[6];
                *codeptr++ = value[7];
            }
        } else {
            ext20(1);
            *codeptr++ = value[7];
            *codeptr++ = value[6];
            *codeptr++ = value[5];
            *codeptr++ = value[4];
            *codeptr++ = value[3];
            *codeptr++ = value[2];
            *codeptr++ = value[1];
            *codeptr++ = value[0];
        }
        signok = 0;
        isext[1] = 0;
        symflag[1] = 0;
        oplow[1] = 0;
        ophigh[1] = 0;
    }
    if (wsflag != 0) {
        skipws();
    }
    if (*lineptr == ',') {
        more = 1;
        lineptr++;
        skipws();
        goto next;
    }
}

/* FLOAT, four bytes */
dirfloat()
{
    int more;

    more = 0;
    wordfmt = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel != 0) {
        cursym2[SYMF31] = cursym2[SYMF31] | 2;
    }
    if (autoeven != 0) {
        if (opt15d0 != 0) {
            alignpc(3);
        } else {
            alignpc(1);
        }
    }
next:
    if (*lineptr == '\n' || *lineptr == ';' || *lineptr == '*') {
        if (more != 0) {
            errsyn();
            return;
        }
        for (g_count = 0; g_count <= 3; g_count++) {
            *codeptr++ = 0;
        }
    } else {
        fpkind = 7;
        getfloat();
        if (lowfirst == 0) {
            for (g_count = 3; g_count >= 0; g_count--) {
                *codeptr++ = value[g_count];
            }
        } else {
            for (g_count = 0; g_count <= 3; g_count++) {
                *codeptr++ = value[g_count];
            }
        }
        signok = 0;
        isext[1] = 0;
        symflag[1] = 0;
        oplow[1] = 0;
        ophigh[1] = 0;
    }
    if (wsflag != 0) {
        skipws();
    }
    if (*lineptr == ',') {
        more = 1;
        lineptr++;
        skipws();
        goto next;
    }
}

/* DOUBLE, eight bytes */
dirdoubl()
{
    int more;

    more = 0;
    wordfmt = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel != 0) {
        cursym2[SYMF31] = cursym2[SYMF31] | 4;
    }
    if (autoeven != 0) {
        if (opt15d0 != 0) {
            alignpc(3);
        } else {
            alignpc(1);
        }
    }
next:
    if (*lineptr == '\n' || *lineptr == ';' || *lineptr == '*') {
        if (more != 0) {
            errsyn();
            return;
        }
        for (g_count = 0; g_count <= 7; g_count++) {
            *codeptr++ = 0;
        }
    } else {
        fpkind = 4;
        getfloat();
        if (lowfirst == 0) {
            for (g_count = 7; g_count >= 0; g_count--) {
                *codeptr++ = value[g_count];
            }
        } else {
            for (g_count = 0; g_count <= 7; g_count++) {
                *codeptr++ = value[g_count];
            }
        }
        signok = 0;
        isext[1] = 0;
        symflag[1] = 0;
        oplow[1] = 0;
        ophigh[1] = 0;
    }
    if (wsflag != 0) {
        skipws();
    }
    if (*lineptr == ',') {
        more = 1;
        lineptr++;
        skipws();
        goto next;
    }
}

/* ASCII, characters up to a | or the end of the line */
dirascii()
{
    bytefmt = 1;
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 1;
    }
    while (*lineptr != '|' && *lineptr != '\n') {
        g_char = *lineptr;
        lineptr++;
        if (highbit != 0) {
            g_char = g_char | 0x80;
        }
        g_char = (g_char & andmask) | ormask;
        *codeptr++ = g_char;
    }
    if (*lineptr == '|') {
        lineptr++;
    }
}

/* FCC, characters between two equal delimiters */
dirfcc()
{
    bytefmt = 1;
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 1;
    }
    g_char = *lineptr;
    lineptr++;
    while (*lineptr != '\n' && *lineptr != g_char) {
        *codeptr++ = *lineptr++;
    }
    if (*lineptr == g_char) {
        lineptr++;
    }
}

/* DATE, the date and time as a string */
dirdate()
{
    flag3282 = 1;
    bytefmt = 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 1;
    }
    g_count = 0;
    while (datestr[g_count] != 0) {
        *codeptr++ = datestr[g_count];
        g_count++;
    }
    *codeptr++ = 0;
}

/* BLKB, DS.B, DCB.B, a block of bytes */
dirblkb()
{
    macline = 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 1;
    }
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    symok = 1;
    uword();
    chkext(1);
    itemp = value[1] << 8;
    itemp &= 0xFF00;
    itemp2 = value[0];
    itemp2 &= 0xFF;
    blkcount = itemp | itemp2;
    fcarry = 0;
    for (g_count = 0; g_count != 10; g_count++) {
        itemp = value[g_count];
        itemp &= 0xFF;
        itemp2 = sectoff[g_count];
        itemp2 &= 0xFF;
        itemp = itemp + itemp2 + fcarry;
        sectoff[g_count] = itemp;
        if ((itemp & 0x100) == 0x100) {
            fcarry = 1;
        } else {
            fcarry = 0;
        }
    }
    flag32ab = 1;
    for (g_count = 0; g_count != 10; g_count++) {
        altaddr[g_count] = locctr[g_count];
    }
    if (pass == 1) {
        g_long = blkcount;
        addval(locctr, g_long, 10);
    }

    /* Fill value */
    skipws();
    value[0] = 0;
    if (*lineptr == ',') {
        lineptr++;
        skipws();
        immbyte();
    }
    if (blkcount != 0) {
        flag3294 = 1;
    }
    if (pass == 2) {
        while (blkcount != 0) {
            g_count = BLKMAX;
            g_char = value[0];
            while (blkcount != 0 && g_count != 0) {
                *codeptr++ = g_char;
                g_count--;
                blkcount--;
            }
            g_long = codeptr - codebuf;
            addval(locctr, g_long, 10);
            objrec();
            if (objerror == 1) {
                goto done;
            }
            codeptr = codebuf;
        }
        if (codeptr != codebuf) {
            g_long = codeptr - codebuf;
            addval(locctr, g_long, 10);
            objrec();
            if (objerror == 1) {
                goto done;
            }
            codeptr = codebuf;
        }
    }
done:;
}

/* BLKW, DS.W, DCB.W, a block of words */
dirblkw()
{
    macline = 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 2;
    }
    if (autoeven != 0) {
        alignpc(1);
    }
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    symok = 1;
    uword();
    chkext(1);
    itemp = value[1] << 8;
    itemp &= 0xFF00;
    itemp2 = value[0];
    itemp2 &= 0xFF;
    blkcount = itemp | itemp2;
    blkcount <<= 1;
    fcarry = 0;
    for (g_index = 0; g_index != 2; g_index++) {
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = value[g_count];
            itemp &= 0xFF;
            itemp2 = sectoff[g_count];
            itemp2 &= 0xFF;
            itemp = itemp + itemp2 + fcarry;
            sectoff[g_count] = itemp;
            if ((itemp & 0x100) == 0x100) {
                fcarry = 1;
            } else {
                fcarry = 0;
            }
        }
    }
    flag32ab = 1;
    for (g_count = 0; g_count != 10; g_count++) {
        altaddr[g_count] = locctr[g_count];
    }
    if (pass == 1) {
        g_long = blkcount;
        addval(locctr, g_long, 10);
    }

    /* Fill value */
    skipws();
    value[0] = 0;
    value[1] = 0;
    if (*lineptr == ',') {
        opnum++;
        lineptr++;
        skipws();
        immword();
        chkext(2);
    }
    if (blkcount != 0) {
        flag3294 = 1;
    }
    if (pass == 2) {
        while (blkcount != 0) {
            g_count = BLKMAX;
            if (lowfirst != 0) {
                g_char = value[0];
                g_char2 = value[1];
            } else {
                g_char = value[1];
                g_char2 = value[0];
            }
            while (blkcount != 0 && g_count != 0) {
                *codeptr++ = g_char;
                *codeptr++ = g_char2;
                g_count -= 2;
                blkcount -= 2;
            }
            g_long = codeptr - codebuf;
            addval(locctr, g_long, 10);
            objrec();
            if (objerror == 1) {
                goto done;
            }
            codeptr = codebuf;
        }
        if (codeptr != codebuf) {
            g_long = codeptr - codebuf;
            addval(locctr, g_long, 10);
            objrec();
            if (objerror == 1) {
                goto done;
            }
            codeptr = codebuf;
        }
    }
done:;
}

/* BLKL, DS.L, DCB.L, a block of long words */
dirblkl()
{
    macline = 1;
    if (haslabel == 1) {
        cursym2[SYMF2F] = cursym2[SYMF2F] | 4;
    }
    if (autoeven != 0) {
        if (opt15d0 != 0) {
            alignpc(3);
        } else {
            alignpc(1);
        }
    }
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    symok = 1;
    uword();
    chkext(1);
    itemp = value[1] << 8;
    itemp &= 0xFF00;
    itemp2 = value[0];
    itemp2 &= 0xFF;
    blkcount = itemp | itemp2;
    blkcount <<= 2;
    fcarry = 0;
    for (g_index = 0; g_index != 4; g_index++) {
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = value[g_count];
            itemp &= 0xFF;
            itemp2 = sectoff[g_count];
            itemp2 &= 0xFF;
            itemp = itemp + itemp2 + fcarry;
            sectoff[g_count] = itemp;
            if ((itemp & 0x100) == 0x100) {
                fcarry = 1;
            } else {
                fcarry = 0;
            }
        }
    }
    flag32ab = 1;
    for (g_count = 0; g_count != 10; g_count++) {
        altaddr[g_count] = locctr[g_count];
    }
    if (pass == 1) {
        g_long = blkcount;
        addval(locctr, g_long, 10);
    }

    /* Fill value */
    skipws();
    value[0] = 0;
    value[1] = 0;
    value[2] = 0;
    value[3] = 0;
    if (*lineptr == ',') {
        lineptr++;
        skipws();
        immlong();
        chkext(2);
    }
    if (blkcount != 0) {
        flag3294 = 1;
    }
    if (pass == 2) {
        while (blkcount != 0) {
            g_count = BLKMAX;
            if (lowfirst != 0) {
                g_char = value[0];
                g_char2 = value[1];
                g_char3 = value[2];
                g_char4 = value[3];
            } else {
                g_char = value[3];
                g_char2 = value[2];
                g_char3 = value[1];
                g_char4 = value[0];
            }
            while (blkcount != 0 && g_count != 0) {
                *codeptr++ = g_char;
                *codeptr++ = g_char2;
                *codeptr++ = g_char3;
                *codeptr++ = g_char4;
                g_count -= 4;
                blkcount -= 4;
            }
            g_long = codeptr - codebuf;
            addval(locctr, g_long, 10);
            objrec();
            if (objerror == 1) {
                goto done;
            }
            codeptr = codebuf;
        }
        if (codeptr != codebuf) {
            g_long = codeptr - codebuf;
            addval(locctr, g_long, 10);
            objrec();
            if (objerror == 1) {
                goto done;
            }
            codeptr = codebuf;
        }
    }
done:;
}

/* DS, DEFS, reserve bytes without filling them */
dirds()
{
    long part;

    flag32c8 = 1;
    if (haslabel == 1) {
        cursym2[SYMF2E] = cursym2[SYMF2E] | 0x40;
    }
    symok = 1;
    exprval();
    chkext(1);
    flag3294 = 1;
    macline = 1;

    /* Record 5 gives the linker the new address */
    p2end = p2beg;
    *p2end++ = 5;
    for (g_count = 0; g_count != 2; g_count++) {
        *p2end++ = locseg[g_count];
    }
    fcarry = 0;
    for (g_count = 0; g_count != 10; g_count++) {
        itemp = value[g_count];
        itemp &= 0xFF;
        itemp2 = sectoff[g_count];
        itemp2 &= 0xFF;
        itemp += itemp2 + fcarry;
        sectoff[g_count] = itemp;
        if ((itemp & 0x100) == 0x100) {
            fcarry = 1;
        } else {
            fcarry = 0;
        }
    }
    itemp = value[0];
    itemp &= 0xFF;
    itemp2 = value[1];
    itemp2 &= 0xFF;
    fbyte = value[2];
    fbyte &= 0xFF;
    fshift = value[3];
    fshift &= 0xFF;
    g_long = fshift;
    g_long <<= 24;
    part = g_long;
    g_long2 = part;
    g_long = fbyte;
    g_long <<= 16;
    part = g_long;
    g_long2 |= part;
    g_long = itemp2;
    g_long <<= 8;
    part = g_long;
    g_long2 |= part | itemp;
    flag32ab = 1;
    for (g_count = 0; g_count != 10; g_count++) {
        altaddr[g_count] = locctr[g_count];
    }
    addval(locctr, g_long2, 10);
    for (g_count = 0; g_count != 10; g_count++) {
        *p2end++ = locctr[g_count];
    }
}

/* ORG */
dirorg()
{
    macline = 1;
    if (sectflag & 4) {
        errorgof();
    }
    if (sectflag & 0x10) {
        errorgin();
    }
    if (haslabel != 0) {
        errlabel();
    }
    symok = 1;
    exprval();
    chkext(1);
    p2end = p2beg;
    *p2end++ = 5;
    for (g_count = 0; g_count != 2; g_count++) {
        locseg[g_count] = valseg[g_count];
        *p2end++ = valseg[g_count];
        if (flag3294 == 0) {
            secttab[cursect].seg[g_count] = valseg[g_count];
        }
    }

    /* Move the offset in the section by the same distance */
    if (flag3294 == 1) {
        fcarry = 0;
        borrow = 0;
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = value[g_count];
            itemp &= 0xFF;
            itemp2 = locctr[g_count];
            itemp2 &= 0xFF;
            fbyte = itemp - itemp2 - borrow;
            if ((fbyte & 0x100) == 0x100) {
                borrow = 1;
            } else {
                borrow = 0;
            }
            fshift = sectoff[g_count];
            fshift &= 0xFF;
            fshift += (fbyte & 0xFF) + fcarry;
            sectoff[g_count] = fshift;
            if ((fshift & 0x100) == 0x100) {
                fcarry = 1;
            } else {
                fcarry = 0;
            }
        }
    }
    for (g_count = 0; g_count != 10; g_count++) {
        locctr[g_count] = value[g_count];
        *p2end++ = value[g_count];
        if (flag3294 == 0) {
            secttab[cursect].val[g_count] = value[g_count];
        }
    }

    /* The symbol of the section gets its address */
    clrval();
    for (g_count = 0; g_count != SYMLEN; g_count++) {
        value[g_count] = secttab[cursect].name[g_count];
    }
    value[g_count] = 0;
    g_count = lookup(value);
    if (g_count != 0) {
        for (g_count = 0; g_count != 2; g_count++) {
            cursym->seg[g_count] = secttab[cursect].seg[g_count];
        }
        for (g_count = 0; g_count != 10; g_count++) {
            cursym->val[g_count] = secttab[cursect].val[g_count];
        }
    }
}

/* END, with an optional entry address */
dirend()
{
    if (lstreloc != 0) {
        noaddr = 1;
    }
    if (*lineptr != '\n' && *lineptr != ';' && *lineptr != '*') {
        symok = 1;
        exprval();
        hasentry = 1;
        for (g_count = 0; g_count != 2; g_count++) {
            entseg[g_count] = valseg[g_count];
        }
        for (g_count = 0; g_count != 10; g_count++) {
            entval[g_count] = value[g_count];
        }
        chkext(1);
        g_count = isrel(1);
        if (g_count == 1) {
            enttype = 2;
            entsect = opsect[1];
        }
    }
    eofflag = 1;
}

/* EXIT "text", stop with an error message */
direxit()
{
    skipws();
    if (*lineptr == '"') {
        lineptr++;
    } else {
        errsyn();
    }
    g_count = 0;
    while (g_count != EXITMAX && *lineptr != '"') {
        exitmsg[g_count] = *lineptr++;
        g_count++;
    }
    exitmsg[g_count] = 0;
    errexit();
    flag15f6 = 1;
}

/* EQU, EQUAL and = */
direqu()
{
    noaddr = 1;
    showequ = 1;
    symok = 1;
    flag32c8 = 1;
    secttab[cursect].f43 = 1;
    secttab[cursect].flags = secttab[cursect].flags | 1;
    if (haslabel == 0) {
        errnolbl();
    } else {
        if (secttype & 1) {
            if (opt15de == 0) {
                immbyte();
            } else {
                immword();
                if (symflag[1] != 0 && value[1] != optbyte) {
                    errpage();
                }
            }
        } else if ((secttype & 2) || (secttype & 4)) {
            if (secttype & 4) {
                exprval3();
                if (symflag[1] != 0) {
                    if ((value[3] & value[2] & 0xFF) == 0xFF) {
                        if ((value[1] & 0x80) == 0) {
                            errbig();
                        }
                    } else {
                        errbig();
                    }
                }
            } else {
                exprword();
            }
        } else {
            exprval2();
        }
        chkext(1);
        for (g_count = 0; g_count != 2; g_count++) {
            equseg[g_count] = valseg[g_count];
            if (pass == 1) {
                *(cursym2 + SYMSEG + g_count) = valseg[g_count];
            } else {
                if (*(cursym2 + SYMSEG + g_count) != valseg[g_count]) {
                    errphase();
                }
            }
        }
        for (g_count = 0; g_count != 10; g_count++) {
            equval[g_count] = value[g_count];
            if (pass == 1) {
                *(cursym2 + SYMVAL + g_count) = value[g_count];
            } else {
                if (*(cursym2 + SYMVAL + g_count) != value[g_count]) {
                    errphase();
                }
            }
        }
        cursym2[SYMF2D] = cursym2[SYMF2D] | 4;
        cursym2[SYMSECT] = opsect[1];
        if (symflag[1] != 0) {
            cursym2[SYMF2D] = cursym2[SYMF2D] | 1;
        } else {
            cursym2[SYMF2D] = cursym2[SYMF2D] & 0xFE;
        }
        if (isext[1] != 0) {
            cursym2[SYMF2D] = cursym2[SYMF2D] | 3;
        }
        if (symb32[1] == 0) {
            cursym2[SYMF32] = cursym2[SYMF32] & 0xFB;
        }
        if (symbit1[1] != 0) {
            cursym2[SYMF2E] = cursym2[SYMF2E] | 1;
        } else if (symbit8[1] != 0) {
            cursym2[SYMF2E] = cursym2[SYMF2E] | 8;
        } else if (undef1[1] != 0) {
            cursym2[SYMF2E] = cursym2[SYMF2E] | 2;
        } else if (undef2[1] != 0) {
            cursym2[SYMF2E] = cursym2[SYMF2E] | 4;
        } else if (symb10[1] != 0) {
            cursym2[SYMF2E] = cursym2[SYMF2E] | 0x10;
        } else if (symb20[1] != 0) {
            cursym2[SYMF2E] = cursym2[SYMF2E] | 0x20;
        }
        if (opt15d5 == 1 || opt15d6 == 1 || opt15d7 == 1 || opt15d8 == 1) {
            if (symkind[1] == 1) {
                cursym2[SYMF2F] = cursym2[SYMF2F] | 1;
            } else if (symkind[1] == 2) {
                cursym2[SYMF2F] = cursym2[SYMF2F] | 2;
            } else if (symkind[1] == 3) {
                cursym2[SYMF2F] = cursym2[SYMF2F] | 4;
            } else if (symkind[1] == 9) {
                cursym2[SYMF2F] = cursym2[SYMF2F] | 0x20;
            }
        }
    }
}

/* SET, VAR, DEFL, a value that can change */
dirset()
{
    noaddr = 1;
    showequ = 1;
    flag32c8 = 1;
    symok = 1;
    if (haslabel == 0) {
        errnolbl();
    } else {
        secttab[cursect].f43 = 1;
        secttab[cursect].flags = secttab[cursect].flags | 1;
        if (secttype & 1) {
            if (opt15de == 0) {
                immbyte();
            } else {
                immword();
                if (symflag[1] != 0 && value[1] != optbyte) {
                    errpage();
                }
            }
        } else if ((secttype & 2) || (secttype & 4)) {
            if (secttype & 4) {
                exprval3();
                if (symflag[1] == 0) {
                    if ((value[3] & value[2] & 0xFF) == 0xFF) {
                        if ((value[1] & 0x80) == 0) {
                            errbig();
                        }
                    } else {
                        errbig();
                    }
                }
            } else {
                exprword();
            }
        } else {
            exprval2();
        }
        chkext(1);
        if (symb32[1] == 0) {
            cursym2[SYMF32] = cursym2[SYMF32] & 0xFB;
        } else {
            cursym2[SYMF32] = cursym2[SYMF32] | 4;
        }
        for (g_count = 0; g_count != 2; g_count++) {
            equseg[g_count] = valseg[g_count];
            *(cursym2 + SYMSEG + g_count) = valseg[g_count];
        }
        for (g_count = 0; g_count != 10; g_count++) {
            equval[g_count] = value[g_count];
            *(cursym2 + SYMVAL + g_count) = value[g_count];
        }
        cursym2[SYMF2D] = cursym2[SYMF2D] | 8;
        cursym2[SYMSECT] = opsect[1];
        if (symflag[1] == 1) {
            cursym2[SYMF2D] = cursym2[SYMF2D] | 1;
        } else {
            cursym2[SYMF2D] = cursym2[SYMF2D] & 0xFE;
        }
        if (isext[1] == 1) {
            cursym2[SYMF2D] = cursym2[SYMF2D] | 2;
        }
        if (opt15d5 == 1 || opt15d6 == 1 || opt15d7 == 1 || opt15d8 == 1) {
            if (symkind[1] == 1) {
                cursym2[SYMF2F] = cursym2[SYMF2F] | 1;
            } else if (symkind[1] == 2) {
                cursym2[SYMF2F] = cursym2[SYMF2F] | 2;
            } else if (symkind[1] == 3) {
                cursym2[SYMF2F] = cursym2[SYMF2F] | 4;
            }
        }
    }
}

/* GLOBALS ON or OFF, make all labels global */
dirglobs()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        flag1606 = 1;
    } else {
        flag1606 = 0;
    }
}

/* SPACES ON or OFF, allow blanks inside operands */
dirspace()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        wsflag = 1;
    } else {
        wsflag = 0;
    }
}

/* MACFIRST ON or OFF, look for macros before instructions */
dirmcfst()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        macfirst = 1;
    } else {
        macfirst = 0;
    }
}

/* EVEN ON or OFF, align words and long words */
direven()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        autoeven = 1;
    } else {
        autoeven = 0;
    }
}

/* ABSOLUTE, labels are absolute */
dirabs()
{
    absmode = 1;
    g_ptr = hashtab['$'].blk[0];
    g_ptr[SYMF2D] = g_ptr[SYMF2D] & 0xFE;
}

/* RELATIVE, labels are relative to their section */
dirrel()
{
    absmode = 0;
    g_ptr = hashtab['$'].blk[0];
    g_ptr[SYMF2D] = g_ptr[SYMF2D] | 1;
}

/* LEADZERO ON or OFF */
dirlead0()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        flag1603 = 1;
    } else {
        flag1603 = 0;
    }
}

/* TWOCHAR ON or OFF */
dir2char()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        flag3290 = 1;
    } else {
        flag3290 = 0;
    }
}

/* LLCHAR, the character that marks local labels */
dirllchr()
{
    noaddr = 1;
    locchar = *lineptr;
    if (*lineptr != '\n') {
        lineptr++;
    } else {
        erridch();
    }
}

/* LIST, LIST ON or LIST OFF */
dirlist()
{
    int on;

    on = 1;
    noaddr = 1;
    if ((*lineptr & UPPER) == 'O' && (lineptr[1] & UPPER) == 'N') {
        g_char = lineptr[2];
        g_count = endword(g_char);
        if (g_count != 0) {
            lineptr += 2;
        }
    } else if ((*lineptr & UPPER) == 'O' && (lineptr[1] & UPPER) == 'F' &&
               (lineptr[2] & UPPER) == 'F') {
        if (lstmode == 4) {
            lstlines--;
        }
        g_char = lineptr[3];
        g_count = endword(g_char);
        if (g_count != 0) {
            on = 0;
            lineptr += 3;
        }
    } else {
        on = 1;
    }
    if ((lstmode == 4 && pass == 2) || (pass == 1 && lsterror == 1)) {
        if (on == 1) {
            lstflags = lstfcond;
        } else {
            lstflags = 0;
            flag327a = 1;
        }
    }
}

/* CONDLIST ON or OFF, list lines of false conditionals */
dircdlst()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        condlst = 1;
    } else {
        condlst = 0;
    }
}

/* MACLIST ON or OFF, list macro expansions */
dirmclst()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        lstmac = 1;
    } else {
        lstmac = 0;
    }
}

/* ASCLIST ON or OFF, list all bytes of a string */
dirascls()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        asclst = 1;
    } else {
        asclst = 0;
    }
}

/* PASS1 ON or OFF, list pass 1 */
dirpass1()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        lsterror = 1;
        lstflags = lstfcond;
    } else {
        lsterror = 0;
        lstflags = 0;
    }
    flag327a = 1;
}

/* SYMBOLS, write all symbols to the object file */
dirsyms()
{
    noaddr = 1;
    symsout = 1;
}

/* FILLCHAR */
dirfill()
{
    noaddr = 1;
    immbyte();
    fillchar = value[0];
}

/* RECSIZE */
dirrecsz()
{
    noaddr = 1;
    ubyte();
    if (value[0] == 0) {
        errarg();
    }
    recsize = value[0];
}

/* COMREC "text" */
dircomrc()
{
    noaddr = 1;
    if (*lineptr != '"') {
        errsyn();
    } else {
        namflag = 1;
        g_count = 0;
        lineptr++;
        while (*lineptr != '"' && *lineptr != '\n' && g_count != RECMAX) {
            recname[g_count] = *lineptr++;
            g_count++;
        }
        if (*lineptr != '"') {
            errsyn();
        }
        recname[g_count] = 0;
        while (*lineptr != ' ' && *lineptr != '\t' && *lineptr != '\n') {
            lineptr++;
        }
    }
}

/* OPTIONS, letters for the linker with commas between them */
diropt()
{
    noaddr = 1;
    g_count = 0;
    while (g_count != OPTMAX && endword(*lineptr) == 0) {
        g_char2 = *lineptr;
        g_char = letter(*lineptr++);
        switch (g_char) {
        case 'M':
        case 'N':
        case 'Z':
            /* These need all symbols */
            symsout = 1;
        case 'D':
        case 'P':
        case 'S':
        case 'A':
        case 'X':
        case 'H':
        case 'E':
        case 'T':
        case '1':
        case '2':
        case '3':
            linkopts[g_count] = g_char2;
            break;
        default:
            errarg();
            goto next;
            break;
        }
    next:
        skipws();
        if (*lineptr == ',') {
            lineptr++;
            skipws();
        }
        g_count++;
    }
}

/* LINKLIST, let the linker put the final addresses into the listing */
dirlnkls()
{
    noaddr = 1;
    if (flag1602 != 0) {
        errmsrel();
    } else if (objfmt == 1) {
        if (pass == 1 && (lstfcond & 4) && (lstmode2 & 6)) {
            lstreloc = 1;
        }
    } else {
        errmsrel();
        flag1602 = 1;
    }
}

/* Read ON or OFF. Returns 1 for ON */
int getonoff()
{
    int on;

    on = 0;
    if ((*lineptr & UPPER) == 'O' && (lineptr[1] & UPPER) == 'N') {
        g_char = lineptr[2];
        g_count = endword(g_char);
        if (g_count != 1) {
            errarg();
        } else {
            on = 1;
            lineptr += 2;
        }
    } else if ((*lineptr & UPPER) == 'O' && (lineptr[1] & UPPER) == 'F' &&
               (lineptr[2] & UPPER) == 'F') {
        g_char = lineptr[3];
        g_count = endword(g_char);
        if (g_count != 1) {
            errarg();
        }
        lineptr += 3;
    } else {
        errarg();
    }
    return on;
}

/* RADIX, the base of numbers without a letter */
dirradix()
{
    noaddr = 1;
    defradix = getradix();
}

/* Sets the other base. Not in the tables */
dirradx2()
{
    noaddr = 1;
    radix = getradix();
}

/* Read a base as a letter or number. Returns 0 for decimal */
int getradix()
{
    if (endword(*lineptr) == 1) {
        return 0;
    }
    g_char = letter(*lineptr++);
    switch (g_char) {
    case 'B':
    case '2':
        return 2;
    case 'Q':
    case 'O':
    case '8':
        return 8;
    case 'D':
        return 0;
    case 'H':
        return 16;
    }
    if (g_char == '1' && *lineptr == '0') {
        lineptr++;
        return 0;
    }
    if (g_char == '1' && *lineptr == '6') {
        lineptr++;
        return 16;
    }
    errarg();
    return 0;
}

/* GLOBAL, names with commas between them */
dirglob()
{
    char c;
    int found;
    int done;

    noaddr = 1;
    done = 0;
    if (pass == 1) {
        noopnd = 1;
    } else {
        while (done == 0) {
            clrval();
            skipws();
            g_ptr = value;
            c = *lineptr;
            while (c != ' ' && c != '\t' && c != '\n' && c != ',' && c != ';' && c != '*') {
                *g_ptr++ = c;
                lineptr++;
                c = *lineptr;
            }
            found = lookup(value);
            if (found != 1) {
                errundef();
            } else {
                g_ptr = &cursym->f2d;
                if (*g_ptr & 2) {
                    errilext();
                }
                if ((*g_ptr & 0x10) == 0) {
                    nexts++;
                    *g_ptr = *g_ptr | 0x10;
                }
            }
            skipws();
            if (c == ',') {
                lineptr++;
            } else {
                done = 1;
            }
        }
    }
}

/* IF, IFNZ, IFN, COND, IFTRUE, IFNFALSE, the value is not 0 */
dirif()
{
    condnew();
    if (condflag == 0) {
        symfound = 1;
        exprval2();
        if (symfound == 0) {
            errundef();
        } else {
            chkext(1);
            g_char = 0;
            for (g_count = 0; g_count != 10; g_count++) {
                g_char = g_char | value[g_count];
            }
            if (g_char == 0) {
                condpush();
            }
        }
    }
}

/* IFZ, IFE, IFFALSE, IFNTRUE, the value is 0 */
dirifz()
{
    condnew();
    if (condflag == 0) {
        symfound = 1;
        exprval2();
        if (symfound == 0) {
            errundef();
        } else {
            chkext(1);
            g_char = 0;
            for (g_count = 0; g_count != 10; g_count++) {
                g_char = g_char | value[g_count];
            }
            if (g_char != 0) {
                condpush();
            }
        }
    }
}

/* IFDEF */
dirifdef()
{
    condnew();
    flag32b5 = 0;
    flag32b6 = 1;
    flag32cd = 1;
    if (condflag == 0) {
        undefd[opnum] = 0;
        symfound = 1;
        exprval2();
        if (symfound == 0 || undefd[opnum] == 1) {
            condpush();
        }
    }
}

/* IFNDEF */
dirifnd()
{
    condnew();
    flag32b5 = 0;
    flag32b6 = 1;
    flag32cd = 1;
    if (condflag == 0) {
        undefd[opnum] = 0;
        symfound = 1;
        exprval2();
        if (symfound == 1 && undefd[opnum] == 0) {
            condpush();
        }
    }
}

/* IFEXT, the symbol is external */
dirifext()
{
    condnew();
    if (condflag == 0) {
        symfound = 0;
        exprval2();
        if (symfound == 0 || (symfound == 1 && isext[1] == 0)) {
            condpush();
        }
    }
}

/* IFNEXT */
dirifnex()
{
    condnew();
    if (condflag == 0) {
        symfound = 0;
        exprval2();
        if (symfound == 1 && isext[1] != 0) {
            condpush();
        }
    }
}

/* IFREL, IFNABS, the value is relative to a section */
dirifrel()
{
    condnew();
    if (condflag == 0) {
        symfound = 0;
        exprval2();
        if (isext[1] != 0) {
            errilext();
        }
        if (isrel(1) == 0) {
            condpush();
        }
    }
}

/* IFABS, IFNREL */
dirifabs()
{
    condnew();
    if (condflag == 0) {
        symfound = 0;
        exprval2();
        if (isext[1] != 0) {
            errilext();
        }
        if (isrel(1) != 0) {
            condpush();
        }
    }
}

/* IFSAME, IFNDIFF, two strings are equal */
dirifsam()
{
    condnew();
    if (condflag == 0) {
        g_count = samestr();
        if (g_count == 0) {
            condpush();
        }
    }
}

/* IFDIFF, IFNSAME */
dirifdif()
{
    condnew();
    if (condflag == 0) {
        g_count = samestr();
        if (g_count != 0) {
            condpush();
        }
    }
}

/* IFMA n, the macro call has argument n */
dirifma()
{
    condnew();
    if (condflag == 0) {
        g_count = hasarg();
        if (g_count == 0) {
            condpush();
        }
    }
}

/* IFNMA */
dirifnma()
{
    condnew();
    if (condflag == 0) {
        g_count = hasarg();
        if (g_count != 0) {
            condpush();
        }
    }
}

/* ELSE */
direlse()
{
    noaddr = 1;
    condline = 1;
    if (condlst == 0) {
        nolist = 1;
    }
    if (elslevel == iflevel) {
        if ((condstk[0] & 1) == 1) {
            condpop();
        } else {
            condpush();
            elslevel = iflevel;
        }
    }
}

/* ENDC, ENDIF */
direndc()
{
    noaddr = 1;
    condline = 1;
    if (condlst == 0) {
        nolist = 1;
    }
    if (elslevel == iflevel) {
        condpop();
        elslevel--;
    }
    iflevel--;
    if (iflevel & 0x80) {
        errcond();
    }
}

/* Start a conditional. Sets condflag when the lines are skipped already */
condnew()
{
    condflag = 0;
    noaddr = 1;
    symok = 1;
    condline = 1;
    flag32b5 = 1;
    iflevel++;
    if ((condstk[0] & 1) != 0) {
        condflag = 1;
        noopnd = 1;
    } else {
        elslevel++;
    }
}

/*
 * Compare the two strings of IFSAME. Quotes are optional. Returns 1 when they
 * are equal.
 */
int samestr()
{
    int same;
    int differ;

    same = 0;
    if (*lineptr == '\'') {
        g_ptr = lineptr;
        while (*lineptr != ',' && *lineptr != '\n') {
            lineptr++;
        }
        if (*lineptr != ',') {
            errsyn();
            goto done;
        }
        while (*lineptr != '\'' && *lineptr != '\n') {
            lineptr++;
        }
        if (*lineptr != '\'') {
            errsyn();
            goto done;
        }
        differ = 0;
        g_ptr++;
        lineptr++;
        while (differ == 0 && *g_ptr != '\'' && *lineptr != '\'' && *lineptr != '\n') {
            if (*g_ptr != *lineptr) {
                differ = 1;
            } else {
                g_ptr++;
                lineptr++;
            }
        }
        if (*g_ptr == '\'' && *lineptr == '\'' && differ == 0) {
            g_ptr++;
            lineptr++;
            same = 1;
        }
    } else {
        g_ptr = lineptr;
        while (*lineptr != ',' && *lineptr != '\n') {
            lineptr++;
        }
        if (*lineptr != ',') {
            errsyn();
            goto done;
        }
        lineptr++;
        while (*lineptr == ' ' || *lineptr == '\t') {
            lineptr++;
        }
        differ = 0;
        while (differ == 0 && olddlm3(*g_ptr) == 0 && olddlm3(*lineptr) == 0) {
            if (*g_ptr != *lineptr) {
                differ = 1;
            } else {
                g_ptr++;
                lineptr++;
            }
        }
        if (differ == 0 && olddlm3(*g_ptr) != 0 && olddlm3(*lineptr) != 0) {
            same = 1;
        }
    }
    if (same == 0) {
        while (*lineptr != '\n') {
            lineptr++;
        }
    }
done:
    return same;
}

/*
 * Returns 1 when the macro call has the argument IFMA asks for. Argument 0 means
 * no arguments at all.
 */
int hasarg()
{
    int done;
    int result;
    int filled;

    ubyte();
    macargp = macframe + ARGS;
    itemp = value[0];
    itemp &= 0xFF;
    itemp2 = 0;
    done = 0;
    while (done == 0) {
        filled = 0;
        while (*macargp == ' ' || *macargp == '\t') {
            macargp++;
        }
        if (*macargp == ';' || *macargp == '*' || *macargp == '\n') {
            done = 1;
        } else {
            itemp2++;
            if (*macargp != ',') {
                filled = 1;
            }
        }
        if (itemp2 == itemp) {
            done = 1;
        }
        if (done == 0) {
            /* Skip the argument */
            while (*macargp != ',' && *macargp != '\n' && *macargp != ';' && *macargp != '*') {
                if (*macargp == '\'') {
                    macargp++;
                    while (*macargp != '\'') {
                        macargp++;
                    }
                } else if (*macargp == '"') {
                    macargp++;
                    while (*macargp != '"') {
                        macargp++;
                    }
                } else if (*macargp == delim1) {
                    macargp++;
                    while (*macargp != delim2 && *macargp != '\n') {
                        macargp++;
                    }
                    if (*macargp == '\n') {
                        macargp--;
                    }
                }
                macargp++;
            }
            if (*macargp == ',') {
                macargp++;
            } else {
                done = 1;
                filled = 0;
            }
        }
    }
    if (itemp2 == 0 && itemp == 0) {
        result = 1;
    } else if (itemp == 0 && itemp2 != 0) {
        result = 0;
    } else if (filled != 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

/* Skip the lines of a new conditional level */
condpush()
{
    fcarry = 1;
    for (g_count = 0; g_count != CONDLEN; g_count++) {
        itemp = condstk[g_count];
        itemp &= 0xFF;
        itemp = (itemp << 1) | fcarry;
        condstk[g_count] = itemp;
        if ((itemp & 0x100) == 0x100) {
            fcarry = 1;
        } else {
            fcarry = 0;
        }
    }
}

/* Go back to the conditional level before */
condpop()
{
    fcarry = 0;
    for (g_count = CONDLEN - 1; g_count != -1; g_count--) {
        itemp = condstk[g_count];
        itemp &= 0xFF;
        condstk[g_count] = (itemp >> 1) | fcarry;
        if ((itemp & 1) == 1) {
            fcarry = 0x80;
        } else {
            fcarry = 0;
        }
    }
}

/* PAGE, EJECT, start a new listing page */
dirpage()
{
    noaddr = 1;
    formfeed = 1;
    if (lstflags & 6) {
        lstlines = pagelen;
    }
}

/* PL, page length */
dirpl()
{
    noaddr = 1;
    uword();
    pagelen = value[0];
    pagelen &= 0xFF;
}

/* PW, page width */
dirpw()
{
    noaddr = 1;
    ubyte();
    lstwidth = value[0] - 1;
    lstwidth &= 0xFF;
    xrefcols = (lstwidth - (flag3268 + 32 + flag326a + 15)) / 7;
    xrefcols -= 1;
}

/* TOP, blank lines at the top of a page */
dirtop()
{
    noaddr = 1;
    ubyte();
    topmarg = value[0];
}

/* TITLE, HEADING */
dirtitle()
{
    noaddr = 1;
    if (*lineptr == '\n') {
        title[g_count] = '\n';
    } else {
        for (g_count = 0; g_count != 8; g_count++) {
            title[g_count] = ' ';
        }
        while (*lineptr != '\n' && g_count != TITLEMAX) {
            title[g_count] = *lineptr++;
            g_count++;
        }
        while (*lineptr != '\n') {
            lineptr++;
        }
    }
    title[g_count] = '\n';
    title[g_count + 1] = 0;
}

/* SUBTITLE, SUBTTL */
dirsttl()
{
    noaddr = 1;
    if (*lineptr == '\n') {
        subttl[g_count] = '\n';
    } else {
        for (g_count = 0; g_count != 8; g_count++) {
            subttl[g_count] = ' ';
        }
        while (*lineptr != '\n' && g_count != TITLEMAX) {
            subttl[g_count] = *lineptr++;
            g_count++;
        }
        while (*lineptr != '\n') {
            lineptr++;
        }
    }
    subttl[g_count] = '\n';
    subttl[g_count + 1] = 0;
}

/* ASK text, set the label to a digit typed by the user */
dirask()
{
    noaddr = 1;
    showequ = 1;
    if (haslabel == 0) {
        errnolbl();
    } else if (pass == 1) {
        while (*lineptr != '\n') {
            putchar(*lineptr++);
        }
        putchar(' ');
        if (argp != 0) {
            value[0] = *argp;
            argp = *argvec++;
            putchar(value[0]);
            putchar('\n');
        } else {
            readline(value);
        }
        g_char = value[0] - '0';
        for (g_count = 0; g_count != 2; g_count++) {
            equseg[g_count] = 0;
            *(cursym2 + SYMSEG + g_count) = 0;
        }
        for (g_count = 0; g_count != 10; g_count++) {
            equval[g_count] = 0;
            *(cursym2 + SYMVAL + g_count) = 0;
        }
        equval[0] = g_char;
        cursym2[SYMVAL] = g_char;
        cursym2[SYMF2D] = cursym2[SYMF2D] | 4;
        cursym2[SYMF2D] = cursym2[SYMF2D] & 0xFE;
    } else {
        for (g_count = 0; g_count != 2; g_count++) {
            equseg[g_count] = 0;
        }
        for (g_count = 0; g_count != 10; g_count++) {
            equval[g_count] = 0;
        }
        equval[0] = cursym2[SYMVAL];
        noopnd = 1;
    }
}

/* The same for any character. Not in the tables */
askchar()
{
    noaddr = 1;
    showequ = 1;
    if (haslabel == 0) {
        errnolbl();
    } else if (pass == 1) {
        while (*lineptr != '\n') {
            putchar(*lineptr++);
        }
        putchar(' ');
        if (argp != 0) {
            value[0] = *argp;
            argp = *argvec++;
            putchar(value[0]);
            putchar('\n');
        } else {
            readline(value);
        }
        g_char = letter(value[0]);
        for (g_count = 0; g_count != 2; g_count++) {
            equseg[g_count] = 0;
            *(cursym2 + SYMSEG + g_count) = 0;
        }
        for (g_count = 0; g_count != 10; g_count++) {
            equval[g_count] = 0;
            *(cursym2 + SYMVAL + g_count) = 0;
        }
        equval[0] = g_char;
        cursym2[SYMVAL] = g_char;
        cursym2[SYMF2D] = cursym2[SYMF2D] | 4;
        cursym2[SYMF2D] = cursym2[SYMF2D] & 0xFE;
    } else {
        for (g_count = 0; g_count != 2; g_count++) {
            equseg[g_count] = 0;
        }
        for (g_count = 0; g_count != 10; g_count++) {
            equval[g_count] = 0;
        }
        equval[0] = cursym2[SYMVAL];
        noopnd = 1;
    }
}

/* The same for an expression. Not in the tables */
askval()
{
    char *save;
    char text[ASKLEN];

    noaddr = 1;
    showequ = 1;
    if (haslabel == 0) {
        errnolbl();
    } else if (pass == 1) {
        while (*lineptr != '\n') {
            putchar(*lineptr++);
        }
        putchar(' ');
        if (argp != 0) {
            for (g_count = 0; argp[g_count] != 0; g_count++) {
                text[g_count] = argp[g_count];
                putchar(argp[g_count]);
            }
            text[g_count++] = '\n';
            putchar('\n');
            text[g_count] = 0;
            argp = *argvec++;
        } else {
            readline(text);
        }
        save = lineptr;
        lineptr = text;
        exprval2();
        lineptr = save;
        for (g_count = 0; g_count != 2; g_count++) {
            equseg[g_count] = valseg[g_count];
            *(cursym2 + SYMSEG + g_count) = valseg[g_count];
        }
        for (g_count = 0; g_count != 10; g_count++) {
            equval[g_count] = value[g_count];
            *(cursym2 + SYMVAL + g_count) = value[g_count];
        }
        cursym2[SYMF2D] = cursym2[SYMF2D] | 4;
        cursym2[SYMF2D] = cursym2[SYMF2D] & 0xFE;
    } else {
        for (g_count = 0; g_count != 2; g_count++) {
            equseg[g_count] = *(cursym2 + SYMSEG + g_count);
        }
        for (g_count = 0; g_count != 10; g_count++) {
            equval[g_count] = *(cursym2 + SYMVAL + g_count);
        }
        noopnd = 1;
    }
}

/* Print a text in quotes during pass 1. Not in the tables */
prtpass1()
{
    noaddr = 1;
    if (pass == 1) {
        g_char = *lineptr;
        lineptr++;
        while (*lineptr != g_char && *lineptr != '\n') {
            putchar(*lineptr++);
        }
        putchar('\n');
    }
    while (*lineptr != '\n') {
        lineptr++;
    }
    noopnd = 1;
}

/* Print a text in quotes and stop. Not in the tables */
prtstop()
{
    noaddr = 1;
    g_char = *lineptr;
    lineptr++;
    while (*lineptr != g_char && *lineptr != '\n') {
        putchar(*lineptr++);
    }
    putchar('\n');
    while (*lineptr != '\n') {
        lineptr++;
    }
    noopnd = 1;
    flag1616 = 1;
}

/* ENDS, go back to the section before */
dirends()
{
    noaddr = 1;
    clrval();
    if (sectsp == secttop) {
        errnest();
    } else {
        sectsp++;
        g_count = *sectsp;
        for (g_index = 0; secttab[g_count].name[g_index] != 0; g_index++) {
            value[g_index] = secttab[g_count].name[g_index];
        }
        symok = 1;
        g_count = lookup(value);
        if (g_count == 0) {
            printf("Internal Nested Sections Error\n");
            nerrors++;
        } else {
            cursym2 = (char *)cursym;
            flag32a7 = 1;
            setsect();
        }
    }
}

/* COMMENT, skip lines up to the next one with the same character */
dircomm()
{
    noaddr = 1;
    commch = *lineptr++;
    incomm = 1;
}

/* MACDELIM, brackets that hold a macro argument together */
dirmcdel()
{
    noaddr = 1;
    delimset = 1;
    if (*lineptr != '{' && *lineptr != '[' && *lineptr != '(') {
        errarg();
    }
    if (*lineptr == '{') {
        delim1 = '{';
        delim2 = '}';
    } else if (*lineptr == '[') {
        delim1 = '[';
        delim2 = ']';
    } else if (*lineptr == '(') {
        delim1 = '(';
        delim2 = ')';
    }
}

/* MODULE name */
dirmod()
{
    int i;

    if (objfmt != 1) {
        errmsrel();
        while (*lineptr != '\n') {
            lineptr++;
        }
    } else {
        if (haslabel != 0) {
            errlabel();
        }
        if (incflag != 0) {
            errmodin();
            flag1611 = 1;
        }
        if (modopen != 0) {
            errnoend();
            flag1611 = 1;
        }
        lineno = 1;
        modopen = 1;
        ismodule = 1;
        eofflag = 0;
        modmore = 0;
        i = 0;
        while (endword(*lineptr) == 0 && i != SYMLEN) {
            modname[i] = *lineptr;
            lineptr++;
            i++;
        }
        modname[i] = 0;
        while (endword(*lineptr) == 0) {
            lineptr++;
        }

        /* Pass 2 starts here again */
        modbeg = srcpos - srcread + (srcptr - srcbuf) - 2;
    }
}

/* ENDMOD */
direndmd()
{
    if (objfmt != 1) {
        errmsrel();
        while (*lineptr != '\n') {
            lineptr++;
        }
    } else {
        if (incflag != 0) {
            errendin();
            flag1611 = 1;
        }
        if (modopen == 0) {
            errnomod();
            flag1611 = 1;
        }
        modopen = 0;
        modmore = 1;
        eofflag = 1;
        srceof = 1;
        modnext = srcpos - srcread + (srcptr - srcbuf);
    }
}

/* MESSG, MESSAGE, print the rest of the line in pass 2 */
dirmessg()
{
    if (pass == 2) {
        while (*lineptr != '\n') {
            putchar(*lineptr++);
        }
        putchar('\n');
    }
}

/* MLIST */
dirmlist()
{
    noaddr = 1;
    lstmac = 1;
}

/* MNLIST */
dirmnlst()
{
    noaddr = 1;
    lstmac = 0;
}

/* NOLIST, NLIST */
dirnolst()
{
    noaddr = 1;
    if ((lstmode == 4 && pass == 2) || (pass == 1 && lsterror == 1)) {
        lstflags = 0;
        flag327a = 1;
    }
}

/* MASK and, or, applied to the characters of strings */
dirmask()
{
    noaddr = 1;
    immbyte();
    andmask = value[0];
    skipws();
    if (*lineptr == ',') {
        lineptr++;
    } else {
        errsyn();
        andmask = 0xFF;
        ormask = 0;
        goto done;
    }
    skipws();
    immbyte();
    ormask = value[0];
done:;
}

/* ARGCHK ON or OFF, report missing macro arguments */
dirargck()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 0) {
        fewparms = 1;
    } else {
        fewparms = 0;
    }
}

/* LONGCHK ON or OFF, check the range of 32-bit values */
dirlngck()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        chk32 = 1;
    } else {
        chk32 = 0;
    }
}

/* SQUOTE ON or OFF */
dirsquot()
{
    noaddr = 1;
    g_count = getonoff();
    if (g_count == 1) {
        flag1604 = 1;
    } else {
        flag1604 = 0;
    }
}

/* Errors of this module */
errmsrel()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL DIRECTIVE IN MICROSOFT REL FORMAT";
    }
}

errexit()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = exitmsg;
    }
}

errorgof()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ORG'S CANNOT BE USED ALONG WITH SECTION OFFSET MODIFIERS";
    }
}

errorgin()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ORG'S CANNOT BE USED ALONG WITH SECTION INDIRECT MODIFIERS";
    }
}
