/*
 * Read a relocation record of a section and apply it.
 *
 * Module at 083C:0005 (linear 083C5) in the target.
 *
 * reloc.c of the assembler writes these records. The fields of two bytes and up
 * that need no special check are done in relfield.c. The 68000 only uses a few
 * of the types here, the others are for other processors.
 */

#include "globals.h"
#include "sections.h"
#include "relvars.h"

extern lstline();
extern printf();
extern int putfname();
extern char readbyte();
extern rel05();
extern rel06();
extern rel07();
extern rel09();
extern rel0d();
extern rel0e();
extern rel1d();
extern rel23();
extern rlong();
extern rpcrel();
extern sprintf();

/* Error messages. The second line of each has the line number below the file */
/* clang-format off */
char msg256[] = "Operand Relocated Out of 256 Byte Range : ";
char lin256[] = "                            Line Number : ";
char msglo32[] = "Operand Relocated Out of Low 32k in File : ";
char linlo32[] = "                             Line Number : ";
char msghi32[] = "Operand Relocated Out of High 32k in File : ";
char linhi32[] = "                              Line Number : ";
char msg64[] = "Operand Relocated Out of Low 64k in File : ";
char lin64[] = "                             Line Number : ";
char msgseg[] = "Low Byte of Relocated Segment Must = 0 in File : ";
char linseg[] = "                                   Line Number : ";
char msgfar[] = "Relative Operand Too Far Away in File : ";
char linfar[] = "                          Line Number : ";
char msgpage[] = "Operand Relocated Out of Page in File : ";
char linpage[] = "                          Line Number : ";
char msgcall[] = "Call/Jump Relocated Out of Bounds in File : ";
char lincall[] = "                              Line Number : ";
char msgjump[] = "Jump Relocated Out of Bounds in File : ";
char linjump[] = "                         Line Number : ";
char msg1f[] = "High Byte of Jump Not 1F Hexadecimal in File : ";
char lin1f[] = "                                 Line Number : ";
char msgff[] = "High Byte of Jump Not FF Hexadecimal in File : ";
char linff[] = "                                 Line Number : ";
char msgbit[] = "Addressable Bit Relocated Above 127 in File : ";
char linbit[] = "                                Line Number : ";
char fmtline[] = "%d\n";
/* clang-format on */

/*
 * Read the rest of a record, which has the type, the offset of the field in the
 * code and the section the field depends on, and change the field in codebuf.
 * Returns 1 when the type isn't known or an earlier write failed.
 */
int relocate()
{
    g_index3 = readbyte() & 0xFF;
    codeoff = readbyte();
    codeoff &= 0xFF;
    relno = readbyte();
    relno &= 0xFF;
    relsect = sectlist[filenum] + relno * SECTSIZE;
    codesect = sectlist[filenum] + cursect * SECTSIZE;

    switch (g_index3) {
    case 0x1A:
        /* A byte whose value has to stay below 128, a bit address */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = relsect[LOAD];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp3 = relsect[LOAD + 1];
        itemp3 &= 0xFF;
        itemp3 += carry;
        if (itemp3 != 0 || (itemp & 0xFF80) != 0) {
            for (g_index3 = 0; msgbit[g_index3] != 0; g_index3++) {
                *lineptr++ = msgbit[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; linbit[g_index3] != 0; g_index3++) {
                *lineptr++ = linbit[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x13:
        /* The low byte of the address, stored twice */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp += relsect[LOAD];
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        *(codebuf + codeoff + 1) = itemp;
        codelst[codeoff + 1] = itemp;
        break;
    case 0x14:
        /* The high byte of a 16-bit address, stored twice. The record has the low byte */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp += relsect[LOAD];
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp2 = *(codebuf + codeoff);
        itemp2 &= 0xFF;
        itemp2 += relsect[LOAD + 1] + carry;
        *(codebuf + codeoff) = itemp2;
        codelst[codeoff] = itemp2;
        *(codebuf + codeoff + 1) = itemp2;
        codelst[codeoff + 1] = itemp2;
        break;
    case 0x15:
        /* A segment of 7 bits and an address of 8 */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = relsect[LOADSEG0];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp & 0x7F;
        codelst[codeoff] = itemp & 0x7F;
        codeoff++;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = relsect[LOAD];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp = relsect[LOAD + 1];
        itemp &= 0xFF;
        itemp += carry;
        if (itemp != 0) {
            for (g_index3 = 0; msg256[g_index3] != 0; g_index3++) {
                *lineptr++ = msg256[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; lin256[g_index3] != 0; g_index3++) {
                *lineptr++ = lin256[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x16:
        /* A segment of 7 bits with the top bit set, then a 16-bit address, high byte first */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = relsect[LOADSEG0];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp | 0x80;
        codelst[codeoff] = itemp | 0x80;
        codeoff += 3;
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
            codeoff--;
        }
        itemp = relsect[LOAD + 2];
        if (itemp != 0) {
            for (g_index3 = 0; msg64[g_index3] != 0; g_index3++) {
                *lineptr++ = msg64[g_index3];
            }
            for (g_index3 = 0; *(filename + filenum * NAMELEN + g_index3) != 0; g_index3++) {
                *lineptr++ = *(filename + filenum * NAMELEN + g_index3);
            }
            *lineptr++ = '\n';
            for (g_index3 = 0; lin64[g_index3] != 0; g_index3++) {
                *lineptr++ = lin64[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x17:
        /* A segment byte and a 24-bit address, high byte first */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = relsect[LOADSEG0];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        codeoff += 3;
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
            codeoff--;
        }
        break;
    case 0x18:
        /* The high byte of the segment and an 8-bit address. The carry is an old one */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = relsect[LOADSEG0 + 1];
        itemp2 &= 0xFF;
        itemp += itemp2 + carry;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        itemp = relsect[LOADSEG0];
        if (itemp != 0) {
            for (g_index3 = 0; msgseg[g_index3] != 0; g_index3++) {
                *lineptr++ = msgseg[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; linseg[g_index3] != 0; g_index3++) {
                *lineptr++ = linseg[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        codeoff++;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = relsect[LOAD];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp = relsect[LOAD + 1];
        itemp &= 0xFF;
        itemp += carry;
        if (itemp != 0) {
            for (g_index3 = 0; msg256[g_index3] != 0; g_index3++) {
                *lineptr++ = msg256[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; lin256[g_index3] != 0; g_index3++) {
                *lineptr++ = lin256[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x19:
        /* A 16-bit segment and a 16-bit address, high bytes first */
        codeoff++;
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
            codeoff--;
        }
        codeoff += 3;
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
            codeoff--;
        }
        break;
    case 0x22:
        /* A 16-bit address, low byte first, and a segment byte */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff + 2);
        itemp &= 0xFF;
        itemp2 = relsect[LOADSEG0];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff + 2) = itemp;
        codelst[codeoff + 2] = itemp;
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
        itemp = relsect[LOAD + 2];
        if (itemp != 0) {
            for (g_index3 = 0; msg64[g_index3] != 0; g_index3++) {
                *lineptr++ = msg64[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; lin64[g_index3] != 0; g_index3++) {
                *lineptr++ = lin64[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x1C:
        /* An address in the same page of 256 bytes as the next instruction */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        instaddr = (itemp2 << 8) | itemp;
        relsect = sectlist[filenum] + cursect * SECTSIZE;
        itemp = relsect[LOAD];
        itemp &= 0xFF;
        itemp2 = relsect[LOAD + 1];
        itemp2 &= 0xFF;
        reladdr = (itemp2 << 8) | itemp;
        destaddr = *(codebuf + codeoff);
        destaddr &= 0xFF;
        destaddr += instaddr & 0xFF00;
        instaddr += reladdr;
        destaddr += reladdr;
        *(codebuf + codeoff) = destaddr;
        codelst[codeoff] = destaddr;
        instaddr++;
        if ((instaddr & 0xFF) == 0) {
            destaddr += 0x100;
        }
        if ((instaddr & 0xFF00) != (destaddr & 0xFF00)) {
            for (g_index3 = 0; msgpage[g_index3] != 0; g_index3++) {
                *lineptr++ = msgpage[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; linpage[g_index3] != 0; g_index3++) {
                *lineptr++ = linpage[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x1B:
        /* An address of 11 bits, the top three in bits 5 to 7 of the first byte */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        itemp3 = readbyte();
        itemp3 &= 0xFF;
        itemp4 = readbyte();
        itemp4 &= 0xFF;
        itemp4 = (itemp4 << 8) | itemp3;
        instaddr = (itemp2 << 8) | itemp;
        instaddr += 2;
        itemp = codesect[LOAD];
        itemp &= 0xFF;
        itemp2 = codesect[LOAD + 1];
        itemp2 &= 0xFF;
        codeaddr = (itemp2 << 8) | itemp;
        itemp = relsect[LOAD];
        itemp &= 0xFF;
        itemp2 = relsect[LOAD + 1];
        itemp2 &= 0xFF;
        reladdr = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp >>= 5;
        itemp &= 7;
        itemp2 = *(codebuf + codeoff + 1);
        itemp2 &= 0xFF;
        destaddr = (itemp << 8) | itemp2;
        if (cputype == 5) {
            destaddr |= itemp4 & 0xF800;
        } else {
            destaddr += instaddr & 0xF800;
        }
        destaddr += reladdr;
        instaddr += codeaddr;
        itemp = (destaddr >> 3) & 0xE0;
        itemp2 = *(codebuf + codeoff);
        itemp2 &= 0x1F;
        itemp |= itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        *(codebuf + codeoff + 1) = destaddr;
        codelst[codeoff + 1] = destaddr;
        if (cputype == 5) {
            instaddr &= 0xF000;
            destaddr &= 0xF000;
        } else {
            instaddr &= 0xF800;
            destaddr &= 0xF800;
        }
        if (instaddr != destaddr) {
            for (g_index3 = 0; msgcall[g_index3] != 0; g_index3++) {
                *lineptr++ = msgcall[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; lincall[g_index3] != 0; g_index3++) {
                *lineptr++ = lincall[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x21:
        /* An address of 12 bits, the top four in the low half of the first byte */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp3 = readbyte();
        itemp3 &= 0xFF;
        itemp4 = readbyte();
        itemp4 &= 0xFF;
        itemp4 = (itemp4 << 8) | itemp3;
        itemp = relsect[LOAD];
        itemp &= 0xFF;
        itemp2 = relsect[LOAD + 1];
        itemp2 &= 0xFF;
        reladdr = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(codebuf + codeoff + 1);
        itemp2 &= 0xFF;
        destaddr = (itemp << 8) | itemp2;
        if (cputype == 14) {
            destaddr |= itemp4 & 0xFF00;
        }
        destaddr += reladdr;
        itemp = (destaddr >> 8) & 0xF;
        itemp2 = *(codebuf + codeoff);
        itemp2 &= 0x90;
        itemp |= itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        *(codebuf + codeoff + 1) = destaddr;
        codelst[codeoff + 1] = destaddr;
        if ((destaddr & 0x6000) != 0) {
            for (g_index3 = 0; msgjump[g_index3] != 0; g_index3++) {
                *lineptr++ = msgjump[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; linjump[g_index3] != 0; g_index3++) {
                *lineptr++ = linjump[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x24:
        /* The low byte of an address in page 1F */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        itemp2 = (itemp2 << 8) | itemp;
        itemp3 = readbyte();
        itemp3 &= 0xFF;
        itemp4 = readbyte();
        itemp4 &= 0xFF;
        itemp4 = (itemp4 << 8) | itemp3;
        itemp = relsect[LOAD];
        itemp &= 0xFF;
        itemp2 = relsect[LOAD + 1];
        itemp2 &= 0xFF;
        reladdr = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(codebuf + codeoff + 1);
        itemp2 &= 0xFF;
        destaddr = (itemp2 << 8) | itemp;
        destaddr += reladdr;
        reladdr += itemp4;
        *(codebuf + codeoff) = destaddr & 0xFF;
        codelst[codeoff] = destaddr & 0xFF;
        if ((reladdr & 0xFF00) != 0x1F00) {
            for (g_index3 = 0; msg1f[g_index3] != 0; g_index3++) {
                *lineptr++ = msg1f[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; lin1f[g_index3] != 0; g_index3++) {
                *lineptr++ = lin1f[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x25:
        /* The low byte of an address in page FF */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        itemp2 = (itemp2 << 8) | itemp;
        itemp3 = readbyte();
        itemp3 &= 0xFF;
        itemp4 = readbyte();
        itemp4 &= 0xFF;
        itemp4 = (itemp4 << 8) | itemp3;
        itemp = relsect[LOAD];
        itemp &= 0xFF;
        itemp2 = relsect[LOAD + 1];
        itemp2 &= 0xFF;
        reladdr = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        destaddr = itemp & 0xFF;
        destaddr += reladdr;
        reladdr += itemp4;
        *(codebuf + codeoff) = destaddr & 0xFF;
        codelst[codeoff] = destaddr & 0xFF;
        if ((reladdr & 0xFF00) != 0xFF00) {
            for (g_index3 = 0; msgff[g_index3] != 0; g_index3++) {
                *lineptr++ = msgff[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; linff[g_index3] != 0; g_index3++) {
                *lineptr++ = linff[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 3:
        /* The low byte of the address */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = relsect[LOAD];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        break;
    case 4:
        /* The second byte of the address. The record has the byte below */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = relsect[LOAD];
        itemp2 &= 0xFF;
        itemp += itemp2;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp2 = *(codebuf + codeoff);
        itemp2 &= 0xFF;
        itemp = relsect[LOAD + 1] + carry;
        itemp &= 0xFF;
        itemp2 += itemp;
        *(codebuf + codeoff) = itemp2;
        codelst[codeoff] = itemp2;
        break;
    case 0x20:
        /* The second and third byte of the address. The record has the lowest one */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = relsect[LOAD];
        itemp2 &= 0xFF;
        itemp += itemp2;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp2 = *(codebuf + codeoff);
        itemp2 &= 0xFF;
        itemp = relsect[LOAD + 1] + carry;
        itemp &= 0xFF;
        itemp2 += itemp;
        *(codebuf + codeoff) = itemp2;
        codelst[codeoff] = itemp2;
        if ((itemp2 & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp3 = *(codebuf + codeoff + 1);
        itemp3 &= 0xFF;
        itemp = relsect[LOAD + 2] + carry;
        itemp &= 0xFF;
        itemp3 += itemp;
        *(codebuf + codeoff + 1) = itemp3;
        codelst[codeoff + 1] = itemp3;
        break;
    case 0x1E:
        /* The low byte of the segment, with the carry of the address in the record */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = relsect[LOAD];
        itemp2 &= 0xFF;
        itemp += itemp2;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        itemp = relsect[LOAD + 1] + carry;
        itemp &= 0xFF;
        itemp2 += itemp;
        if ((itemp2 & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp3 = *(codebuf + codeoff);
        itemp3 &= 0xFF;
        itemp = relsect[LOADSEG0] + carry;
        itemp &= 0xFF;
        itemp3 += itemp;
        *(codebuf + codeoff) = itemp3;
        codelst[codeoff] = itemp3;
        break;
    case 0x1F:
        /* The upper 16 bits of the address. The record has the lower ones */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = relsect[LOAD];
        itemp2 &= 0xFF;
        itemp += itemp2;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        itemp = relsect[LOAD + 1] + carry;
        itemp &= 0xFF;
        itemp2 += itemp;
        if ((itemp2 & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp3 = *(codebuf + codeoff);
        itemp3 &= 0xFF;
        itemp = relsect[LOAD + 2] + carry;
        itemp &= 0xFF;
        itemp3 += itemp;
        *(codebuf + codeoff) = itemp3;
        codelst[codeoff] = itemp3;
        if ((itemp3 & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp4 = *(codebuf + codeoff + 1);
        itemp4 &= 0xFF;
        itemp = relsect[LOAD + 3] + carry;
        itemp &= 0xFF;
        itemp4 += itemp;
        *(codebuf + codeoff + 1) = itemp4;
        codelst[codeoff + 1] = itemp4;
        break;
    case 8:
        /* An 8-bit address */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = relsect[LOAD];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp = relsect[LOAD + 1];
        itemp &= 0xFF;
        itemp += carry;
        if (cputype != 15 && itemp != 0) {
            for (g_index3 = 0; msg256[g_index3] != 0; g_index3++) {
                *lineptr++ = msg256[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; lin256[g_index3] != 0; g_index3++) {
                *lineptr++ = lin256[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0xB:
        /* An absolute short address in the low 32k */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff + 1);
        itemp &= 0xFF;
        itemp2 = relsect[LOAD];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff + 1) = itemp;
        codelst[codeoff + 1] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp = relsect[LOAD + 1];
        itemp &= 0xFF;
        itemp2 = *(codebuf + codeoff);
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
        for (g_count = 2; g_count != 4; g_count++) {
            itemp3 = *(relsect + LOAD + g_count);
            itemp3 &= 0xFF;
            itemp3 += carry;
            itemp2 |= itemp3;
            if ((itemp3 & 0x100) == 0x100) {
                carry = 1;
            } else {
                carry = 0;
            }
        }
        if ((itemp & 0x80) != 0 || itemp2 != 0) {
            for (g_index3 = 0; msglo32[g_index3] != 0; g_index3++) {
                *lineptr++ = msglo32[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; linlo32[g_index3] != 0; g_index3++) {
                *lineptr++ = linlo32[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0xC:
        /* An absolute short address in the high 32k */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff + 1);
        itemp &= 0xFF;
        itemp2 = relsect[LOAD];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff + 1) = itemp;
        codelst[codeoff + 1] = itemp;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp = relsect[LOAD + 1];
        itemp &= 0xFF;
        itemp2 = *(codebuf + codeoff);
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
        for (g_count = 2; g_count != 4; g_count++) {
            itemp3 = *(relsect + LOAD + g_count);
            itemp3 &= 0xFF;
            itemp5 = *(relsect + OFFSET + g_count);
            itemp5 &= 0xFF;
            itemp3 += itemp5 + carry;
            itemp2 &= itemp3;
            if ((itemp3 & 0x100) == 0x100) {
                carry = 1;
            } else {
                carry = 0;
            }
        }
        if ((itemp & 0x80) != 0x80 || itemp2 != 0xFF) {
            for (g_index3 = 0; msghi32[g_index3] != 0; g_index3++) {
                *lineptr++ = msghi32[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; linhi32[g_index3] != 0; g_index3++) {
                *lineptr++ = linhi32[g_index3];
            }
            sprintf(lineptr, fmtline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 1:
        /* A 16-bit address, low byte first */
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
        break;
    case 2:
        /* A 16-bit address, high byte first */
        carry = 0;
        codeoff++;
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
            codeoff--;
        }
        break;
    case 0x10:
        /* A 16-bit displacement, high byte first */
        carry = 0;
        codeoff++;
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
            codeoff--;
        }
        break;
    case 6:
        rel06();
        break;
    case 0x12:
        rpcrel();
        break;
    case 7:
        rel07();
        break;
    case 0x23:
        rel23();
        break;
    case 5:
        rel05();
        break;
    case 0x1D:
        rel1d();
        break;
    case 9:
        rel09();
        break;
    case 0xA:
        rlong();
        break;
    case 0xE:
        rel0e();
        break;
    case 0xD:
        rel0d();
        break;
    default:
        printf("Unknown Relocation Record Type : %d\n", g_index3);
        goto bad;
        break;

    /* The breaks after the gotos do nothing, but the original has them */
    bad:
        wrerr = 1;
        goto done;
        break;
    }
done:
    return wrerr;
}
