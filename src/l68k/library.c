/*
 * Libraries, and the symbols and sections of object files.
 *
 * Module at 1729:0008 (linear 17298) in the target.
 */

#include "globals.h"
#include "sections.h"
#include "relvars.h"
#include "extvars.h"
#include "libvars.h"

extern char *alloc();
extern int close();
extern int findinc();
extern int lookup();
extern long lseek();
extern lstline();
extern int openraw();
extern printf();
extern int putfname();
extern int read();
extern int readline();
extern int setext();
extern char *strcpy();
extern int strncmp();

extern char hostvms;   /* 03BA, the host is VMS */
extern char incname[]; /* 305B, name found by findinc, also a read buffer */
extern int memerr;     /* 99D6, the last allocation failed */

char msgmult[] = "Multiple Defined Global Symbol : ";
char msgfound[] = "\nFound in Files '";
char msgand[] = "'  &  '";

/*
 * Get the names of the libraries from the command line, the command file or the
 * user, until an empty one. Returns 0 when one can't be found and there is no
 * user to ask again.
 */
int asklibs()
{
    int ok;
    int fd;
    int asked;

    ok = 1;
    libsdone = 0;
    asked = fd = 0;
    while (libsdone == 0) {
        asked++;
        if (fromargs == 0 && quiet == 0) {
            if (hostvms != 0 && asked == 1) {
                printf("\n");
            }
            printf("Library Filename : ");
        }
        if (fromargs == 1) {
            if (argp != 0 &&
                ((argp[0] == '-' && argp[1] == 'L') || (argp[0] == '-' && argp[1] == 'B'))) {
                argp += 2;
                g_index4 = 0;
                while (*argp != 0) {
                    cmdline[g_index4] = *argp;
                    argp++;
                    g_index4++;
                }
                cmdline[g_index4] = '\n';
                cmdline[g_index4 + 1] = 0;
                argp = *argvec++;
            } else {
                cmdline[0] = '\n';
                cmdline[1] = 0;
            }
        } else {
            readline(cmdline);
        }
        if (cmdline[0] == '\n') {
            libsdone = 1;
        }
        if (libsdone == 0) {
            g_count = setext(cmdline, 'l', 'i', 'b');
            if (g_count == 0) {
                fd = findinc(cmdline);
                if (fd == -1) {
                    printf("Can't Find File  : %s \n", cmdline);
                    if (fromargs == 1 || fromfile == 1) {
                        ok = 0;
                        break;
                    }
                } else {
                    for (g_index = 0; incname[g_index] != 0; g_index++) {
                        libname[libnum][g_index] = incname[g_index];
                    }
                    libname[libnum][g_index] = 0;
                    libnum++;
                    nlibs++;
                    if (libnum == MAXLIBS) {
                        libsdone = 1;
                    }
                }
            }
        }
    }
    return ok;
}

char msglobs[] = "\nError Reading Global Symbols in : %s\n";
char msgmem[] = "\nNot Enough Memory\n\n";

/*
 * Read the global symbols of file n and add them to the hash table. Reports a
 * symbol that is already there. Returns 0 on an error.
 */
int rdglobs(fd, n)
int fd;
int n;
{
    int ok;

    ok = 1;
    ltemp = globpos[n];
    lseek(fd, ltemp, 0);
    g_index = read(fd, &g_byte, 1);
    g_index2 = read(fd, &g_byte2, 1);
    if (g_index != 1 || g_index2 != 1) {
        printf(msglobs, filename + n * NAMELEN);
        ok = 0;
    } else {
        itemp = g_byte;
        itemp &= 0xFF;
        itemp2 = g_byte2;
        itemp2 &= 0xFF;
        nglobs = (itemp2 << 8) | itemp;
        for (g_index2 = 0; g_index2 != nglobs; g_index2++) {
            g_count2 = read(fd, cmdline, EXTSIZE);
            if (g_count2 != EXTSIZE) {
                printf(msglobs, filename + n * NAMELEN);
                ok = 0;
            } else {
                cmdline[SYMFILE2] = n & 0xFF;
                cmdline[SYMFILE2 + 1] = (n >> 8) & 0xFF;
                g_count2 = lookup(cmdline);
                if (g_count2 == 1) {
                    /* The original loses the high byte of the file number here */
                    itemp = cursym[SYMFILE2];
                    itemp2 = cursym[SYMFILE2 + 1];
                    g_count3 = ((itemp2 << 8) & 0xFF) | (itemp & 0xFF);
                    for (g_count2 = 0; msgmult[g_count2] != 0; g_count2++) {
                        *lineptr++ = msgmult[g_count2];
                    }
                    for (g_count2 = 0; g_count2 != SYMLEN && cmdline[g_count2] != 0; g_count2++) {
                        *lineptr++ = cmdline[g_count2];
                    }
                    for (g_count2 = 0; msgfound[g_count2] != 0; g_count2++) {
                        *lineptr++ = msgfound[g_count2];
                    }
                    putfname(g_count3);
                    for (g_count2 = 0; msgand[g_count2] != 0; g_count2++) {
                        *lineptr++ = msgand[g_count2];
                    }
                    putfname(n);
                    *lineptr++ = '\'';
                    *lineptr++ = '\n';
                    *lineptr++ = '\n';
                    *lineptr = 0;
                    lstline(linebuf);
                    nerrors++;
                }

                /* Add it to its bucket */
                g_ptr = cmdline;
                hash = g_ptr[0] + g_ptr[1] + g_ptr[3] + g_ptr[5] + g_ptr[7] + g_ptr[9];
                hash &= NBUCKETS - 1;
                newsym = hashtab[hash].next;
                if (hashtab[hash].last == SYMPERBLK ||
                    (hashtab[hash].last == 0 && hashtab[hash].nblk == -1)) {
                    ltemp = SYMPERBLK * sizeof(struct sym);
                    newsym = alloc(ltemp);
                    if (memerr == 1) {
                        printf(msgmem);
                        ok = 0;
                    } else {
                        hashtab[hash].nblk++;
                        if (hashtab[hash].nblk == 35) {
                            printf("Symbol Table Buffer Section Overflow\n\n");
                            nerrors++;
                            ok = 0;
                        } else {
                            g_index = hashtab[hash].nblk;
                            hashtab[hash].blk[g_index] = newsym;
                            hashtab[hash].last = 0;
                        }
                    }
                }
                if (ok != 0) {
                    hashtab[hash].next = newsym + 1;
                    hashtab[hash].last++;
                    text1 = newsym;
                    g_ptr[SYMFILE] = n;
                    for (g_count2 = 0; g_count2 != sizeof(struct sym); g_count2++) {
                        *text1++ = *g_ptr++;
                    }
                }
            }
        }
    }
    return ok;
}

/* Add the start of its section to the value of cursym, the first time it is used */
relsym()
{
    if ((cursym[SYMF2D] & 1) != 0 && (cursym[SYMF30] & SYMFINAL) == 0) {
        cursym[SYMF30] = cursym[SYMF30] | SYMFINAL;
        g_count3 = cursym[SYMFILE];
        g_count3 &= 0xFF;
        relsect = sectlist[g_count3];
        relno = cursym[SYMSECT] & 0xFF;
        relsect += relno * SECTSIZE;
        itemp = 0;
        carry = 0;
        for (g_index3 = 0; g_index3 != 10; g_index3++) {
            itemp = *(cursym + SYMVAL + g_index3) & 0xFF;
            itemp2 = *(relsect + LOAD + g_index3) & 0xFF;
            itemp += itemp2 + carry;
            *(cursym + SYMVAL + g_index3) = itemp;
            if ((itemp & 0x100) == 0x100) {
                carry = 1;
            } else {
                carry = 0;
            }
        }
        itemp = 0;
        carry = 0;
        for (g_index3 = 0; g_index3 != 2; g_index3++) {
            itemp = *(cursym + SYMSEG + g_index3) & 0xFF;
            itemp += (*(relsect + LOADSEG0 + g_index3) + carry) & 0xFF;
            *(cursym + SYMSEG + g_index3) = itemp;
            if ((itemp & 0x100) == 0x100) {
                carry = 1;
            } else {
                carry = 0;
            }
        }
    }
}

char msgopen[] = "Can't Open File : %s \n";
char msglib[] = "Error Reading Library : %s\n";

/*
 * Look for a symbol in the libraries and add the module that defines it to the
 * input files. Each library has a sorted list of its symbols, LIBENT bytes each.
 * Returns 0 on an error. symfound tells whether the symbol was there.
 */
int findmod(name)
char *name;
{
    int ok;
    int order;
    int high;
    int low;
    int middle;

    ok = 1;
    libnum = symfound = 0;
    for (; libnum != nlibs; libnum++) {
        libfd = openraw(libname[libnum], 0);
        if (libfd < 0) {
            ok = 0;
            printf(msgopen, libname[libnum]);
        } else {
            /* Position of the list, low byte first */
            ltemp = 0x3B;
            lseek(libfd, ltemp, 0);
            g_count = read(libfd, incname, 4);
            if (g_count != 4) {
                ok = 0;
                printf(msglib, libname[libnum]);
                break;
            }
            ltemp2 = 0;
            for (g_index = 0; g_index != 4; g_index++) {
                ltemp2 = ltemp = ltemp2 << 8;
                g_index4 = 3 - g_index;
                ltemp2 |= incname[g_index4] & 0xFF;
            }
            ltemp = lseek(libfd, ltemp2, 0);
            g_index = read(libfd, &g_byte, 1);
            g_index2 = read(libfd, &g_byte2, 1);
            if (g_index != 1 || g_index2 != 1) {
                ok = 0;
                printf(msglib, libname[libnum]);
                break;
            }
            itemp = g_byte;
            itemp &= 0xFF;
            itemp2 = g_byte2;
            itemp2 &= 0xFF;

            /* Binary search */
            high = (itemp2 << 8) | itemp;
            low = 1;
            ltemp2 = lseek(libfd, 0L, 1);
            while (low <= high) {
                middle = (low + high) / 2;
                ltemp = (middle - 1) * LIBENT;
                ltemp += ltemp2;
                lseek(libfd, ltemp, 0);
                g_count = read(libfd, incname, SYMLEN);
                if (g_count != SYMLEN) {
                    ok = 0;
                    printf(msglib, libname[libnum]);
                    break;
                }
                incname[SYMLEN] = 0;
                order = strncmp(name, incname, SYMLEN);
                if (order > 0) {
                    low = middle + 1;
                } else if (order < 0) {
                    high = middle - 1;
                } else {
                    symfound = 1;
                    break;
                }
            }
        }
        if (symfound != 0) {
            strcpy(filename + nfiles * NAMELEN, name);
            filelib[nfiles] = libnum;
            g_count = addmod();
            if (g_count == 0) {
                ok = 0;
            }
            nfiles++;
            close(libfd);
            break;
        }
        close(libfd);
    }
    return ok;
}

/*
 * Add a library module as input file nfiles. The library is positioned after
 * the name in the list entry, which has the positions of the parts of the
 * module, low byte first.
 */
int addmod()
{
    int ok;
    long pos;

    ok = 1;
    lseek(libfd, 8L, 1);
    g_index = read(libfd, cmdline, 12);
    if (g_index != 12) {
        ok = 0;
        printf(msglib, libname[libnum]);
    } else {
        extpos[nfiles] = 0;
        sectpos = 0;
        for (g_index = 0; g_index != 4; g_index++) {
            pos = extpos[nfiles] << 8;
            extpos[nfiles] = pos;
            g_index4 = 3 - g_index;
            extpos[nfiles] |= cmdline[g_index4] & 0xFF;
            pos = sectpos << 8;
            sectpos = pos;
            g_index4 = 7 - g_index;
            sectpos |= cmdline[g_index4] & 0xFF;
        }
    }
    g_index = read(libfd, cmdline, 16);
    if (g_index != 16) {
        ok = 0;
        printf(msglib, libname[libnum]);
    } else {
        codepos[nfiles] = 0;
        globpos[nfiles] = 0;
        allpos[nfiles] = 0;
        for (g_index = 0; g_index != 4; g_index++) {
            pos = codepos[nfiles] << 8;
            codepos[nfiles] = pos;
            g_index4 = 3 - g_index;
            codepos[nfiles] |= cmdline[g_index4] & 0xFF;
            pos = globpos[nfiles] << 8;
            globpos[nfiles] = pos;
            g_index4 = 7 - g_index;
            globpos[nfiles] |= cmdline[g_index4] & 0xFF;
            pos = allpos[nfiles] << 8;
            allpos[nfiles] = pos;
            g_index4 = 15 - g_index;
            allpos[nfiles] |= cmdline[g_index4] & 0xFF;
        }
        lseek(libfd, allpos[nfiles], 0);
        read(libfd, &g_byte, 1);
        if (g_byte == 0x7F) {
            allpos[nfiles] = 0;
        }

        /* Sections */
        lseek(libfd, sectpos, 0);
        g_index = read(libfd, &g_byte, 1);
        if (g_index != 1) {
            ok = 0;
            printf(msglib, libname[libnum]);
        } else {
            itemp = g_byte;
            itemp &= 0xFF;
            sectcnt[nfiles] = itemp;
            for (g_count = 0; g_count != sectcnt[nfiles]; g_count++) {
                ok = rdsect(libfd, g_count);
                if (ok == 0) {
                    break;
                }
                /* Is there an offset? */
                g_byte2 = g_byte = 0;
                for (g_index = 0; g_index != 10; g_index++) {
                    g_byte |= secttab[g_count].val[g_index];
                }
                for (g_index = 0; g_index != 2; g_index++) {
                    g_byte2 |= secttab[g_count].seg[g_index];
                }
                if (g_byte == 0 && g_byte2 == 0) {
                    hasaddr[g_count] = 0;
                    sectflg[g_count] = 1;
                    sectf21[g_count] = 0;
                } else {
                    hasaddr[g_count] = 1;
                    sectflg[g_count] = 0;
                    sectf21[g_count] = 0;
                }
                for (g_index = 0; g_index != 2; g_index++) {
                    startseg[g_count][g_index] = 0;
                }
                for (g_index = 0; g_index != 10; g_index++) {
                    startadr[g_count][g_index] = 0;
                }
            }
            if (ok != 0) {
                ltemp = sectcnt[nfiles] * SECTSIZE;
                g_ptr = alloc(ltemp);
                if (memerr == 1) {
                    printf(msgmem);
                    ok = 0;
                } else {
                    sectlist[nfiles] = g_ptr;
                    newsect = g_ptr;
                    for (g_count = 0; g_count != sectcnt[nfiles]; g_count++) {
                        mksect(g_count);
                    }
                    ok = rdglobs(libfd, nfiles);
                }
            }
        }
    }
    return ok;
}

char msgexts[] = "Error Reading External Symbols in : %s\n";

/* Read the external symbols of file n into extlist. Leaves the file open in infd */
int rdexts(n)
int n;
{
    int ok;

    ok = 1;
    if (extpos[n] == 0) {
        /* An object file. With up to 10 of them they are all kept open */
        if (nfiles > 10) {
            infd = openraw(filename + n * NAMELEN, 0);
        } else {
            infd = filefd[n];
        }
        ltemp = 0x13B;
    } else {
        g_count = filelib[n];
        infd = openraw(libname[g_count], 0);
        ltemp = extpos[n];
    }
    lseek(infd, ltemp, 0);
    g_index = read(infd, &g_byte, 1);
    g_index2 = read(infd, &g_byte2, 1);
    if (g_index != 1 || g_index2 != 1) {
        printf(msgexts, filename + n * NAMELEN);
        ok = 0;
    } else {
        itemp = g_byte;
        itemp &= 0xFF;
        itemp2 = g_byte2;
        itemp2 &= 0xFF;
        nexts = (itemp2 << 8) | itemp;
        if (nexts != 0) {
            g_index = nexts * EXTSIZE;
            extp = extlist;
            if ((g_index & 0x8000) == 0) {
                g_index2 = read(infd, extp, g_index);
                if (g_index2 != g_index) {
                    printf(msgexts, filename + n * NAMELEN);
                    ok = 0;
                }
            } else {
                /* Too much for one read */
                g_count2 = 0x7FFF;
                g_index2 = read(infd, extp, g_count2);
                if (g_index2 != g_count2) {
                    printf(msgexts, filename + n * NAMELEN);
                    ok = 0;
                } else {
                    extp += g_count2;
                    g_count2 = g_index - g_count2;
                    g_index2 = read(infd, extp, g_count2);
                    if (g_index2 != g_count2) {
                        printf(msgexts, filename + n * NAMELEN);
                        ok = 0;
                    }
                }
            }
        }
    }
    return ok;
}

/*
 * Look for the external symbols of file n in the libraries when no input file
 * defines them. Returns 0 on an error.
 */
int needmods(n)
int n;
{
    int ok;
    int i;

    ok = 1;
    for (i = 0; i != nexts; i++) {
        extp = extlist + i * EXTSIZE;
        if ((extp[SYMF30] & 8) == 0) {
            g_ptr = extp;
            for (g_index3 = 0; g_index3 != EXTSIZE; g_index3++) {
                cmdline[g_index3] = *g_ptr;
                g_ptr++;
            }
            cmdline[g_index3] = 0;
            g_index3 = lookup(cmdline);
            if (g_index3 != 1) {
                g_index3 = findmod(cmdline);
                if (g_index3 != 1) {
                    ok = 0;
                }
                if (nfiles == MAXFILES && i != nexts) {
                    ok = 0;
                    printf("Maximum File Count Exceeded : %s\n", filename + n * NAMELEN);
                    break;
                }
            }
        }
    }
    return ok;
}

/* Read a section entry of an object file into secttab[n]. Returns 0 on an error */
int rdsect(fd, n)
int fd;
int n;
{
    int ok;

    ok = 1;
    g_index = read(fd, secttab[n].name, SYMLEN);
    if (g_index != SYMLEN) {
        ok = 0;
    } else {
        g_index = read(fd, secttab[n].val, 10);
        if (g_index != 10) {
            ok = 0;
        } else {
            g_index = read(fd, secttab[n].seg, 2);
            if (g_index != 2) {
                ok = 0;
            } else {
                g_index = read(fd, secttab[n].size, 10);
                if (g_index != 10) {
                    ok = 0;
                } else {
                    g_index = read(fd, &secttab[n].flags, 1);
                    if (g_index != 1) {
                        ok = 0;
                    }
                }
            }
        }
    }
    return ok;
}

/* Make the next entry of the section list from secttab[n]. sections.h has its layout */
mksect(n)
int n;
{
    g_ptr = newsect;
    for (g_index2 = 0; g_index2 != SYMLEN; g_index2++) {
        *g_ptr++ = secttab[n].name[g_index2];
    }
    *g_ptr++ = hasaddr[n];
    *g_ptr++ = sectf21[n];
    *g_ptr++ = sectflg[n];
    for (g_index2 = 0; g_index2 != 10; g_index2++) {
        *g_ptr++ = secttab[n].val[g_index2];
    }
    for (g_index2 = 0; g_index2 != 2; g_index2++) {
        *g_ptr++ = secttab[n].seg[g_index2];
    }
    for (g_index2 = 0; g_index2 != 10; g_index2++) {
        *g_ptr++ = startadr[n][g_index2];
    }
    for (g_index2 = 0; g_index2 != 2; g_index2++) {
        *g_ptr++ = startseg[n][g_index2];
    }
    for (g_index2 = 0; g_index2 != 10; g_index2++) {
        *g_ptr++ = 0;
    }
    for (g_index2 = 0; g_index2 != 2; g_index2++) {
        *g_ptr++ = 0;
    }
    *g_ptr++ = 0;
    for (g_index2 = 0; g_index2 != 10; g_index2++) {
        *g_ptr++ = secttab[n].size[g_index2];
    }
    *g_ptr++ = 0;
    *g_ptr++ = 1;
    *g_ptr++ = 0;
    *g_ptr++ = 0;
    *g_ptr++ = 0;
    *g_ptr++ = 0;
    *g_ptr++ = sectf58[n];
    newsect = g_ptr;
}
