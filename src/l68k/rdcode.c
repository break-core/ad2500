/*
 * Read the records of an object file and write its code.
 *
 * Module at 058E:000A (linear 058EA) in the target. rdcode is too large for LC2
 * to compile in one piece.
 */

#include "stdio.h"
#include "globals.h"
#include "sections.h"
#include "relvars.h"
#include "extvars.h"
#include "libvars.h"
#include "runvars.h"
#include "codevars.h"
#include "mapvars.h"

extern int memerr;  /* 99D6, the last allocation failed */
extern int srcread; /* 9A42, bytes of a symbol record after the name */
extern int rectype; /* 99B6 */

/* Position of a value in the assembler listing */
extern char posbyte[]; /* 31C5, 4 bytes, low byte first */
extern long lstadr;    /* A292, the same as a number */
extern int lstoff;     /* 9A52, offset of the byte in the code */

extern char hexchar();
extern char readbyte();
extern int close();
extern int lookup();
extern long lseek();
extern lstline();
extern int openraw();
extern outcode();
extern printf();
extern putrec();
extern int read();
extern relextrn();
extern relocate();
extern relsym();
extern int write();

char msgnolst[] = "Can't Find Assembler Listing File : ";
char msgseek[] = "Error Locating Position in Listing File : ";
char msgupd[] = "Error Updating Listing File : ";
char msgmoved[] = "                       Listing Has Been Relocated";

/* Work on one record. Returns 1 when the link has to stop, with the reason in ineof */
int rdcode()
{
    char value[20];
    char seg[10];
    char text[30];
    char name[34];
    int stop;
    long savpos;

    wrerr = 0;
    gapleft = 0;
    atorg = 0;
    noout = 0;
    fromrec = 0;
    rectype = readbyte() & 0xFF;
    switch (rectype) {
    /* Code */
    case 1:
        g_ptr = codebuf;
        fromrec = 1;
        while (g_ptr != codeend) {
            outcode(*g_ptr++);
        }
        fromrec = 0;
        codeend = codebuf;
        g_byte = readbyte();
        while (g_byte != 0) {
            g_byte2 = readbyte();
            *codeend++ = g_byte2;
            g_byte -= 1;
        }
        break;

    case 2:
        relocate();
        break;

    case 3:
        relextrn();
        break;

    /* Another section */
    case 4:
        g_ptr = codebuf;
        fromrec = 1;
        while (g_ptr != codeend) {
            outcode(*g_ptr);
            g_ptr++;
        }
        fromrec = 0;
        codeend = codebuf;
        prevsec = cursec;
        secchg = 1;
        cursect = readbyte() & 0xFF;
        relsect = sectlist[filenum] + cursect * SECTSIZE;
        secnew = relsect[UNUSED];
        cursec = relsect[SECTNUM] & 0xFF;
        if (secnew == 1) {
            nstarted++;
            for (g_count3 = 0; g_count3 != 10; g_count3++) {
                codeloc[cursec][g_count3] = *(relsect + ADDR + g_count3);
                sectaddr[cursec][g_count3] = codeloc[cursec][g_count3];
            }
            relsect[UNUSED] = 0;
            relsect[NEWSTART] = 0;
        } else if (relsect[NEWSTART] != 0) {
            for (g_count3 = 0; g_count3 != 10; g_count3++) {
                codeloc[cursec][g_count3] = *(relsect + ADDR + g_count3);
            }
            relsect[NEWSTART] = 0;
        } else {
            for (g_count3 = 0; g_count3 != 10; g_count3++) {
                codeloc[cursec][g_count3] = sectaddr[cursec][g_count3];
            }
        }
        noout = 1;
        if (isfirst == 0) {
            nocode = 0;
            itemp = 0;
            for (g_count = 0; g_count != 10; g_count++) {
                itemp |= *(relsect + SIZE + g_count);
            }
            outcode(0);
        } else {
            if (gotfirst == 1) {
                outcode(0);
            }
            isfirst = 0;
        }
        noout = 0;
        nocode = relsect[NOCODE];
        break;

    /* ORG, the code goes on at another address */
    case 5:
        relsect = sectlist[filenum] + cursect * SECTSIZE;
        atorg = 1;
        for (g_count = 0; g_count != 2; g_count++) {
            curseg[g_count] = readbyte() & 0xFF;
        }
        for (g_count = 0; g_count != 10; g_count++) {
            curadr[g_count] = readbyte() & 0xFF;
        }
        carry = 0;
        for (g_count = 0; g_count != 2; g_count++) {
            itemp = curseg[g_count] & 0xFF;
            itemp2 = *(relsect + ADDRSEG + g_count) & 0xFF;
            itemp = itemp + itemp2 + carry;
            curseg[g_count] = itemp & 0xFF;
            if ((itemp & 0x100) == 0x100) {
                carry = 1;
            } else {
                carry = 0;
            }
        }
        borrow = 0;
        for (g_count = 0; g_count != 2; g_count++) {
            itemp = curseg[g_count] & 0xFF;
            itemp2 = *(relsect + OFFSEG + g_count) & 0xFF;
            itemp = itemp - itemp2 - borrow;
            curseg[g_count] = itemp & 0xFF;
            if ((itemp & 0x100) == 0x100) {
                borrow = 1;
            } else {
                borrow = 0;
            }
        }
        carry = 0;
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = curadr[g_count] & 0xFF;
            itemp2 = *(relsect + ADDR + g_count) & 0xFF;
            itemp = itemp + itemp2 + carry;
            curadr[g_count] = itemp & 0xFF;
            if ((itemp & 0x100) == 0x100) {
                carry = 1;
            } else {
                carry = 0;
            }
        }
        borrow = 0;
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = curadr[g_count] & 0xFF;
            itemp2 = *(relsect + OFFSET + g_count) & 0xFF;
            itemp = itemp - itemp2 - borrow;
            curadr[g_count] = itemp & 0xFF;
            if ((itemp & 0x100) == 0x100) {
                borrow = 1;
            } else {
                borrow = 0;
            }
        }
        relsect[SECT55] = 0;
        g_ptr = codebuf;
        fromrec = 1;
        while (g_ptr != codeend) {
            outcode(*g_ptr);
            g_ptr++;
        }
        fromrec = 0;
        codeend = codebuf;
        if (outfmt == FMTEXE) {
            /* Fill up to the address, which can't be lower than the current one */
            notzero = borrow = 0;
            for (g_count = 0; g_count != 10; g_count++) {
                itemp = curadr[g_count];
                itemp &= 0xFF;
                itemp2 = sectaddr[cursec][g_count];
                itemp2 &= 0xFF;
                itemp = itemp - itemp2 - borrow;
                orgsize[g_count] = itemp & 0xFF;
                notzero |= itemp & 0xFF;
                if ((itemp & 0x100) == 0x100) {
                    borrow = 1;
                } else {
                    borrow = 0;
                }
            }
            if ((orgsize[9] & 0x80) != 0) {
                printf("\n\nDescending Addresses Detected in File : %s",
                       filename + filenum * NAMELEN);
                printf("\nLink Terminated\n\n");
                wrerr = 1;
                ineof = 4;
            } else {
                while (notzero != 0) {
                    outcode(fillchar);
                    borrow = 1;
                    notzero = 0;
                    for (g_count = 0; g_count != 10; g_count++) {
                        itemp = orgsize[g_count] & 0xFF;
                        itemp -= borrow;
                        orgsize[g_count] = itemp & 0xFF;
                        notzero |= itemp & 0xFF;
                        if ((itemp & 0x100) == 0x100) {
                            borrow = 1;
                        } else {
                            borrow = 0;
                        }
                    }
                }
                atorg = 0;
            }
        } else if (outfmt == FMTHEX || outfmt == FMTXHEX || outfmt == FMTTEK || outfmt == FMTS19 ||
                   outfmt == FMTS28 || outfmt == FMTS37) {
            /* Records of the load map */
            if (mapopen == 1) {
                putrec(RECEND);
                borrow = 1;
                for (g_index4 = 0; g_index4 != 10; g_index4++) {
                    itemp = hexaddr[g_index4];
                    itemp &= 0xFF;
                    itemp -= borrow;
                    mapsize[g_index4] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        borrow = 1;
                    } else {
                        borrow = 0;
                    }
                }
                for (g_index4 = 0; g_index4 != outabyte; g_index4++) {
                    putrec(mapsize[outabyte - 1 - g_index4]);
                }
                mapopen = 0;
                if (memerr == 1) {
                    goto done;
                }
            }
            putrec(RECSECT);
            putrec(cursec);
            if (relsect[INMAP] == 0) {
                g_char = relsect[0];
                if (relsect[NOCODE] == 1) {
                    putrec('-');
                }
                g_index4 = 1;
                while (g_char != 0) {
                    putrec(g_char);
                    g_char = *(relsect + g_index4);
                    g_index4++;
                }
                putrec(0);
                if (memerr == 1) {
                    goto done;
                }
                relsect[INMAP] = 1;
            } else {
                putrec(0);
            }
            mapopen = 1;
            putrec(RECSTART);
            if (outfmt == FMTXHEX) {
                for (g_index4 = 0; g_index4 != outsbyte; g_index4++) {
                    putrec(curseg[outsbyte - 1 - g_index4]);
                }
            }
            for (g_index4 = 0; g_index4 != outabyte; g_index4++) {
                putrec(curadr[outabyte - 1 - g_index4]);
            }
            if (memerr == 1) {
                goto done;
            }
            for (g_index4 = 0; g_index4 != 2; g_index4++) {
                hexseg[g_index4] = curseg[g_index4];
            }
            for (g_index4 = 0; g_index4 != 10; g_index4++) {
                hexaddr[g_index4] = curadr[g_index4];
            }
            hexend = 1;
            outcode(0);
            atorg = 0;
        }
        break;

    /* Entry address */
    case 6:
        for (g_index3 = 0; g_index3 != 2; g_index3++) {
            g_byte = readbyte();
            entryseg[g_index3] = g_byte;
        }
        for (g_index3 = 0; g_index3 != 10; g_index3++) {
            g_byte = readbyte();
            entryadr[g_index3] = g_byte;
        }
        g_byte = readbyte();
        if (g_byte == 2) {
            relno = readbyte();
            relno &= 0xFF;
            relsect = sectlist[filenum] + relno * SECTSIZE;
            carry = 0;
            for (g_index3 = 0; g_index3 != 2; g_index3++) {
                itemp = entryseg[g_index3];
                itemp2 = *(relsect + LOADSEG0 + g_index3);
                itemp = (itemp & 0xFF) + (itemp2 & 0xFF) + carry;
                entryseg[g_index3] = itemp;
                if ((itemp & 0x100) == 0x100) {
                    carry = 1;
                } else {
                    carry = 0;
                }
            }
            carry = 0;
            for (g_index3 = 0; g_index3 != 10; g_index3++) {
                itemp = entryadr[g_index3];
                itemp2 = *(relsect + LOAD + g_index3);
                itemp = (itemp & 0xFF) + (itemp2 & 0xFF) + carry;
                entryadr[g_index3] = itemp;
                if ((itemp & 0x100) == 0x100) {
                    carry = 1;
                } else {
                    carry = 0;
                }
            }
        }
        if (outfmt == FMTHEX || outfmt == FMTXHEX || outfmt == FMTTEK || outfmt == FMTS19 ||
            outfmt == FMTS28 || outfmt == FMTS37) {
            hasentry = 1;
        }
        break;

    case 8:
        dirpage = readbyte();
        break;

    /* Text for the S0 record */
    case 9:
        if (outfmt == FMTS19 || outfmt == FMTS28 || outfmt == FMTS37) {
            g_ptr = codebuf;
            fromrec = 1;
            while (g_ptr != codeend) {
                outcode(*g_ptr++);
            }
            fromrec = 0;
            codeend = codebuf;
            hexend = 1;
            outcode(0);
            g_byte = ishead = 1;
            while (g_byte != 0) {
                g_byte = readbyte();
                if (g_byte != 0) {
                    outcode(g_byte);
                }
            }
            hexend = 1;
            outcode(0);
            ishead = 0;
        } else {
            g_byte = 1;
            while (g_byte != 0) {
                g_byte = readbyte();
            }
        }
        break;

    /* Name of the assembler listing, which gets the final addresses */
    case 10:
        g_count = 0;
        while ((g_byte = readbyte()) != 0) {
            relname[g_count] = g_byte;
            g_count++;
        }
        relname[g_count] = 0;
        relfd = openraw(relname, 2);
        if (relfd == -1) {
            g_index3 = 0;
            while (msgnolst[g_index3] != 0) {
                *lineptr++ = msgnolst[g_index3];
                g_index3++;
            }
            g_index3 = 0;
            while (relname[g_index3] != 0) {
                *lineptr++ = relname[g_index3];
                g_index3++;
            }
            *lineptr++ = '\n';
            *lineptr = 0;
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        } else {
            lstreloc = 1;
        }
        break;

    /* Place of the title in the listing */
    case 13:
        for (g_count = 0; g_count != 4; g_count++) {
            posbyte[g_count] = readbyte();
        }
        lstadr = 0;
        for (g_count = 3; g_count != -1; g_count--) {
            itemp = posbyte[g_count];
            itemp &= 0xFF;
            lstadr <<= 8;
            lstadr |= itemp;
        }
        if (lstreloc != 0) {
            ltemp = lseek(relfd, lstadr, 0);
            if (ltemp != lstadr) {
                g_index3 = 0;
                while (msgseek[g_index3] != 0) {
                    *lineptr++ = msgseek[g_index3];
                    g_index3++;
                }
                g_index3 = 0;
                while (relname[g_index3] != 0) {
                    *lineptr++ = relname[g_index3];
                    g_index3++;
                }
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                lineptr = linebuf;
                close(relfd);
                lstreloc = 0;
                nerrors++;
            } else {
                g_index3 = 0;
                while (msgmoved[g_index3] != 0) {
                    g_index3++;
                }
                g_count = write(relfd, msgmoved, g_index3);
                if (g_count != g_index3) {
                    g_index3 = 0;
                    while (msgupd[g_index3] != 0) {
                        *lineptr++ = msgupd[g_index3];
                        g_index3++;
                    }
                    g_index3 = 0;
                    while (relname[g_index3] != 0) {
                        *lineptr++ = relname[g_index3];
                        g_index3++;
                    }
                    *lineptr++ = '\n';
                    *lineptr = 0;
                    lstline(linebuf);
                    lineptr = linebuf;
                    close(relfd);
                    lstreloc = 0;
                    nerrors++;
                }
            }
        }
        break;

    /* Address of a line in the listing */
    case 12:
        for (g_count = 0; g_count != 4; g_count++) {
            posbyte[g_count] = readbyte();
        }
        lstadr = 0;
        for (g_count = 3; g_count != -1; g_count--) {
            itemp = posbyte[g_count];
            itemp &= 0xFF;
            lstadr <<= 8;
            lstadr |= itemp;
        }
        if (lstreloc != 0) {
            ltemp = lseek(relfd, lstadr, 0);
            if (ltemp != lstadr) {
                g_index3 = 0;
                while (msgseek[g_index3] != 0) {
                    *lineptr++ = msgseek[g_index3];
                    g_index3++;
                }
                g_index3 = 0;
                while (relname[g_index3] != 0) {
                    *lineptr++ = relname[g_index3];
                    g_index3++;
                }
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                lineptr = linebuf;
                close(relfd);
                lstreloc = 0;
                nerrors++;
            } else {
                relsect = sectlist[filenum] + cursect * SECTSIZE;
                if ((relsect[FLAGS] & 2) != 0) {
                    g_index3 = segdigs - 1;
                    borrow = carry = 0;
                    for (g_count3 = 0; g_count3 != segbytes; g_count3++) {
                        itemp = *(relsect + LOADSEG0 + g_count3);
                        itemp &= 0xFF;
                        itemp2 = *(relsect + OFFSEG + g_count3);
                        itemp2 &= 0xFF;
                        itemp += itemp2 + carry;
                        if (!(itemp & 0x100)) {
                            carry = 0;
                        } else {
                            carry = 1;
                        }
                        if (outfmt == FMTEXE) {
                            itemp3 = sectaddr[cursec][g_count3];
                        } else {
                            itemp3 = hexseg[g_count3];
                        }
                        itemp3 &= 0xFF;
                        itemp4 = *(relsect + ADDRSEG + g_count3);
                        itemp4 &= 0xFF;
                        itemp3 = itemp3 - itemp4 - borrow;
                        if (itemp > 0xFF) {
                            borrow = 1;
                        } else {
                            borrow = 0;
                        }
                        itemp += itemp3;
                        g_byte = itemp;
                        g_byte2 = (g_byte >> 4) & 15;
                        value[g_index3--] = hexchar(g_byte & 15);
                        value[g_index3--] = hexchar(g_byte2);
                    }
                    if (segdigs != 0) {
                        value[segdigs] = ':';
                        g_index3 = segdigs + adrdigs;
                    } else {
                        g_index3 = adrdigs - 1;
                    }
                    borrow = carry = 0;
                    for (g_count3 = 0; g_count3 != addrlen; g_count3++) {
                        itemp = *(relsect + LOAD + g_count3);
                        itemp &= 0xFF;
                        itemp2 = *(relsect + OFFSET + g_count3);
                        itemp2 &= 0xFF;
                        itemp += itemp2 + carry;
                        if (!(itemp & 0x100)) {
                            carry = 0;
                        } else {
                            carry = 1;
                        }
                        if (outfmt == FMTEXE) {
                            itemp3 = sectaddr[cursec][g_count3];
                        } else {
                            itemp3 = hexaddr[g_count3];
                        }
                        itemp3 &= 0xFF;
                        itemp4 = *(relsect + ADDR + g_count3);
                        itemp4 &= 0xFF;
                        itemp3 = itemp3 - itemp4 - borrow;
                        if (itemp > 0xFF) {
                            borrow = 1;
                        } else {
                            borrow = 0;
                        }
                        itemp += itemp3;
                        g_byte = itemp;
                        g_byte2 = (g_byte >> 4) & 15;
                        value[g_index3--] = hexchar(g_byte & 15);
                        value[g_index3--] = hexchar(g_byte2);
                    }
                    if (segdigs == 0) {
                        g_index3 = adrdigs;
                    } else {
                        g_index3 = segdigs + adrdigs + 1;
                    }
                } else {
                    g_index3 = 0;
                    g_count3 = segbytes - 1;
                    while (g_count3 != -1) {
                        if (outfmt == FMTEXE) {
                            g_byte = sectaddr[cursec][g_count3];
                        } else {
                            g_byte = hexseg[g_count3];
                        }
                        g_byte2 = (g_byte >> 4) & 15;
                        value[g_index3++] = hexchar(g_byte2);
                        value[g_index3++] = hexchar(g_byte & 15);
                        g_count3--;
                    }
                    if (segdigs != 0) {
                        value[g_index3++] = ':';
                    }
                    g_count3 = addrlen - 1;
                    while (g_count3 != -1) {
                        if (outfmt == FMTEXE) {
                            g_byte = sectaddr[cursec][g_count3];
                        } else {
                            g_byte = hexaddr[g_count3];
                        }
                        g_byte2 = (g_byte >> 4) & 15;
                        value[g_index3++] = hexchar(g_byte2);
                        value[g_index3++] = hexchar(g_byte & 15);
                        g_count3--;
                    }
                }
                g_count = write(relfd, value, g_index3);
                if (g_count != g_index3) {
                    g_index3 = 0;
                    while (msgupd[g_index3] != 0) {
                        *lineptr++ = msgupd[g_index3];
                        g_index3++;
                    }
                    g_index3 = 0;
                    while (relname[g_index3] != 0) {
                        *lineptr++ = relname[g_index3];
                        g_index3++;
                    }
                    *lineptr++ = '\n';
                    *lineptr = 0;
                    lstline(linebuf);
                    lineptr = linebuf;
                    close(relfd);
                    lstreloc = 0;
                    nerrors++;
                }
            }
        }
        break;

    /* Byte of code in the listing */
    case 11:
        for (g_count = 0; g_count != 4; g_count++) {
            posbyte[g_count] = readbyte();
        }
        itemp = readbyte();
        itemp &= 0xFF;
        lstoff = itemp;
        lstadr = 0;
        for (g_count = 3; g_count != -1; g_count--) {
            itemp = posbyte[g_count];
            itemp &= 0xFF;
            lstadr <<= 8;
            lstadr |= itemp;
        }
        if (lstreloc != 0) {
            ltemp = lseek(relfd, lstadr, 0);
            if (ltemp != lstadr) {
                g_index3 = 0;
                while (msgseek[g_index3] != 0) {
                    *lineptr++ = msgseek[g_index3];
                    g_index3++;
                }
                g_index3 = 0;
                while (relname[g_index3] != 0) {
                    *lineptr++ = relname[g_index3];
                    g_index3++;
                }
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                lineptr = linebuf;
                close(relfd);
                lstreloc = 0;
                nerrors++;
            } else {
                g_byte = codelst[lstoff];
                g_byte2 = (g_byte >> 4) & 15;
                value[0] = hexchar(g_byte2);
                value[1] = hexchar(g_byte & 15);
                g_count = write(relfd, value, 2);
                if (g_count != 2) {
                    g_index3 = 0;
                    while (msgupd[g_index3] != 0) {
                        *lineptr++ = msgupd[g_index3];
                        g_index3++;
                    }
                    g_index3 = 0;
                    while (relname[g_index3] != 0) {
                        *lineptr++ = relname[g_index3];
                        g_index3++;
                    }
                    *lineptr++ = '\n';
                    *lineptr = 0;
                    lstline(linebuf);
                    lineptr = linebuf;
                    close(relfd);
                    lstreloc = 0;
                    nerrors++;
                }
            }
        }
        break;

    /* Address in the listing, with a space after the first two bytes */
    case 14:
        for (g_count = 0; g_count != 4; g_count++) {
            posbyte[g_count] = readbyte();
        }
        relno = readbyte();
        relno &= 0xFF;
        lstadr = 0;
        for (g_count = 3; g_count != -1; g_count--) {
            itemp = posbyte[g_count];
            itemp &= 0xFF;
            lstadr <<= 8;
            lstadr |= itemp;
        }
        for (g_count = 0; g_count != segbytes; g_count++) {
            seg[g_count] = readbyte();
        }
        for (g_count = 0; g_count != addrlen; g_count++) {
            value[g_count] = readbyte();
        }
        if (lstreloc != 0) {
            ltemp = lseek(relfd, lstadr, 0);
            if (ltemp != lstadr) {
                g_index3 = 0;
                while (msgseek[g_index3] != 0) {
                    *lineptr++ = msgseek[g_index3];
                    g_index3++;
                }
                g_index3 = 0;
                while (relname[g_index3] != 0) {
                    *lineptr++ = relname[g_index3];
                    g_index3++;
                }
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                lineptr = linebuf;
                close(relfd);
                lstreloc = 0;
                nerrors++;
            } else {
                relsect = sectlist[filenum] + relno * SECTSIZE;
                carry = 0;
                for (g_count = 0; g_count != segbytes; g_count++) {
                    itemp = *(relsect + LOADSEG0 + g_count);
                    itemp &= 0xFF;
                    itemp2 = seg[g_count];
                    itemp2 &= 0xFF;
                    itemp += itemp2 + carry;
                    if (!(itemp & 0x100)) {
                        carry = 0;
                    } else {
                        carry = 1;
                    }
                    seg[g_count] = itemp;
                }
                carry = 0;
                for (g_count = 0; g_count != addrlen; g_count++) {
                    itemp = *(relsect + LOAD + g_count);
                    itemp &= 0xFF;
                    itemp2 = value[g_count];
                    itemp2 &= 0xFF;
                    itemp += itemp2 + carry;
                    if (!(itemp & 0x100)) {
                        carry = 0;
                    } else {
                        carry = 1;
                    }
                    value[g_count] = itemp;
                }
                g_index = 0;
                for (g_count = 0; g_count != segbytes; g_count++) {
                    g_byte = seg[segbytes - 1 - g_count];
                    g_byte2 = (g_byte >> 4) & 15;
                    text[g_index++] = hexchar(g_byte2);
                    text[g_index++] = hexchar(g_byte & 15);
                }
                if (segbytes != 0) {
                    text[g_index++] = ':';
                }
                for (g_count = 0; g_count != addrlen; g_count++) {
                    g_byte = value[addrlen - 1 - g_count];
                    g_byte2 = (g_byte >> 4) & 15;
                    if (g_count == 2) {
                        text[g_index++] = ' ';
                    }
                    text[g_index++] = hexchar(g_byte2);
                    text[g_index++] = hexchar(g_byte & 15);
                }
                g_count = write(relfd, text, g_index);
                if (g_count != g_index) {
                    g_index3 = 0;
                    while (msgupd[g_index3] != 0) {
                        *lineptr++ = msgupd[g_index3];
                        g_index3++;
                    }
                    g_index3 = 0;
                    while (relname[g_index3] != 0) {
                        *lineptr++ = relname[g_index3];
                        g_index3++;
                    }
                    *lineptr++ = '\n';
                    *lineptr = 0;
                    lstline(linebuf);
                    lineptr = linebuf;
                    close(relfd);
                    lstreloc = 0;
                    nerrors++;
                }
            }
        }
        break;

    /* The same without the space */
    case 17:
        for (g_count = 0; g_count != 4; g_count++) {
            posbyte[g_count] = readbyte();
        }
        relno = readbyte();
        relno &= 0xFF;
        lstadr = 0;
        for (g_count = 3; g_count != -1; g_count--) {
            itemp = posbyte[g_count];
            itemp &= 0xFF;
            lstadr <<= 8;
            lstadr |= itemp;
        }
        for (g_count = 0; g_count != segbytes; g_count++) {
            seg[g_count] = readbyte();
        }
        for (g_count = 0; g_count != addrlen; g_count++) {
            value[g_count] = readbyte();
        }
        if (lstreloc != 0) {
            ltemp = lseek(relfd, lstadr, 0);
            if (ltemp != lstadr) {
                g_index3 = 0;
                while (msgseek[g_index3] != 0) {
                    *lineptr++ = msgseek[g_index3];
                    g_index3++;
                }
                g_index3 = 0;
                while (relname[g_index3] != 0) {
                    *lineptr++ = relname[g_index3];
                    g_index3++;
                }
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                lineptr = linebuf;
                close(relfd);
                lstreloc = 0;
                nerrors++;
            } else {
                relsect = sectlist[filenum] + relno * SECTSIZE;
                carry = 0;
                for (g_count = 0; g_count != segbytes; g_count++) {
                    itemp = *(relsect + LOADSEG0 + g_count);
                    itemp &= 0xFF;
                    itemp2 = seg[g_count];
                    itemp2 &= 0xFF;
                    itemp += itemp2 + carry;
                    if (!(itemp & 0x100)) {
                        carry = 0;
                    } else {
                        carry = 1;
                    }
                    seg[g_count] = itemp;
                }
                carry = 0;
                for (g_count = 0; g_count != addrlen; g_count++) {
                    itemp = *(relsect + LOAD + g_count);
                    itemp &= 0xFF;
                    itemp2 = value[g_count];
                    itemp2 &= 0xFF;
                    itemp += itemp2 + carry;
                    if (!(itemp & 0x100)) {
                        carry = 0;
                    } else {
                        carry = 1;
                    }
                    value[g_count] = itemp;
                }
                g_index = 0;
                for (g_count = 0; g_count != segbytes; g_count++) {
                    g_byte = seg[segbytes - 1 - g_count];
                    g_byte2 = (g_byte >> 4) & 15;
                    text[g_index++] = hexchar(g_byte2);
                    text[g_index++] = hexchar(g_byte & 15);
                }
                if (segbytes != 0) {
                    text[g_index++] = ':';
                }
                for (g_count = 0; g_count != addrlen; g_count++) {
                    g_byte = value[addrlen - 1 - g_count];
                    g_byte2 = (g_byte >> 4) & 15;
                    switch (cputype) {
                    case 3:
                    case 10:
                    case 16:
                    case 19:
                        break;
                    }
                    text[g_index++] = hexchar(g_byte2);
                    text[g_index++] = hexchar(g_byte & 15);
                }
                g_count = write(relfd, text, g_index);
                if (g_count != g_index) {
                    g_index3 = 0;
                    while (msgupd[g_index3] != 0) {
                        *lineptr++ = msgupd[g_index3];
                        g_index3++;
                    }
                    g_index3 = 0;
                    while (relname[g_index3] != 0) {
                        *lineptr++ = relname[g_index3];
                        g_index3++;
                    }
                    *lineptr++ = '\n';
                    *lineptr = 0;
                    lstline(linebuf);
                    lineptr = linebuf;
                    close(relfd);
                    lstreloc = 0;
                    nerrors++;
                }
            }
        }
        break;

    /* Symbol table of the listing */
    case 15:
        savpos = lseek(infd, 0L, 1);
        lseek(infd, allpos[filenum], 0);
        stop = 0;
        while (stop == 0) {
            read(infd, &g_byte, 1);
            switch (g_byte) {
            case 7:
                switch (cputype) {
                case 7:
                case 8:
                case 9:
                    srcread = 11;
                    break;
                case 33:
                case 24:
                case 27:
                case 2:
                    srcread = 10;
                    break;
                case 3:
                case 10:
                case 16:
                case 19:
                    srcread = 11;
                    break;
                case 28:
                    srcread = 13;
                    break;
                default:
                    srcread = 9;
                    break;
                }
                read(infd, &g_byte2, 1);
                lseek(infd, (long)(srcread + g_byte2), 1);
                break;
            /* Symbol of the file */
            case 0xE:
                for (g_count = 0; g_count != 4; g_count++) {
                    read(infd, &g_byte, 1);
                    posbyte[g_count] = g_byte;
                }
                read(infd, &g_byte, 1);
                relno = g_byte;
                relno &= 0xFF;
                lstadr = 0;
                for (g_count = 3; g_count != -1; g_count--) {
                    itemp = posbyte[g_count];
                    itemp &= 0xFF;
                    lstadr <<= 8;
                    lstadr |= itemp;
                }
                for (g_count = 0; g_count != segbytes; g_count++) {
                    read(infd, &g_byte, 1);
                    seg[g_count] = g_byte;
                }
                for (g_count = 0; g_count != addrlen; g_count++) {
                    read(infd, &g_byte, 1);
                    value[g_count] = g_byte;
                }
                if (lstreloc != 0) {
                    ltemp = lseek(relfd, lstadr, 0);
                    if (ltemp != lstadr) {
                        g_index3 = 0;
                        while (msgseek[g_index3] != 0) {
                            *lineptr++ = msgseek[g_index3];
                            g_index3++;
                        }
                        g_index3 = 0;
                        while (relname[g_index3] != 0) {
                            *lineptr++ = relname[g_index3];
                            g_index3++;
                        }
                        *lineptr++ = '\n';
                        *lineptr = 0;
                        lstline(linebuf);
                        lineptr = linebuf;
                        close(relfd);
                        lstreloc = 0;
                        nerrors++;
                        stop = 1;
                    } else {
                        relsect = sectlist[filenum] + relno * SECTSIZE;
                        carry = 0;
                        for (g_count = 0; g_count != segbytes; g_count++) {
                            itemp = *(relsect + LOADSEG0 + g_count);
                            itemp &= 0xFF;
                            itemp2 = seg[g_count];
                            itemp2 &= 0xFF;
                            itemp += itemp2 + carry;
                            if (!(itemp & 0x100)) {
                                carry = 0;
                            } else {
                                carry = 1;
                            }
                            seg[g_count] = itemp;
                        }
                        carry = 0;
                        for (g_count = 0; g_count != addrlen; g_count++) {
                            itemp = *(relsect + LOAD + g_count);
                            itemp &= 0xFF;
                            itemp2 = value[g_count];
                            itemp2 &= 0xFF;
                            itemp += itemp2 + carry;
                            if (!(itemp & 0x100)) {
                                carry = 0;
                            } else {
                                carry = 1;
                            }
                            value[g_count] = itemp;
                        }
                        g_index = 0;
                        for (g_count = 0; g_count != segbytes; g_count++) {
                            g_byte = seg[segbytes - 1 - g_count];
                            g_byte2 = (g_byte >> 4) & 15;
                            text[g_index++] = hexchar(g_byte2);
                            text[g_index++] = hexchar(g_byte & 15);
                        }
                        if (segbytes != 0) {
                            text[g_index++] = ':';
                        } else {
                            text[g_index++] = ' ';
                        }
                        for (g_count = 0; g_count != addrlen; g_count++) {
                            g_byte = value[addrlen - 1 - g_count];
                            g_byte2 = (g_byte >> 4) & 15;
                            text[g_index++] = hexchar(g_byte2);
                            text[g_index++] = hexchar(g_byte & 15);
                        }
                        g_count = write(relfd, text, g_index);
                        if (g_count != g_index) {
                            g_index3 = 0;
                            while (msgupd[g_index3] != 0) {
                                *lineptr++ = msgupd[g_index3];
                                g_index3++;
                            }
                            g_index3 = 0;
                            while (relname[g_index3] != 0) {
                                *lineptr++ = relname[g_index3];
                                g_index3++;
                            }
                            *lineptr++ = '\n';
                            *lineptr = 0;
                            lstline(linebuf);
                            lineptr = linebuf;
                            close(relfd);
                            lstreloc = 0;
                            nerrors++;
                            stop = 1;
                        }
                    }
                }
                break;
            /* External symbol */
            case 0x10:
                for (g_count = 0; g_count != 4; g_count++) {
                    read(infd, &g_byte, 1);
                    posbyte[g_count] = g_byte;
                }
                read(infd, &g_byte, 1);
                relno = g_byte;
                relno &= 0xFF;
                lstadr = 0;
                for (g_count = 3; g_count != -1; g_count--) {
                    itemp = posbyte[g_count];
                    itemp &= 0xFF;
                    lstadr <<= 8;
                    lstadr |= itemp;
                }
                read(infd, name, SYMLEN);
                g_index3 = lookup(name);
                if (g_index3 != 0) {
                    relsym();
                    if (lstreloc != 0) {
                        ltemp = lseek(relfd, lstadr, 0);
                        if (ltemp != lstadr) {
                            g_index3 = 0;
                            while (msgseek[g_index3] != 0) {
                                *lineptr++ = msgseek[g_index3];
                                g_index3++;
                            }
                            g_index3 = 0;
                            while (relname[g_index3] != 0) {
                                *lineptr++ = relname[g_index3];
                                g_index3++;
                            }
                            *lineptr++ = '\n';
                            *lineptr = 0;
                            lstline(linebuf);
                            lineptr = linebuf;
                            close(relfd);
                            lstreloc = 0;
                            nerrors++;
                            stop = 1;
                        } else {
                            g_index = 0;
                            for (g_count = 0; g_count != segbytes; g_count++) {
                                g_byte = *(cursym + SYMSEG + segbytes - 1 - g_count);
                                g_byte2 = (g_byte >> 4) & 15;
                                text[g_index++] = hexchar(g_byte2);
                                text[g_index++] = hexchar(g_byte & 15);
                            }
                            if (segbytes != 0) {
                                text[g_index++] = ':';
                            }
                            for (g_count = 0; g_count != addrlen; g_count++) {
                                g_byte = *(cursym + SYMVAL + addrlen - 1 - g_count);
                                g_byte2 = (g_byte >> 4) & 15;
                                text[g_index++] = hexchar(g_byte2);
                                text[g_index++] = hexchar(g_byte & 15);
                            }
                            while (g_index < 8) {
                                text[g_index++] = ' ';
                            }
                            g_count = write(relfd, text, g_index);
                            if (g_count != g_index) {
                                g_index3 = 0;
                                while (msgupd[g_index3] != 0) {
                                    *lineptr++ = msgupd[g_index3];
                                    g_index3++;
                                }
                                g_index3 = 0;
                                while (relname[g_index3] != 0) {
                                    *lineptr++ = relname[g_index3];
                                    g_index3++;
                                }
                                *lineptr++ = '\n';
                                *lineptr = 0;
                                lstline(linebuf);
                                lineptr = linebuf;
                                close(relfd);
                                lstreloc = 0;
                                nerrors++;
                                stop = 1;
                            }
                        }
                    }
                }
                break;
            default:
                stop = 1;
                break;
            }
        }
        lseek(infd, savpos, 0);
        break;

    /* End of the code */
    case 0x7E:
        g_ptr = codebuf;
        fromrec = 1;
        while (g_ptr != codeend) {
            outcode(*g_ptr);
            g_ptr++;
        }
        fromrec = 0;
        codeend = codebuf;
        if (outfmt == FMTEXE) {
            codedone = 1;
            outcode(0);
        } else if (outfmt == FMTHEX || outfmt == FMTXHEX || outfmt == FMTTEK || outfmt == FMTS19 ||
                   outfmt == FMTS28 || outfmt == FMTS37) {
            atend = hexend = 1;
            nocode = 0;
            outcode(0);
            atend = 0;
            codedone = 1;
            if (mapopen == 1) {
                putrec(RECEND);
                borrow = 1;
                for (g_index4 = 0; g_index4 != 10; g_index4++) {
                    itemp = hexaddr[g_index4];
                    itemp &= 0xFF;
                    itemp -= borrow;
                    mapsize[g_index4] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        borrow = 1;
                    } else {
                        borrow = 0;
                    }
                }
                for (g_index4 = 0; g_index4 != outabyte; g_index4++) {
                    putrec(mapsize[outabyte - 1 - g_index4]);
                }
                mapopen = 0;
            }
        }
        break;

    default:
        printf("Unknown object code record type = %d\n", rectype);
        goto bad;
        break;

    /* As in relocate, the breaks after the gotos do nothing */
    bad:
        wrerr = 1;
        goto done;
        break;
    }
done:
    return wrerr;
}
