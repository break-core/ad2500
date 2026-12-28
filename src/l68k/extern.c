/*
 * Read an external record of a section and apply it.
 *
 * Module at 0B91:000D (linear B91D) in the target.
 *
 * reloc.c of the assembler writes these records for fields that use a symbol of
 * another file. Twenty of the types are done in extfield.c.
 *
 * To see if a value fits, g_byte is the OR of its upper bytes (0 when a positive
 * value fits) and g_byte2 the AND (FF when a negative value fits).
 */

#include "globals.h"
#include "sections.h"
#include "relvars.h"
#include "extvars.h"

extern lookup();
extern lstline();
extern printf();
extern int putfname();
extern char readbyte();
extern relsym();
extern sprintf();
extern ext01();
extern ext02();
extern ext04();
extern ext05();
extern ext06();
extern ext08();
extern ext09();
extern ext0A();
extern ext0B();
extern ext0C();
extern ext0D();
extern ext0F();
extern ext11();
extern ext1C();
extern ext20();
extern ext21();
extern ext22();
extern ext23();
extern ext26();
extern ext27();

/* Error messages. extfield.c uses some of them too */
/* clang-format off */
char xunres[] = "Unresolved External Reference : ";
char xunfile[] = "\n                      In File : ";
char xmsg8[] = "External Data Value Larger Than 8 Bits.\n   Global Symbol Filename : ";
char xname[] = "   Global Symbol Name     : ";
char xmsgseg2[] = "Relative Call/Jump To a Global Symbol In a Different Segment\n  Global Symbol Name : ";
char xextfile[] = "External Filename : ";
char xmsgfar[] = "Relative Reference To a Global Symbol Too Far Away\n   Global Symbol Filename : ";
char xmsgpg0[] = "External Data Value Relocated Out of Page 0.\n   Global Symbol Filename : ";
char xmsgdir[] = "External Data Value Relocated Out of Direct Page.\n   Global Symbol Filename : ";
char xmsglo[] = "External Data Value Relocated Out of Low 32k.\n   Global Symbol Filename : ";
char xmsghi[] = "External Data Value Relocated Out of High 32k.\n   Global Symbol Filename : ";
char xmsgseg[] = "Low 8 Bits of External Data Value Segment Not = 0\n   Global Symbol Filename : ";
char xmsg64[] = "External Data Value Relocated Out of Low 64k.\n   Global Symbol Filename : ";
char xmsgcall[] = "External Call/Jump Relocated Out of Bounds.\n   Global Symbol Filename   : ";
char xinfile[] = "   External Symbol Filename : ";
char xsymname[] = "   Global Symbol Name       : ";
char xline[] = "   Line Number              : ";
char xmsgjump[] = "External Jump Relocated Out of Bounds.\n   Global Symbol Filename   : ";
char xmsg1f[] = "High Byte of External Jump Must Be 1F Hexadecimal. \n   Global Symbol Filename   : ";
char xmsgff[] = "High Byte of External Jump Must Be FF Hexadecimal. \n   Global Symbol Filename   : ";
char xmsgbit[] = "External Addressable Bit Relocated Above 127.\n   Global Symbol Filename : ";
char fmtxline[] = "%d\n";
/* clang-format on */

/*
 * Read an external record, which has the number of the external symbol, the
 * offset of the field in the code and the type, and change the field in
 * codebuf. Looks up the symbol the first time it is used. Returns 1 when the
 * type isn't known or an earlier write failed.
 */
int relextrn()
{
    itemp = readbyte();
    itemp &= 0xFF;
    itemp2 = readbyte();
    itemp2 &= 0xFF;
    itemp |= itemp2 << 8;
    extp = extlist + itemp * EXTSIZE;
    if ((extp[SYMF30] & RESOLVED) != 0) {
        cursym = extp;
    } else if ((extp[SYMF30] & BADREF) != 0) {
        cursym = nosym;
    } else {
        g_ptr = extp;
        for (g_index3 = 0; g_index3 != EXTSIZE; g_index3++) {
            cmdline[g_index3] = *g_ptr++;
        }
        cmdline[g_index3] = 0;
        g_index3 = lookup(cmdline);
        if (g_index3 == 1) {
            /* Keep the value of the symbol in the entry */
            relsym();
            for (g_index3 = 0; g_index3 != 2; g_index3++) {
                *(extp + SYMSEG + g_index3) = *(cursym + SYMSEG + g_index3);
            }
            for (g_index3 = 0; g_index3 != 10; g_index3++) {
                *(extp + SYMVAL + g_index3) = *(cursym + SYMVAL + g_index3);
            }
            extp[SYMFILE] = cursym[SYMFILE];
            extp[SYMF30] = extp[SYMF30] | RESOLVED;
            extp[SYMF2D] = cursym[SYMF2D];
        } else {
            for (g_index3 = 0; xunres[g_index3] != 0; g_index3++) {
                *lineptr++ = xunres[g_index3];
            }
            for (g_index3 = 0; g_index3 != SYMLEN && cmdline[g_index3] != 0; g_index3++) {
                *lineptr++ = cmdline[g_index3];
            }
            for (g_index3 = 0; xunfile[g_index3] != 0; g_index3++) {
                *lineptr++ = xunfile[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            *lineptr++ = '\n';
            *lineptr = 0;
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
            extp[SYMF30] = extp[SYMF30] | BADREF;
            cursym = nosym;
        }
    }

    codeoff = readbyte();
    codeoff &= 0xFF;
    g_index3 = readbyte() & 0xFF;
    relsect = sectlist[filenum] + relno * SECTSIZE;

    switch (g_index3) {
    case 0x18:
        /* A byte whose value has to stay below 128, a bit address */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        g_byte = 0;
        for (g_index3 = 1; g_index3 != 10; g_index3++) {
            g_byte |= *(cursym + SYMVAL + g_index3);
        }
        if ((extp[SYMF30] & BADREF) == 0) {
            if ((itemp & 0xFF80) != 0 || g_byte != 0) {
                for (g_index3 = 0; xmsgbit[g_index3] != 0; g_index3++) {
                    *lineptr++ = xmsgbit[g_index3];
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
        break;
    case 0x12:
        /* A byte, stored twice */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        *(codebuf + codeoff + 1) = itemp;
        codelst[codeoff + 1] = itemp;
        g_byte = 0;
        g_byte2 = 0xFF;
        if ((*(cursym + SYMSEG - 1) & 0x80) == 0) {
            for (g_index3 = 1; g_index3 != 10; g_index3++) {
                g_byte |= *(cursym + SYMVAL + g_index3);
            }
        } else {
            for (g_index3 = 1; g_index3 != 10; g_index3++) {
                g_byte2 &= *(cursym + SYMVAL + g_index3);
            }
        }
        if ((extp[SYMF30] & BADREF) == 0) {
            if ((itemp & 0xFF00) != 0 || g_byte != 0 || (g_byte2 & 0xFF) != 0xFF) {
                for (g_index3 = 0; xmsg8[g_index3] != 0; g_index3++) {
                    *lineptr++ = xmsg8[g_index3];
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
        break;
    case 0x13:
        /* A segment of 7 bits and an address of 8 */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMSEG];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp & 0x7F;
        codelst[codeoff] = itemp & 0x7F;
        codeoff++;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        g_byte = 0;
        g_byte2 = 0xFF;
        if ((*(cursym + SYMSEG - 1) & 0x80) == 0) {
            for (g_index3 = 1; g_index3 != 10; g_index3++) {
                g_byte |= *(cursym + SYMVAL + g_index3);
            }
        } else {
            for (g_index3 = 1; g_index3 != 10; g_index3++) {
                g_byte2 &= *(cursym + SYMVAL + g_index3);
            }
        }
        if ((extp[SYMF30] & BADREF) == 0) {
            if ((itemp & 0xFF00) != 0 || g_byte != 0 || (g_byte2 & 0xFF) != 0xFF) {
                for (g_index3 = 0; xmsgpg0[g_index3] != 0; g_index3++) {
                    *lineptr++ = xmsgpg0[g_index3];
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
        break;
    case 0x14:
        /* A segment of 7 bits with the top bit set, then a 16-bit address, high byte first */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMSEG];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp | 0x80;
        codelst[codeoff] = itemp | 0x80;
        codeoff += 3;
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
            codeoff--;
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
        if (cputype == 16 && itemp2 != 0) {
            if ((extp[SYMF30] & BADREF) == 0) {
                for (g_index3 = 0; xmsg64[g_index3] != 0; g_index3++) {
                    *lineptr++ = xmsg64[g_index3];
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
        break;
    case 0x25:
        /* A 16-bit address, low byte first, and a segment byte. The check has no effect */
        itemp = *(codebuf + codeoff + 2);
        itemp &= 0xFF;
        itemp2 = cursym[SYMSEG];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff + 2) = itemp;
        codelst[codeoff + 2] = itemp;
        carry = 0;
        for (g_index3 = 0; g_index3 != 2; g_index3++) {
            itemp = *(codebuf + codeoff + g_index3);
            itemp &= 0xFF;
            itemp2 = *(cursym + SYMVAL + g_index3);
            itemp2 &= 0xFF;
            itemp += itemp2 + carry;
            *(codebuf + codeoff + g_index3) = itemp;
            codelst[codeoff + g_index3] = itemp;
            if ((itemp & 0x100) == 0x100) {
                carry = 1;
            } else {
                carry = 0;
            }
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
        break;
    case 0x15:
        /* A segment byte and a 24-bit address, high byte first */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMSEG];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        codeoff += 3;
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
            codeoff--;
        }
        break;
    case 0x16:
        /* The high byte of the segment and an 8-bit address */
        codeoff++;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMSEG + 1];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        itemp = cursym[SYMSEG];
        if (itemp != 0 && (extp[SYMF30] & BADREF) == 0) {
            for (g_index3 = 0; xmsgseg[g_index3] != 0; g_index3++) {
                *lineptr++ = xmsgseg[g_index3];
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
        codeoff += 3;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        g_byte = 0;
        g_byte2 = 0xFF;
        if ((*(cursym + SYMSEG - 1) & 0x80) == 0) {
            for (g_index3 = 1; g_index3 != 10; g_index3++) {
                g_byte |= *(cursym + SYMVAL + g_index3);
            }
        } else {
            for (g_index3 = 1; g_index3 != 10; g_index3++) {
                g_byte2 &= *(cursym + SYMVAL + g_index3);
            }
        }
        if ((extp[SYMF30] & BADREF) == 0) {
            if ((itemp & 0xFF00) != 0 || g_byte != 0 || (g_byte2 & 0xFF) != 0xFF) {
                for (g_index3 = 0; xmsgpg0[g_index3] != 0; g_index3++) {
                    *lineptr++ = xmsgpg0[g_index3];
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
        break;
    case 0x17:
        /* A 16-bit segment and a 16-bit address, high bytes first */
        carry = 0;
        codeoff++;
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
            codeoff--;
        }
        codeoff += 3;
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
            codeoff--;
        }
        break;
    case 0x19:
        /* An address of 11 bits, the top three in bits 5 to 7 of the first byte */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        instaddr = (itemp2 << 8) | itemp;
        instaddr += 2;
        itemp3 = readbyte();
        itemp3 &= 0xFF;
        itemp4 = readbyte();
        itemp4 &= 0xFF;
        recline = (itemp4 << 8) | itemp3;
        relsect = sectlist[filenum] + cursect * SECTSIZE;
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
        itemp = cursym[SYMVAL];
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL + 1];
        itemp2 &= 0xFF;
        itemp2 = (itemp2 << 8) | itemp;
        destaddr += itemp2;
        instaddr += reladdr;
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
            for (g_index3 = 0; xmsgcall[g_index3] != 0; g_index3++) {
                *lineptr++ = xmsgcall[g_index3];
            }
            itemp = cursym[SYMFILE];
            putfname(itemp);
            *lineptr++ = '\n';
            for (g_index3 = 0; xinfile[g_index3] != 0; g_index3++) {
                *lineptr++ = xinfile[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; xsymname[g_index3] != 0; g_index3++) {
                *lineptr++ = xsymname[g_index3];
            }
            for (g_index3 = 0; cursym[g_index3] != 0 && g_index3 != SYMLEN; g_index3++) {
                *lineptr++ = cursym[g_index3];
            }
            *lineptr++ = '\n';
            for (g_index3 = 0; xline[g_index3] != 0; g_index3++) {
                *lineptr++ = xline[g_index3];
            }
            sprintf(lineptr, fmtxline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x24:
        /* An address of 12 bits, the top four in the low half of the first byte */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = relsect[LOAD];
        itemp &= 0xFF;
        itemp2 = relsect[LOAD + 1];
        itemp2 &= 0xFF;
        reladdr = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(codebuf + codeoff + 1);
        itemp2 &= 0xF;
        destaddr = (itemp << 8) | itemp2;
        itemp = cursym[SYMVAL];
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL + 1];
        itemp2 &= 0xFF;
        itemp2 = (itemp2 << 8) | itemp;
        destaddr += itemp2;
        itemp = (destaddr >> 8) & 0xF;
        itemp2 = *(codebuf + codeoff);
        itemp2 &= 0x90;
        itemp |= itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        *(codebuf + codeoff + 1) = destaddr;
        codelst[codeoff + 1] = destaddr;
        if ((destaddr & 0x6000) != 0) {
            for (g_index3 = 0; xmsgjump[g_index3] != 0; g_index3++) {
                *lineptr++ = xmsgjump[g_index3];
            }
            itemp = cursym[SYMFILE];
            putfname(itemp);
            *lineptr++ = '\n';
            for (g_index3 = 0; xinfile[g_index3] != 0; g_index3++) {
                *lineptr++ = xinfile[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; xsymname[g_index3] != 0; g_index3++) {
                *lineptr++ = xsymname[g_index3];
            }
            for (g_index3 = 0; cursym[g_index3] != 0 && g_index3 != SYMLEN; g_index3++) {
                *lineptr++ = cursym[g_index3];
            }
            *lineptr++ = '\n';
            for (g_index3 = 0; xline[g_index3] != 0; g_index3++) {
                *lineptr++ = xline[g_index3];
            }
            sprintf(lineptr, fmtxline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x28:
        /* The low byte of an address in page 1F */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = relsect[LOAD];
        itemp &= 0xFF;
        itemp2 = relsect[LOAD + 1];
        itemp2 &= 0xFF;
        reladdr = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(codebuf + codeoff + 1);
        itemp2 &= 0xF;
        destaddr = (itemp << 8) | itemp2;
        itemp = cursym[SYMVAL];
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL + 1];
        itemp2 &= 0xFF;
        itemp2 = (itemp2 << 8) | itemp;
        destaddr += itemp2;
        *(codebuf + codeoff) = destaddr;
        codelst[codeoff] = destaddr;
        if ((destaddr & 0xFF00) != 0x1F00) {
            for (g_index3 = 0; xmsg1f[g_index3] != 0; g_index3++) {
                *lineptr++ = xmsg1f[g_index3];
            }
            itemp = cursym[SYMFILE];
            putfname(itemp);
            *lineptr++ = '\n';
            for (g_index3 = 0; xinfile[g_index3] != 0; g_index3++) {
                *lineptr++ = xinfile[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; xsymname[g_index3] != 0; g_index3++) {
                *lineptr++ = xsymname[g_index3];
            }
            for (g_index3 = 0; cursym[g_index3] != 0 && g_index3 != SYMLEN; g_index3++) {
                *lineptr++ = cursym[g_index3];
            }
            *lineptr++ = '\n';
            for (g_index3 = 0; xline[g_index3] != 0; g_index3++) {
                *lineptr++ = xline[g_index3];
            }
            sprintf(lineptr, fmtxline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 0x29:
        /* The low byte of an address in page FF */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        recline = (itemp2 << 8) | itemp;
        itemp = relsect[LOAD];
        itemp &= 0xFF;
        itemp2 = relsect[LOAD + 1];
        itemp2 &= 0xFF;
        reladdr = (itemp2 << 8) | itemp;
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = *(codebuf + codeoff + 1);
        itemp2 &= 0xF;
        destaddr = (itemp << 8) | itemp2;
        itemp = cursym[SYMVAL];
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL + 1];
        itemp2 &= 0xFF;
        itemp2 = (itemp2 << 8) | itemp;
        destaddr += itemp2;
        *(codebuf + codeoff) = destaddr & 0xFF;
        codelst[codeoff] = destaddr & 0xFF;
        if ((destaddr & 0xFF00) != 0xFF00) {
            for (g_index3 = 0; xmsgff[g_index3] != 0; g_index3++) {
                *lineptr++ = xmsgff[g_index3];
            }
            itemp = cursym[SYMFILE];
            putfname(itemp);
            *lineptr++ = '\n';
            for (g_index3 = 0; xinfile[g_index3] != 0; g_index3++) {
                *lineptr++ = xinfile[g_index3];
            }
            putfname(filenum);
            *lineptr++ = '\n';
            for (g_index3 = 0; xsymname[g_index3] != 0; g_index3++) {
                *lineptr++ = xsymname[g_index3];
            }
            for (g_index3 = 0; cursym[g_index3] != 0 && g_index3 != SYMLEN; g_index3++) {
                *lineptr++ = cursym[g_index3];
            }
            *lineptr++ = '\n';
            for (g_index3 = 0; xline[g_index3] != 0; g_index3++) {
                *lineptr++ = xline[g_index3];
            }
            sprintf(lineptr, fmtxline, recline);
            lstline(linebuf);
            lineptr = linebuf;
            nerrors++;
        }
        break;
    case 3:
        /* A byte that may be negative */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        if ((itemp & 0x80) != 0) {
            isneg = 1;
        } else {
            isneg = 0;
        }
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        if (isneg != 0) {
            itemp &= 0xFF;
        }
        g_byte = 0;
        g_byte2 = 0xFF;
        if ((*(cursym + SYMSEG - 1) & 0x80) == 0) {
            for (g_index3 = 1; g_index3 != 10; g_index3++) {
                g_byte |= *(cursym + SYMVAL + g_index3);
            }
        } else {
            for (g_index3 = 1; g_index3 != 10; g_index3++) {
                g_byte2 &= *(cursym + SYMVAL + g_index3);
            }
        }
        if ((extp[SYMF30] & BADREF) == 0) {
            if ((itemp & 0xFF00) != 0 || g_byte != 0 || (g_byte2 & 0xFF) != 0xFF) {
                for (g_index3 = 0; xmsg8[g_index3] != 0; g_index3++) {
                    *lineptr++ = xmsg8[g_index3];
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
        break;
    case 0x1A:
        /* The low byte of the value */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        break;
    case 0x1B:
        /* The second byte of the value. The record has the byte below */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        itemp += itemp2;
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
        break;
    case 0x1F:
        /* The second and third byte of the value. The carry and the copy use the wrong byte */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        itemp += itemp2;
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
        if ((itemp2 & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp3 = *(codebuf + codeoff + 1);
        itemp3 &= 0xFF;
        itemp2 = cursym[SYMVAL + 2];
        itemp2 &= 0xFF;
        itemp3 += itemp2 + carry;
        *(codebuf + codeoff + 1) = itemp3;
        codelst[codeoff + 1] = itemp;
        break;
    case 0x1D:
        /* The low byte of the segment, with the carry of the value in the record */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        itemp += itemp2;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        itemp3 = cursym[SYMVAL + 1];
        itemp3 &= 0xFF;
        itemp2 += itemp3 + carry;
        if ((itemp2 & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp3 = *(codebuf + codeoff);
        itemp3 &= 0xFF;
        itemp2 = cursym[SYMSEG];
        itemp2 &= 0xFF;
        itemp3 += itemp2 + carry;
        *(codebuf + codeoff) = itemp3;
        codelst[codeoff] = itemp3;
        break;
    case 0x1E:
        /* The upper 16 bits of the value. The record has the lower ones */
        itemp = readbyte();
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        itemp += itemp2;
        if ((itemp & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp2 = readbyte();
        itemp2 &= 0xFF;
        itemp3 = cursym[SYMVAL + 1];
        itemp3 &= 0xFF;
        itemp2 += itemp3 + carry;
        if ((itemp2 & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp3 = *(codebuf + codeoff);
        itemp3 &= 0xFF;
        itemp4 = cursym[SYMVAL + 2];
        itemp4 &= 0xFF;
        itemp3 += itemp4 + carry;
        *(codebuf + codeoff) = itemp3;
        codelst[codeoff] = itemp3;
        if ((itemp3 & 0x100) == 0x100) {
            carry = 1;
        } else {
            carry = 0;
        }
        itemp4 = *(codebuf + codeoff + 1);
        itemp4 &= 0xFF;
        itemp = cursym[SYMVAL + 3];
        itemp &= 0xFF;
        itemp4 += itemp + carry;
        *(codebuf + codeoff + 1) = itemp4;
        codelst[codeoff + 1] = itemp4;
        break;
    case 0xE:
        /* A byte */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        g_byte = 0;
        g_byte2 = 0xFF;
        if ((*(cursym + SYMSEG - 1) & 0x80) == 0) {
            for (g_index3 = 1; g_index3 != 10; g_index3++) {
                g_byte |= *(cursym + SYMVAL + g_index3);
            }
        } else {
            for (g_index3 = 1; g_index3 != 10; g_index3++) {
                g_byte2 &= *(cursym + SYMVAL + g_index3);
            }
        }
        if ((extp[SYMF30] & BADREF) == 0) {
            if ((itemp & 0xFF00) != 0 || g_byte != 0 || (g_byte2 & 0xFF) != 0xFF) {
                for (g_index3 = 0; xmsg8[g_index3] != 0; g_index3++) {
                    *lineptr++ = xmsg8[g_index3];
                }
                itemp = cursym[SYMFILE];
                putfname(itemp);
                *lineptr++ = '\n';
                /* Bug in the original, it copies the wrong text here */
                for (g_index3 = 0; xname[g_index3] != 0; g_index3++) {
                    *lineptr++ = xmsg8[g_index3];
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
        break;
    case 7:
        /* An 8-bit address in the direct page */
        itemp = *(codebuf + codeoff);
        itemp &= 0xFF;
        itemp2 = cursym[SYMVAL];
        itemp2 &= 0xFF;
        itemp += itemp2;
        *(codebuf + codeoff) = itemp;
        codelst[codeoff] = itemp;
        itemp3 = cursym[SYMVAL + 1];
        itemp3 &= 0xFF;
        if ((itemp & 0x100) != 0) {
            itemp3++;
        }
        g_byte = 0;
        g_byte2 = 0xFF;
        if ((*(cursym + SYMSEG - 1) & 0x80) == 0) {
            for (g_index3 = 2; g_index3 != 10; g_index3++) {
                g_byte |= *(cursym + SYMVAL + g_index3);
            }
        } else {
            for (g_index3 = 2; g_index3 != 10; g_index3++) {
                g_byte2 &= *(cursym + SYMVAL + g_index3);
            }
        }
        if (cputype != 15) {
            if ((extp[SYMF30] & BADREF) == 0) {
                itemp2 = dirpage;
                itemp2 &= 0xFF;
                itemp3 -= itemp2;
                if (itemp3 != 0 || g_byte != 0 || (g_byte2 & 0xFF) != 0xFF) {
                    if (cputype == 15) {
                        for (g_index3 = 0; xmsgdir[g_index3] != 0; g_index3++) {
                            *lineptr++ = xmsgdir[g_index3];
                        }
                    } else {
                        for (g_index3 = 0; xmsgpg0[g_index3] != 0; g_index3++) {
                            *lineptr++ = xmsgpg0[g_index3];
                        }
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
        break;
    case 0xA:
        ext0A();
        break;
    case 0xB:
        ext0B();
        break;
    case 1:
        ext01();
        break;
    case 2:
        ext02();
        break;
    case 0xF:
        ext0F();
        break;
    case 4:
        ext04();
        break;
    case 6:
        ext06();
        break;
    case 0x26:
        ext26();
        break;
    case 5:
        ext05();
        break;
    case 0x11:
        ext11();
        break;
    case 0x1C:
        ext1C();
        break;
    case 8:
        ext08();
        break;
    case 9:
        ext09();
        break;
    case 0xD:
        ext0D();
        break;
    case 0x22:
        ext22();
        break;
    case 0x20:
        ext20();
        break;
    case 0x21:
        ext21();
        break;
    case 0x23:
        ext23();
        break;
    case 0xC:
        ext0C();
        break;
    case 0x27:
        ext27();
        break;
    default:
        printf("Unknown External Record Type : %d\n", g_index3);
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
