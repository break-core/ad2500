/*
 * Output of the code. Writes the bytes in the chosen output format, the last
 * record, and for the executable format the sections in address order.
 *
 * Module at 100F:000E (linear 100FE) in the target.
 */

#include "stdio.h"
#include "globals.h"
#include "relvars.h"
#include "runvars.h"
#include "codevars.h"
#include "sections.h"

extern char *alloc();
extern int close();
extern int creatraw();
extern delfile();
extern char hexchar();
extern long lseek();
extern int openraw();
extern int read();
extern int write();

extern int memerr; /* 99D6, the last allocation failed */

/*
 * Write a byte of code. The executable format collects the bytes of each
 * section in a temporary file. The others go straight into the output buffer.
 */
outcode(c)
char c;
{
    if (nocode == 1) {
        /* No code, only the address goes on */
        if (fromrec == 1) {
            if (noout == 0) {
                if (outfmt == FMTHEX || outfmt == FMTXHEX || outfmt == FMTTEK || outfmt == FMTS19 ||
                    outfmt == FMTS28 || outfmt == FMTS37) {
                    carry = 1;
                    for (g_count3 = 0; g_count3 != 10; g_count3++) {
                        itemp = hexaddr[g_count3];
                        itemp &= 0xFF;
                        itemp += carry;
                        hexaddr[g_count3] = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            carry = 1;
                        } else {
                            carry = 0;
                        }
                    }
                }
            }
        }
        goto done;
    }

    if (outfmt == FMTEXE) {
        if (secnew == 0) {
            if (tempptr[cursec] == tempbuf[cursec] + 0x200) {
                g_index = 0x200;
                g_count = write(tempfd[cursec], tempbuf[cursec], g_index);
                if (g_count != 0x200) {
                    outerr = wrerr = 1;
                    ineof = 2;
                    goto done;
                }
                tempptr[cursec] = tempbuf[cursec];
            }
        }
        if (secchg == 1) {
            if (secfirst == 0 && cursec != prevsec) {
                temppos[prevsec] = lseek(tempfd[prevsec], 0L, 1);
                close(tempfd[prevsec]);
            }
            secchg = 0;
            if (secnew == 1) {
                tempfd[cursec] = creatraw(tempname[cursec], 0777);
                if (tempfd[cursec] == -1) {
                    printf("\nCan't Create Temporary Object File\n");
                    outerr = wrerr = 1;
                    ineof = 2;
                    goto done;
                }
                filemark[cursec] = 1;
                temppos[cursec] = 0;
                close(tempfd[cursec]);
            }
            if (secfirst == 1 || cursec != prevsec) {
                tempfd[cursec] = openraw(tempname[cursec], 2);
                if (tempfd[cursec] == -1) {
                    /* An empty section doesn't need its file */
                    itemp = 0;
                    for (g_count = 0; g_count != 10; g_count++) {
                        itemp |= *(relsect + SIZE + g_count);
                    }
                    if (itemp != 0) {
                        printf("\nCan't Open Temporary Object File\n");
                        outerr = wrerr = 1;
                        ineof = 2;
                        goto done;
                    }
                }
                lseek(tempfd[cursec], temppos[cursec], 0);
            }
            secfirst = 0;
            if (secnew == 1) {
                ltemp3 = 0x200;
                tempbuf[cursec] = alloc(ltemp3);
                if (memerr == 1) {
                    outerr = wrerr = 1;
                    ineof = 3;
                    goto done;
                }
                tempptr[cursec] = tempbuf[cursec];
                secnew = 0;
            }

            /* Fill the gap up to the address of the code */
            borrow = 0;
            notzero = 0;
            if (atorg == 0 && noout == 0) {
                for (g_count3 = 0; g_count3 != 10; g_count3++) {
                    itemp = codeloc[cursec][g_count3];
                    itemp &= 0xFF;
                    itemp2 = sectaddr[cursec][g_count3];
                    itemp2 &= 0xFF;
                    itemp = itemp - itemp2 - borrow;
                    gapsize[g_count3] = itemp;
                    notzero |= itemp & 0xFF;
                    if ((itemp & 0x100) == 0x100) {
                        borrow = 1;
                    } else {
                        borrow = 0;
                    }
                }
            }
            if (notzero != 0) {
                savcode = c;
                gapleft = 1;
                while (gapleft != 0) {
                    outcode(fillchar);
                    if (outerr == 1) {
                        goto done;
                    }
                    gapleft = 0;
                    borrow = 1;
                    for (g_count3 = 0; g_count3 != 10; g_count3++) {
                        itemp = gapsize[g_count3];
                        itemp &= 0xFF;
                        itemp -= borrow;
                        gapsize[g_count3] = itemp;
                        gapleft |= itemp & 0xFF;
                        if ((itemp & 0x100) == 0x100) {
                            borrow = 1;
                        } else {
                            borrow = 0;
                        }
                    }
                }
                c = savcode;
            }
        }
        if (codedone == 0 && noout == 0) {
            *tempptr[cursec]++ = c;
            if (tempptr[cursec] == tempbuf[cursec] + 0x200) {
                g_index = 0x200;
                g_count = write(tempfd[cursec], tempbuf[cursec], g_index);
                if (g_count != 0x200) {
                    outerr = wrerr = 1;
                    ineof = 2;
                    goto done;
                }
                tempptr[cursec] = tempbuf[cursec];
            }
            carry = 1;
            for (g_count3 = 0; g_count3 != 10; g_count3++) {
                itemp = sectaddr[cursec][g_count3];
                itemp &= 0xFF;
                itemp += carry;
                sectaddr[cursec][g_count3] = itemp;
                if ((itemp & 0x100) == 0x100) {
                    carry = 1;
                } else {
                    carry = 0;
                }
            }
        }
    }

    /* Intel Hex */
    if ((outfmt == FMTHEX || outfmt == FMTXHEX) && noout == 0) {
        if (outend <= outptr) {
            g_count = write(outfd, outbuf, outptr - outbuf);
            if (g_count != outptr - outbuf) {
                outerr = wrerr = 1;
                ineof = 2;
            }
            outptr = outbuf;
        }
        if (hexend == 0) {
            *hexptr++ = hexchar((c >> 4) & 15);
            *hexptr++ = hexchar(c & 15);
            hexcnt += c;
            hexfull += 1;
            carry = 1;
            for (g_count3 = 0; g_count3 != 10; g_count3++) {
                itemp = hexaddr[g_count3];
                itemp &= 0xFF;
                itemp += carry;
                hexaddr[g_count3] = itemp;
                if ((itemp & 0x100) == 0x100) {
                    carry = 1;
                } else {
                    carry = 0;
                }
            }
        }
        if (hexfull == recsize || hexend == 1) {
            if (hexfull != 0) {
                *outptr++ = ':';
                *outptr++ = hexchar((hexfull >> 4) & 15);
                *outptr++ = hexchar(hexfull & 15);
                hexcnt += hexfull;
                g_char = newaddr[1];
                *outptr++ = hexchar((g_char >> 4) & 15);
                *outptr++ = hexchar(g_char & 15);
                hexcnt += g_char;
                g_char = newaddr[0];
                *outptr++ = hexchar((g_char >> 4) & 15);
                *outptr++ = hexchar(g_char & 15);
                hexcnt += g_char;
                *outptr++ = '0';
                *outptr++ = '0';
                g_index4 = hexptr - hexbuf;
                hexptr = hexbuf;
                while (g_index4 != 0) {
                    *outptr = *hexptr;
                    hexptr++;
                    outptr++;
                    g_index4--;
                }
                hexcnt = -hexcnt;
                *outptr++ = hexchar((hexcnt >> 4) & 15);
                *outptr++ = hexchar(hexcnt & 15);
                *outptr++ = '\r';
                *outptr++ = '\n';
            }
            hexptr = hexbuf;
            hexcnt = 0;
            hexfull = 0;
            for (g_index4 = 0; g_index4 != 10; g_index4++) {
                newaddr[g_index4] = hexaddr[g_index4];
            }
        }
        if (atend == 0 && hexend == 1 && outfmt == FMTXHEX) {
            /* The stray semicolon is in the original, so a segment record is always written */
            if (hexseg[0] != newseg[0] || hexseg[1] != newseg[1])
                ;
            *outptr++ = ':';
            *outptr++ = '0';
            *outptr++ = '2';
            segcnt = 2;
            *outptr++ = '0';
            *outptr++ = '0';
            *outptr++ = '0';
            *outptr++ = '0';
            *outptr++ = '0';
            *outptr++ = '2';
            segcnt += 2;
            g_char = hexseg[1];
            *outptr++ = hexchar((g_char >> 4) & 15);
            *outptr++ = hexchar(g_char & 15);
            segcnt += g_char;
            g_char = hexseg[0];
            *outptr++ = hexchar((g_char >> 4) & 15);
            *outptr++ = hexchar(g_char & 15);
            segcnt += g_char;
            segcnt = -segcnt;
            *outptr++ = hexchar((segcnt >> 4) & 15);
            *outptr++ = hexchar(segcnt & 15);
            *outptr++ = '\r';
            *outptr++ = '\n';
            newseg[0] = hexseg[0];
            newseg[1] = hexseg[1];
        }
        hexend = 0;
    }

    /* Motorola S19 */
    if (outfmt == FMTS19 && noout == 0) {
        if (outend <= outptr) {
            g_count = write(outfd, outbuf, outptr - outbuf);
            if (g_count != outptr - outbuf) {
                outerr = wrerr = 1;
                ineof = 2;
            }
            outptr = outbuf;
        }
        if (hexend == 0) {
            *hexptr++ = hexchar((c >> 4) & 15);
            *hexptr++ = hexchar(c & 15);
            hexcnt += c;
            hexfull += 1;
            if (ishead == 0) {
                carry = 1;
                for (g_count3 = 0; g_count3 != 10; g_count3++) {
                    itemp = hexaddr[g_count3];
                    itemp &= 0xFF;
                    itemp += carry;
                    hexaddr[g_count3] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        carry = 1;
                    } else {
                        carry = 0;
                    }
                }
            }
        }
        if (hexfull == recsize || hexend == 1) {
            if (hexfull != 0) {
                if (ishead != 0) {
                    *outptr++ = 'S';
                    *outptr++ = '0';
                } else {
                    *outptr++ = 'S';
                    *outptr++ = '1';
                }
                hexfull += 3;
                *outptr++ = hexchar((hexfull >> 4) & 15);
                *outptr++ = hexchar(hexfull & 15);
                hexcnt += hexfull;
                if (ishead != 0) {
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                } else {
                    g_char = newaddr[1];
                    *outptr++ = hexchar((g_char >> 4) & 15);
                    *outptr++ = hexchar(g_char & 15);
                    hexcnt += g_char;
                    g_char = newaddr[0];
                    *outptr++ = hexchar((g_char >> 4) & 15);
                    *outptr++ = hexchar(g_char & 15);
                    hexcnt += g_char;
                }
                g_index4 = hexptr - hexbuf;
                hexptr = hexbuf;
                while (g_index4 != 0) {
                    *outptr = *hexptr;
                    hexptr++;
                    outptr++;
                    g_index4--;
                }
                hexcnt = ~hexcnt;
                *outptr++ = hexchar((hexcnt >> 4) & 15);
                *outptr++ = hexchar(hexcnt & 15);
                *outptr++ = '\r';
                *outptr++ = '\n';
            }
            hexptr = hexbuf;
            hexcnt = 0;
            hexend = 0;
            hexfull = 0;
            for (g_index4 = 0; g_index4 != 10; g_index4++) {
                newaddr[g_index4] = hexaddr[g_index4];
            }
        }
    }

    /* Motorola S28 */
    if (outfmt == FMTS28 && noout == 0) {
        if (outend <= outptr) {
            g_count = write(outfd, outbuf, outptr - outbuf);
            if (g_count != outptr - outbuf) {
                outerr = wrerr = 1;
                ineof = 2;
            }
            outptr = outbuf;
        }
        if (hexend == 0) {
            *hexptr++ = hexchar((c >> 4) & 15);
            *hexptr++ = hexchar(c & 15);
            hexcnt += c;
            hexfull += 1;
            if (ishead == 0) {
                carry = 1;
                for (g_count3 = 0; g_count3 != 10; g_count3++) {
                    itemp = hexaddr[g_count3];
                    itemp &= 0xFF;
                    itemp += carry;
                    hexaddr[g_count3] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        carry = 1;
                    } else {
                        carry = 0;
                    }
                }
            }
        }
        if (hexfull == recsize || hexend == 1) {
            if (hexfull != 0) {
                if (ishead != 0) {
                    *outptr++ = 'S';
                    *outptr++ = '0';
                } else {
                    *outptr++ = 'S';
                    *outptr++ = '2';
                }
                hexfull += 4;
                *outptr++ = hexchar((hexfull >> 4) & 15);
                *outptr++ = hexchar(hexfull & 15);
                hexcnt += hexfull;
                if (ishead != 0) {
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                } else {
                    g_char = newaddr[2];
                    *outptr++ = hexchar((g_char >> 4) & 15);
                    *outptr++ = hexchar(g_char & 15);
                    hexcnt += g_char;
                    g_char = newaddr[1];
                    *outptr++ = hexchar((g_char >> 4) & 15);
                    *outptr++ = hexchar(g_char & 15);
                    hexcnt += g_char;
                    g_char = newaddr[0];
                    *outptr++ = hexchar((g_char >> 4) & 15);
                    *outptr++ = hexchar(g_char & 15);
                    hexcnt += g_char;
                }
                g_index4 = hexptr - hexbuf;
                hexptr = hexbuf;
                while (g_index4 != 0) {
                    *outptr = *hexptr;
                    hexptr++;
                    outptr++;
                    g_index4--;
                }
                hexcnt = ~hexcnt;
                *outptr++ = hexchar((hexcnt >> 4) & 15);
                *outptr++ = hexchar(hexcnt & 15);
                *outptr++ = '\r';
                *outptr++ = '\n';
            }
            hexptr = hexbuf;
            hexcnt = 0;
            hexend = 0;
            hexfull = 0;
            for (g_index4 = 0; g_index4 != 10; g_index4++) {
                newaddr[g_index4] = hexaddr[g_index4];
            }
        }
    }

    /* Motorola S37 */
    if (outfmt == FMTS37 && noout == 0) {
        if (outend <= outptr) {
            g_count = write(outfd, outbuf, outptr - outbuf);
            if (g_count != outptr - outbuf) {
                outerr = wrerr = 1;
                ineof = 2;
            }
            outptr = outbuf;
        }
        if (hexend == 0) {
            *hexptr++ = hexchar((c >> 4) & 15);
            *hexptr++ = hexchar(c & 15);
            hexcnt += c;
            hexfull += 1;
            if (ishead == 0) {
                carry = 1;
                for (g_count3 = 0; g_count3 != 10; g_count3++) {
                    itemp = hexaddr[g_count3];
                    itemp &= 0xFF;
                    itemp += carry;
                    hexaddr[g_count3] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        carry = 1;
                    } else {
                        carry = 0;
                    }
                }
            }
        }
        if (hexfull == recsize || hexend == 1) {
            if (hexfull != 0) {
                if (ishead != 0) {
                    *outptr++ = 'S';
                    *outptr++ = '0';
                } else {
                    *outptr++ = 'S';
                    *outptr++ = '3';
                }
                hexfull += 5;
                *outptr++ = hexchar((hexfull >> 4) & 15);
                *outptr++ = hexchar(hexfull & 15);
                hexcnt += hexfull;
                if (ishead != 0) {
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                    *outptr++ = '0';
                } else {
                    g_char = newaddr[3];
                    *outptr++ = hexchar((g_char >> 4) & 15);
                    *outptr++ = hexchar(g_char & 15);
                    hexcnt += g_char;
                    g_char = newaddr[2];
                    *outptr++ = hexchar((g_char >> 4) & 15);
                    *outptr++ = hexchar(g_char & 15);
                    hexcnt += g_char;
                    g_char = newaddr[1];
                    *outptr++ = hexchar((g_char >> 4) & 15);
                    *outptr++ = hexchar(g_char & 15);
                    hexcnt += g_char;
                    g_char = newaddr[0];
                    *outptr++ = hexchar((g_char >> 4) & 15);
                    *outptr++ = hexchar(g_char & 15);
                    hexcnt += g_char;
                }
                g_index4 = hexptr - hexbuf;
                hexptr = hexbuf;
                while (g_index4 != 0) {
                    *outptr = *hexptr;
                    hexptr++;
                    outptr++;
                    g_index4--;
                }
                hexcnt = ~hexcnt;
                *outptr++ = hexchar((hexcnt >> 4) & 15);
                *outptr++ = hexchar(hexcnt & 15);
                *outptr++ = '\r';
                *outptr++ = '\n';
            }
            hexptr = hexbuf;
            hexcnt = 0;
            hexend = 0;
            hexfull = 0;
            for (g_index4 = 0; g_index4 != 10; g_index4++) {
                newaddr[g_index4] = hexaddr[g_index4];
            }
        }
    }

    /* Tektronix Hex. The checksums add up digits */
    if (outfmt == FMTTEK && noout == 0) {
        if (outend <= outptr) {
            g_count = write(outfd, outbuf, outptr - outbuf);
            if (g_count != outptr - outbuf) {
                outerr = wrerr = 1;
                ineof = 2;
            }
            outptr = outbuf;
        }
        if (hexend == 0) {
            hidigit = c >> 4;
            hidigit &= 15;
            c &= 15;
            hexcnt += hidigit + c;
            *hexptr++ = hexchar(hidigit);
            *hexptr++ = hexchar(c);
            hexfull += 1;
            carry = 1;
            for (g_count3 = 0; g_count3 != 10; g_count3++) {
                itemp = hexaddr[g_count3];
                itemp &= 0xFF;
                itemp += carry;
                hexaddr[g_count3] = itemp;
                if ((itemp & 0x100) == 0x100) {
                    carry = 1;
                } else {
                    carry = 0;
                }
            }
        }
        if (hexfull == recsize || hexend == 1) {
            if (hexfull != 0) {
                recsum = 0;
                *outptr++ = '/';
                g_char = newaddr[1];
                hidigit = g_char >> 4;
                g_char &= 15;
                hidigit &= 15;
                recsum += g_char + hidigit;
                *outptr++ = hexchar(hidigit);
                *outptr++ = hexchar(g_char);
                g_char = newaddr[0];
                hidigit = g_char >> 4;
                g_char &= 15;
                hidigit &= 15;
                recsum += g_char + hidigit;
                *outptr++ = hexchar(hidigit);
                *outptr++ = hexchar(g_char);
                g_char = hexfull;
                hidigit = g_char >> 4;
                g_char &= 15;
                hidigit &= 15;
                recsum += g_char + hidigit;
                *outptr++ = hexchar(hidigit);
                *outptr++ = hexchar(g_char);
                *outptr++ = hexchar((recsum >> 4) & 15);
                *outptr++ = hexchar(recsum & 15);
                g_index4 = hexptr - hexbuf;
                hexptr = hexbuf;
                while (g_index4 != 0) {
                    *outptr = *hexptr;
                    hexptr++;
                    outptr++;
                    g_index4--;
                }
                *outptr++ = hexchar((hexcnt >> 4) & 15);
                *outptr++ = hexchar(hexcnt & 15);
                *outptr++ = '\r';
                *outptr++ = '\n';
            }
            hexptr = hexbuf;
            hexcnt = 0;
            hexend = 0;
            hexfull = 0;
            for (g_index4 = 0; g_index4 != 10; g_index4++) {
                newaddr[g_index4] = hexaddr[g_index4];
            }
        }
    }

done:;
}

/* Write the last record with the entry address and empty the buffers */
outflush()
{
    if (outfmt == FMTEXE) {
        temppos[cursec] = lseek(tempfd[cursec], 0L, 1);
        close(tempfd[cursec]);
        for (g_count = 0; g_count != sectno; g_count++) {
            if (tempptr[g_count] != tempbuf[g_count]) {
                g_index2 = tempptr[g_count] - tempbuf[g_count];
                tempfd[g_count] = openraw(tempname[g_count], 2);
                if (tempfd[g_count] != -1) {
                    lseek(tempfd[g_count], temppos[g_count], 0);
                    g_index = write(tempfd[g_count], tempbuf[g_count], g_index2);
                    if (g_index != g_index2) {
                        outerr = wrerr = 1;
                        ineof = 2;
                        goto done;
                    }
                    temppos[g_count] += g_index;
                    close(tempfd[g_count]);
                }
            }
            if (temppos[g_count] == 0) {
                secdone[g_count] = 1;
            }
        }
        goto done;
    }
    if (outfmt == FMTHEX || outfmt == FMTXHEX) {
        if (hasentry != 0) {
            if (outfmt == FMTXHEX) {
                *outptr++ = ':';
                *outptr++ = '0';
                *outptr++ = '2';
                hexcnt = 2;
                *outptr++ = '0';
                *outptr++ = '0';
                *outptr++ = '0';
                *outptr++ = '0';
                *outptr++ = '0';
                *outptr++ = '2';
                hexcnt += 2;
                g_char = entryseg[1];
                *outptr++ = hexchar((g_char >> 4) & 15);
                *outptr++ = hexchar(g_char & 15);
                hexcnt += g_char;
                g_char = entryseg[0];
                *outptr++ = hexchar((g_char >> 4) & 15);
                *outptr++ = hexchar(g_char & 15);
                hexcnt += g_char;
                hexcnt = -hexcnt;
                *outptr++ = hexchar((hexcnt >> 4) & 15);
                *outptr++ = hexchar(hexcnt & 15);
                *outptr++ = '\r';
                *outptr++ = '\n';
                hexcnt = 0;
            }
            *outptr++ = ':';
            *outptr++ = '0';
            *outptr++ = '2';
            hexcnt = 2;
            g_char = entryadr[1];
            *outptr++ = hexchar((g_char >> 4) & 15);
            *outptr++ = hexchar(g_char & 15);
            hexcnt += g_char;
            g_char = entryadr[0];
            *outptr++ = hexchar((g_char >> 4) & 15);
            *outptr++ = hexchar(g_char & 15);
            hexcnt += g_char;
            *outptr++ = '0';
            *outptr++ = '3';
            hexcnt += 3;
            g_char = entryadr[1];
            *outptr++ = hexchar((g_char >> 4) & 15);
            *outptr++ = hexchar(g_char & 15);
            hexcnt += g_char;
            g_char = entryadr[0];
            *outptr++ = hexchar((g_char >> 4) & 15);
            *outptr++ = hexchar(g_char & 15);
            hexcnt += g_char;
            hexcnt = -hexcnt;
            *outptr++ = hexchar((hexcnt >> 4) & 15);
            *outptr++ = hexchar(hexcnt & 15);
            *outptr++ = '\r';
            *outptr++ = '\n';
            hexcnt = 0;
        }
        *outptr++ = ':';
        *outptr++ = '0';
        *outptr++ = '0';
        *outptr++ = '0';
        *outptr++ = '0';
        *outptr++ = '0';
        *outptr++ = '0';
        *outptr++ = '0';
        *outptr++ = '1';
        *outptr++ = 'F';
        *outptr++ = 'F';
        *outptr++ = '\r';
        *outptr++ = '\n';
        if (outptr != outbuf) {
            g_count = outptr - outbuf;
            g_index = write(outfd, outbuf, g_count);
            if (g_index != g_count) {
                outerr = wrerr = 1;
                ineof = 2;
                goto done;
            }
        }
        goto done;
    }
    if (outfmt == FMTS19) {
        if (hasentry == 0) {
            entryadr[0] = entryadr[1] = 0;
        }
        *outptr++ = 'S';
        *outptr++ = '9';
        recsum = 3;
        *outptr++ = '0';
        *outptr++ = '3';
        g_char = entryadr[1];
        recsum += g_char;
        hidigit = g_char >> 4;
        g_char &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(g_char);
        g_char = entryadr[0];
        recsum += g_char;
        hidigit = g_char >> 4;
        g_char &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(g_char);
        recsum = ~recsum;
        hidigit = recsum >> 4;
        recsum &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(recsum);
        *outptr++ = '\r';
        *outptr++ = '\n';
        if (outptr != outbuf) {
            g_count = outptr - outbuf;
            g_index = write(outfd, outbuf, g_count);
            if (g_index != g_count) {
                outerr = wrerr = 1;
                ineof = 2;
                goto done;
            }
        }
        goto done;
    }
    if (outfmt == FMTS28) {
        if (hasentry == 0) {
            entryadr[0] = entryadr[1] = entryadr[2] = 0;
        }
        *outptr++ = 'S';
        *outptr++ = '8';
        recsum = 4;
        *outptr++ = '0';
        *outptr++ = '4';
        g_char = entryadr[2];
        recsum += g_char;
        hidigit = g_char >> 4;
        g_char &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(g_char);
        g_char = entryadr[1];
        recsum += g_char;
        hidigit = g_char >> 4;
        g_char &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(g_char);
        g_char = entryadr[0];
        recsum += g_char;
        hidigit = g_char >> 4;
        g_char &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(g_char);
        recsum = ~recsum;
        hidigit = recsum >> 4;
        recsum &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(recsum);
        *outptr++ = '\r';
        *outptr++ = '\n';
        if (outptr != outbuf) {
            g_count = outptr - outbuf;
            g_index = write(outfd, outbuf, g_count);
            if (g_index != g_count) {
                outerr = wrerr = 1;
                ineof = 2;
                goto done;
            }
        }
        goto done;
    }
    if (outfmt == FMTS37) {
        if (hasentry == 0) {
            entryadr[0] = entryadr[1] = entryadr[2] = entryadr[3] = 0;
        }
        *outptr++ = 'S';
        *outptr++ = '7';
        recsum = 5;
        *outptr++ = '0';
        *outptr++ = '5';
        g_char = entryadr[3];
        recsum += g_char;
        hidigit = g_char >> 4;
        g_char &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(g_char);
        g_char = entryadr[2];
        recsum += g_char;
        hidigit = g_char >> 4;
        g_char &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(g_char);
        g_char = entryadr[1];
        recsum += g_char;
        hidigit = g_char >> 4;
        g_char &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(g_char);
        g_char = entryadr[0];
        recsum += g_char;
        hidigit = g_char >> 4;
        g_char &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(g_char);
        recsum = ~recsum;
        hidigit = recsum >> 4;
        recsum &= 15;
        hidigit &= 15;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(recsum);
        *outptr++ = '\r';
        *outptr++ = '\n';
        if (outptr != outbuf) {
            g_count = outptr - outbuf;
            g_index = write(outfd, outbuf, g_count);
            if (g_index != g_count) {
                outerr = wrerr = 1;
                ineof = 2;
                goto done;
            }
        }
        goto done;
    }
    if (outfmt == FMTTEK) {
        *outptr++ = '/';
        if (hasentry == 0) {
            entryadr[0] = entryadr[1] = 0;
        }
        recsum = 0;
        g_char = entryadr[1];
        hidigit = g_char >> 4;
        g_char &= 15;
        hidigit &= 15;
        recsum += g_char + hidigit;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(g_char);
        g_char = entryadr[0];
        hidigit = g_char >> 4;
        g_char &= 15;
        hidigit &= 15;
        recsum += g_char + hidigit;
        *outptr++ = hexchar(hidigit);
        *outptr++ = hexchar(g_char);
        *outptr++ = '0';
        *outptr++ = '0';
        *outptr++ = hexchar((recsum >> 4) & 15);
        *outptr++ = hexchar(recsum & 15);
        *outptr++ = '0';
        *outptr++ = '0';
        *outptr++ = '\r';
        *outptr++ = '\n';
        if (outptr != outbuf) {
            g_count = outptr - outbuf;
            g_index = write(outfd, outbuf, g_count);
            if (g_index != g_count) {
                outerr = wrerr = 1;
                ineof = 2;
                goto done;
            }
        }
        goto done;
    }

done:;
}

/*
 * Put the temporary files of the sections into the output file, lowest
 * address first, with the gaps filled. Then delete them.
 */
outclose()
{
    if (outfmt == FMTEXE) {
        firstout = 1;
        for (g_count = 0; g_count != sectno; g_count++) {
            g_index = 0;
            while (secdone[g_index] != 0 && g_index != sectno) {
                g_index++;
            }
            if (g_index != sectno) {
                /* Look for the lowest address of those left */
                lowsect = g_index;
                if (sectno - 1 != g_index) {
                    for (g_index2 = g_index + 1; g_index2 != sectno; g_index2++) {
                        if (secdone[g_index2] == 0) {
                            borrow = 0;
                            notzero = 0;
                            for (g_count2 = 0; g_count2 != 2; g_count2++) {
                                itemp = sectseg[g_index][g_count2];
                                itemp &= 0xFF;
                                itemp2 = sectseg[g_index2][g_count2];
                                itemp2 &= 0xFF;
                                itemp = itemp - itemp2 - borrow;
                                notzero |= itemp & 0xFF;
                                if ((itemp & 0x100) == 0x100) {
                                    borrow = 1;
                                } else {
                                    borrow = 0;
                                }
                            }
                            if (notzero != 0 && borrow == 0) {
                                lowsect = g_index2;
                                g_index = g_index2;
                            } else {
                                if (notzero == 0) {
                                    borrow = 0;
                                    for (g_count2 = 0; g_count2 != 10; g_count2++) {
                                        itemp = sectload[g_index][g_count2];
                                        itemp &= 0xFF;
                                        itemp2 = sectload[g_index2][g_count2];
                                        itemp2 &= 0xFF;
                                        itemp = itemp - itemp2 - borrow;
                                        if ((itemp & 0x100) == 0x100) {
                                            borrow = 1;
                                        } else {
                                            borrow = 0;
                                        }
                                    }
                                    if (borrow == 0) {
                                        lowsect = g_index2;
                                        g_index = g_index2;
                                    }
                                }
                            }
                        }
                    }
                }
                if (filemark[lowsect] == 0) {
                    continue;
                }
                tempfd[lowsect] = openraw(tempname[lowsect], 2);
                if (tempfd[lowsect] == -1) {
                    printf("\nError Opening Temporary File\n");
                    outerr = wrerr = 1;
                    ineof = 2;
                    goto done;
                }
                if (firstout == 0) {
                    borrow = 0;
                    for (g_index4 = 0; g_index4 != 10; g_index4++) {
                        itemp = sectload[lowsect][g_index4];
                        itemp &= 0xFF;
                        itemp2 = lastadr[g_index4];
                        itemp2 &= 0xFF;
                        itemp = itemp - itemp2 - borrow;
                        gapsize[g_index4] = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            borrow = 1;
                        } else {
                            borrow = 0;
                        }
                    }
                    ltemp3 = 0;
                    for (g_index4 = 3; g_index4 >= 0; g_index4--) {
                        itemp = gapsize[g_index4];
                        itemp &= 0xFF;
                        ltemp3 = (ltemp3 << 8) | itemp;
                    }
                    if (temppos[lowsect] == 0) {
                        ltemp3 = 0;
                    }
                    if (ltemp3 < 0) {
                        printf("\nOverlapping Addresses.  Link Terminated\n");
                        nerrors++;
                        wrerr = 3;
                        goto done;
                    }
                    g_char = fillchar;
                    while (ltemp3 != 0) {
                        g_index4 = write(outfd, &g_char, 1);
                        if (g_index4 != 1) {
                            printf("\nError Writing Output File\n");
                            outerr = wrerr = 1;
                            ineof = 2;
                            goto done;
                        }
                        ltemp3--;
                    }
                }
                for (g_index4 = 0; g_index4 != 10; g_index4++) {
                    lastadr[g_index4] = sectload[lowsect][g_index4];
                }
                inlast = 0;
                while (inlast == 0) {
                    g_index3 = read(tempfd[lowsect], tempbuf[lowsect], 0x200);
                    if (g_index3 != 0x200) {
                        inlast = 1;
                    }
                    g_count3 = write(outfd, tempbuf[lowsect], g_index3);
                    if (g_count3 != g_index3) {
                        printf("\nError Writing Output File\n");
                        outerr = wrerr = 1;
                        ineof = 2;
                        goto done;
                    }
                    /* Address after the bytes written */
                    carry = 0;
                    ltemp3 = g_index3;
                    ltemp3 &= 0xFFFFFFFF;
                    for (g_index4 = 0; g_index4 != 10; g_index4++) {
                        itemp = lastadr[g_index4];
                        itemp &= 0xFF;
                        itemp = itemp + (ltemp3 & 0xFF) + carry;
                        lastadr[g_index4] = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            carry = 1;
                        } else {
                            carry = 0;
                        }
                        ltemp3 >>= 8;
                    }
                }
                secdone[lowsect] = 1;
                firstout = 0;
                close(tempfd[lowsect]);
                delfile(tempname[lowsect]);
                filemark[lowsect] = 0;
            }
        }
    }

done:
    for (g_count = 0; g_count != 256; g_count++) {
        if (filemark[g_count] != 0) {
            delfile(tempname[g_count]);
            filemark[g_count] = 0;
        }
    }
}
