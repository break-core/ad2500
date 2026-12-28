/*
 * Command line, symbol listing and small text helpers.
 *
 * Module at 04D1:0007 (linear 04D17) in the target. Its DATA starts at
 * DGROUP:15CC with the options of the assembler.
 */

#include "globals.h"
#include "evalvars.h"
#include "utilvars.h"
#include "outvars.h"
#include "filevars.h"

extern char *alloc();
extern int always1();
extern close();
extern int creatraw();
extern long lseek();
extern lstflush();
extern lsthead();
extern lstline();
extern int nullfn2();
extern objcode();
extern int openraw();
extern printf();
extern readline();
extern int setext();
extern sprintf();

extern argdir();
extern askdir();
extern char hexchar();
extern int hexdig();
extern char letter();
extern int nextref();
extern int nextsym();
extern int oldquote();
extern puthex();
extern putoct16();
extern upcase();

/*
 * Options and settings. Those named by address have no known meaning, and most
 * of them are never used by the 68000 assembler.
 */
char opt15cc = 0;
char opt15cd = 0;
char opt15ce = 0;
char flag15cf = 0;
char opt15d0 = 0;
char opt15d1 = 0;
char opt15d2 = 0;
char opt15d3 = 0;
char opt15d4 = 0;
char opt15d5 = 0;
char opt15d6 = 0;
char opt15d7 = 0;
char opt15d8 = 0;
char opt15d9 = 0;
char opt15da = 0;
char opt15db = 0;
char opt15dc = 0;
char opt15dd = 0;
char opt15de = 0;
char opt15df = 0;
char opt15e0 = 0;
char opt15e1 = 0;
char opt15e2 = 0;
char opt15e3 = 0;
char opt15e4 = 0;
char opt15e5 = 0;
char opt15e6 = 0;
char opt15e7 = 0;
char opt15e8 = 0;
char opt15e9 = 0;
char opt15ea = 0;
char opt15eb = 0;
char opt15ec = 0;
char hostbig = 0; /* The host stores floats as big-endian IEEE */
char hostdos = 0; /* The host is MS-DOS */
char hostvms = 0; /* The host is VMS */
char hostmbf2 = 0;
char hostle = 0;   /* The host stores floats as little-endian IEEE */
char haslsdir = 0; /* The command line has a folder for the disk listing */
char opt15f3 = 0;
char opt15f4 = 0;
char quiet = 0; /* Don't show the banner and the command keys */
char flag15f6 = 0;
char lstopnd = 0; /* The disk listing file is open */
char topmarg = 0; /* Blank lines above the page header */
char opt15f9 = 0;
char opt15fa = 0;
char flag15fb = 0;
char flag15fc = 0;
char flag15fd = 0;
char opt15fe = 0;
char formfeed = 0; /* Start the next page with a form feed */
char lstreloc = 0; /* The listing is relocated by the linker */
char macline = 0;  /* The line is a macro call or end */
char flag1602 = 0;
char flag1603 = 0;
char flag1604 = 0;
char symsout = 0; /* Write all symbols to the object file */
char flag1606 = 0;
char flag1607 = 0;
char flag1608 = 0;
char highbit = 0;
char lasthigh = 0;
char optbyte = 0;
char optflag = 0;
char flag160d = 0;
char ismodule = 0; /* The source has modules */
char fromcmd = 0;  /* The file names came from the command line */
char nolstopt = 0; /* The command line has no listing option */
char flag1611 = 0;
char namflag = 0;
char flag1613 = 0;
char fewparms = 0; /* Missing macro arguments are allowed */
char keepf30 = 0;
char flag1616 = 0;
char flag1617 = 1;
char chk32 = 1;       /* Check the range of 32-bit values */
char fillchar = 0xFF; /* Set by FILLCHAR */
char recsize = 0x10;  /* Set by RECSIZE */
char objfmt = 1;      /* Object format */
char flag161c = 0;

/* Memory blocks, errors of all modules, symbols written for the linker */
int nblocks = 0;
int modnerr = 0;
int cnt1622 = 0;

long hdrpos = 0;   /* Start of the module in the object file */
long exitcode = 0; /* Exit code of the program */

/* Page size of the listing */
unsigned lstwidth = 132;
unsigned pagelen = 62;

/* Texts */
/* clang-format off */
char msgunk[] = "Unknown Command Line Option : ";
char msgill[] = "Illegal Command Line Option : ";
char msgdest[] = "Illegal Listing Destination\n";
char msgnoin[] = "No Input Filename\n";
char fmtopt[] = "%s%c\n";
char msgbadin[] = "Illegal Input Filename\n";
char msgnofil[] = "Can't Find File : %s \n";
char msgnobj1[] = "Can't Create Object File \n";
char msgbadob[] = "Illegal Object Filename\n";
char msgsame1[] = "Input and Output Filenames are Indentical\n";
char msgnobj2[] = "Can't Create Object File\n";
char fmtstr[] = "%s";
char askxref[] = "Generate Cross Reference ? (Y/N  <CR> = No) : ";
char msgbadre[] = "Illegal Response\n\n";
char newline[] = "\n";
char newline2[] = "\n\n";
char askin[] = "Input  Filename : ";
char askout[] = "Output Filename : ";
char msgsame2[] = "Input and Output Filename are the Same\n";
char fmtnum[] = "%5u";
char fmtchar[] = "%c";
/* clang-format on */

/*
 * Get the file names and the listing options from the command line, or ask for
 * them. Returns 0, 1 for a bad command line, 2 when a file can't be created
 * and 3 without memory.
 */
int getargs()
{
    int result;

    result = 0;
    if (argcnt != 1) {
        argvec++;
        argp = *argvec;
        if (*argp == '-' && (argp[1] & UPPER) == 'Q') {
            quiet = 1;
            argvec++;
        }
    }
    if (quiet == 0) {
        printf(banner);
    }
    memleft = 0;
    if (argcnt != 1) {
        fromcmd = 1;
        hadopt = 0;
        argp = *argvec++;
        if (argp == 0) {
            printf(msgnoin);
            result = 1;
            goto done;
        }

        /* Listing option in front of the names */
        if (*argp == '-') {
            hadopt = 1;
            argp++;
            itemp = *argp++ & UPPER;
            switch (itemp) {
            case 'N':
                lstmode = 1;
                lstflags = 0;
                break;
            case 'T':
                lstmode = 2;
                lstflags = 1;
                break;
            case 'P':
                g_count = always1();
                if (g_count == 0) {
                    printf(fmtopt, msgill, itemp);
                    lstflags = 1;
                    break;
                }
                lstflags = lstmode = 2;
                if (*argp != 0) {
                    itemp = *argp++ & UPPER;
                    if (itemp == 'X') {
                        xrefon = 1;
                    } else {
                        printf(fmtopt, msgunk, itemp);
                    }
                }
                break;
            case 'D':
                lstmode = 2;
                lstflags = 4;
                if (*argp != 0 && *argp != ',') {
                    itemp = *argp++ & UPPER;
                    if (itemp == 'X') {
                        xrefon = 1;
                    } else {
                        printf(fmtopt, msgunk, itemp);
                    }
                }
                argdir();
                break;
            case 'E':
                lstmode = 3;
                itemp = *argp++ & UPPER;
                switch (itemp) {
                case 'T':
                    lstflags = 1;
                    break;
                case 'P':
                    g_count = always1();
                    if (g_count == 0) {
                        printf(fmtopt, msgill, itemp);
                        lstflags = 1;
                    } else {
                        lstflags = 2;
                    }
                    break;
                case 'D':
                    lstflags = 4;
                    argdir();
                    break;
                default:
                    printf(fmtopt, msgunk, itemp);
                    lstflags = 1;
                    break;
                }
                break;
            case 'L':
                lstmode = 4;
                itemp = *argp++ & UPPER;
                switch (itemp) {
                case 'T':
                    lstflags = 1;
                    break;
                case 'P':
                    g_count = always1();
                    if (g_count == 0) {
                        printf(fmtopt, msgill, itemp);
                        lstflags = 1;
                    } else {
                        lstflags = 2;
                    }
                    itemp = *argp++ & UPPER;
                    if (itemp == 'X') {
                        xrefon = 1;
                    } else {
                        if (itemp != 0) {
                            printf(fmtopt, msgunk, itemp);
                        }
                    }
                    break;
                case 'D':
                    lstflags = 4;
                    if ((*argp & UPPER) == 'X') {
                        xrefon = 1;
                        argp++;
                    } else {
                        if (*argp != ',' && *argp != 0) {
                            printf(fmtopt, msgunk, itemp);
                        }
                        if (*argp != ',') {
                            argp++;
                        }
                    }
                    argdir();
                    break;
                default:
                    printf(fmtopt, msgunk, itemp);
                    lstflags = 1;
                    break;
                }
                break;
            default:
                printf(fmtopt, msgunk, itemp);
                lstflags = 1;
                break;
            }
            argp = *argvec++;
        }

        /* Source file */
        g_ptr = srcname;
        while (*argp != 0) {
            *g_ptr++ = *argp++;
        }
        *g_ptr = '\n';
        g_count = setext(srcname, 'a', 's', 'm');
        if (g_count != 0) {
            printf(msgbadin);
            result = 1;
            goto done;
        }
        if (hostvms == 0) {
            srcfd = openraw(srcname, 0);
        } else {
            srcfd = nullfn2(srcname, 0);
        }
        if (srcfd == -1) {
            printf(msgnofil, srcname);
            result = 1;
            goto done;
        }

        /* Object file, named after the source when it isn't given */
        argp = *argvec++;
        if (argp == 0 || *argp == '-') {
            g_count = 0;
            while (srcname[g_count] != 0) {
                if (hostvms != 0 && srcname[g_count] == '[') {
                    while (srcname[g_count] != ']') {
                        objfile[g_count] = srcname[g_count];
                        g_count++;
                    }
                }
                objfile[g_count] = srcname[g_count];
                g_count++;
            }
            objfile[g_count] = '\n';
            while (objfile[g_count] != dirsep && g_count != 0) {
                if (objfile[g_count] == '.') {
                    objfile[g_count] = '\n';
                    break;
                }
                g_count--;
            }
            g_count = setext(objfile, 'o', 'b', 'j');
            objfd = creatraw(objfile, 0777);
            if (g_count != 0 || objfd == -1) {
                printf(msgnobj1);
                result = 2;
                goto done;
            }
            close(objfd);
            objfd = openraw(objfile, 2);
        } else if (*argp != '-') {
            g_count = 0;
            while (*argp != 0) {
                objfile[g_count] = *argp;
                argp++;
                g_count++;
            }
            objfile[g_count] = '\n';
            g_count = setext(objfile, 'o', 'b', 'j');
            if (g_count != 0) {
                printf(msgbadob);
                result = 1;
                goto done;
            }
            g_count = differs = 0;
            while (srcname[g_count] != 0 && objfile[g_count] != 0) {
                if (srcname[g_count] != objfile[g_count]) {
                    differs = 1;
                }
                g_count++;
            }
            if (differs == 0) {
                printf(msgsame1);
                result = 1;
                goto done;
            }
            objfd = creatraw(objfile, 0777);
            if (objfd == -1) {
                printf(msgnobj2);
                result = 2;
                goto done;
            }
            close(objfd);
            objfd = openraw(objfile, 2);
            argp = *argvec++;
        }

        /* Listing option behind the names */
        if (argp == 0 || *argp != '-') {
            if (hadopt == 0) {
                lstmode = 3;
                nolstopt = lstflags = 1;
            }
        } else {
            argp++;
            itemp = *argp++ & UPPER;
            switch (itemp) {
            case 'N':
                lstmode = 1;
                lstflags = 0;
                break;
            case 'T':
                lstmode = 2;
                lstflags = 1;
                break;
            case 'P':
                g_count = always1();
                if (g_count == 0) {
                    printf(fmtopt, msgill, itemp);
                    lstflags = 1;
                    break;
                }
                lstflags = lstmode = 2;
                if (*argp != 0) {
                    itemp = *argp++ & UPPER;
                    if (itemp == 'X') {
                        xrefon = 1;
                    } else {
                        printf(fmtopt, msgunk, itemp);
                    }
                }
                break;
            case 'D':
                lstmode = 2;
                lstflags = 4;
                if (*argp != 0 && *argp != ',') {
                    itemp = *argp++ & UPPER;
                    if (itemp == 'X') {
                        xrefon = 1;
                    } else {
                        printf(fmtopt, msgunk, itemp);
                    }
                }
                argdir();
                break;
            case 'E':
                lstmode = 3;
                itemp = *argp++ & UPPER;
                switch (itemp) {
                case 'T':
                    lstflags = 1;
                    break;
                case 'P':
                    g_count = always1();
                    if (g_count == 0) {
                        printf(fmtopt, msgill, itemp);
                        lstflags = 1;
                    } else {
                        lstflags = 2;
                    }
                    break;
                case 'D':
                    lstflags = 4;
                    argdir();
                    break;
                default:
                    printf(fmtopt, msgunk, itemp);
                    lstflags = 1;
                    break;
                }
                break;
            case 'L':
                lstmode = 4;
                itemp = *argp++ & UPPER;
                switch (itemp) {
                case 'T':
                    lstflags = 1;
                    break;
                case 'P':
                    g_count = always1();
                    if (g_count == 0) {
                        printf(fmtopt, msgill, itemp);
                        lstflags = 1;
                    } else {
                        lstflags = 2;
                    }
                    itemp = *argp++ & UPPER;
                    if (itemp == 'X') {
                        xrefon = 1;
                    } else {
                        if (itemp != 0) {
                            printf(fmtopt, msgunk, itemp);
                        }
                    }
                    break;
                case 'D':
                    lstflags = 4;
                    if ((*argp & UPPER) == 'X') {
                        xrefon = 1;
                        argp++;
                    } else {
                        if (*argp != ',' && *argp != 0) {
                            printf(fmtopt, msgunk, itemp);
                        }
                        if (*argp != ',') {
                            argp++;
                        }
                    }
                    argdir();
                    break;
                default:
                    printf(fmtopt, msgunk, itemp);
                    lstflags = 1;
                    break;
                }
                break;
            default:
                printf(fmtopt, msgunk, itemp);
                lstflags = 1;
                break;
            }
            argp = *argvec++;
        }
    } else {
        /* No arguments, ask for everything */
        g_char2 = 0;
        while (g_char2 == 0) {
            printf(fmtstr, lstask);
            readline(cmdline);
            g_char2 = 1;
            switch (letter(cmdline[0])) {
            case '\n':
            case 'N':
                lstflags = 0;
                lstmode = 1;
                break;
            case 'T':
                lstflags = 1;
                lstmode = 2;
                break;
            case 'P':
                g_count = always1();
                if (g_count == 0) {
                    printf(fmtstr, msgdest);
                    g_char2 = 0;
                } else {
                    lstmode = lstflags = 2;
                }
                break;
            case 'D':
                lstflags = 4;
                askdir();
                lstmode = 2;
                break;
            case 'E':
                lstmode = 3;
                g_char = 0;
                while (g_char == 0) {
                    printf(fmtstr, errask);
                    readline(cmdline);
                    g_char = 1;
                    switch (letter(cmdline[0])) {
                    case '\n':
                    case 'T':
                        lstflags = 1;
                        break;
                    case 'P':
                        g_count = always1();
                        if (g_count == 0) {
                            printf(fmtstr, msgdest);
                            g_char2 = 0;
                        } else {
                            lstflags = 2;
                        }
                        break;
                    case 'D':
                        lstflags = 4;
                        askdir();
                        break;
                    default:
                        printf(fmtstr, msgdest);
                        g_char = 0;
                        break;
                    }
                }
                break;
            case 'L':
                lstmode = 4;
                g_char = 0;
                while (g_char == 0) {
                    printf(fmtstr, onoffask);
                    readline(cmdline);
                    g_char = 1;
                    switch (letter(cmdline[0])) {
                    case '\n':
                    case 'T':
                        lstflags = 1;
                        break;
                    case 'P':
                        g_count = always1();
                        if (g_count == 0) {
                            printf(fmtstr, msgdest);
                            g_char2 = 0;
                        } else {
                            lstflags = 2;
                        }
                        break;
                    case 'D':
                        lstflags = 4;
                        askdir();
                        break;
                    default:
                        printf(fmtstr, msgdest);
                        g_char2 = 0;
                        break;
                    }
                }
                break;
            default:
                printf(fmtstr, msgdest);
                g_char2 = 0;
                break;
            }
        }
        if ((lstmode == 2 || lstmode == 4) && (lstflags == 4 || lstflags == 2)) {
            g_char = 0;
            while (g_char == 0) {
                printf(askxref);
                readline(cmdline);
                upcase(cmdline);
                g_char = cmdline[0];
                switch (g_char & 0xFF) {
                case 'Y':
                    xrefon = 1;
                    break;
                case 'N':
                case '\n':
                    xrefon = 0;
                    break;
                default:
                    printf(msgbadre);
                    g_char = 0;
                    break;
                }
            }
        }
        srcfd = -1;
        asknames = 1;
        while (srcfd == -1) {
            if (hostvms == 0) {
                printf(newline);
            } else {
                printf(newline2);
            }
            printf(askin);
            if (asknames == 1) {
                srcbuf = alloc(g_long = 10);
                if (memerr == 1) {
                    result = 3;
                    goto done;
                }
                asknames = 0;
            }
            readline(srcname);
            g_count = setext(srcname, 'a', 's', 'm');
            if (g_count != 0) {
                continue;
            }
            printf(askout);
            readline(objfile);
            if (objfile[0] == '\n') {
                g_count = 0;
                while (srcname[g_count] != 0) {
                    if (hostvms != 0 && srcname[g_count] == '[') {
                        while (srcname[g_count] != ']') {
                            objfile[g_count] = srcname[g_count];
                            g_count++;
                        }
                    }
                    objfile[g_count] = srcname[g_count];
                    g_count++;
                }
                objfile[g_count] = '\n';
                while (objfile[g_count] != dirsep && g_count != 0) {
                    if (objfile[g_count] == '.') {
                        objfile[g_count] = '\n';
                        break;
                    }
                    g_count--;
                }
            }
            g_count = setext(objfile, 'o', 'b', 'j');
            if (g_count != 0) {
                continue;
            }
            if (hostvms == 0) {
                srcfd = openraw(srcname, 0);
            } else {
                srcfd = nullfn2(srcname, 0);
            }
            if (srcfd == -1) {
                printf(msgnofil, srcname);
                continue;
            }
            opfound = 1;
            g_count = 0;
            /* The index is missing in the second test, so it is always true */
            while (srcname[g_count] != 0 && objfile != 0) {
                if (srcname[g_count] != objfile[g_count]) {
                    opfound = 0;
                }
                g_count++;
            }
            if (opfound == 1) {
                printf(msgsame2);
                srcfd = -1;
                continue;
            }
            objfd = creatraw(objfile, 0777);
            if (objfd == -1) {
                printf(msgnobj2);
                result = 2;
                goto done;
            }
            close(objfd);
            objfd = openraw(objfile, 2);
        }
    }
    if (hostvms != 0) {
        printf(newline);
    }
done:
    return result;
}

/* List the symbols with their cross reference and write them for the linker */
symlist()
{
    if (objfmt != 1) {
        symsout = 0;
    }
    if (xrefon != 0 || symsout != 0 || (xrefon != 0 && lstreloc != 0)) {
        if (xrefon == 1) {
            lstflags = lstfcond;
            g_count = 0;
            while (xrefhead[g_count] != 0) {
                subttl[g_count] = xrefhead[g_count];
                g_count++;
            }
            title[0] = '\n';
            lstlines = pagelen + 1;
            xrefptr[3] = 0xFF;
        }
        g_ptr = hashtab['$'].blk[0];
        g_ptr[SYMF30] = g_ptr[SYMF30] | LISTED;
        if (symsout != 0 || lstreloc != 0) {
            sympos = lseek(objfd, 0L, 1);
        } else {
            sympos = 0;
        }
        while (nextsym() == 1) {
            lsthead();
            if ((kbstop & 0xFF) == 0xFF) {
                goto done;
            }
            if (symsout == 1 && (cursym[SYMF2D] & 2) == 0 && (cursym[SYMF2D] & 0x20) == 0) {
                /* Record 7, the length of the name goes into the second byte */
                *codeptr++ = 7;
                codeptr++;
                g_count = 0;
                while (cursym[g_count] != 0) {
                    *codeptr++ = cursym[g_count];
                    g_count++;
                }
                codebuf[1] = g_count;
                *codeptr++ = cursym[SYMF2D];
                *codeptr++ = cursym[SYMF2E];
                *codeptr++ = cursym[SYMF2F];
                *codeptr++ = 0;
                *codeptr++ = cursym[SYMF31];
                *codeptr++ = 0;
                *codeptr++ = cursym[SYMSECT];
                switch (flag3266) {
                case 7:
                case 8:
                case 9:
                    *codeptr++ = cursym[SYMSEG];
                    *codeptr++ = cursym[SYMSEG + 1];
                    *codeptr++ = cursym[SYMVAL];
                    *codeptr++ = cursym[SYMVAL + 1];
                    break;
                case 0x21:
                case 0x18:
                case 0x1B:
                case 2:
                    *codeptr++ = cursym[SYMSEG];
                    *codeptr++ = cursym[SYMVAL];
                    *codeptr++ = cursym[SYMVAL + 1];
                    break;
                case 3:
                case 10:
                case 0x10:
                case 0x13:
                    *codeptr++ = cursym[SYMVAL];
                    *codeptr++ = cursym[SYMVAL + 1];
                    *codeptr++ = cursym[SYMVAL + 2];
                    *codeptr++ = cursym[SYMVAL + 3];
                    break;
                case 0x1C:
                    *codeptr++ = cursym[SYMSEG];
                    *codeptr++ = cursym[SYMSEG + 1];
                    *codeptr++ = cursym[SYMVAL];
                    *codeptr++ = cursym[SYMVAL + 1];
                    *codeptr++ = cursym[SYMVAL + 2];
                    *codeptr++ = cursym[SYMVAL + 3];
                    break;
                default:
                    *codeptr++ = cursym[SYMVAL];
                    *codeptr++ = cursym[SYMVAL + 1];
                    break;
                }
                objcode();
                codeptr = codebuf;
            }
            if (xrefon == 1) {
                /* Line that defines the symbol */
                itemp = cursym[SYMLINE + 1];
                itemp &= 0xFF;
                itemp2 = cursym[SYMLINE];
                itemp2 &= 0xFF;
                itemp = (itemp << 8) | itemp2;
                if (itemp == 0) {
                    *hdrptr++ = ' ';
                    *hdrptr++ = ' ';
                    *hdrptr++ = 'P';
                    *hdrptr++ = 'r';
                    *hdrptr++ = 'e';
                } else {
                    sprintf(hdrptr, fmtnum, itemp);
                    while (*hdrptr != 0) {
                        hdrptr++;
                    }
                }
                for (g_count = 0; g_count != 4; g_count++) {
                    *hdrptr++ = ' ';
                }

                /* Name, with = behind a symbol that isn't a label */
                for (g_count = 0; g_count != SYMLEN && cursym[g_count] != 0; g_count++) {
                    *hdrptr++ = cursym[g_count];
                }
                while (g_count != SYMLEN) {
                    *hdrptr++ = ' ';
                    g_count++;
                }
                if ((cursym[SYMF2D] & 4) || (cursym[SYMF2D] & 8)) {
                    *hdrptr++ = '=';
                } else {
                    *hdrptr++ = ' ';
                }
                if (lstreloc != 0) {
                    *hdrptr = 0;
                    lstline(hdrbuf);
                    hdrptr = hdrbuf;
                    lstflush();
                    lstpos = lseek(lstfd, 0L, 1);
                }
                if (cursym[SYMF2D] & 2) {
                    *hdrptr++ = ' ';
                    *hdrptr++ = ' ';
                    if (lstreloc != 0 && (cursym[SYMF2D] & 1)) {
                        lstpos += 2;
                        *codeptr++ = 0x10;
                        g_long = lstpos;
                        for (g_index = 0; g_index != 4; g_index++) {
                            *codeptr++ = g_long;
                            g_long >>= 8;
                        }
                        *codeptr++ = cursym[SYMSECT];
                        for (g_count = 0; g_count != SYMLEN; g_count++) {
                            *codeptr++ = cursym[g_count];
                        }
                        objcode();
                        codeptr = codebuf;
                    }
                    *hdrptr++ = 'E';
                    *hdrptr++ = 'x';
                    *hdrptr++ = 't';
                    *hdrptr++ = 'e';
                    *hdrptr++ = 'r';
                    *hdrptr++ = 'n';
                    *hdrptr++ = 'a';
                    *hdrptr++ = 'l';
                    *hdrptr++ = ' ';
                    if (flag3268 == 0) {
                        *hdrptr++ = ' ';
                    }
                } else {
                    *hdrptr++ = ' ';
                    if (lstreloc != 0 && (cursym[SYMF2D] & 1)) {
                        lstpos += 1;
                        *codeptr++ = 0x0E;
                        g_long = lstpos;
                        for (g_index = 0; g_index != 4; g_index++) {
                            *codeptr++ = g_long;
                            g_long >>= 8;
                        }
                        *codeptr++ = cursym[SYMSECT];
                        for (g_count = 0; flag3269 != g_count; g_count++) {
                            *codeptr++ = *(cursym + SYMSEG + g_count);
                        }
                        for (g_count = 0; flag326b != g_count; g_count++) {
                            *codeptr++ = *(cursym + SYMVAL + g_count);
                        }
                        objcode();
                        codeptr = codebuf;
                    }
                    for (g_count = 0; flag3269 != g_count; g_count++) {
                        puthex(*(cursym + SYMSEG + (flag3269 - 1 - g_count)));
                    }
                    if (opt15ec == 0) {
                        if (flag3268 != 0) {
                            *hdrptr++ = ':';
                        } else {
                            *hdrptr++ = ' ';
                        }
                        for (g_count = 0; flag326b != g_count; g_count++) {
                            puthex(*(cursym + SYMVAL + (flag326b - 1 - g_count)));
                        }
                        for (g_count = 0; g_count != 9 - (flag3268 + flag326a); g_count++) {
                            *hdrptr++ = ' ';
                        }
                        if (flag3268 == 0) {
                            *hdrptr++ = ' ';
                        }
                    } else {
                        putoct16(cursym[SYMVAL + 1], cursym[SYMVAL]);
                        for (g_count = 0; g_count != 9 - (flag3268 + flag326a); g_count++) {
                            *hdrptr++ = ' ';
                        }
                    }
                }

                /* Lines that use the symbol */
                refid1 = cursym[SYMID];
                refid2 = cursym[SYMID + 1];
                reffirst = 1;
                refcol = 0;
                while (nextref() == 1) {
                    if (refcol == xrefcols) {
                        *hdrptr++ = '\n';
                        *hdrptr = 0;
                        lstline(hdrbuf);
                        hdrptr = hdrbuf;
                        lsthead();
                        if ((kbstop & 0xFF) == 0xFF) {
                            goto done;
                        }
                        for (g_count = 0; g_count != 53; g_count++) {
                            *hdrptr++ = ' ';
                        }
                        if (flag3268 == 0) {
                            *hdrptr++ = ' ';
                        }
                        refcol = 0;
                    }
                    refcol += 1;
                    for (g_count = 0; g_count != 2; g_count++) {
                        *hdrptr++ = ' ';
                    }
                    sprintf(hdrptr, fmtnum, refline);
                    while (*hdrptr != 0) {
                        hdrptr++;
                    }
                    reffirst = 0;
                }
                *hdrptr++ = '\n';
                *hdrptr = 0;
                lstline(hdrbuf);
                hdrptr = hdrbuf;
            }
        }
        if (xrefon == 1) {
            *hdrptr++ = '\n';
            *hdrptr = 0;
            lstline(hdrbuf);
            hdrptr = hdrbuf;
        }
    }
done:;
}

/*
 * Find the next reference to the symbol refid1 refid2 and take it out of the
 * list. An entry is the number of the symbol and the line. Returns 1 when there
 * is one.
 */
int nextref()
{
    opfound = 0;
    refend = 0;
    if (reffirst == 1) {
        xrefptr = xreflast = xrefbeg;
    }
    while (opfound == 0 && refend == 0) {
        if (reffirst == 1) {
            g_long2 = *(long *)xreflast;
            xreflast = xrefptr = (char *)g_long2;
            if (xrefptr == 0) {
                refend = 1;
            }
            xrefptr += 8;
        }
        reffirst = 1;
        if (refend == 0) {
            while (opfound == 0 && (xrefptr[3] & 0xFF) != 0xFF) {
                if (xrefptr[0] == refid1 && xrefptr[1] == refid2) {
                    opfound = 1;
                    itemp = xrefptr[3];
                    itemp &= 0xFF;
                    itemp2 = xrefptr[2];
                    itemp2 &= 0xFF;
                    refline = (itemp << 8) | itemp2;
                    xrefptr[0] = 0;
                    xrefptr[1] = 0;
                }
                xrefptr += 4;
            }
        }
    }
    return opfound;
}

/*
 * Find the first symbol in alphabetical order that wasn't listed yet. Upper and
 * lower case count as the same. Returns 1 and sets cursym when there is one.
 */
int nextsym()
{
    char c;
    char *best;
    char *sp;
    int left;
    int bucket;
    char name[SYMLEN];
    char *bestsym;

    best = bestsym = 0;
    for (bucket = 0; bucket != NBUCKETS; bucket++) {
        nblk = hashtab[bucket].nblk;
        left = 0;
        blkidx = -1;
        while (left == 0 && blkidx != nblk) {
            blkidx++;
            sp = hashtab[bucket].blk[blkidx];
            if (blkidx == nblk) {
                left = hashtab[bucket].last;
            } else {
                left = SYMPERBLK;
            }
            do {
                if ((sp[SYMF30] & LISTED) == 0) {
                    best = sp;
                    goto compare;
                }
                sp += sizeof(struct sym);
            } while ((left -= 1) != 0);
        }
    }
    goto found;

/* Compare it with the symbols that follow */
compare:
    bestsym = best;
    for (g_count = 0; g_count != SYMLEN; g_count++) {
        name[g_count] = letter(best[g_count]);
    }
    best = name;
    for (; bucket != NBUCKETS; bucket++) {
        nblk = hashtab[bucket].nblk;
        left = 0;
        blkidx = -1;
        while (left == 0 && blkidx != nblk) {
            blkidx++;
            sp = hashtab[bucket].blk[blkidx];
            if (blkidx == nblk) {
                left = hashtab[bucket].last;
            } else {
                left = SYMPERBLK;
            }
            do {
                if ((sp[SYMF30] & LISTED) == 0 && bestsym != sp) {
                    g_ptr = best;
                    g_ptr2 = sp;
                    lstcol = isbelow = isabove = 0;
                    while (isabove == 0 && isbelow == 0 && lstcol != SYMLEN) {
                        c = letter(*sp);
                        if (*best < c) {
                            isabove = 1;
                        } else if (*best > c) {
                            isbelow = 1;
                        } else {
                            best++;
                            sp++;
                        }
                        lstcol++;
                    }
                    best = g_ptr;
                    sp = g_ptr2;
                    if (isabove == 0) {
                        bestsym = best = sp;
                        for (g_count = 0; g_count != SYMLEN; g_count++) {
                            name[g_count] = letter(best[g_count]);
                        }
                        best = name;
                    }
                }
                sp += sizeof(struct sym);
            } while ((left -= 1) != 0);
        }
    }
    best = bestsym;

found:
    cursym = best;
    if (cursym == 0) {
        opfound = 0;
    } else {
        opfound = 1;
        cursym[SYMF30] = cursym[SYMF30] | LISTED;
    }
    return opfound;
}

/* Add n to the number in buf, which has len bytes with the low one first */
addval(buf, n, len)
char *buf;
long n;
int len;
{
    int i;
    long rest;
    int sum;
    int low;

    rest = n;
    for (i = 0; i != len && rest != 0; i++) {
        sum = *buf & 0xFF;
        low = (int)rest & 0xFF;
        sum += low;
        *buf++ = sum;
        rest >>= 8;
        if ((sum & 0x100) == 0x100) {
            rest += 1;
        }
    }
}

/* Change a line to upper case */
upcase(s)
char *s;
{
    while (*s != 0 && *s != '\n') {
        if (*s >= 'a' && *s <= 'z') {
            *s -= 0x20;
        }
        s++;
    }
}

/* Upper case of a character */
char letter(c)
char c;
{
    if (c >= 'a' && c <= 'z') {
        c -= 0x20;
    }
    return c;
}

/* Skip blanks and tabs in the source line */
skipws()
{
    while (*lineptr == ' ' || *lineptr == '\t') {
        lineptr++;
    }
}

/* Clear the value buffer */
clrval()
{
    int i;

    for (i = 0; i != VALSIZE; i++) {
        value[i] = 0;
    }
}

/* Add a byte to the listing line in hexadecimal */
puthex(c)
char c;
{
    int digit;
    int n;

    n = (c >> 4) & 15;
    digit = hexdig(n);
    *hdrptr++ = digit;
    n = c & 15;
    digit = hexdig(n);
    *hdrptr++ = digit;
}

/* Print a byte in hexadecimal */
prthex(c)
int c;
{
    int digit;
    int n;

    n = (c >> 4) & 15;
    digit = hexdig(n);
    printf(fmtchar, digit);
    n = c & 15;
    digit = hexdig(n);
    printf(fmtchar, digit);
}

int hexdig(n)
int n;
{
    if (n <= 9) {
        n += '0';
    } else {
        n += 'A' - 10;
    }
    return n;
}

/* Add a 16-bit value to the listing line in octal */
putoct16(high, low)
char high;
char low;
{
    *hdrptr++ = ((high >> 7) & 1) + '0';
    *hdrptr++ = ((high >> 4) & 7) + '0';
    *hdrptr++ = ((high >> 1) & 7) + '0';
    *hdrptr++ = ((((low >> 6) & 3) | (high << 2)) & 7) + '0';
    *hdrptr++ = ((low >> 3) & 7) + '0';
    *hdrptr++ = (low & 7) + '0';
}

/* Add a byte to the listing line in octal */
putoct8(c)
char c;
{
    *hdrptr++ = ((c >> 6) & 3) + '0';
    *hdrptr++ = ((c >> 3) & 7) + '0';
    *hdrptr++ = (c & 7) + '0';
}

/*
 * Delimiter tests, which give 0 for a character in quotes. Only endword is
 * still used. expr.c has newer versions of the others.
 */
int oldcomma(c)
char c;
{
    olddel = 0;
    if (c == ',') {
        olddel = oldquote(c);
    }
    return olddel;
}

int oldplus(c)
char c;
{
    olddel = 0;
    if (c == '+') {
        olddel = oldquote(c);
    }
    return olddel;
}

int oldminus(c)
char c;
{
    olddel = 0;
    if (c == '-') {
        olddel = oldquote(c);
    }
    return olddel;
}

int oldclose(c)
char c;
{
    olddel = 0;
    if (c == ')') {
        olddel = oldquote(c);
    }
    return olddel;
}

int oldopen(c)
char c;
{
    olddel = 0;
    if (c == '(') {
        olddel = oldquote(c);
    }
    return olddel;
}

int olddot(c)
char c;
{
    olddel = 0;
    if (c == '.') {
        olddel = oldquote(c);
    }
    return olddel;
}

int olddlm1(c)
char c;
{
    olddel = 0;
    if (c == ':') {
        olddel = oldquote(c);
    }
    if (c == ')') {
        olddel = oldquote(c);
    }
    if (c == '+') {
        olddel = oldquote(c);
    }
    if (c == '-') {
        olddel = oldquote(c);
    }
    if (c == ',') {
        olddel = oldquote(c);
    }
    if (c == ' ') {
        olddel = oldquote(c);
    }
    if (c == '\t') {
        olddel = oldquote(c);
    }
    if (c == ';') {
        olddel = oldquote(c);
    }
    if (c == '\n') {
        olddel = oldquote(c);
    }
    if (c == ']') {
        olddel = oldquote(c);
    }
    return olddel;
}

int olddlm2(c)
char c;
{
    olddel = 0;
    if (c == ')') {
        olddel = oldquote(c);
    }
    if (c == '+') {
        olddel = oldquote(c);
    }
    if (c == '-') {
        olddel = oldquote(c);
    }
    if (c == ',') {
        olddel = oldquote(c);
    }
    if (c == ' ') {
        olddel = oldquote(c);
    }
    if (c == '\t') {
        olddel = oldquote(c);
    }
    if (c == ';') {
        olddel = oldquote(c);
    }
    if (c == '\n') {
        olddel = oldquote(c);
    }
    if (c == ']') {
        olddel = oldquote(c);
    }
    return olddel;
}

int olddlm3(c)
char c;
{
    olddel = 0;
    if (c == ',') {
        olddel = oldquote(c);
    }
    if (c == ' ') {
        olddel = oldquote(c);
    }
    if (c == '\t') {
        olddel = oldquote(c);
    }
    if (c == ';') {
        olddel = oldquote(c);
    }
    if (c == '\n') {
        olddel = oldquote(c);
    }
    return olddel;
}

/* Returns 1 for a character that ends a word */
int endword(c)
char c;
{
    olddel = 0;
    if (c == ' ') {
        olddel = oldquote(c);
    }
    if (c == '\t') {
        olddel = oldquote(c);
    }
    if (c == ';') {
        olddel = oldquote(c);
    }
    if (c == '\n') {
        olddel = oldquote(c);
    }
    return olddel;
}

/* Returns 1 when the character c at the scan position is not inside quotes */
int oldquote(c)
char c;
{
    olddel = 1;
    if (*lineptr == c) {
        if (lineptr[1] == '"' && *(lineptr - 1) == '"') {
            olddel = 0;
        }
        if (lineptr[1] == '\'' && *(lineptr - 1) == '\'') {
            olddel = 0;
        }
    }
    if (*(lineptr - 1) == c) {
        if (*lineptr == '"' && *(lineptr - 2) == '"') {
            olddel = 0;
        }
        if (*lineptr == '\'' && *(lineptr - 2) == '\'') {
            olddel = 0;
        }
    }
    return olddel;
}

/* Print a 32-bit value in hexadecimal on a line of its own */
prtlong(n)
long n;
{
    char digit;
    char text[10];
    long rest;

    rest = n;
    digit = (rest >> 28) & 15;
    text[0] = hexchar(digit);
    digit = (rest >> 24) & 15;
    text[1] = hexchar(digit);
    digit = (rest >> 20) & 15;
    text[2] = hexchar(digit);
    digit = (rest >> 16) & 15;
    text[3] = hexchar(digit);
    digit = (rest >> 12) & 15;
    text[4] = hexchar(digit);
    digit = (rest >> 8) & 15;
    text[5] = hexchar(digit);
    digit = (rest >> 4) & 15;
    text[6] = hexchar(digit);
    digit = rest & 15;
    text[7] = hexchar(digit);
    text[8] = '\n';
    text[9] = 0;
    printf(fmtstr, text);
}

char hexchar(c)
char c;
{
    c += '0';
    if (c > '9') {
        c += 7;
    }
    return c;
}

/* Get the folder for the disk listing from an answer such as D,FOLDER */
askdir()
{
    g_count = 0;
    while (cmdline[g_count] != '\n' && cmdline[g_count] != ',') {
        g_count++;
    }
    if (cmdline[g_count] == ',') {
        g_index = 0;
        g_count++;
        while (cmdline[g_count] != ' ' && cmdline[g_count] != '\n') {
            lstdir[g_index] = cmdline[g_count];
            g_count++;
            g_index++;
            haslsdir = 1;
        }
    }
}

/* Get the folder for the disk listing from an option such as -D,FOLDER */
argdir()
{
    while (*argp != '\n' && *argp != ',' && *argp != 0) {
        argp++;
    }
    if (*argp == ',') {
        g_index = 0;
        argp++;
        while (*argp != ' ' && *argp != '\n' && *argp != 0) {
            lstdir[g_index] = *argp;
            argp++;
            g_index++;
            haslsdir = 1;
        }
    }
}
