/*
 * List the global symbols, and write the symbols of all files to the debug
 * file for a Microtek or Zax emulator.
 *
 * Module at 14E3:0003 (linear 14E33) in the target.
 */

#include "stdio.h"
#include "globals.h"
#include "extvars.h"
#include "sections.h"
#include "libvars.h"
#include "relvars.h"
#include "runvars.h"
#include "dbgvars.h"

extern int srcread;   /* 9A42, bytes of a symbol record after the name */
extern char nosymtab; /* 03BE, a file has no symbols */

extern int nextsym();
extern putdbg();
extern flushdbg();
extern dbghex();
extern char dbgtype();
extern puthex();
extern putfname();
extern lstline();
extern printf();
extern int openraw();
extern int read();
extern int write();
extern int close();
extern long lseek();

char msgglob[] = "\nGlobal Symbol Name             Global Value     Global Filename\n\n";
char msgsym[] = "\nSymbol Name                    Global Value\n\n";
char msgfile[] = "\n\n\nFilename : ";
char msgnosym[] = "No 'SYMBOLS' Directive in File : ";

/* List the symbols. The options pick the format of the debug file */
symlist()
{
    int stop;
    long skip;

    if (optmic == 0 && optext == 0 && optzax == 0) {
        lstflags &= 0xFE;
        if (nerrors != 0) {
            *lineptr++ = '\f';
            *lineptr++ = '\n';
            *lineptr++ = 0;
            lstline(linebuf);
        }
        lstline(msgglob);
        if (optsym == 1 && optabbr == 0) {
            putdbg(0xE0);
        }
        symfound = 1;
        while (symfound == 1) {
            nextsym();
            if (symfound == 1) {
                g_count = 0;
                while (cursym[g_count] != 0 && g_count != SYMLEN) {
                    *lineptr++ = cursym[g_count];
                    if (optsym == 1) {
                        if (optabbr == 1) {
                            if (g_count <= 9) {
                                putdbg(cursym[g_count]);
                            }
                        } else {
                            putdbg(cursym[g_count]);
                        }
                    }
                    g_count++;
                }
                if (optsym == 1) {
                    g_index = g_count;
                    while (g_index != SYMLEN) {
                        if (optabbr == 1) {
                            if (g_index < 10) {
                                putdbg(0);
                            }
                        } else {
                            putdbg(0);
                        }
                        g_index++;
                    }
                }
                while (0x24 - (addrlen + segbytes) >= g_count) {
                    *lineptr++ = ' ';
                    g_count++;
                }

                /* Add the start of its section, once */
                if ((cursym[SYMF2D] & 1) != 0 && (cursym[SYMF30] & SYMFINAL) == 0) {
                    itemp = cursym[SYMFILE2];
                    itemp &= 0xFF;
                    itemp2 = cursym[SYMFILE2 + 1];
                    itemp2 &= 0xFF;
                    filenum = (itemp2 << 8) | itemp;
                    relsect = sectlist[filenum];
                    relno = cursym[SYMSECT];
                    relno &= 0xFF;
                    relsect += relno * SECTSIZE;
                    g_index3 = carry = 0;
                    while (g_index3 != addrlen) {
                        itemp = *(cursym + SYMVAL + g_index3);
                        itemp &= 0xFF;
                        itemp2 = *(relsect + LOAD + g_index3);
                        itemp2 &= 0xFF;
                        itemp += itemp2 + carry;
                        *(cursym + SYMVAL + g_index3) = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            carry = 1;
                        } else {
                            carry = 0;
                        }
                        g_index3++;
                    }
                    g_index3 = carry = 0;
                    while (g_index3 != segbytes) {
                        itemp = *(cursym + SYMSEG + g_index3);
                        itemp &= 0xFF;
                        itemp += (*(relsect + LOADSEG0 + g_index3) + carry) & 0xFF;
                        *(cursym + SYMSEG + g_index3) = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            carry = 1;
                        } else {
                            carry = 0;
                        }
                        g_index3++;
                    }
                    cursym[SYMF30] = cursym[SYMF30] | SYMFINAL;
                }

                /* Segment and address, high byte first */
                if (optsym != 0) {
                    symb2d = cursym[SYMF2D];
                    symb2e = cursym[SYMF2D + 1];
                    symb2f = cursym[SYMF2D + 2];
                    symb30 = cursym[SYMF30];
                    symb31 = cursym[SYMF30 + 1];
                    symb32 = cursym[SYMF30 + 2];
                    g_count = 0;
                    while (g_count != segbytes) {
                        putdbg(*(cursym + SYMSEG + (segbytes - 1 - g_count)));
                        g_count++;
                    }
                }
                g_count = 0;
                while (g_count != segbytes) {
                    puthex(*(cursym + SYMSEG + (segbytes - 1 - g_count)));
                    g_count++;
                }
                if (segbytes != 0) {
                    *lineptr++ = ':';
                }
                if (optsym != 0) {
                    g_count = 0;
                    while (g_count != addrlen) {
                        putdbg(*(cursym + SYMVAL + (addrlen - 1 - g_count)));
                        g_count++;
                    }
                }
                g_count = 0;
                while (g_count != addrlen) {
                    puthex(*(cursym + SYMVAL + (addrlen - 1 - g_count)));
                    g_count++;
                }
                if (optsym != 0) {
                    putdbg(0);
                    putdbg(dbgtype());
                }

                for (g_count = 0; g_count != 10 - (outabyte + outsbyte); g_count++) {
                    *lineptr++ = ' ';
                }
                if (outsbyte == 0) {
                    *lineptr++ = ' ';
                }
                itemp = cursym[SYMFILE2];
                itemp &= 0xFF;
                itemp2 = cursym[SYMFILE2 + 1];
                itemp2 &= 0xFF;
                g_index = (itemp2 << 8) | itemp;
                putfname(g_index);
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
            }
        }
        if (optsym != 0) {
            putdbg(0xFF);
        }
        *lineptr++ = '\n';
        *lineptr++ = 0;
        lstline(linebuf);
        lstflags |= 1;
    } else if (optmic != 0 || optext != 0) {
        /* Microtek format */
        lstflags &= 0xFE;
        *lineptr++ = '\f';
        *lineptr++ = '\n';
        *lineptr++ = 0;
        lstline(linebuf);
        if (optext != 0) {
            putdbg(0xF0);
        } else {
            putdbg(0xFE);
        }
        flushdbg();
        for (filenum = 0; filenum != nfiles; filenum++) {
            if (allpos[filenum] == 0) {
                *lineptr++ = '\n';
                *lineptr++ = 0;
                lstline(linebuf);
                lstflags |= 1;
                g_count = 0;
                while (msgnosym[g_count] != 0) {
                    *lineptr++ = msgnosym[g_count];
                    g_count++;
                }
                putfname(filenum);
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                lstflags &= 0xFE;
                nosymtab = 1;
            } else {
                putdbg(0);
                *lineptr++ = '\n';
                *lineptr++ = '\n';
                *lineptr++ = 0;
                lstline(linebuf);
                g_count = 0;
                while (msgfile[g_count] != 0) {
                    *lineptr++ = msgfile[g_count];
                    g_count++;
                }
                putfname(filenum);
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                lstline(msgsym);

                /* File name, with its length in front */
                g_count = 0;
                while (*(filename + filenum * NAMELEN + g_count) != 0 && g_count < 0x20) {
                    g_byte = *(filename + filenum * NAMELEN + g_count);
                    putdbg(g_byte);
                    g_count++;
                }
                *dbgbuf = g_count;
                flushdbg();

                /* Room for the size of what follows */
                dbgpos = lseek(dbgfd, 0L, 1);
                putdbg(0);
                putdbg(0);
                putdbg(0);
                ltemp = 0;
                switch (cputype) {
                case 7:
                case 8:
                case 9:
                    putdbg(4);
                    srcread = 13;
                    break;
                case 33:
                case 24:
                case 27:
                case 2:
                    putdbg(3);
                    srcread = 12;
                    break;
                case 3:
                    putdbg(3);
                    srcread = 13;
                    break;
                case 10:
                case 16:
                case 19:
                    putdbg(5);
                    srcread = 13;
                    break;
                case 28:
                    putdbg(6);
                    srcread = 15;
                    break;
                default:
                    putdbg(2);
                    srcread = 11;
                    break;
                }
                ltemp += 1;

                /* Open the object file or its library */
                if (extpos[filenum] == 0) {
                    if (nfiles > 10) {
                        curfd = openraw(filename + filenum * NAMELEN, 0);
                        if (curfd == -1) {
                            printf("\nError Opening File For Microtek Format\n");
                            wrerr = 1;
                            goto done;
                        }
                    } else {
                        curfd = filefd[filenum];
                    }
                } else {
                    g_count = filelib[filenum];
                    curfd = openraw(libname[g_count], 0);
                    if (curfd == -1) {
                        printf("\nError Opening File For Microtek Format\n");
                        wrerr = 1;
                        goto done;
                    }
                }
                lseek(curfd, allpos[filenum], 0);

                /* Skip the records before the first symbol */
                stop = 0;
                while (stop == 0) {
                    read(curfd, &g_byte, 1);
                    switch (g_byte) {
                    case 0xE:
                        skip = segbytes + 5 + addrlen;
                        lseek(curfd, skip, 1);
                        break;
                    case 0x10:
                        skip = 0x25;
                        lseek(curfd, skip, 1);
                        break;
                    default:
                        stop = 1;
                        break;
                    }
                }
                read(curfd, &g_byte2, 1);
                if (g_byte != 7) {
                    lstflags |= 1;
                    g_count = 0;
                    while (msgnosym[g_count] != 0) {
                        *lineptr++ = msgnosym[g_count];
                        g_count++;
                    }
                    putfname(filenum);
                    *lineptr++ = '\n';
                    *lineptr = 0;
                    lstline(linebuf);
                    lstflags &= 0xFE;
                    nosymtab = 1;
                    goto done;
                }

                stop = 0;
                while (stop == 0) {
                    switch (g_byte) {
                    case 0xE:
                        skip = segbytes + 4 + addrlen;
                        lseek(curfd, skip, 1);
                        read(curfd, &g_byte, 1);
                        read(curfd, &g_byte2, 1);
                        break;
                    case 0x10:
                        skip = 0x24;
                        lseek(curfd, skip, 1);
                        read(curfd, &g_byte, 1);
                        read(curfd, &g_byte2, 1);
                        break;
                    case 7:
                        read(curfd, cmdline, srcread + g_byte2);
                        putdbg(g_byte2);
                        ltemp += 1;
                        g_count = 0;
                        while (g_byte2 != g_count) {
                            putdbg(cmdline[g_count]);
                            ltemp += 1;
                            *lineptr++ = cmdline[g_count];
                            g_count++;
                        }
                        g_index = g_count;
                        while (0x24 - (outabyte + outsbyte) >= g_index) {
                            *lineptr++ = ' ';
                            g_index++;
                        }
                        symb2d = cmdline[g_count];
                        symb2e = cmdline[g_count + 1];
                        symb2f = cmdline[g_count + 2];
                        symb30 = cmdline[g_count + 3];
                        symb31 = cmdline[g_count + 4];
                        symb32 = cmdline[g_count + 5];
                        if ((cmdline[g_count] & 1) != 0) {
                            /* Add the start of its section */
                            relsect = sectlist[filenum];
                            relno = cmdline[g_count + 6];
                            relno &= 0xFF;
                            relsect += relno * SECTSIZE;
                            carry = itemp = 0;
                            g_index = g_count + 7 + segbytes;
                            g_index3 = 0;
                            while (g_index3 != addrlen) {
                                itemp = cmdline[g_index + g_index3];
                                itemp &= 0xFF;
                                itemp2 = *(relsect + LOAD + g_index3);
                                itemp2 &= 0xFF;
                                itemp += itemp2 + carry;
                                cmdline[g_index + g_index3] = itemp;
                                if ((itemp & 0x100) == 0x100) {
                                    carry = 1;
                                } else {
                                    carry = 0;
                                }
                                g_index3++;
                            }
                            carry = itemp = 0;
                            g_index = g_count + 7;
                            g_index3 = 0;
                            while (g_index3 != segbytes) {
                                itemp = cmdline[g_index + g_index3];
                                itemp &= 0xFF;
                                itemp += (*(relsect + LOADSEG0 + g_index3) + carry) & 0xFF;
                                cmdline[g_index + g_index3] = itemp;
                                if ((itemp & 0x100) == 0x100) {
                                    carry = 1;
                                } else {
                                    carry = 0;
                                }
                                g_index3++;
                            }
                        }
                        g_count += 7;
                        switch (cputype) {
                        case 7:
                        case 8:
                        case 9:
                            putdbg(cmdline[g_count]);
                            putdbg(cmdline[g_count + 1]);
                            putdbg(cmdline[g_count + 2]);
                            putdbg(cmdline[g_count + 3]);
                            ltemp += 4;
                            puthex(cmdline[g_count + 1]);
                            puthex(cmdline[g_count]);
                            *lineptr++ = ':';
                            puthex(cmdline[g_count + 3]);
                            puthex(cmdline[g_count + 2]);
                            g_count += 4;
                            break;
                        case 33:
                        case 24:
                        case 2:
                        case 27:
                            putdbg(cmdline[g_count]);
                            putdbg(cmdline[g_count + 1]);
                            putdbg(cmdline[g_count + 2]);
                            ltemp += 3;
                            puthex(cmdline[g_count]);
                            *lineptr++ = ':';
                            puthex(cmdline[g_count + 2]);
                            puthex(cmdline[g_count + 1]);
                            g_count += 3;
                            break;
                        case 3:
                            putdbg(cmdline[g_count + 2]);
                            putdbg(cmdline[g_count + 1]);
                            putdbg(cmdline[g_count]);
                            ltemp += 3;
                            puthex(cmdline[g_count + 3]);
                            puthex(cmdline[g_count + 2]);
                            puthex(cmdline[g_count + 1]);
                            puthex(cmdline[g_count]);
                            g_count += 4;
                            break;
                        case 10:
                        case 16:
                        case 19:
                            putdbg(cmdline[g_count + 3]);
                            putdbg(cmdline[g_count + 2]);
                            putdbg(cmdline[g_count + 1]);
                            putdbg(cmdline[g_count]);
                            ltemp += 4;
                            puthex(cmdline[g_count + 3]);
                            puthex(cmdline[g_count + 2]);
                            puthex(cmdline[g_count + 1]);
                            puthex(cmdline[g_count]);
                            g_count += 4;
                            break;
                        case 28:
                            putdbg(cmdline[g_count]);
                            putdbg(cmdline[g_count + 1]);
                            putdbg(cmdline[g_count + 2]);
                            putdbg(cmdline[g_count + 3]);
                            putdbg(cmdline[g_count + 4]);
                            putdbg(cmdline[g_count + 5]);
                            ltemp += 6;
                            puthex(cmdline[g_count + 1]);
                            puthex(cmdline[g_count]);
                            *lineptr++ = ':';
                            puthex(cmdline[g_count + 5]);
                            puthex(cmdline[g_count + 4]);
                            puthex(cmdline[g_count + 3]);
                            puthex(cmdline[g_count + 2]);
                            g_count += 6;
                            break;
                        default:
                            putdbg(cmdline[g_count]);
                            putdbg(cmdline[g_count + 1]);
                            puthex(cmdline[g_count + 1]);
                            puthex(cmdline[g_count]);
                            ltemp += 2;
                            g_count += 2;
                            break;
                        }
                        if (optext != 0) {
                            g_byte = dbgtype();
                            putdbg(g_byte);
                            ltemp += 1;
                        }
                        g_byte = cmdline[g_count++];
                        g_byte2 = cmdline[g_count];
                        *lineptr++ = '\n';
                        *lineptr = 0;
                        lstline(linebuf);
                        break;
                    default:
                        stop = 1;
                        break;
                    }
                }
                if (optext != 0) {
                    putdbg(0xF0);
                } else {
                    putdbg(0xFE);
                }
                ltemp += 1;
                flushdbg();

                /* Go back and write the size */
                lseek(dbgfd, dbgpos, 0);
                cmdline[0] = ltemp >> 16;
                cmdline[1] = ltemp >> 8;
                cmdline[2] = ltemp;
                write(dbgfd, cmdline, 3);
                lseek(dbgfd, 0L, 2);
            }
            if (extpos[filenum] == 0) {
                if (nfiles > 10) {
                    close(curfd);
                } else {
                    filefd[filenum] = curfd;
                }
            } else {
                close(curfd);
            }
        }
        putdbg(0xFF);
        *lineptr++ = '\n';
        *lineptr++ = 0;
        lstline(linebuf);
        lstflags |= 1;
    } else if (optzax != 0) {
        /* Zax format, a text file */
        lstflags &= 0xFE;
        *lineptr++ = '\f';
        *lineptr++ = '\n';
        *lineptr++ = 0;
        lstline(linebuf);
        for (filenum = 0; filenum != nfiles; filenum++) {
            if (allpos[filenum] == 0) {
                *lineptr++ = '\n';
                *lineptr++ = 0;
                lstline(linebuf);
                lstflags |= 1;
                g_count = 0;
                while (msgnosym[g_count] != 0) {
                    *lineptr++ = msgnosym[g_count];
                    g_count++;
                }
                putfname(filenum);
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                lstflags &= 0xFE;
                nosymtab = 1;
            } else {
                *lineptr++ = '\n';
                *lineptr++ = '\n';
                *lineptr++ = 0;
                lstline(linebuf);
                g_count = 0;
                while (msgfile[g_count] != 0) {
                    *lineptr++ = msgfile[g_count];
                    g_count++;
                }
                putfname(filenum);
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                lstline(msgsym);
                putdbg('$');
                putdbg('$');
                putdbg(' ');
                g_count = 0;
                while (g_count < 0x20 && *(filename + filenum * NAMELEN + g_count) != 0 &&
                       *(filename + filenum * NAMELEN + g_count) != '.') {
                    g_byte = *(filename + filenum * NAMELEN + g_count);
                    putdbg(g_byte);
                    g_count++;
                }
                putdbg('\r');
                putdbg('\n');
                switch (cputype) {
                case 7:
                case 8:
                case 9:
                    srcread = 13;
                    break;
                case 33:
                case 24:
                case 27:
                case 2:
                    srcread = 12;
                    break;
                case 3:
                    srcread = 13;
                    break;
                case 10:
                case 16:
                case 19:
                    srcread = 13;
                    break;
                case 28:
                    srcread = 15;
                    break;
                default:
                    srcread = 11;
                    break;
                }

                /* Open the object file or its library */
                if (extpos[filenum] == 0) {
                    if (nfiles > 10) {
                        curfd = openraw(filename + filenum * NAMELEN, 0);
                        if (curfd == -1) {
                            printf("\nError Opening File For Zax Format\n");
                            wrerr = 1;
                            goto done;
                        }
                    } else {
                        curfd = filefd[filenum];
                    }
                } else {
                    g_count = filelib[filenum];
                    curfd = openraw(libname[g_count], 0);
                    if (curfd == -1) {
                        printf("\nError Opening File For Zax Format\n");
                        wrerr = 1;
                        goto done;
                    }
                }
                lseek(curfd, allpos[filenum], 0);

                /* Skip the records before the first symbol */
                stop = 0;
                while (stop == 0) {
                    read(curfd, &g_byte, 1);
                    switch (g_byte) {
                    case 0xE:
                        skip = segbytes + 5 + addrlen;
                        lseek(curfd, skip, 1);
                        break;
                    case 0x10:
                        skip = 0x25;
                        lseek(curfd, skip, 1);
                        break;
                    default:
                        stop = 1;
                        break;
                    }
                }
                read(curfd, &g_byte2, 1);
                if (g_byte != 7) {
                    lstflags |= 1;
                    g_count = 0;
                    while (msgnosym[g_count] != 0) {
                        *lineptr++ = msgnosym[g_count];
                        g_count++;
                    }
                    putfname(filenum);
                    *lineptr++ = '\n';
                    *lineptr = 0;
                    lstline(linebuf);
                    lstflags &= 0xFE;
                    nosymtab = 1;
                    goto done;
                }

                stop = 0;
                while (stop == 0) {
                    switch (g_byte) {
                    case 0xE:
                        skip = segbytes + 4 + addrlen;
                        lseek(curfd, skip, 1);
                        read(curfd, &g_byte, 1);
                        read(curfd, &g_byte2, 1);
                        break;
                    case 0x10:
                        skip = 0x24;
                        lseek(curfd, skip, 1);
                        read(curfd, &g_byte, 1);
                        read(curfd, &g_byte2, 1);
                        break;
                    case 7:
                        g_count = read(curfd, cmdline, srcread + g_byte2);
                        putdbg(' ');
                        g_count = 0;
                        while (g_byte2 != g_count) {
                            putdbg(cmdline[g_count]);
                            *lineptr++ = cmdline[g_count];
                            g_count++;
                        }
                        g_index = g_count;
                        while (0x24 - (outabyte + outsbyte) >= g_index) {
                            *lineptr++ = ' ';
                            g_index++;
                        }
                        if ((cmdline[g_count] & 1) != 0) {
                            /* Add the start of its section */
                            relsect = sectlist[filenum];
                            relno = cmdline[g_count + 6];
                            relno &= 0xFF;
                            relsect += relno * SECTSIZE;
                            carry = itemp = 0;
                            g_index = g_count + 7 + segbytes;
                            g_index3 = 0;
                            while (g_index3 != addrlen) {
                                itemp = cmdline[g_index + g_index3];
                                itemp &= 0xFF;
                                itemp2 = *(relsect + LOAD + g_index3);
                                itemp2 &= 0xFF;
                                itemp += itemp2 + carry;
                                cmdline[g_index + g_index3] = itemp;
                                if ((itemp & 0x100) == 0x100) {
                                    carry = 1;
                                } else {
                                    carry = 0;
                                }
                                g_index3++;
                            }
                            carry = itemp = 0;
                            g_index = g_count + 7;
                            g_index3 = 0;
                            while (g_index3 != segbytes) {
                                itemp = cmdline[g_index + g_index3];
                                itemp &= 0xFF;
                                itemp += (*(relsect + LOADSEG0 + g_index3) + carry) & 0xFF;
                                cmdline[g_index + g_index3] = itemp;
                                if ((itemp & 0x100) == 0x100) {
                                    carry = 1;
                                } else {
                                    carry = 0;
                                }
                                g_index3++;
                            }
                        }
                        g_count += 7;
                        putdbg(' ');
                        switch (cputype) {
                        case 7:
                        case 8:
                        case 9:
                            dbghex(cmdline[g_count + 1]);
                            dbghex(cmdline[g_count]);
                            putdbg(':');
                            dbghex(cmdline[g_count + 3]);
                            dbghex(cmdline[g_count + 2]);
                            putdbg('H');
                            puthex(cmdline[g_count + 1]);
                            puthex(cmdline[g_count]);
                            *lineptr++ = ':';
                            puthex(cmdline[g_count + 3]);
                            puthex(cmdline[g_count + 2]);
                            g_count += 4;
                            break;
                        case 33:
                        case 24:
                        case 27:
                        case 2:
                            dbghex(cmdline[g_count]);
                            putdbg(':');
                            dbghex(cmdline[g_count + 2]);
                            dbghex(cmdline[g_count + 1]);
                            putdbg('H');
                            puthex(cmdline[g_count]);
                            *lineptr++ = ':';
                            puthex(cmdline[g_count + 2]);
                            puthex(cmdline[g_count + 1]);
                            g_count += 3;
                            break;
                        case 3:
                            dbghex(cmdline[g_count + 2]);
                            dbghex(cmdline[g_count + 1]);
                            dbghex(cmdline[g_count]);
                            putdbg('H');
                            puthex(cmdline[g_count + 3]);
                            puthex(cmdline[g_count + 2]);
                            puthex(cmdline[g_count + 1]);
                            puthex(cmdline[g_count]);
                            g_count += 4;
                            break;
                        case 10:
                        case 16:
                        case 19:
                            dbghex(cmdline[g_count + 3]);
                            dbghex(cmdline[g_count + 2]);
                            dbghex(cmdline[g_count + 1]);
                            dbghex(cmdline[g_count]);
                            putdbg('H');
                            puthex(cmdline[g_count + 3]);
                            puthex(cmdline[g_count + 2]);
                            puthex(cmdline[g_count + 1]);
                            puthex(cmdline[g_count]);
                            g_count += 4;
                            break;
                        case 28:
                            dbghex(cmdline[g_count + 1]);
                            dbghex(cmdline[g_count]);
                            putdbg(':');
                            dbghex(cmdline[g_count + 3]);
                            dbghex(cmdline[g_count + 2]);
                            dbghex(cmdline[g_count + 5]);
                            dbghex(cmdline[g_count + 4]);
                            putdbg('H');
                            puthex(cmdline[g_count + 1]);
                            puthex(cmdline[g_count]);
                            *lineptr++ = ':';
                            puthex(cmdline[g_count + 3]);
                            puthex(cmdline[g_count + 2]);
                            puthex(cmdline[g_count + 5]);
                            puthex(cmdline[g_count + 4]);
                            g_count += 6;
                            break;
                        default:
                            dbghex(cmdline[g_count + 1]);
                            dbghex(cmdline[g_count]);
                            putdbg('H');
                            puthex(cmdline[g_count + 1]);
                            puthex(cmdline[g_count]);
                            g_count += 2;
                            break;
                        }
                        g_byte = cmdline[g_count++];
                        g_byte2 = cmdline[g_count];
                        *lineptr++ = '\n';
                        *lineptr = 0;
                        lstline(linebuf);
                        putdbg('\r');
                        putdbg('\n');
                        break;
                    default:
                        stop = 1;
                        break;
                    }
                }
                putdbg('$');
                putdbg('$');
                putdbg(' ');
                g_count = 0;
                while (g_count < 0x20 && *(filename + filenum * NAMELEN + g_count) != 0 &&
                       *(filename + filenum * NAMELEN + g_count) != '.') {
                    g_byte = *(filename + filenum * NAMELEN + g_count);
                    putdbg(g_byte);
                    g_count++;
                }
                putdbg('\r');
                putdbg('\n');
            }
            if (extpos[filenum] == 0) {
                if (nfiles > 10) {
                    close(curfd);
                } else {
                    filefd[filenum] = curfd;
                }
            } else {
                close(curfd);
            }
        }
        *lineptr++ = '\n';
        *lineptr++ = 0;
        lstline(linebuf);
        lstflags |= 1;
    }
done:;
}
