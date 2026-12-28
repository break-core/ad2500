/*
 * Program entry, sections, the address and code columns of the listing, the
 * operator and directive tables, and error messages.
 *
 * Module at 00F1:0008 (linear 00F18) in the target.
 */

#include "globals.h"
#include "opvars.h"
#include "outvars.h"
#include "filevars.h"

/* Most sections a program can have */
#define MAXSECT 0x100

/* Symbol entered by addsym, 3D9E in DGROUP */
extern struct sym *cursym2;

extern addsym();
extern addval();
extern assemble();
extern chkext();
extern clrval();
extern exit();
extern int expr();
extern exprval();
extern int isrel();
extern char letter();
extern long lseek();
extern lstflush();
extern lsthead();
extern lstline();
extern objcode();
extern objrec();
extern printf();
extern puthex();
extern skipws();
extern sprintf();
extern int setsect();

/* Layout of the listing */
int codecols = 20;
int lstindnt = 40;

/* Titles */
/* clang-format off */
char banner[] = "\n                   68000 Macro Assembler  -  Version 4.05a \n                Copyright (C) 1985 by 2500 A.D. Software, Inc.\n\n";
char lsttitle[] = "\n\n\n               2500 A.D. 68000 Macro Assembler - Version 4.05a\n";
char lstrule[] = "               -----------------------------------------------\n\n";
char xrefhead[] = "Defined            Symbol Name               Value              References\n\n";
/* clang-format on */

main(argc, argv, envp)
int argc;
char **argv;
char **envp;
{
    argcnt = argc;
    argvec = argv;
    envvec = envp;
    flag15cf = 1;
    flag3266 = 3;
    flag326a = 8;
    lowfirst = 0;
    flag329f = 1;
    locchar = '?';
    flag3267 = 5;
    flag32ad = 0;
    flag1604 = 0;
    assemble();
    exit(exitcode);
}

/* Create the four standard sections */
sectinit()
{
    andmask = 0xFF;
    ormask = 0;
    *srcline = '\n';
    lineptr = srcline;
    clrval();
    g_ptr = value;
    *g_ptr++ = 'C';
    *g_ptr++ = 'O';
    *g_ptr++ = 'D';
    *g_ptr++ = 'E';
    addsym();
    for (g_count = 0; g_count != 2; g_count++) {
        cursym2->seg[g_count] = 0;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        cursym2->val[g_count] = 0;
    }
    cursym2->f2d |= 0x20;
    secttab[0].name[0] = 'C';
    secttab[0].name[1] = 'O';
    secttab[0].name[2] = 'D';
    secttab[0].name[3] = 'E';
    secttab[0].name[4] = 0;
    secttab[0].flags = 0;
    secttab[0].type = 0;

    clrval();
    g_ptr = value;
    *g_ptr++ = 'D';
    *g_ptr++ = 'A';
    *g_ptr++ = 'T';
    *g_ptr++ = 'A';
    addsym();
    for (g_count = 0; g_count != 2; g_count++) {
        cursym2->seg[g_count] = 0;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        cursym2->val[g_count] = 0;
    }
    cursym2->f2d |= 0x20;
    cursym2->sect = 1;
    secttab[1].name[0] = 'D';
    secttab[1].name[1] = 'A';
    secttab[1].name[2] = 'T';
    secttab[1].name[3] = 'A';
    secttab[1].name[4] = 0;
    secttab[1].flags = 0;
    secttab[1].type = 0;

    clrval();
    g_ptr = value;
    *g_ptr++ = 'L';
    *g_ptr++ = 'O';
    *g_ptr++ = 'W';
    *g_ptr++ = '3';
    *g_ptr++ = '2';
    *g_ptr++ = 'K';
    addsym();
    for (g_count = 0; g_count != 2; g_count++) {
        cursym2->seg[g_count] = 0;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        cursym2->val[g_count] = 0;
    }
    cursym2->f2d |= 0x20;
    cursym2->sect = 2;
    secttab[2].name[0] = 'L';
    secttab[2].name[1] = 'O';
    secttab[2].name[2] = 'W';
    secttab[2].name[3] = '3';
    secttab[2].name[4] = '2';
    secttab[2].name[5] = 'K';
    secttab[2].name[6] = 0;
    secttab[2].flags = 0;
    secttab[2].type = 2;

    clrval();
    g_ptr = value;
    *g_ptr++ = 'H';
    *g_ptr++ = 'I';
    *g_ptr++ = 'G';
    *g_ptr++ = 'H';
    *g_ptr++ = '3';
    *g_ptr++ = '2';
    *g_ptr++ = 'K';
    addsym();
    for (g_count = 0; g_count != 2; g_count++) {
        cursym2->seg[g_count] = 0;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        cursym2->val[g_count] = 0;
    }
    cursym2->f2d |= 0x20;
    cursym2->sect = 3;
    secttab[3].name[0] = 'H';
    secttab[3].name[1] = 'I';
    secttab[3].name[2] = 'G';
    secttab[3].name[3] = 'H';
    secttab[3].name[4] = '3';
    secttab[3].name[5] = '2';
    secttab[3].name[6] = 'K';
    secttab[3].name[7] = 0;
    secttab[3].flags = 0;
    secttab[3].type = 4;
}

/* Set the standard sections back to address 0 */
sectrst()
{
    wsflag = 0;
    for (g_count = 0; g_count != 10; g_count++) {
        secttab[0].off[g_count] = 0;
        secttab[0].val[g_count] = 0;
        secttab[0].loc[g_count] = 0;
        secttab[1].off[g_count] = 0;
        secttab[1].val[g_count] = 0;
        secttab[1].loc[g_count] = 0;
        secttab[2].off[g_count] = 0;
        secttab[2].val[g_count] = 0;
        secttab[2].loc[g_count] = 0;
        secttab[3].off[g_count] = 0;
        secttab[3].val[g_count] = 0;
        secttab[3].loc[g_count] = 0;
    }
    for (g_count = 0; g_count != 2; g_count++) {
        secttab[0].seg[g_count] = 0;
        secttab[0].locseg[g_count] = 0;
        secttab[1].seg[g_count] = 0;
        secttab[1].locseg[g_count] = 0;
        secttab[2].seg[g_count] = 0;
        secttab[2].locseg[g_count] = 0;
        secttab[3].seg[g_count] = 0;
        secttab[3].locseg[g_count] = 0;
    }
    nsect = 4;
    secttab[0].f43 = 0;
    secttab[1].f43 = 0;
    secttab[2].f43 = 0;
    secttab[3].f43 = 0;
    flag3294 = 0;
    flag3290 = 1;
    flag32c6 = 1;
    autoeven = 1;
    flag1604 = 0;
}

/* Reset the symbols of the standard sections for pass 2 */
sectpas2()
{
    andmask = 0xFF;
    ormask = 0;
    symok = 1;
    clrval();
    lineptr = value;
    g_ptr = value;
    *g_ptr++ = 'C';
    *g_ptr++ = 'O';
    *g_ptr++ = 'D';
    *g_ptr++ = 'E';
    addsym();
    for (g_count = 0; g_count != 2; g_count++) {
        cursym2->seg[g_count] = 0;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        cursym2->val[g_count] = 0;
    }
    secttab[0].flags = 0;
    secttab[0].type = 0;

    clrval();
    g_ptr = value;
    *g_ptr++ = 'D';
    *g_ptr++ = 'A';
    *g_ptr++ = 'T';
    *g_ptr++ = 'A';
    addsym();
    for (g_count = 0; g_count != 2; g_count++) {
        cursym2->seg[g_count] = 0;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        cursym2->val[g_count] = 0;
    }
    secttab[1].flags = 0;
    secttab[1].type = 0;

    clrval();
    g_ptr = value;
    *g_ptr++ = 'L';
    *g_ptr++ = 'O';
    *g_ptr++ = 'W';
    *g_ptr++ = '3';
    *g_ptr++ = '2';
    *g_ptr++ = 'K';
    addsym();
    for (g_count = 0; g_count != 2; g_count++) {
        cursym2->seg[g_count] = 0;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        cursym2->val[g_count] = 0;
    }
    secttab[2].flags = 0;
    secttab[2].type = 2;

    clrval();
    g_ptr = value;
    *g_ptr++ = 'H';
    *g_ptr++ = 'I';
    *g_ptr++ = 'G';
    *g_ptr++ = 'H';
    *g_ptr++ = '3';
    *g_ptr++ = '2';
    *g_ptr++ = 'K';
    addsym();
    for (g_count = 0; g_count != 2; g_count++) {
        cursym2->seg[g_count] = 0;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        cursym2->val[g_count] = 0;
    }
    secttab[3].flags = 0;
    secttab[3].type = 4;
}

/* Reset the operand state for a new line */
lineinit()
{
    symok = 1;
    for (g_count = 0; g_count <= 4; g_count++) {
        undefd[g_count] = 0;
        undef1[g_count] = 0;
        undef2[g_count] = 0;
    }
    ext1[1] = 0;
    ext1[0] = 0;
    ext2[1] = 0;
    ext2[0] = 0;
    size2 = 0;
    size1 = 0;
    relflag = 0;
    extword = 0;
    lasthigh = 0;
    regflg1 = 0;
    regflg2 = 0;
}

/* Write the address column of the listing */
putaddr()
{
    if (noaddr == 1) {
        for (g_count = 0; g_count != 11; g_count++) {
            *hdrptr++ = ' ';
        }
    } else {
        if (lstreloc != 0) {
            *hdrptr = 0;
            lstline(hdrbuf);
            hdrptr = hdrbuf;
            lstflush();
            lstpos = lseek(lstfd, 0L, 1);
        }
        if (flag32ab != 0) {
            puthex(altaddr[3]);
            puthex(altaddr[2]);
            puthex(altaddr[1]);
            puthex(altaddr[0]);
        } else {
            puthex(locctr[3]);
            puthex(locctr[2]);
            puthex(locctr[1]);
            puthex(locctr[0]);
        }
        for (g_count = 0; g_count != 3; g_count++) {
            *hdrptr++ = ' ';
        }
        if (lstreloc != 0) {
            if (macline == 0) {
                *p5end++ = 0x0C;
                g_long = lstpos;
                for (g_index = 0; g_index != 4; g_index++) {
                    *p5end++ = g_long;
                    g_long >>= 8;
                }
            } else {
                *p5end++ = 0x11;
                g_long = lstpos;
                for (g_index = 0; g_index != 4; g_index++) {
                    *p5end++ = g_long;
                    g_long >>= 8;
                }
                *p5end++ = cursect;
                if (flag32ab != 0) {
                    *p5end++ = altaddr[0];
                    *p5end++ = altaddr[1];
                    *p5end++ = altaddr[2];
                    *p5end++ = altaddr[3];
                } else {
                    *p5end++ = locctr[0];
                    *p5end++ = locctr[1];
                    *p5end++ = locctr[2];
                    *p5end++ = locctr[3];
                }
            }
        }
    }
}

/* Write the code column of the listing */
putcode()
{
    nbytes = codeptr - codebuf;
    if (nocode == 0) {
        if (lstreloc != 0) {
            *hdrptr = 0;
            lstline(hdrbuf);
            hdrptr = hdrbuf;
            lstflush();
            lstpos = lseek(lstfd, 0L, 1);
            bytepos = 0;
        }
        if (bytefmt == 1) {
            lstcode = codebuf;
            g_count = 0;
            while (nbytes != 0 && g_count != 6) {
                puthex(*lstcode++);
                if (lstreloc != 0 && relmark[bytepos] != 0) {
                    *p5end++ = 0x0B;
                    g_long = lstpos;
                    for (g_index = 0; g_index != 4; g_index++) {
                        *p5end++ = g_long;
                        g_long >>= 8;
                    }
                    *p5end++ = bytepos;
                }
                *hdrptr++ = ' ';
                nbytes--;
                g_count++;
                colsleft -= 3;
                lstpos += 3;
                bytepos++;
            }
            g_long = lstcode - codebuf;
            addval(locctr, g_long, 10);
        } else if (wordfmt == 1) {
            lstcode = codebuf;
            g_count = 0;
            while (nbytes != 0 && g_count != 4) {
                puthex(*lstcode++);
                if (lstreloc != 0 && relmark[bytepos] != 0) {
                    *p5end++ = 0x0B;
                    g_long = lstpos;
                    for (g_index = 0; g_index != 4; g_index++) {
                        *p5end++ = g_long;
                        g_long >>= 8;
                    }
                    *p5end++ = bytepos;
                }
                lstpos += 2;
                bytepos++;
                puthex(*lstcode++);
                if (lstreloc != 0 && relmark[bytepos] != 0) {
                    *p5end++ = 0x0B;
                    g_long = lstpos;
                    for (g_index = 0; g_index != 4; g_index++) {
                        *p5end++ = g_long;
                        g_long >>= 8;
                    }
                    *p5end++ = bytepos;
                }
                *hdrptr++ = ' ';
                nbytes -= 2;
                g_count++;
                colsleft -= 5;
                lstpos += 3;
                bytepos++;
            }
            g_long = lstcode - codebuf;
            addval(locctr, g_long, 10);
        } else if (showequ == 1) {
            puthex(equval[3]);
            puthex(equval[2]);
            *hdrptr++ = ' ';
            puthex(equval[1]);
            puthex(equval[0]);
            if (lstreloc != 0 && symflag[1] != 0) {
                *p5end++ = 0x0E;
                g_long = lstpos;
                for (g_index = 0; g_index != 4; g_index++) {
                    *p5end++ = g_long;
                    g_long >>= 8;
                }
                *p5end++ = opsect[1];
                *p5end++ = equval[0];
                *p5end++ = equval[1];
                *p5end++ = equval[2];
                *p5end++ = equval[3];
            }
            colsleft -= 9;
        } else {
            g_count = 0;
            lstcode = codebuf;
            while (nbytes != 0 && g_count != 8) {
                puthex(*lstcode++);
                if (lstreloc != 0 && relmark[bytepos] != 0) {
                    *p5end++ = 0x0B;
                    g_long = lstpos;
                    for (g_index = 0; g_index != 4; g_index++) {
                        *p5end++ = g_long;
                        g_long >>= 8;
                    }
                    *p5end++ = bytepos;
                }
                lstpos += 2;
                bytepos++;
                puthex(*lstcode++);
                if (lstreloc != 0 && relmark[bytepos] != 0) {
                    *p5end++ = 0x0B;
                    g_long = lstpos;
                    for (g_index = 0; g_index != 4; g_index++) {
                        *p5end++ = g_long;
                        g_long >>= 8;
                    }
                    *p5end++ = bytepos;
                }
                nbytes -= 2;
                *hdrptr++ = ' ';
                g_count += 2;
                colsleft -= 5;
                lstpos += 3;
                bytepos++;
            }
            g_long = lstcode - codebuf;
            addval(locctr, g_long, 10);
        }
        if (nbytes != 0) {
            morecode = 1;
        }
    }
    while (colsleft != 0) {
        *hdrptr++ = ' ';
        colsleft--;
    }
    *hdrptr++ = '\t';
}

/* Write more listing lines for code that did not fit on the first one */
putmore()
{
    linecode = lstcode;
    hdrptr = hdrbuf;
    lsthead();
    if ((kbstop & 0xFF) != 0xFF) {
        for (g_count = 0; g_count != 8; g_count++) {
            *hdrptr++ = ' ';
        }
        if (lstreloc != 0) {
            noaddr = 1;
        }
        putaddr();
        if (nocode == 0) {
            if (lstreloc != 0) {
                *hdrptr = 0;
                lstline(hdrbuf);
                hdrptr = hdrbuf;
                lstflush();
                lstpos = lseek(lstfd, 0L, 1);
            }
            if (bytefmt == 1) {
                g_count = 0;
                while (nbytes != 0 && g_count != 6) {
                    puthex(*lstcode++);
                    if (lstreloc != 0 && relmark[bytepos] != 0) {
                        *p5end++ = 0x0B;
                        g_long = lstpos;
                        for (g_index = 0; g_index != 4; g_index++) {
                            *p5end++ = g_long;
                            g_long >>= 8;
                        }
                        *p5end++ = bytepos;
                    }
                    *hdrptr++ = ' ';
                    nbytes--;
                    g_count++;
                    colsleft -= 3;
                    lstpos += 3;
                    bytepos++;
                }
                g_long = lstcode - linecode;
                addval(locctr, g_long, 10);
            } else if (wordfmt == 1) {
                g_count = 0;
                while (nbytes != 0 && g_count != 4) {
                    puthex(*lstcode++);
                    if (lstreloc != 0 && relmark[bytepos] != 0) {
                        *p5end++ = 0x0B;
                        g_long = lstpos;
                        for (g_index = 0; g_index != 4; g_index++) {
                            *p5end++ = g_long;
                            g_long >>= 8;
                        }
                        *p5end++ = bytepos;
                    }
                    lstpos += 2;
                    bytepos++;
                    puthex(*lstcode++);
                    if (lstreloc != 0 && relmark[bytepos] != 0) {
                        *p5end++ = 0x0B;
                        g_long = lstpos;
                        for (g_index = 0; g_index != 4; g_index++) {
                            *p5end++ = g_long;
                            g_long >>= 8;
                        }
                        *p5end++ = bytepos;
                    }
                    *hdrptr++ = ' ';
                    nbytes -= 2;
                    g_count++;
                    colsleft -= 5;
                    lstpos += 3;
                    bytepos++;
                }
                g_long = lstcode - linecode;
                addval(locctr, g_long, 10);
            } else {
                g_count = 0;
                while (nbytes != 0 && g_count != 8) {
                    puthex(*lstcode++);
                    if (lstreloc != 0 && relmark[bytepos] != 0) {
                        *p5end++ = 0x0B;
                        g_long = lstpos;
                        for (g_index = 0; g_index != 4; g_index++) {
                            *p5end++ = g_long;
                            g_long >>= 8;
                        }
                        *p5end++ = bytepos;
                    }
                    lstpos += 2;
                    bytepos++;
                    puthex(*lstcode++);
                    if (lstreloc != 0 && relmark[bytepos] != 0) {
                        *p5end++ = 0x0B;
                        g_long = lstpos;
                        for (g_index = 0; g_index != 4; g_index++) {
                            *p5end++ = g_long;
                            g_long >>= 8;
                        }
                        *p5end++ = bytepos;
                    }
                    nbytes -= 2;
                    *hdrptr++ = ' ';
                    g_count += 2;
                    colsleft -= 5;
                    lstpos += 3;
                    bytepos++;
                }
                g_long = lstcode - linecode;
                addval(locctr, g_long, 10);
            }
        }
        *hdrptr++ = '\n';
        *hdrptr++ = 0;
        lstline(hdrbuf);
        if (nbytes != 0) {
            putmore();
        }
    }
}

/* Write the line number column */
putlno()
{
    sprintf(hdrptr, "%5u  ", lineno);
    while (*hdrptr != 0) {
        hdrptr++;
    }
}

/* Read an expression and turn it into a displacement from the PC */
int pcdisp()
{
    int ret;

    ret = expr();
    g_count = isrel(opnum);
    if (g_count == 1) {
        /* The PC is 2 bytes past the instruction, or 4 with another word before the address */
        if (extword != 0) {
            pcadj[0] = 0xFC;
        } else {
            pcadj[0] = 0xFE;
        }
        for (g_count = 1; g_count != 10; g_count++) {
            pcadj[g_count] = 0xFF;
        }
        fcarry = 0;
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = value[g_count];
            itemp &= 0xFF;
            itemp2 = pcadj[g_count];
            itemp2 &= 0xFF;
            itemp = itemp + itemp2 + fcarry;
            value[g_count] = itemp;
            if ((itemp & 0x100) == 0x100) {
                fcarry = 1;
            } else {
                fcarry = 0;
            }
        }
        fcarry = 0;
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = value[g_count];
            itemp &= 0xFF;
            itemp2 = locctr[g_count];
            itemp2 &= 0xFF;
            itemp = itemp - itemp2 - fcarry;
            value[g_count] = itemp;
            if ((itemp & 0x100) == 0x100) {
                fcarry = 1;
            } else {
                fcarry = 0;
            }
        }
    }

    /* itemp is 0 or FF when the upper bytes only extend the sign of the low byte */
    if (!(value[0] & 0x80)) {
        itemp = 0;
        for (g_count = 1; g_count != 10; g_count++) {
            itemp |= value[g_count];
        }
    } else {
        itemp = 0xFF;
        for (g_count = 1; g_count != 10; g_count++) {
            itemp &= value[g_count];
        }
    }
    return ret;
}

extern int opadd();
extern int opand();
extern int opclose();
extern int opdiv();
extern int opeq();
extern int opgt();
extern int ophibyte();
extern int oplobyte();
extern int oplt();
extern int opmod();
extern int opmul();
extern int opneg();
extern int opnot();
extern int opopen();
extern int opor();
extern int opplus();
extern int oppow();
extern int opshl();
extern int opshr();
extern int opsub();
extern int opugt();
extern int opult();
extern int opxor();

extern int alignd();
extern int alignf();
extern int aligni();
extern int alignl();
extern int alignp();
extern int dir2char();
extern int dirabs();
extern int dirargck();
extern int dirascii();
extern int dirascls();
extern int dirask();
extern int dirblkb();
extern int dirblkl();
extern int dirblkw();
extern int dirbyte();
extern int dircdlst();
extern int dircomm();
extern int dircomrc();
extern int dirdate();
extern int dirdoubl();
extern int dirds();
extern int direlse();
extern int dirend();
extern int direndc();
extern int direndmd();
extern int dirends();
extern int direqu();
extern int direven();
extern int direxit();
extern int dirext();
extern int dirfcc();
extern int dirfill();
extern int dirfloat();
extern int dirglob();
extern int dirglobs();
extern int dirif();
extern int dirifabs();
extern int dirifdef();
extern int dirifdif();
extern int dirifext();
extern int dirifma();
extern int dirifnd();
extern int dirifnex();
extern int dirifnma();
extern int dirifrel();
extern int dirifsam();
extern int dirifz();
extern int dirincl();
extern int dirlead0();
extern int dirlist();
extern int dirllchr();
extern int dirlngck();
extern int dirlnkls();
extern int dirlong();
extern int dirmask();
extern int dirmcdel();
extern int dirmcfst();
extern int dirmclst();
extern int dirmessg();
extern int dirmlist();
extern int dirmnlst();
extern int dirmod();
extern int dirnolst();
extern int dirnone();
extern int diropt();
extern int dirorg();
extern int dirpage();
extern int dirpass1();
extern int dirpl();
extern int dirpw();
extern int dirradix();
extern int dirrecsz();
extern int dirrel();
extern int dirsect();
extern int dirset();
extern int dirspace();
extern int dirsquot();
extern int dirsttl();
extern int dirsyms();
extern int dirtitle();
extern int dirtop();
extern int dirword();
extern int macend();
extern int macexit();
extern int macstart();

/* Operators. A later entry with the same name is the operator without a left operand */
/* clang-format off */
struct oper opertab[] = {
    {"(     ", 7, 0,  0, opopen},
    {"+     ", 4, 4,  1, opadd},
    {"-     ", 4, 4,  2, opsub},
    {"*     ", 5, 5,  3, opmul},
    {"/     ", 5, 5,  4, opdiv},
    {"**    ", 6, 5,  5, oppow},
    {"\\     ", 7, 6,  8, opnot},
    {"!     ", 7, 6,  8, opnot},
    {".NOT. ", 7, 6,  8, opnot},
    {"&     ", 3, 3,  9, opand},
    {".AND. ", 3, 3,  9, opand},
    {"^     ", 2, 2, 10, opor},
    {".OR.  ", 2, 2, 10, opor},
    {".XOR. ", 2, 2, 11, opxor},
    {"=     ", 1, 1, 12, opeq},
    {".EQ.  ", 1, 1, 12, opeq},
    {">     ", 1, 1, 13, opgt},
    {".GT.  ", 1, 1, 13, opgt},
    {"<     ", 1, 1, 14, oplt},
    {".LT.  ", 1, 1, 14, oplt},
    {".UGT. ", 1, 1, 15, opugt},
    {".ULT. ", 1, 1, 16, opult},
    {".SHR. ", 5, 4, 17, opshr},
    {".SHL. ", 5, 4, 18, opshl},
    {".MOD. ", 5, 5, 19, opmod},
    {">     ", 7, 1, 20, ophibyte},
    {".HIGH.", 7, 1, 20, ophibyte},
    {"<     ", 7, 1, 21, oplobyte},
    {".LOW. ", 7, 1, 21, oplobyte},
    {")     ", 0, 0, 22, opclose},
    {"+     ", 7, 6,  6, opplus},
    {"-     ", 7, 6,  7, opneg},
    {"~     ", 7, 6,  8, opnot},
    {"",       0, 0,  0, opclose},
};

/* Directives by first letter. Each table ends with an empty name */
struct direct dir_a[] = {
    {"ASCII",    0, 1, dirascii},
    {"ASK",      0, 1, dirask},
    {"ARGCHK",   0, 1, dirargck},
    {"ASCLIST",  0, 1, dirascls},
    {"ABSOLUTE", 0, 1, dirabs},
    {"",         0, 1, dirnone},
};

struct direct dir_b[] = {
    {"BYTE",     0, 1, dirbyte},
    {"BLKB",     0, 1, dirblkb},
    {"BLKW",     0, 1, dirblkw},
    {"BLKL",     0, 1, dirblkl},
    {"",         0, 1, dirnone},
};

struct direct dir_c[] = {
    {"COMMENT",  0, 1, dircomm},
    {"COND",     0, 0, dirif},
    {"COMREC",   0, 1, dircomrc},
    {"CONDLIST", 0, 1, dircdlst},
    {"",         0, 1, dirnone},
};

struct direct dir_d[] = {
    {"DC.B",     0, 1, dirbyte},
    {"DC.W",     0, 1, dirword},
    {"DC.L",     0, 1, dirlong},
    {"DL",       0, 1, dirlong},
    {"DB",       0, 1, dirbyte},
    {"DEFB",     0, 1, dirbyte},
    {"DW",       0, 1, dirword},
    {"DEFW",     0, 1, dirword},
    {"DS",       0, 1, dirds},
    {"DEFS",     0, 1, dirds},
    {"DEFL",     0, 1, dirset},
    {"DOUBLE",   0, 1, dirdoubl},
    {"D_ALIGN",  0, 1, alignd},
    {"DATE",     0, 1, dirdate},
    {"DS.B",     0, 1, dirblkb},
    {"DS.W",     0, 1, dirblkw},
    {"DS.L",     0, 1, dirblkl},
    {"DCB.B",    0, 1, dirblkb},
    {"DCB.W",    0, 1, dirblkw},
    {"DCB.L",    0, 1, dirblkl},
    {"",         0, 1, dirnone},
};

struct direct dir_e[] = {
    {"EQU",      0, 1, direqu},
    {"EQUAL",    0, 1, direqu},
    {"ENDC",     0, 0, direndc},
    {"ENDIF",    0, 0, direndc},
    {"ELSE",     0, 0, direlse},
    {"ENDM",     0, 1, macend},
    {"EXTERN",   0, 1, dirext},
    {"EXTERNAL", 0, 1, dirext},
    {"EJECT",    0, 0, dirpage},
    {"END",      0, 0, dirend},
    {"EVEN",     0, 1, direven},
    {"ENDS",     0, 1, dirends},
    {"ENDMOD",   0, 0, direndmd},
    {"EXIT",     0, 1, direxit},
    {"",         0, 1, dirnone},
};

struct direct dir_f[] = {
    {"FCB",      0, 1, dirbyte},
    {"FDB",      0, 1, dirword},
    {"FCC",      0, 1, dirfcc},
    {"FLOAT",    0, 1, dirfloat},
    {"FILLCHAR", 0, 1, dirfill},
    {"F_ALIGN",  0, 1, alignf},
    {"",         0, 1, dirnone},
};

struct direct dir_g[] = {
    {"GLOBAL",   0, 1, dirglob},
    {"GLOBALS",  0, 1, dirglobs},
    {"",         0, 1, dirnone},
};

struct direct dir_h[] = {
    {"HEADING",  0, 1, dirtitle},
    {"",         0, 1, dirnone},
};

struct direct dir_i[] = {
    {"IFNZ",     0, 0, dirif},
    {"IFZ",      0, 0, dirifz},
    {"IF",       0, 0, dirif},
    {"IFE",      0, 0, dirifz},
    {"IFN",      0, 0, dirif},
    {"INCLUDE",  0, 1, dirincl},
    {"IFMA",     0, 0, dirifma},
    {"IFNMA",    0, 0, dirifnma},
    {"IFCLEAR",  0, 1, direndc},
    {"IFTRUE",   0, 0, dirif},
    {"IFNTRUE",  0, 0, dirifz},
    {"IFFALSE",  0, 0, dirifz},
    {"IFNFALSE", 0, 0, dirif},
    {"IFNDEF",   0, 0, dirifnd},
    {"IFDEF",    0, 0, dirifdef},
    {"IFSAME",   0, 0, dirifsam},
    {"IFNSAME",  0, 0, dirifdif},
    {"IFDIFF",   0, 0, dirifdif},
    {"IFNDIFF",  0, 0, dirifsam},
    {"IFEXT",    0, 0, dirifext},
    {"IFNEXT",   0, 0, dirifnex},
    {"IFREL",    0, 0, dirifrel},
    {"IFNREL",   0, 0, dirifabs},
    {"IFABS",    0, 0, dirifabs},
    {"IFNABS",   0, 0, dirifrel},
    {"I_ALIGN",  0, 1, aligni},
    {"",         0, 1, dirnone},
};

struct direct dir_j[] = {
    {"",         0, 1, dirnone},
};

struct direct dir_k[] = {
    {"",         0, 1, dirnone},
};

struct direct dir_l[] = {
    {"LIST",     0, 1, dirlist},
    {"LONG",     0, 1, dirlong},
    {"LWORD",    0, 1, dirlong},
    {"LONGW",    0, 1, dirlong},
    {"LLCHAR",   0, 1, dirllchr},
    {"L_ALIGN",  0, 1, alignl},
    {"LINKLIST", 0, 1, dirlnkls},
    {"LEADZERO", 0, 1, dirlead0},
    {"LONGCHK",  0, 1, dirlngck},
    {"",         0, 1, dirnone},
};

struct direct dir_m[] = {
    {"MESSG",    0, 1, dirmessg},
    {"MESSAGE",  0, 1, dirmessg},
    {"MASK",     0, 0, dirmask},
    {"MACRO",    0, 1, macstart},
    {"MACEND",   0, 1, macend},
    {"MACEXIT",  0, 1, macexit},
    {"MACLIST",  0, 1, dirmclst},
    {"MACFIRST", 0, 1, dirmcfst},
    {"MACDELIM", 0, 1, dirmcdel},
    {"MODULE",   0, 0, dirmod},
    {"MLIST",    0, 1, dirmlist},
    {"MNLIST",   0, 1, dirmnlst},
    {"",         0, 1, dirnone},
};

struct direct dir_n[] = {
    {"NAM",      0, 1, dirtitle},
    {"NOLIST",   0, 1, dirnolst},
    {"NLIST",    0, 1, dirnolst},
    {"",         0, 1, dirnone},
};

struct direct dir_o[] = {
    {"ORG",      0, 1, dirorg},
    {"ORIGIN",   0, 1, dirorg},
    {"OPTIONS",  0, 1, diropt},
    {"",         0, 1, dirnone},
};

struct direct dir_p[] = {
    {"PAG",      0, 0, dirpage},
    {"PAGE",     0, 0, dirpage},
    {"PW",       0, 0, dirpw},
    {"PL",       0, 0, dirpl},
    {"PASS1",    0, 1, dirpass1},
    {"PUBLIC",   0, 1, dirglob},
    {"P_ALIGN",  0, 1, alignp},
    {"",         0, 1, dirnone},
};

struct direct dir_q[] = {
    {"",         0, 1, dirnone},
};

struct direct dir_r[] = {
    {"RMB",      0, 1, dirds},
    {"RECSIZE",  0, 1, dirrecsz},
    {"RADIX",    0, 1, dirradix},
    {"RELATIVE", 0, 1, dirrel},
    {"",         0, 1, dirnone},
};

struct direct dir_s[] = {
    {"SET",      0, 1, dirset},
    {"STTL",     0, 1, dirsttl},
    {"SUBTTL",   0, 1, dirsttl},
    {"SUBTITLE", 0, 1, dirsttl},
    {"SECTION",  0, 1, dirsect},
    {"SPACES",   0, 1, dirspace},
    {"STRING",   0, 1, dirbyte},
    {"SYMBOLS",  0, 1, dirsyms},
    {"SQUOTE",   0, 1, dirsquot},
    {"",         0, 1, dirnone},
};

struct direct dir_t[] = {
    {"TTL",      0, 1, dirtitle},
    {"TITLE",    0, 1, dirtitle},
    {"TWOCHAR",  0, 1, dir2char},
    {"TOP",      0, 1, dirtop},
    {"",         0, 1, dirnone},
};

struct direct dir_u[] = {
    {"",         0, 1, dirnone},
};

struct direct dir_v[] = {
    {"VAR",      0, 1, dirset},
    {"",         0, 1, dirnone},
};

struct direct dir_w[] = {
    {"WORD",     0, 1, dirword},
    {"",         0, 1, dirnone},
};

struct direct dir_x[] = {
    {"XREF",     0, 1, dirext},
    {"XDEF",     0, 1, dirglob},
    {"",         0, 1, dirnone},
};

struct direct dir_y[] = {
    {"",         0, 1, dirnone},
};

struct direct dir_z[] = {
    {"",         0, 1, dirnone},
};

struct direct *dirtab[] = {
    dir_a, dir_b, dir_c, dir_d, dir_e, dir_f,
    dir_g, dir_h, dir_i, dir_j, dir_k, dir_l,
    dir_m, dir_n, dir_o, dir_p, dir_q, dir_r,
    dir_s, dir_t, dir_u, dir_v, dir_w, dir_x,
    dir_y, dir_z,
};
/* clang-format on */

/* Handler of the empty entries that end the directive tables */
dirnone()
{
}

/* EXTERNAL directive. Names can follow LOW32K or HIGH32K */
dirext()
{
    int i;
    int done;
    int low;
    int high;

    noaddr = 1;
    flag3293 = 1;
    done = 0;
    while (done == 0) {
        clrval();
        skipws();
        high = 0;
        low = 0;
        g_ptr = value;
        g_char = *lineptr;
        while (g_char != ' ' && g_char != '\t' && g_char != '\n' && g_char != ',' &&
               g_char != ';' && g_char != '*') {
            *g_ptr++ = g_char;
            lineptr++;
            g_char = *lineptr;
        }
        if ((value[0] & 0xDF) == 'L' && (value[1] & 0xDF) == 'O' && (value[2] & 0xDF) == 'W' &&
            value[3] == '3' && value[4] == '2' && (value[5] & 0xDF) == 'K' && value[6] == 0) {
            low = 1;
            clrval();
            skipws();
            g_ptr = value;
            g_char = *lineptr;
            while (g_char != ' ' && g_char != '\t' && g_char != '\n' && g_char != ',' &&
                   g_char != ';' && g_char != '*') {
                *g_ptr++ = g_char;
                lineptr++;
                g_char = *lineptr;
            }
        } else if ((value[0] & 0xDF) == 'H' && (value[1] & 0xDF) == 'I' &&
                   (value[2] & 0xDF) == 'G' && (value[3] & 0xDF) == 'H' && value[4] == '3' &&
                   value[5] == '2' && (value[6] & 0xDF) == 'K' && value[7] == 0) {
            high = 1;
            clrval();
            skipws();
            g_ptr = value;
            g_char = *lineptr;
            while (g_char != ' ' && g_char != '\t' && g_char != '\n' && g_char != ',' &&
                   g_char != ';' && g_char != '*') {
                *g_ptr++ = g_char;
                lineptr++;
                g_char = *lineptr;
            }
        }
        addsym();
        if (pass == 1) {
            g_ptr = cursym2->val;
            *g_ptr++ = extnext & 0xFF;
            *g_ptr = extnext >> 8 & 0xFF;
            extnext++;
            if (extnext == 0xFFFC) {
                errextmx();
                break;
            }
            cursym2->f2d |= 2;
            cursym2->f2d &= 0xFE;
            cursym2->f30 |= 8;
            if (low != 0) {
                cursym2->f2e |= 2;
            }
            if (high != 0) {
                cursym2->f2e |= 4;
            }
            for (i = 0; i != sizeof(struct sym); i++) {
                *codeptr++ = cursym2->name[i];
            }
            objcode();
            if (objerror == 1) {
                break;
            }
            codeptr = codebuf;
        }
        skipws();
        g_char = *lineptr;
        if (g_char == ',') {
            lineptr++;
            isext[0] = 0;
        } else {
            done = 1;
        }
    }
}

/* SECTION directive. The label names the section */
dirsect()
{
    int err;

    err = 0;
    if (haslabel == 0) {
        errnolbl();
    } else {
        err = setsect();
        if (err != 0) {
            objerror = 1;
        }
    }
}

/* Switch to the section named by cursym2, and create it if it is new */
int setsect()
{
    int i;

    if (lstreloc != 0) {
        noaddr = 1;
    }
    if (flag32a7 == 0) {
        /* Remember the current section. The oldest one is dropped when the stack is full */
        if (sectsp <= sectbase) {
            sectto = secttop;
            sectfrom = sectto - 1;
            while (sectbase != sectto) {
                *sectto = *sectfrom;
                sectfrom--;
                sectto--;
            }
            sectsp++;
        }
        *sectsp-- = cursect;
    }
    flag32a7 = 0;

    /* Look for a section with this name */
    for (g_count = 0; g_count != SYMLEN; g_count++) {
        value[g_count] = cursym2->name[g_count];
    }
    value[g_count] = 0;
    for (i = 0; i != nsect; i++) {
        g_ptr = secttab[i].name;
        g_ptr2 = value;
        while (*g_ptr == *g_ptr2 && *g_ptr != 0 && *g_ptr2 != 0) {
            g_ptr++;
            g_ptr2++;
        }
        if (*g_ptr == *g_ptr2) {
            break;
        }
    }

    if (i == nsect) {
        /* Create it */
        if (nsect == MAXSECT) {
            printf("Maximum Section Count (%d) Exceeded. Assembly Terminated\n", MAXSECT);
            return 1;
        }
        for (g_index = 0; g_index != SYMLEN; g_index++) {
            secttab[i].name[g_index] = value[g_index];
        }
        for (g_index = 0; g_index != 10; g_index++) {
            secttab[i].off[g_index] = 0;
            secttab[i].val[g_index] = 0;
            secttab[i].loc[g_index] = 0;
        }
        for (g_index = 0; g_index != 2; g_index++) {
            secttab[i].seg[g_index] = 0;
            secttab[i].locseg[g_index] = 0;
        }
        secttab[i].flags = 0;
        secttab[i].f43 = 0;
        if (flag32aa == 0) {
            secttab[i].type = 0;
            secttab[i].flags = 0;
            for (;;) {
                clrval();
                skipws();
                g_ptr = value;
                g_char = letter(*lineptr);
                while (g_char != ' ' && g_char != '\t' && g_char != '\n' && g_char != ',' &&
                       g_char != ';' && g_char != '*') {
                    *g_ptr++ = g_char;
                    lineptr++;
                    g_char = letter(*lineptr);
                }
                if (value[0] == 'L' && value[1] == 'O' && value[2] == 'W' && value[3] == '3' &&
                    value[4] == '2' && value[5] == 'K' && value[6] == 0) {
                    secttab[i].type = 2;
                } else if (value[0] == 'H' && value[1] == 'I' && value[2] == 'G' &&
                           value[3] == 'H' && value[4] == '3' && value[5] == '2' &&
                           value[6] == 'K' && value[7] == 0) {
                    secttab[i].type = 4;
                } else if (value[0] == 'S' && value[1] == 'T' && value[2] == 'A' &&
                           value[3] == 'C' && value[4] == 'K' && value[5] == 'E' &&
                           value[6] == 'D' && value[7] == 0) {
                    secttab[i].flags |= 2;
                } else if (value[0] == 'R' && value[1] == 'E' && value[2] == 'F' &&
                           value[3] == '_' && value[4] == 'O' && value[5] == 'N' &&
                           value[6] == 'L' && value[7] == 'Y' && value[8] == 0) {
                    secttab[i].flags |= 0x0A;
                } else if (value[0] == 'I' && value[1] == 'N' && value[2] == 'D' &&
                           value[3] == 'I' && value[4] == 'R' && value[5] == 'E' &&
                           value[6] == 'C' && value[7] == 'T' && value[8] == 0) {
                    skipws();
                    g_char = *lineptr;
                    if (g_char != ',' && g_char != ';' && g_char != '*' && g_char != '\n') {
                        symok = 1;
                        exprval();
                        chkext(1);
                        for (g_count = 0; g_count != 2; g_count++) {
                            secttab[i].seg[g_count] = valseg[g_count];
                        }
                        for (g_count = 0; g_count != 10; g_count++) {
                            secttab[i].val[g_count] = value[g_count];
                        }
                        secttab[i].flags |= 4;
                    }
                    secttab[i].flags |= 0x12;
                } else if (value[0] == 'O' && value[1] == 'F' && value[2] == 'F' &&
                           value[3] == 'S' && value[4] == 'E' && value[5] == 'T' && value[6] == 0) {
                    skipws();
                    symok = 1;
                    exprval();
                    chkext(1);
                    for (g_count = 0; g_count != 2; g_count++) {
                        secttab[i].seg[g_count] = valseg[g_count];
                    }
                    for (g_count = 0; g_count != 10; g_count++) {
                        secttab[i].val[g_count] = value[g_count];
                    }
                    secttab[i].flags |= 6;
                } else {
                    g_char = *lineptr;
                    if (g_char == ';' || g_char == '*' || g_char == '\n') {
                        break;
                    } else {
                        errarg();
                        break;
                    }
                }
                skipws();
                g_char = *lineptr;
                if (g_char == ',') {
                    lineptr++;
                    continue;
                }
                if (g_char == ';' || g_char == '*' || g_char == '\n') {
                    break;
                } else {
                    errarg();
                    break;
                }
            }
        }
        nsect++;
    }

    /* Save the state of the current section and load that of the new one */
    for (g_index = 0; g_index != 10; g_index++) {
        secttab[cursect].loc[g_index] = locctr[g_index];
        secttab[cursect].off[g_index] = sectoff[g_index];
    }
    for (g_index = 0; g_index != 2; g_index++) {
        secttab[cursect].locseg[g_index] = locseg[g_index];
    }
    secttab[cursect].f43 = flag3294;
    cursect = i;
    for (g_index = 0; g_index != 10; g_index++) {
        locctr[g_index] = secttab[cursect].loc[g_index];
        sectoff[g_index] = secttab[cursect].off[g_index];
    }
    for (g_index = 0; g_index != 2; g_index++) {
        locseg[g_index] = secttab[cursect].locseg[g_index];
    }
    flag3294 = secttab[cursect].f43;
    *p1end++ = 4;
    *p1end++ = cursect & 0xFF;
    p2end = p2beg;
    *p2end++ = 5;
    for (g_count = 0; g_count != 2; g_count++) {
        cursym2->seg[g_count] = secttab[cursect].seg[g_count];
        *p2end++ = locseg[g_count];
    }
    for (g_count = 0; g_count != 10; g_count++) {
        cursym2->val[g_count] = secttab[cursect].val[g_count];
        *p2end++ = locctr[g_count];
    }
    cursym2->f2d |= 0x20;
    secttype = secttab[cursect].type;
    sectflag = secttab[cursect].flags;
    if (haslabel != 0) {
        labsym->sect = cursect;
        labsym->f2d |= 0x20;
        for (g_count = 0; g_count != 2; g_count++) {
            labsym->seg[g_count] = cursym2->seg[g_count];
        }
        for (g_count = 0; g_count != 10; g_count++) {
            labsym->val[g_count] = cursym2->val[g_count];
        }
    }
    return 0;
}

/* I_ALIGN directive. Skips a byte when the address is odd */
aligni()
{
    if (locctr[0] & 1) {
        skipbyt(1);
    }
}

/* L_ALIGN directive */
alignl()
{
    if (locctr[0] & 1) {
        skipbyt(1);
    }
}

/* F_ALIGN directive */
alignf()
{
    alignl();
}

/* D_ALIGN directive */
alignd()
{
    alignl();
}

/* P_ALIGN directive */
alignp()
{
    alignl();
}

/* Skip n bytes, marked in the listing with ^ */
skipbyt(n)
int n;
{
    if (haslabel != 0) {
        errlabel();
    }
    g_long = n;
    addval(locctr, g_long, 10);
    for (g_count = 0; g_count != 8; g_count++) {
        *hdrptr++ = ' ';
    }
    for (g_count = 0; g_count != n; g_count++) {
        *hdrptr++ = '^';
    }
    *hdrptr++ = '\n';
    for (g_count = 0; g_count != n; g_count++) {
        *codeptr++ = 0;
    }
    fcarry = n;
    for (g_count = 0; g_count != 10; g_count++) {
        itemp = sectoff[g_count];
        itemp &= 0xFF;
        itemp += fcarry;
        sectoff[g_count] = itemp;
        if ((itemp & 0x100) == 0x100) {
            fcarry = 1;
        } else {
            fcarry = 0;
        }
    }
    if (pass == 2) {
        objrec();
    }
    codeptr = codebuf;
    flag3294 = 1;

    /* Move the current location symbol too. Its value follows the name */
    g_ptr = (char *)hashtab[36].blk[0];
    fcarry = n;
    for (g_count = 0; g_count != 10; g_count++) {
        itemp = *(g_ptr + SYMLEN + g_count);
        itemp &= 0xFF;
        itemp += fcarry;
        *(g_ptr + SYMLEN + g_count) = itemp;
        if ((itemp & 0x100) == 0x100) {
            fcarry = 1;
        } else {
            fcarry = 0;
        }
    }
}

/*
 * Calls for object format 2, which this version has no code for.
 */

objsym2()
{
}

objrec2()
{
}

objend2()
{
}

/* Text around an error message in the listing */
char errpre[] = "        ***** ";
char errpost[] = " *****";

/*
 * Error messages. Only the first error of a line is kept. Errors that depend on
 * symbol values are only reported in pass 2.
 */

errreg()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL REGISTER";
    }
}

errsyn()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "SYNTAX ERROR";
    }
}

errres()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "CAN'T RESOLVE OPERAND";
    }
}

errmode()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL ADDRESSING MODE";
    }
}

errarg()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL ARGUMENT";
    }
}

errmult()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MULTIPLE DEFINED SYMBOL";
    }
}

errmnem()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL MNEMONIC";
    }
}

errext()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MULTIPLE EXTERNALS IN SAME OPERAND";
    }
}

errhex()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "HEX # AND SYMBOL ARE IDENTICAL";
    }
}

errbig()
{
    if (pass == 2) {
        if (lineerr == 0) {
            lineerr = 1;
            errmsg = "# TOO LARGE";
        }
    }
}

errundef()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "UNDEFINED SYMBOL";
    }
}

errrel()
{
    if (pass == 2) {
        if (lineerr == 0) {
            lineerr = 1;
            errmsg = "RELATIVE JUMP TOO LARGE";
        }
    }
}

errascd()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL ASCII DESIGNATOR";
    }
}

errextra()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "EXTRA CHARACTERS AT END OF OPERAND";
    }
}

errdiv()
{
    if (pass == 2) {
        if (lineerr == 0) {
            lineerr = 1;
            errmsg = "ATTEMPTED DIVISION BY 0";
        }
    }
}

errbase()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "CAN'T RECOGNIZE NUMBER BASE";
    }
}

errseg()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "OPERAND TOKENS NOT IN SAME SEGMENT";
    }
}

errphase()
{
    if (nerrors == 0) {
        if (lineerr == 0) {
            lineerr = 1;
            errmsg = "LABEL VALUE CHANGED BETWEEN PASSES";
        }
    }
}

char msgcond[] = "NESTED CONDITIONAL ASSEMBLY UNBALANCE DETECTED";

errcond()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = msgcond;
    }
}

errilext()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL EXTERNAL REFERENCE";
    }
}

char msgendm[] = "MISSING ENDM OR MACEND DIRECTIVE DETECTED AT END OF ASSEMBLY";

errendm2()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = msgendm;
    }
}

errparm()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "NOT ENOUGH PARAMETERS";
    }
}

erridch()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL LABEL 1ST CHARACTER";
    }
}

errextmx()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MAXIMUM EXTERNAL SYMBOL COUNT EXCEEDED";
    }
}

errincl()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL NESTED INCLUDE";
    }
}

errnoinc()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "NON-EXISTENT INCLUDE FILE";
    }
}

errstack()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MACRO STACK OVERFLOW";
    }
}

errnest()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "NESTED SECTION UNBALANCE";
    }
}

/* Empty in the original */
unused2()
{
}

errlabel()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "A LABEL IS ILLEGAL ON THIS INSTRUCTION";
    }
}

errnoc()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "CODE AND DATA GENERATION NOT ALLOWED IN CURRENT SECTION";
    }
}

/* For object format 2 */
objdat2()
{
}

errname()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MACRO NAME MUST APPEAR ON SAME LINE AS MACRO DEFINITION";
    }
}

errlocal()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL LOCAL LABEL";
    }
}

errnolbl()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MISSING LABEL";
    }
}

errnoend()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MISSING 'ENDMOD' DIRECTIVE.  ASSEMBLY TERMINATED.";
    }
}

errnomod()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MISSING 'MODULE' DIRECTIVE.  ASSEMBLY TERMINATED";
    }
}

errmodin()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "'MODULE' CAN'T BE IN 'INCLUDE' FILE.  ASSEMBLY TERMINATED";
    }
}

errendin()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "'ENDMOD' CAN'T BE IN 'INCLUDE' FILE.  ASSEMBLY TERMINATED";
    }
}

errdelim()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MISSING DELIMITER IN MACRO CALL LINE";
    }
}

errrsize()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL REGISTER SIZE";
    }
}

errisize()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL INSTRUCTION SIZE";
    }
}

errsize()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL SIZE SPECIFIER";
    }
}

errsame()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MUST BE IN SAME SECTION";
    }
}

errlong()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MUST USE LONG OFFSET";
    }
}

errascii()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "ILLEGAL ASCII CHARACTER";
    }
}

/* Empty in this version. EQU calls it when a value isn't in the page of optbyte */
errpage()
{
}
