/*
 * The link run. Reads the command line, the command file or the answers of the
 * user, loads the symbols and sections of all files, then relocates the code
 * and writes the output.
 *
 * Module at 02F3:000E (linear 02F3E) in the target.
 */

#include "stdio.h"
#include "globals.h"
#include "relvars.h"
#include "extvars.h"
#include "libvars.h"
#include "dbgvars.h"
#include "runvars.h"
#include "mapvars.h"
#include "sections.h"

/* Set to 1 to write memory.use with the number of symbol blocks */
#define MEMUSE 0

extern char *alloc();
extern int asklibs();
extern int close();
extern int creatraw();
extern mapexe();
extern maphex();
extern mapxhex();
extern char *getblk();
extern initio();
extern char letter();
extern long lseek();
extern lstline();
extern mksect();
extern int needmods();
extern nullfn1();
extern int nullfn2();
extern int openraw();
extern int openrd();
extern outclose();
extern outcode();
extern outflush();
extern putrec();
extern int rdcode();
extern int rdexts();
extern int rdglobs();
extern int rdsect();
extern int read();
extern int readline();
extern int setaddrs();
extern setdefa();
extern int setext();
extern setlong();
extern skipws();
extern symlist();
extern upcase();
extern int write();

extern char hostvms;
extern char flag03bd;    /* set by option P, keeps the listing on the terminal */
extern char nosymtab;    /* a file has no symbols for the debug file */
extern char banner[];    /* defined in main.c */
extern unsigned memleft; /* 1A60 */
extern int memerr;       /* 99D6, the last allocation failed */

/* Texts of the summary */
char msgreloc[] = "Assembler Listing Relocated : ";
char msglist[] = "Disk Listing  Filename : ";
char msgsymf[] = "Symbol Table  Filename : ";
char msgform[] = "Format   : ";
char msgout[] = "Linker Output Filename : ";
char symmic[] = "Microtek";
char symxmic[] = "Extended Microtek";
char symzax[] = "Zax";
char symabbr[] = "Abbreviated 2500 A.D.";
char sym2500[] = "2500 A.D.";
char msgnone[] = "<None Specified>";
char msgerrs[] = "\n         Link Errors :  ";
char msgofmt[] = "         Output Format :  ";
char fmtexe[] = "Executable";
char fmthex[] = "Intel Hex";
char fmtxhex[] = "Extended Intel Hex";
char fmttek[] = "Tektronix Hex";
char fmts19[] = "Motorola S19";
char fmts28[] = "Motorola S28";
char fmts37[] = "Motorola S37";

link()
{
    long pos;

    initio();
    if (MEMUSE) {
        printf("\nMemory Usage Enabled\n");
    }

    /* Tables */
    ltemp = MAXFILES * NAMELEN;
    filename = getblk(ltemp);
    if (memerr == 1) {
        goto nomem;
    }
    ltemp = MAXLIBS * NAMELEN;
    libname = getblk(ltemp);
    if (memerr == 1) {
        goto nomem;
    }
    ltemp = 256 * sizeof(struct sect);
    g_ptr = getblk(ltemp);
    if (memerr == 1) {
        goto nomem;
    }
    secttab = g_ptr;
    ltemp = NBUCKETS * sizeof(struct bucket);
    g_ptr = getblk(ltemp);
    if (memerr == 1) {
        goto nomem;
    }
    hashtab = g_ptr;
    for (g_count = 0; g_count != NBUCKETS; g_count++) {
        hashtab[g_count].last = 0;
        hashtab[g_count].f96 = 0;
        hashtab[g_count].nblk = -1;
    }
    memleft = 0;
    ltemp = 0xFF80;
    extlist = alloc(ltemp);
    if (memerr == 1) {
        goto nomem;
    }

    /* Defaults */
    memleft = 0;
    ineof2 = 0;
    outerr = 0;
    nerrors = 0;
    nfiles = 0;
    hasentry = 0;
    optlist = 0;
    optsym = 0;
    optmic = 0;
    optzax = 0;
    optabbr = 0;
    quiet = 0;
    fromargs = 0;
    fromfile = 0;
    skipofs = 0;
    gotfirst = 0;
    dirpage = 0;
    fillchar = 0xFF;
    recsize = 0x10;
    lstflags = 1;
    for (g_count = 0; g_count != 256; g_count++) {
        filemark[g_count] = 0;
    }
    setdefa();
    tmpchr[0] = 'A';
    tmpchr[1] = 'A';
    libsdone = 0;
    filenum = 0;
    libnum = 0;
    nlibs = 0;

    /* -Q is quiet, -C takes the answers from the command line, otherwise it names a command file */
    if (argcnt != 1) {
        argvec++;
        argp = *argvec;
        argvec++;
        if (*argp == '-' && (argp[1] & 0xDF) == 'Q') {
            quiet = 1;
            argp = *argvec;
            argvec++;
        }
        if (*argp == '-' && (argp[1] & 0xDF) == 'C') {
            fromargs = 1;
            argp = *argvec;
            argvec++;
        } else {
            fromfile = 1;
            g_count = 0;
            while (*argp != 0) {
                cmdfile[g_count] = *argp;
                argp++;
                g_count++;
            }
            cmdfile[g_count] = '\n';
            cmdfile[g_count + 1] = 0;
            g_count = setext(cmdfile, 'l', 'n', 'k');
            if (hostvms == 0) {
                cmdfd = openrd(cmdfile, 0);
            } else {
                cmdfd = nullfn2(cmdfile, 0);
            }
            if (g_count != 0 || cmdfd == -1) {
                printf("Can't Find Linker Data File : %s\n", cmdfile);
                goto fail;
            }
            /* The buffer of the external symbols is still free */
            cmdptr = extlist;
            itemp = 0x7FFF;
            if (hostvms == 0) {
                g_count = read(cmdfd, cmdptr, itemp);
            } else {
                g_count = fread(cmdptr, 1, itemp, cmdfp);
            }
            for (g_index = 0; g_index != 256; g_index++) {
                *(cmdptr + g_count + g_index) = '\n';
            }
            if (hostvms == 0) {
                close(cmdfd);
            } else {
                fclose(cmdfp);
            }
        }
    }
    ltemp = 0x200;
    linebuf = alloc(ltemp);
    if (memerr == 1) {
        goto nomem;
    }
    lineptr = linebuf;
    if (quiet == 0) {
        printf("%s", banner);
    }

    /* Input files, until an empty name */
    while (libsdone == 0 || curfd == -1) {
        if (fromargs == 0 && quiet == 0) {
        askfile:
            printf("Input   Filename : ");
        }
        if (filenum == 0) {
            ltemp = 0x10;
            g_ptr = alloc(ltemp);
            if (memerr == 1) {
                goto nomem;
            }
        }
        readline(cmdline);
        if (cmdline[0] == '\n') {
            if (filenum == 0) {
                goto askfile;
            }
            libsdone = 1;
            curfd = 0;
        }
        if (cmdline[NAMELEN] != 0) {
            printf("\nInput Filename Exceeds Maximum Number of Characters : %d\n", NAMELEN - 1);
            goto fail;
        }
        if (libsdone != 0) {
            continue;
        }
        g_count = setext(cmdline, 'o', 'b', 'j');
        if (g_count != 0) {
            continue;
        }
        *g_ptr = 0;
        curfd = openraw(cmdline, 0);
        if (curfd == -1) {
            printf("Can't Find File  : %s \n", cmdline);
            if (fromargs == 1) {
                goto fail;
            }
            if (fromfile == 1) {
                goto fail;
            }
            continue;
        }
        for (g_index = 0; cmdline[g_index] != 0; g_index++) {
            *(filename + filenum * NAMELEN + g_index) = cmdline[g_index];
        }
        *(filename + filenum * NAMELEN + g_index) = 0;

        /* The first byte tells the kind of file */
        g_index = read(curfd, &g_char, 1);
        if (g_index != 1) {
            close(curfd);
            goto badfile;
        }
        itemp = g_char;
        itemp &= 0xFF;
        switch (itemp) {
        case 'Z':
            break;
            /* clang-format off */
        case '\\':
            close(curfd);
            printf("\n'%s' is a Series 4 Packed Object File which can onlyk\nbe used with the Series 4 Librarian.\n\n", cmdline);
            return 1;
        case 'j':
            close(curfd);
            printf("\n'%s' is a Series 5 Object File.\nThis file must be reassembled with a Series 4 Assembler\nbefore it can be used with the Series 4 Linker.\n\n", cmdline);
            return 1;
        case 'l':
            close(curfd);
            printf("\n'%s' is a Series 5 Packed Object File which can only\nbe used with the Series 5 Librarian.\n\n", cmdline);
            return 1;
        case 0x80:
            close(curfd);
            printf("\n'%s' is in the Microsoft Relocation Format.\n", cmdline);
            printf("Use the Microsoft Linker or Put the '.OUTPUT  2500AD'\n");
            printf("Directive in the Source File.\n\n");
            return 1;
        default:
            close(curfd);
            printf("Illegal Object File : %s \n\n", cmdline);
            return 1;
            /* clang-format on */
        }

        /* Header. docs/FORMATS.md has its layout */
        g_index = read(curfd, cmdline, 3);
        if (g_index != 3) {
            close(curfd);
            goto badfile;
        }
        cputype = cmdline[0];
        cputype &= 0xFF;
        segdigs = cmdline[1];
        segdigs &= 0xFF;
        segbytes = segdigs >> 1;
        adrdigs = cmdline[2];
        adrdigs &= 0xFF;
        addrlen = adrdigs >> 1;
        g_index = read(curfd, cmdline, 12);
        if (g_index != 12) {
            close(curfd);
            goto badfile;
        }
        globpos[filenum] = 0;
        sectpos = 0;
        for (g_index = 0; g_index != 4; g_index++) {
            pos = globpos[filenum] << 8;
            globpos[filenum] = pos;
            g_index4 = 3 - g_index;
            globpos[filenum] |= cmdline[g_index4] & 0xFF;
            pos = sectpos << 8;
            sectpos = pos;
            g_index4 = 7 - g_index;
            sectpos |= cmdline[g_index4] & 0xFF;
            pos = allpos[filenum] << 8;
            allpos[filenum] = pos;
            g_index4 = 11 - g_index;
            allpos[filenum] |= cmdline[g_index4] & 0xFF;
        }
        g_index = read(curfd, cmdline, 3);
        if (g_index != 3) {
            close(curfd);
            goto badfile;
        }
        outfmt = cmdline[0];
        outfmt &= 0xFF;
        if (cmdline[1] != 0x10) {
            recsize = cmdline[1];
        }
        if ((cmdline[2] & 0xFF) != 0xFF) {
            fillchar = cmdline[2];
        }
        g_index = read(curfd, cmdline, 40);
        if (g_index != 40) {
            close(curfd);
            goto badfile;
        }
        if (cmdline[0] != 0) {
            for (g_index = 0; g_index != 40; g_index++) {
                linkopts[g_index] = cmdline[g_index];
            }
        }
        g_index = read(curfd, cmdline, 212);
        if (g_index != 212) {
            close(curfd);
            goto badfile;
        }
        extpos[filenum] = 0;

        /* Sections */
        lseek(curfd, sectpos, 0);
        g_char = 0;
        g_index = read(curfd, &g_char, 1);
        if (g_index != 1) {
            close(curfd);
            goto badfile;
        }
        sectcnt[filenum] = g_char;
        sectcnt[filenum] &= 0xFF;
        for (g_count = 0; g_count != sectcnt[filenum]; g_count++) {
            g_index = rdsect(curfd, g_count);
            if (g_index == 0) {
                close(curfd);
                goto badfile;
            }
            hasaddr[g_count] = 0;
            sectflg[g_count] = 0;
            sectf21[g_count] = 0;
            if ((secttab[g_count].flags & 2) != 0) {
                /* The source says where it goes */
                if (filenum == 0 && g_count == 0) {
                    hasaddr[g_count] = 1;
                    sectflg[g_count] = 0;
                    sectf21[g_count] = 0;
                    gotfirst = 1;
                } else {
                    if ((secttab[g_count].flags & 8) != 0) {
                        sectf21[g_count] = 1;
                    }
                    if ((secttab[g_count].flags & 4) != 0) {
                        hasaddr[g_count] = 1;
                        if ((secttab[g_count].flags & 0x10) != 0) {
                            sectflg[g_count] = 2;
                            sectf21[g_count] = 0;
                        }
                    } else {
                        if ((secttab[g_count].flags & 0x10) != 0) {
                            sectflg[g_count] = 3;
                            sectf21[g_count] = 0;
                        } else {
                            sectflg[g_count] = 1;
                        }
                    }
                }
                for (g_index2 = 0; g_index2 != 2; g_index2++) {
                    startseg[g_count][g_index2] = secttab[g_count].seg[g_index2];
                    secttab[g_count].seg[g_index2] = 0;
                }
                for (g_index2 = 0; g_index2 != 10; g_index2++) {
                    startadr[g_count][g_index2] = secttab[g_count].val[g_index2];
                    secttab[g_count].val[g_index2] = 0;
                }
            } else if ((secttab[g_count].flags & 1) != 0) {
                asking = 1;
                while (asking == 1) {
                    if (fromargs == 0 && quiet == 0) {
                        printf("        Enter Offset For '");
                        for (g_index2 = 0; secttab[g_count].name[g_index2] != 0; g_index2++) {
                            putchar(secttab[g_count].name[g_index2]);
                        }
                        putchar('\'');
                        for (; g_index2 < 24; g_index2++) {
                            putchar(' ');
                        }
                        printf(" : ");
                    }
                    if (fromargs == 1 && skipofs == 0) {
                        if (argp != 0 && argp[0] == '-' && argp[1] == 'l') {
                            argp += 2;
                            g_index4 = 0;
                            while (*argp != 0) {
                                cmdline[g_index4] = *argp;
                                argp++;
                                g_index4++;
                            }
                            cmdline[g_index4] = '\n';
                            cmdline[g_index4 + 1] = 0;
                            argp = *argvec;
                            argvec++;
                        } else {
                            cmdline[0] = '\n';
                            cmdline[1] = 0;
                        }
                    } else {
                        if (skipofs != 0) {
                            cmdline[0] = '\n';
                            cmdline[1] = 0;
                            putchar('\n');
                        } else {
                            readline(cmdline);
                        }
                    }

                    /* After a ';' the remaining sections get no offset */
                    if (skipofs == 0) {
                        g_index4 = 0;
                        while (cmdline[g_index4] != '\n') {
                            if (cmdline[g_index4] == ';') {
                                skipofs = 1;
                                cmdline[g_index4] = '\n';
                            }
                            g_index4++;
                        }
                    }
                    hascolon = 0;
                    asking = 0;
                    for (g_index2 = 0; g_index2 != 2; g_index2++) {
                        startseg[g_count][g_index2] = 0;
                    }
                    for (g_index2 = 0; g_index2 != 10; g_index2++) {
                        startadr[g_count][g_index2] = 0;
                    }
                    if (filenum == 0 && g_count == 0) {
                        hasaddr[g_count] = 1;
                        sectflg[g_count] = 0;
                        sectf21[g_count] = 0;
                        gotfirst = 1;
                    } else if (cmdline[0] == '\n') {
                        /* Goes after the section before */
                        hasaddr[g_count] = 0;
                        sectflg[g_count] = 1;
                        sectf21[g_count] = 0;
                        if (skipofs != 0) {
                            sectflg[g_count] = sectflg[g_count] | 4;
                        }
                    } else if (cmdline[0] == '-') {
                        hasaddr[g_count] = 0;
                        sectf21[g_count] = 1;
                        g_index3 = 1;
                        while (cmdline[g_index3] == ' ' || cmdline[g_index3] == '\t') {
                            g_index3++;
                        }
                        if (cmdline[g_index3] == '\n') {
                            sectflg[g_count] = 1;
                            if ((sectflg[g_count - 1] & 2) != 0) {
                                sectflg[g_count] = sectflg[g_count] | 2;
                            }
                        } else {
                            sectflg[g_count] = 0;
                            hasaddr[g_count] = 1;
                        }
                    } else if (cmdline[0] == '@') {
                        hasaddr[g_count] = 0;
                        sectflg[g_count] = 3;
                        g_index3 = 1;
                        while (cmdline[g_index3] == ' ' || cmdline[g_index3] == '\t') {
                            g_index3++;
                        }
                        if (cmdline[g_index3] != '\n') {
                            sectflg[g_count] = 2;
                            hasaddr[g_count] = 1;
                        }
                    } else {
                        hasaddr[g_count] = 1;
                        sectflg[g_count] = 0;
                        sectf21[g_count] = 0;
                    }

                    /* Read the number, SEGMENT:ADDRESS or ADDRESS, in hexadecimal */
                    g_index2 = 0;
                    while (cmdline[g_index2] != '\n') {
                        if (cmdline[g_index2] == ':') {
                            hascolon = 1;
                        }
                        g_index2++;
                    }
                    g_index2 = 0;
                    g_count2 = 0;
                    switch (cmdline[0]) {
                    case '@':
                    case '-':
                        g_index2++;
                    }
                    if (hascolon == 1) {
                        while (cmdline[g_index2] != ':') {
                            g_byte = letter(cmdline[g_index2]);
                            if (g_byte < '0') {
                                asking = 1;
                            }
                            g_byte -= '0';
                            if (g_byte > 9 && g_byte < 0x11) {
                                asking = 1;
                            }
                            if (g_byte > 9) {
                                g_byte -= 7;
                            }
                            if (g_byte > 15) {
                                asking = 1;
                            }
                            /* Shift the number 4 bits */
                            for (g_count4 = 0; g_count4 != 4; g_count4++) {
                                itemp2 = 0;
                                for (g_count3 = 0; g_count3 != 2; g_count3++) {
                                    itemp = startseg[g_count][g_count3] & 0xFF;
                                    itemp = (itemp << 1) | itemp2;
                                    startseg[g_count][g_count3] = itemp & 0xFF;
                                    if ((itemp & 0x100) == 0x100) {
                                        itemp2 = 1;
                                    } else {
                                        itemp2 = 0;
                                    }
                                }
                            }
                            startseg[g_count][0] |= g_byte;
                            g_index2++;
                        }
                        g_index2++;
                    }
                    while (cmdline[g_index2] != '\n' && cmdline[g_index2] != 'h' &&
                           cmdline[g_index2] != 'H') {
                        g_byte = letter(cmdline[g_index2]);
                        if (g_byte < '0') {
                            asking = 1;
                        }
                        g_byte -= '0';
                        if (g_byte > 9 && g_byte < 0x11) {
                            asking = 1;
                        }
                        if (g_byte > 9) {
                            g_byte -= 7;
                        }
                        if (g_byte > 15) {
                            asking = 1;
                        }
                        /* Shift the number 4 bits */
                        for (g_count4 = 0; g_count4 != 4; g_count4++) {
                            itemp2 = 0;
                            for (g_count3 = 0; g_count3 != 10; g_count3++) {
                                itemp = startadr[g_count][g_count3] & 0xFF;
                                itemp = (itemp << 1) | itemp2;
                                startadr[g_count][g_count3] = itemp & 0xFF;
                                if ((itemp & 0x100) == 0x100) {
                                    itemp2 = 1;
                                } else {
                                    itemp2 = 0;
                                }
                            }
                        }
                        startadr[g_count][0] |= g_byte;
                        g_index2++;
                        g_count2++;
                    }
                    nullfn1();
                    if (asking == 1) {
                        printf("        Illegal Address\n");
                        if (fromargs == 1) {
                            goto fail;
                        }
                        if (fromfile == 1) {
                            goto fail;
                        }
                    }
                }
            }
        }

        /* The code follows the sections */
        ltemp = lseek(curfd, 0L, 1);
        codepos[filenum] = ltemp;
        if (curfd != -1) {
            if (nfiles > MAXOPEN) {
                close(curfd);
            } else {
                filefd[filenum] = curfd;
            }
            ltemp = sectcnt[filenum] * SECTSIZE;
            g_ptr = alloc(ltemp);
            if (memerr == 1) {
                goto nomem;
            }
            sectlist[filenum] = g_ptr;
            newsect = g_ptr;
            for (g_index = 0; g_index != sectcnt[filenum]; g_index++) {
                mksect(g_index);
            }
            nfiles++;
            filenum++;
            if (filenum == MAXFILES) {
                /* clang-format off */
                printf("\nMaximum Number of Input Files (%d) Exceeded.  Link Terminated.\n\n", MAXFILES);
                /* clang-format on */
                goto fail;
            }
        }
    }
    if (nfiles > MAXOPEN) {
        for (g_count = 0; g_count != MAXOPEN; g_count++) {
            close(filefd[g_count]);
        }
    }

    /* Output file and libraries */
    if (fromargs == 0 && quiet == 0) {
        if (hostvms != 0) {
            printf("\n");
        }
        printf("\nOutput  Filename : ");
    }
    if (fromargs == 1) {
        if (argp != 0 && argp[0] == '-' && (argp[1] & 0xDF) == 'O') {
            argp += 2;
            g_index4 = 0;
            while (*argp != 0) {
                outname[g_index4] = *argp;
                argp++;
                g_index4++;
            }
            outname[g_index4] = '\n';
            outname[g_index4 + 1] = 0;
            argp = *argvec;
            argvec++;
        } else {
            outname[0] = '\n';
            outname[1] = 0;
        }
    } else {
        readline(outname);
    }
    if (outname[NAMELEN] != 0) {
        printf("\nOutput Filename Exceeds Maximum Number of Characters : %d\n", NAMELEN - 1);
        goto fail;
    }
    if (fromargs == 0 && quiet == 0) {
        printf("\n");
    }
    g_count = asklibs();
    if (g_count == 0) {
        goto fail;
    }
    if (fromargs == 0 && quiet == 0) {
        printf("\n");
    }

    /* Options from the source, then from the user */
    upcase(linkopts);
    g_ptr = linkopts;
    skipws(g_ptr);
    while (*g_ptr != 0) {
        switch (*g_ptr++) {
        case 'D':
            lstflags |= 4;
            optlist = 1;
            break;
        case 'S':
            optabbr = 0;
            optmic = 0;
            optext = 0;
            optzax = 0;
            optsym = 1;
            optlist = 1;
            break;
        case 'A':
            optabbr = 1;
            optmic = 0;
            optext = 0;
            optzax = 0;
            optsym = 1;
            optlist = 1;
            break;
        case 'M':
            optabbr = 0;
            optmic = 1;
            optext = 0;
            optzax = 0;
            optsym = 1;
            optlist = 1;
            break;
        case 'N':
            optabbr = 0;
            optmic = 0;
            optext = 1;
            optzax = 0;
            optsym = 1;
            optlist = 1;
            break;
        case 'Z':
            optabbr = 0;
            optmic = 0;
            optext = 0;
            optzax = 1;
            optsym = 1;
            optlist = 1;
            break;
        case 'X':
            outfmt = FMTEXE;
            break;
        case 'H':
            outfmt = FMTHEX;
            break;
        case 'E':
            outfmt = FMTXHEX;
            break;
        case 'T':
            outfmt = FMTTEK;
            break;
        case '1':
            outfmt = FMTS19;
            break;
        case '2':
            outfmt = FMTS28;
            break;
        case '3':
            outfmt = FMTS37;
            break;
        case 'P':
            flag03bd = 1;
            break;
        default:
            printf("Unknown Linker Option : %c\n", *(g_ptr - 1));
            goto askopts;
        }
    }
askopts:
    differs = 1;
    while (differs == 1) {
        if (fromargs == 0 && quiet == 0) {
            if (hostvms != 0) {
                printf("\n");
            }
            printf("Options (D, P, S, A, M, N, Z, X, H, E, T, 1, 2, 3,  <CR> = Default) : ");
        }
        if (fromargs == 1) {
            if (argp != 0 && *argp == '-') {
                argp++;
                g_index4 = 0;
                while (*argp != 0) {
                    cmdline[g_index4] = *argp;
                    argp++;
                    g_index4++;
                }
                cmdline[g_index4] = '\n';
                cmdline[g_index4 + 1] = 0;
                argp = *argvec;
                argvec++;
            } else {
                cmdline[0] = '\n';
                cmdline[1] = 0;
            }
        } else {
            readline(cmdline);
        }
        if (fromargs == 0 && quiet == 0) {
            printf("\n\n");
        }
        upcase(cmdline);
        differs = 0;
        g_ptr = cmdline;
        skipws(g_ptr);
        while (*g_ptr != '\n') {
            switch (*g_ptr) {
            case 'D':
                lstflags |= 4;
                optlist = 1;
                break;
            case 'S':
                optabbr = 0;
                optmic = 0;
                optext = 0;
                optzax = 0;
                optsym = 1;
                optlist = 1;
                break;
            case 'A':
                optabbr = 1;
                optmic = 0;
                optext = 0;
                optzax = 0;
                optsym = 1;
                optlist = 1;
                break;
            case 'M':
                optabbr = 0;
                optmic = 1;
                optext = 0;
                optzax = 0;
                optsym = 1;
                optlist = 1;
                break;
            case 'N':
                optabbr = 0;
                optext = 1;
                optzax = 0;
                optsym = 1;
                optlist = 1;
                break;
            case 'Z':
                optabbr = 0;
                optmic = 0;
                optext = 0;
                optzax = 1;
                optsym = 1;
                optlist = 1;
                break;
            case 'X':
                outfmt = FMTEXE;
                break;
            case 'H':
                outfmt = FMTHEX;
                break;
            case 'E':
                outfmt = FMTXHEX;
                break;
            case 'T':
                outfmt = FMTTEK;
                break;
            case '1':
                outfmt = FMTS19;
                break;
            case '2':
                outfmt = FMTS28;
                break;
            case '3':
                outfmt = FMTS37;
                break;
            case 'P':
                flag03bd = 1;
                break;
            default:
                printf("Unknown Linker Option : %c\n", *g_ptr);
                if (fromargs == 1) {
                    goto fail;
                }
                if (fromfile == 1) {
                    goto fail;
                }
                differs = 1;
                g_ptr[1] = '\n';
            }
            g_ptr++;
            skipws(g_ptr);
            if (*g_ptr == ',') {
                g_ptr++;
                skipws(g_ptr);
            }
        }
    }

    switch (outfmt) {
    case FMTEXE:
        ext1 = 't';
        ext2 = 's';
        ext3 = 'k';
        outsdigs = segdigs;
        outsbyte = segbytes;
        outadigs = adrdigs;
        outabyte = addrlen;
        fmtname = fmtexe;
        break;
    case FMTHEX:
        ext1 = 'h';
        ext2 = 'e';
        ext3 = 'x';
        outsdigs = segdigs;
        outsbyte = segbytes;
        outadigs = 4;
        outabyte = 2;
        fmtname = fmthex;
        break;
    case FMTXHEX:
        ext1 = 'h';
        ext2 = 'e';
        ext3 = 'x';
        outsdigs = 4;
        outsbyte = 2;
        outadigs = 4;
        outabyte = 2;
        fmtname = fmtxhex;
        break;
    case FMTTEK:
        ext1 = 't';
        ext2 = 'e';
        ext3 = 'k';
        outsdigs = segdigs;
        outsbyte = segbytes;
        outadigs = 4;
        outabyte = 2;
        fmtname = fmttek;
        break;
    case FMTS19:
        ext1 = 's';
        ext2 = '1';
        ext3 = '9';
        outsdigs = segdigs;
        outsbyte = segbytes;
        outadigs = 4;
        outabyte = 2;
        fmtname = fmts19;
        break;
    case FMTS28:
        ext1 = 's';
        ext2 = '2';
        ext3 = '8';
        outsdigs = segdigs;
        outsbyte = segbytes;
        outadigs = 6;
        outabyte = 3;
        fmtname = fmts28;
        break;
    case FMTS37:
        ext1 = 's';
        ext2 = '3';
        ext3 = '7';
        outsdigs = segdigs;
        outsbyte = segbytes;
        outadigs = 8;
        outabyte = 4;
        fmtname = fmts37;
        break;
    }

    /* Without a name the output is named after the first input file */
    if (outname[0] == '\n') {
        for (g_count = 0; *(filename + g_count) != 0; g_count++) {
            if (hostvms != 0 && *(filename + g_count) == '[') {
                while (*(filename + g_count) != ']') {
                    outname[g_count] = *(filename + g_count);
                    g_count++;
                }
            }
            outname[g_count] = *(filename + g_count);
        }
        while (outname[g_count] != '.') {
            g_count--;
        }
        outname[g_count] = '\n';
    }
    extres = setext(outname, ext1, ext2, ext3);
    if (extres == 1) {
        goto fail;
    }
    outfd = creatraw(outname, 0777);
    if (outfd == -1) {
        printf("Can't Create Output File  -  Disk May Be Full\n");
        goto fail;
    } else {
        close(outfd);
        outfd = openraw(outname, 2);
    }

    /* Map file */
    if (lstflags & 4) {
        ltemp = OUTLEN;
        lstbuf = alloc(ltemp);
        if (memerr == 1) {
            goto nomem;
        }
        lstptr = lstbuf;
        lstend = lstbuf + OUTLEN - 1;
    }
    if (lstflags & 4) {
        g_count = 0;
        while (outname[g_count] != 0) {
            if (hostvms != 0 && outname[g_count] == '[') {
                while (outname[g_count] != ']') {
                    lstname[g_count] = outname[g_count];
                    g_count++;
                }
            }
            lstname[g_count] = outname[g_count];
            g_count++;
        }
        while (lstname[g_count] != '.') {
            g_count--;
        }
        lstname[g_count] = '\n';
        ext1 = 'm';
        ext2 = 'a';
        ext3 = 'p';
        wrerr = setext(lstname, ext1, ext2, ext3);
        if (wrerr == 1) {
            goto fail;
        }
        lstfd = creatraw(lstname, 0777);
        if (lstfd == -1) {
            printf("Can't Create Listing File  -  Disk May Be Full\n");
            goto fail;
        }
    }

    /* Symbol file */
    if (optsym == 1) {
        ltemp = DBGLEN;
        dbgbuf = alloc(ltemp);
        if (memerr == 1) {
            goto nomem;
        }
        dbgptr = dbgbuf;
        dbgend = dbgbuf + DBGLEN;
    }
    if (optsym == 1) {
        g_count = 0;
        while (outname[g_count] != 0) {
            if (hostvms != 0 && outname[g_count] == '[') {
                while (outname[g_count] != ']') {
                    dbgname[g_count] = outname[g_count];
                    g_count++;
                }
            }
            dbgname[g_count] = outname[g_count];
            g_count++;
        }
        while (dbgname[g_count] != '.') {
            g_count--;
        }
        dbgname[g_count] = '\n';
        ext1 = 's';
        ext2 = 'y';
        ext3 = 'm';
        wrerr = setext(dbgname, ext1, ext2, ext3);
        if (wrerr == 1) {
            goto fail;
        }
        dbgfd = creatraw(dbgname, 0777);
        if (dbgfd == -1) {
            printf("Can't Create Symbol File  -  Disk May Be Full\n");
            goto fail;
        }
    }

    /* Global symbols of all files */
    for (filenum = 0; filenum != nfiles; filenum++) {
        if (nfiles > MAXOPEN) {
            curfd = openraw(filename + filenum * NAMELEN, 0);
        } else {
            curfd = filefd[filenum];
        }
        g_count = rdglobs(curfd, filenum);
        if (g_count == 0) {
            goto fail;
        }
        if (nfiles > MAXOPEN) {
            close(curfd);
        }
    }

    /* Modules from the libraries. They are added to the end of the files */
    if (nlibs != 0) {
        for (filenum = 0; filenum != nfiles; filenum++) {
            g_count = rdexts(filenum);
            if (g_count == 0) {
                goto fail;
            }
            if (extpos[filenum] == 0) {
                if (nfiles > MAXOPEN) {
                    close(infd);
                } else {
                    filefd[filenum] = infd;
                }
            } else {
                close(infd);
            }
            g_count = needmods(filenum);
            if (g_count == 0) {
                goto fail;
            }
        }
    }

    /* Buffers */
    ltemp = 0x200;
    codebuf = alloc(ltemp);
    if (memerr == 1) {
        goto nomem;
    }
    codeend = codebuf;
    ltemp = INLEN;
    inbuf = alloc(ltemp);
    if (memerr == 1) {
        goto nomem;
    }
    inend = inbuf + INLEN;
    if (outfmt == FMTHEX || outfmt == FMTXHEX || outfmt == FMTTEK || outfmt == FMTS19 ||
        outfmt == FMTS28 || outfmt == FMTS37) {
        ltemp = OUTLEN + 500;
        outbuf = alloc(ltemp);
        if (memerr == 1) {
            goto nomem;
        }
        outend = outbuf + OUTLEN;
        outptr = outbuf;
        hexcnt = 0;
        hexfull = 0;
        ltemp = 0x200;
        hexbuf = alloc(ltemp);
        if (memerr == 1) {
            goto nomem;
        }
        hexptr = hexbuf;
        for (g_count = 0; g_count != 2; g_count++) {
            hexseg[g_count] = 0;
            newseg[g_count] = 0;
        }
        for (g_count = 0; g_count != 10; g_count++) {
            hexaddr[g_count] = 0;
            newaddr[g_count] = 0;
        }
        hexcnt = 0;
    }
    if (outfmt == FMTHEX || outfmt == FMTXHEX || outfmt == FMTTEK || outfmt == FMTS19 ||
        outfmt == FMTS28 || outfmt == FMTS37) {
        ltemp = RECLEN + 10;
        recptr = alloc(ltemp);
        if (memerr == 1) {
            goto nomem;
        }
        recblk[0] = recptr;
        recleft = RECLEN;
        recnum = 0;
    }

    /* Addresses of the sections, then the code */
    g_count = setaddrs();
    if (g_count != 0) {
        goto fail;
    }
    cursec = 0;
    prevsec = 0;
    secfirst = 1;
    isfirst = 1;
    nstarted = 0;
    for (g_count = 0; g_count != sizeof(struct sym); g_count++) {
        nosym[g_count] = 0;
    }
    for (filenum = 0; filenum != nfiles; filenum++) {
        ishead = 0;
        lstreloc = 0;
        if (outfmt == FMTHEX || outfmt == FMTXHEX || outfmt == FMTTEK || outfmt == FMTS19 ||
            outfmt == FMTS28 || outfmt == FMTS37) {
            /* 1 and the name of the file */
            g_byte = 1;
            putrec(g_byte);
            g_count = 0;
            while (*(filename + filenum * NAMELEN + g_count) != 0 && g_count < SYMLEN) {
                putrec(*(filename + filenum * NAMELEN + g_count));
                g_count++;
            }
            putrec(0L);
            if (memerr == 1) {
                goto nomem;
            }
        }
        g_count = rdexts(filenum);
        if (g_count == 0) {
            goto fail;
        }
        ltemp = codepos[filenum];
        lseek(infd, ltemp, 0);
        inptr = inend;
        cursect = 0;
        secchg = 0;
        secnew = 0;
        inlast = 0;
        codedone = 0;
        mapsect = 0;
        atend = 0;
        while (codedone == 0) {
            wrerr = rdcode();
            if (wrerr != 0) {
                switch (ineof) {
                case 1:
                    goto badfile;
                case 2:
                    goto diskerr;
                case 3:
                    goto nomem;
                case 4:
                    goto quit;
                default:
                    goto badfile;
                }
            }
        }
        if (extpos[filenum] == 0) {
            if (nfiles > MAXOPEN) {
                close(infd);
            } else {
                filefd[filenum] = infd;
            }
        } else {
            close(infd);
        }
        if (lstreloc != 0) {
            close(relfd);
            if (quiet == 0) {
                for (g_count = 0; msgreloc[g_count] != 0; g_count++) {
                    *lineptr++ = msgreloc[g_count];
                }
                for (g_count = 0; relname[g_count] != 0; g_count++) {
                    *lineptr++ = relname[g_count];
                }
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                lineptr = linebuf;
            }
        }
    }

    /* The code left in the buffers */
    g_ptr = codebuf;
    while (g_ptr != codeend) {
        outcode(*g_ptr);
        if (outerr != 0) {
            goto diskerr;
        }
        g_ptr++;
    }
    outflush();
    if (outerr != 0) {
        goto diskerr;
    }
    outclose();
    if (outerr != 0) {
        goto diskerr;
    }
    close(outfd);
    if (outfmt == FMTHEX || outfmt == FMTXHEX || outfmt == FMTTEK || outfmt == FMTS19 ||
        outfmt == FMTS28 || outfmt == FMTS37) {
        g_byte = 0x7F;
        putrec(g_byte);
        if (memerr == 1) {
            goto nomem;
        }
    }

    /* Symbols */
    if (optlist == 1) {
        symlist();
        if (wrerr == 1) {
            goto fail;
        }
        *lineptr++ = '\f';
    }
    if (quiet != 0 || flag03bd == 0) {
        lstflags &= 0xFE;
    }
    if (outfmt == FMTEXE) {
        mapexe();
    }
    if (outfmt == FMTHEX || outfmt == FMTTEK || outfmt == FMTS19 || outfmt == FMTS28 ||
        outfmt == FMTS37) {
        maphex();
    }
    if (outfmt == FMTXHEX) {
        mapxhex();
    }
    if (memerr == 1) {
        goto nomem;
    }
    if (wrerr == 1) {
        goto fail;
    }
    if (quiet == 0) {
        lstflags |= 1;
    }

    /* Summary */
    if (nosymtab != 0) {
        *lineptr++ = '\n';
    }
    for (g_count = 0; g_count != 18; g_count++) {
        *lineptr++ = ' ';
    }
    for (g_count = 0; msgout[g_count] != 0; g_count++) {
        *lineptr++ = msgout[g_count];
    }
    for (g_count = 0; outname[g_count] != 0; g_count++) {
        *lineptr++ = outname[g_count];
    }
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
    for (g_count = 0; g_count != 18; g_count++) {
        *lineptr++ = ' ';
    }
    for (g_count = 0; msglist[g_count] != 0; g_count++) {
        *lineptr++ = msglist[g_count];
    }
    if (lstname[0] == 0) {
        for (g_count = 0; msgnone[g_count] != 0; g_count++) {
            *lineptr++ = msgnone[g_count];
        }
    } else {
        for (g_count = 0; lstname[g_count] != 0; g_count++) {
            *lineptr++ = lstname[g_count];
        }
    }
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
    for (g_count = 0; g_count != 18; g_count++) {
        *lineptr++ = ' ';
    }
    for (g_count = 0; msgsymf[g_count] != 0; g_count++) {
        *lineptr++ = msgsymf[g_count];
    }
    if (dbgname[0] == 0) {
        for (g_count = 0; msgnone[g_count] != 0; g_count++) {
            *lineptr++ = msgnone[g_count];
        }
    } else {
        for (g_count = 0; dbgname[g_count] != 0; g_count++) {
            *lineptr++ = dbgname[g_count];
        }
        *lineptr++ = '\n';
        for (g_count = 0; g_count != 32; g_count++) {
            *lineptr++ = ' ';
        }
        for (g_count = 0; msgform[g_count] != 0; g_count++) {
            *lineptr++ = msgform[g_count];
        }
        if (optmic != 0) {
            for (g_count = 0; symmic[g_count] != 0; g_count++) {
                *lineptr++ = symmic[g_count];
            }
        } else if (optext != 0) {
            for (g_count = 0; symxmic[g_count] != 0; g_count++) {
                *lineptr++ = symxmic[g_count];
            }
        } else if (optzax != 0) {
            for (g_count = 0; symzax[g_count] != 0; g_count++) {
                *lineptr++ = symzax[g_count];
            }
        } else if (optabbr != 0) {
            for (g_count = 0; symabbr[g_count] != 0; g_count++) {
                *lineptr++ = symabbr[g_count];
            }
        } else if (optsym != 0) {
            for (g_count = 0; sym2500[g_count] != 0; g_count++) {
                *lineptr++ = sym2500[g_count];
            }
        } else {
            for (g_count = 0; msgnone[g_count] != 0; g_count++) {
                *lineptr++ = msgnone[g_count];
            }
        }
    }
    *lineptr++ = '\n';
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
    for (g_count = 0; msgerrs[g_count] != 0; g_count++) {
        *lineptr++ = msgerrs[g_count];
    }
    sprintf(lineptr, "%d", nerrors);
    while (*lineptr != 0) {
        lineptr++;
    }
    switch (outfmt) {
    case FMTEXE:
    case FMTHEX:
        for (g_count = 0; g_count != 7; g_count++) {
            *lineptr++ = ' ';
        }
        break;
    case FMTS19:
    case FMTS28:
    case FMTS37:
    case FMTTEK:
        for (g_count = 0; g_count != 4; g_count++) {
            *lineptr++ = ' ';
        }
        break;
    }
    for (g_count = 0; msgofmt[g_count] != 0; g_count++) {
        *lineptr++ = msgofmt[g_count];
    }
    while (*fmtname != 0) {
        *lineptr++ = *fmtname++;
    }
    *lineptr++ = '\n';
    *lineptr++ = '\n';
    *lineptr++ = '\f';
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);

    /* Write what is left in the buffers */
    if (lstflags & 4) {
        if (lstptr != lstbuf) {
            g_count = lstptr - lstbuf;
            g_index = write(lstfd, lstbuf, g_count);
            if (g_index != g_count) {
                printf("\nError Writing Disk Listing File  -  Disk May Be Full\n\n");
                goto fail;
            }
        }
        close(lstfd);
    }
    if (optsym == 1) {
        if (dbgptr != dbgbuf) {
            g_count = dbgptr - dbgbuf;
            g_index = write(dbgfd, dbgbuf, g_count);
            if (g_index != g_count) {
                printf("\nError Writing Debug File  -  Disk May Be Full\n\n");
                goto fail;
            }
        }
        close(dbgfd);
    }
    goto done;

fail:
    nerrors = 1;
    goto done;

diskerr:
    if (outerr == 2) {
        goto nomem;
    }
    if (outerr == 3) {
        nerrors = 1;
        goto done;
    }
    printf("\nError Writing Linker Output File  -  Disk May Be Full\n\n");
    nerrors = 1;

nomem:
    printf("\nNot Enough Memory\n\n");
    nerrors = 1;
    goto done;

badfile:
    printf("\nBad Object File : %s\n\n", filename + filenum * NAMELEN);
    nerrors = 1;
    goto done;

quit:
    nerrors = 1;

done:
    if (MEMUSE) {
        /* Only the texts of this block are left in the target, so its code is a reconstruction */
        cmdfp = fopen("memory.use", "w");
        if (cmdfp == NULL) {
            printf("Can't Create File 'memory_usage'\n");
        } else {
            for (g_count = 0; g_count != NBUCKETS; g_count++) {
                fprintf(
                    cmdfp,
                    "Table Index = %5u, Buffers Allocated = %5u, Symbols in Last Buffer = %5u\n",
                    g_count, hashtab[g_count].nblk, hashtab[g_count].last);
            }
            fclose(cmdfp);
        }
    }
    nerrors |= wrerr;
    setlong();
}
