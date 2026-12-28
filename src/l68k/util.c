/*
 * Input lines, listing output, the global symbol table, the object file
 * reader, section addresses and text helpers.
 *
 * Module at 01AD:000B (linear 01ADB) in the target.
 */

#include "stdio.h"
#include "globals.h"
#include "sections.h"

extern int lstcrlf();
extern int read();
extern int write();

int lstout();

/* Program settings. Names with an address have no known meaning yet */
char flag03b8 = 0;
char hostdos = 0; /* the host is MS-DOS: CR LF line ends, ';' between LIB folders */
char hostvms = 0;
char flag03bb = 0;
char flag03bc = 0;
char flag03bd = 0;
char nosymtab = 0;
char formfeed = 0; /* start the next page with a form feed */
int nblocks = 0;   /* blocks of memory in use */

/* Format of lstline */
char fmtchar[] = "%c";

/*
 * Read a line into s, from the command line, a command file or the keyboard.
 * Blanks typed at the keyboard are dropped.
 */
int readline(s)
char *s;
{
    int ret;

    ret = 0;
    if (fromargs == 1) {
        if (argp != 0 && *argp != '-') {
            while (*argp != 0) {
                *s++ = *argp++;
            }
            argp = *argvec;
            argvec++;
        }
    } else if (fromfile == 1) {
        /* Lines that start with * are comments */
        while (*cmdptr == '*') {
            while (*cmdptr != '\r' && *cmdptr != '\n' && *cmdptr != 0) {
                cmdptr++;
            }
            if (*cmdptr == '\r') {
                cmdptr++;
            }
            if (*cmdptr == '\n') {
                cmdptr++;
            }
        }
        if (*cmdptr == '_') {
            cmdptr++;
        }
        while (*cmdptr != '\r' && *cmdptr != '\n' && *cmdptr != 0) {
            *s++ = *cmdptr;
            if (quiet == 0) {
                putchar(*cmdptr);
            }
            cmdptr++;
        }
        if (*cmdptr == '\r') {
            cmdptr++;
        }
        if (*cmdptr == '\n') {
            cmdptr++;
        }
        if (quiet == 0) {
            putchar('\n');
        }
    } else {
        while ((g_char = getchar()) != '\n') {
            if (g_char != ' ' && g_char != '\t') {
                *s++ = g_char;
            }
        }
    }
    *s = '\n';
    s[1] = 0;
    return ret;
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

/* Skip blanks and tabs. The new position is lost, so this has no effect */
skipws(s)
char *s;
{
    while (*s == ' ' || *s == '\t') {
        s++;
    }
}

/* Send a line to the terminal and to the listing file, then empty the line buffer */
lstline(s)
char *s;
{
    int i;

    if (lstflags & 1) {
        for (i = 0; s[i] != 0; i++) {
            if (s[i] != '\f') {
                printf(fmtchar, s[i]);
            } else {
                printf(fmtchar, '\n');
            }
        }
    }
    if (lstflags & 4) {
        lstout(s);
    }
    lineptr = linebuf;
}

/* Add a text to the buffer of the listing file and write the buffer when it is full */
lstout(s)
char *s;
{
    int n;

    while (*s != 0) {
        if (*s == '\n') {
            n = lstcrlf(lstptr);
            lstptr += n;
            s++;
        } else {
            *lstptr++ = *s++;
        }
        if (lstptr >= lstend + 1) {
            n = lstptr - lstbuf;
            write(lstfd, lstbuf, n);
            lstptr = lstbuf;
        }
    }
}

/* Find a global symbol. Sets cursym and returns 1 when it exists */
int lookup(name)
char *name;
{
    char c1;
    char c2;
    char nul;
    char *s;
    char *t;
    int n;
    int count;
    int hash;

    symname = name;
    symfound = 0;
    nul = 0;
    hash = (symname[0] + symname[1] + symname[3] + symname[5] + symname[7] + symname[9]) & 0x3F;
    nblk = hashtab[hash].nblk;
    count = 0;
    blkidx = -1;
nextblk:
    if (count == 0) {
        if (blkidx == nblk) {
            goto notfound;
        }
        blkidx++;
        symp = hashtab[hash].blk[blkidx];
        if (blkidx == nblk) {
            count = hashtab[hash].last;
        } else {
            count = SYMPERBLK;
        }
        goto nextsym;
    }
    goto notfound;
nextsym:
    s = symname;
    t = symp->name;
    n = SYMLEN;
cmpsym:
    if ((c1 = *s) != (c2 = *t)) {
        symp++;
        if ((count -= 1) == 0) {
            goto nextblk;
        }
        goto nextsym;
    }
    if (c1 == nul && c2 == nul) {
        goto found;
    }
    if ((n -= 1) == 0) {
        goto found;
    }
    s++;
    t++;
    goto cmpsym;
found:
    symfound = 1;
    cursym = (char *)symp;
notfound:
    return symfound;
}

/* Read the next byte of the object file */
char readbyte()
{
    if (inptr == inend) {
        if (inlast != 1) {
            inread = read(infd, inbuf, INLEN);
            if (inread != INLEN) {
                inlast = 1;
            }
            inptr = inbuf;
        } else {
            ineof = ineof2 = 1;
            inptr = inbuf;
        }
    }
    g_char = *inptr;
    inptr++;
    return g_char;
}

/*
 * Give every section its address. Sections of the same name in later files
 * follow the first one. Returns 1 when there are too many sections.
 */
int setaddrs()
{
    sectno = -1;
    for (filenum = 0; filenum != nfiles; filenum++) {
        sectp = sectlist[filenum];
        for (g_count = 0; g_count != sectcnt[filenum]; g_count++) {
            if (sectp[DONE] == 0) {
                if (sectno == MAXSECT) {
                    /* clang-format off */
                    printf("\nMaximum Number of Different Sections (%d) Exceeded.  Link Terminated.\n\n", MAXSECT);
                    /* clang-format on */
                    return 1;
                }
                /* The section starts at the address the user gave */
                if (sectp[HASADDR] != 0 && (sectp[FLAGS] & 2) == 0) {
                    sectno += 1;
                    sectp[UNUSED] = 1;
                    sectp[SECT55] = 1;
                    sectp[SECT56] = 1;
                    sectp[SECTNUM] = sectno;
                    /* Name of the temporary file for the section */
                    tempname[sectno][0] = 'T';
                    tempname[sectno][1] = 'E';
                    tempname[sectno][2] = 'M';
                    tempname[sectno][3] = 'P';
                    tempname[sectno][4] = '.';
                    tempname[sectno][5] = tmpchr[0];
                    tempname[sectno][6] = tmpchr[1];
                    g_count2 = 0;
                    while (tmpext[g_count2] != 0) {
                        tempname[sectno][g_count2 + 7] = tmpext[g_count2];
                        g_count2++;
                    }
                    tempname[sectno][g_count2 + 7] = 0;
                    if ((tmpchr[1] += 1) > 'Z') {
                        tmpchr[0] += 1;
                        tmpchr[1] = 'A';
                        if (tmpchr[0] > 'Z' && tmpchr[0] < 'a') {
                            tmpchr[0] = 'a';
                        }
                    }
                    /* Segment */
                    carry = 0;
                    for (g_count3 = 0; g_count3 != 2; g_count3++) {
                        itemp = *(sectp + ADDRSEG + g_count3);
                        itemp &= 0xFF;
                        itemp2 = *(sectp + OFFSEG + g_count3);
                        itemp2 &= 0xFF;
                        itemp += itemp2 + carry;
                        *(sectp + LOADSEG0 + g_count3) = *(sectp + ADDRSEG + g_count3);
                        *(sectp + ADDRSEG + g_count3) = itemp;
                        sectseg[sectno][g_count3] = itemp;
                        nextseg[g_count3] = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            carry = 1;
                        } else {
                            carry = 0;
                        }
                    }
                    /* Address */
                    carry = 0;
                    for (g_count3 = 0; g_count3 != 10; g_count3++) {
                        itemp = *(sectp + ADDR + g_count3);
                        itemp &= 0xFF;
                        itemp2 = *(sectp + OFFSET + g_count3);
                        itemp2 &= 0xFF;
                        itemp += itemp2 + carry;
                        *(sectp + LOAD + g_count3) = *(sectp + ADDR + g_count3);
                        *(sectp + ADDR + g_count3) = itemp;
                        sectload[sectno][g_count3] = itemp;
                        sectaddr[sectno][g_count3] = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            carry = 1;
                        } else {
                            carry = 0;
                        }
                    }
                    /* End of the section */
                    carry = 0;
                    for (g_count3 = 0; g_count3 != 10; g_count3++) {
                        itemp = *(sectp + ADDR + g_count3);
                        itemp &= 0xFF;
                        itemp2 = *(sectp + SIZE + g_count3);
                        itemp2 &= 0xFF;
                        itemp += itemp2 + carry;
                        nextaddr[g_count3] = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            carry = 1;
                        } else {
                            carry = 0;
                        }
                    }
                    secdone[sectno] = 0;
                }
                /* The section follows the ones before it */
                if (sectp[FLAGS] != 0) {
                    sectno += 1;
                    sectp[UNUSED] = 1;
                    sectp[SECT55] = 1;
                    sectp[SECT56] = 1;
                    sectp[SECTNUM] = sectno & 0xFF;
                    /* Name of the temporary file for the section */
                    tempname[sectno][0] = 'T';
                    tempname[sectno][1] = 'E';
                    tempname[sectno][2] = 'M';
                    tempname[sectno][3] = 'P';
                    tempname[sectno][4] = '.';
                    tempname[sectno][5] = tmpchr[0];
                    tempname[sectno][6] = tmpchr[1];
                    g_count2 = 0;
                    while (tmpext[g_count2] != 0) {
                        tempname[sectno][g_count2 + 7] = tmpext[g_count2];
                        g_count2++;
                    }
                    tempname[sectno][g_count2 + 7] = 0;
                    if ((tmpchr[1] += 1) > 'Z') {
                        tmpchr[0] += 1;
                        tmpchr[1] = 'A';
                        if (tmpchr[0] > 'Z' && tmpchr[0] < 'a') {
                            tmpchr[0] = 'a';
                        }
                    }
                    /* Segment */
                    carry = 0;
                    for (g_count3 = 0; g_count3 != 2; g_count3++) {
                        if ((sectp[FLAGS] & 2) == 0) {
                            itemp = nextseg[g_count3];
                        } else if (sectp[HASADDR] != 0) {
                            itemp = *(sectp + ADDRSEG + g_count3);
                            loadseg[g_count3] = itemp;
                        } else {
                            itemp = loadseg[g_count3];
                        }
                        itemp &= 0xFF;
                        *(sectp + LOADSEG0 + g_count3) = itemp;
                        itemp = nextseg[g_count3];
                        itemp &= 0xFF;
                        itemp2 = *(sectp + OFFSEG + g_count3);
                        itemp2 &= 0xFF;
                        itemp += itemp2 + carry;
                        *(sectp + ADDRSEG + g_count3) = itemp;
                        sectseg[sectno][g_count3] = itemp;
                        nextseg[g_count3] = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            carry = 1;
                        } else {
                            carry = 0;
                        }
                    }
                    /* Address */
                    carry = 0;
                    for (g_count3 = 0; g_count3 != 10; g_count3++) {
                        if ((sectp[FLAGS] & 2) == 0) {
                            itemp = nextaddr[g_count3];
                        } else if (sectp[HASADDR] != 0) {
                            itemp = *(sectp + ADDR + g_count3);
                            loadaddr[g_count3] = itemp;
                        } else {
                            itemp = loadaddr[g_count3];
                        }
                        itemp &= 0xFF;
                        *(sectp + LOAD + g_count3) = itemp;
                        itemp = nextaddr[g_count3];
                        itemp &= 0xFF;
                        itemp2 = *(sectp + OFFSET + g_count3);
                        itemp2 &= 0xFF;
                        itemp += itemp2 + carry;
                        *(sectp + ADDR + g_count3) = itemp;
                        sectload[sectno][g_count3] = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            carry = 1;
                        } else {
                            carry = 0;
                        }
                    }
                    /* End of the section */
                    carry = 0;
                    for (g_count3 = 0; g_count3 != 10; g_count3++) {
                        itemp = *(sectp + ADDR + g_count3);
                        itemp &= 0xFF;
                        itemp2 = *(sectp + SIZE + g_count3);
                        itemp2 &= 0xFF;
                        itemp += itemp2 + carry;
                        nextaddr[g_count3] = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            carry = 1;
                        } else {
                            carry = 0;
                        }
                    }
                    if (sectp[FLAGS] & 2) {
                        /* End of the section in the separate address range */
                        carry = 0;
                        for (g_count3 = 0; g_count3 != 10; g_count3++) {
                            itemp = loadaddr[g_count3];
                            itemp &= 0xFF;
                            itemp2 = *(sectp + SIZE + g_count3);
                            itemp2 &= 0xFF;
                            itemp += itemp2 + carry;
                            loadaddr[g_count3] = itemp;
                            if ((itemp & 0x100) == 0x100) {
                                carry = 1;
                            } else {
                                carry = 0;
                            }
                        }
                    }
                }
                sectp[DONE] = 1;
                if (sectp[HASADDR] != 0 || sectp[FLAGS] != 0) {
                    /* Look for the section in the files after this one */
                    g_ptr = sectp;
                    lastfile = filenum;
                    differs = 0;
                    for (g_index = lastfile + 1; g_index != nfiles; g_index++) {
                        differs = 0;
                        g_ptr2 = sectlist[g_index];
                        for (g_index2 = 0; differs == 0 && g_index2 != sectcnt[g_index];
                             g_index2++) {
                            text1 = g_ptr;
                            text2 = g_ptr2;
                            if (g_ptr2[DONE] != 0) {
                                differs = 1;
                            }
                            while (differs == 0 && *text1 != 0 && *text2 != 0) {
                                if (*text1 != *text2) {
                                    differs = 1;
                                }
                                text1++;
                                text2++;
                            }
                            if (*text1 != *text2) {
                                differs = 1;
                            }
                            if (differs == 1) {
                                g_ptr2 += SECTSIZE;
                                differs = 0;
                            } else {
                                if (sectp[NOCODE] != 0 && (g_ptr2[FLAGS] & 4) != 0) {
                                    g_ptr2[NOCODE] = 1;
                                }
                                if (extpos[g_index] != 0 && sectp[NOCODE] != 0) {
                                    g_ptr2[NOCODE] = 1;
                                }
                                /* The same section in this file has its own address */
                                if (g_ptr2[HASADDR] != 0 && (g_ptr2[FLAGS] & 2) == 0) {
                                    g_ptr2[SECTNUM] = sectno;
                                    /* Segment */
                                    carry = 0;
                                    for (g_count3 = 0; g_count3 != 2; g_count3++) {
                                        itemp = *(g_ptr2 + ADDRSEG + g_count3);
                                        itemp &= 0xFF;
                                        itemp2 = *(g_ptr2 + OFFSEG + g_count3);
                                        itemp2 &= 0xFF;
                                        itemp += itemp2 + carry;
                                        *(g_ptr2 + LOADSEG0 + g_count3) =
                                            *(g_ptr2 + ADDRSEG + g_count3);
                                        *(g_ptr2 + ADDRSEG + g_count3) = itemp;
                                        nextseg[g_count3] = itemp;
                                        if ((itemp & 0x100) == 0x100) {
                                            carry = 1;
                                        } else {
                                            carry = 0;
                                        }
                                    }
                                    /* Address */
                                    carry = 0;
                                    for (g_count3 = 0; g_count3 != 10; g_count3++) {
                                        itemp = *(g_ptr2 + ADDR + g_count3);
                                        itemp &= 0xFF;
                                        itemp2 = *(g_ptr2 + OFFSET + g_count3);
                                        itemp2 &= 0xFF;
                                        itemp += itemp2 + carry;
                                        *(g_ptr2 + LOAD + g_count3) = *(g_ptr2 + ADDR + g_count3);
                                        *(g_ptr2 + ADDR + g_count3) = itemp;
                                        if ((itemp & 0x100) == 0x100) {
                                            carry = 1;
                                        } else {
                                            carry = 0;
                                        }
                                    }
                                    /* End of the section */
                                    carry = 0;
                                    for (g_count3 = 0; g_count3 != 10; g_count3++) {
                                        itemp = *(g_ptr2 + ADDR + g_count3);
                                        itemp &= 0xFF;
                                        itemp2 = *(g_ptr2 + SIZE + g_count3);
                                        itemp2 &= 0xFF;
                                        itemp += itemp2 + carry;
                                        nextaddr[g_count3] = itemp;
                                        if ((itemp & 0x100) == 0x100) {
                                            carry = 1;
                                        } else {
                                            carry = 0;
                                        }
                                    }
                                }
                                /* The same section in this file goes after the last one */
                                if (g_ptr2[FLAGS] != 0) {
                                    g_ptr2[SECTNUM] = sectno;
                                    /* Segment */
                                    carry = 0;
                                    for (g_count3 = 0; g_count3 != 2; g_count3++) {
                                        if ((sectp[FLAGS] & 2) == 0) {
                                            itemp = nextseg[g_count3];
                                        } else {
                                            itemp = loadseg[g_count3];
                                        }
                                        itemp &= 0xFF;
                                        *(g_ptr2 + LOADSEG0 + g_count3) = itemp;
                                        itemp = nextseg[g_count3];
                                        itemp &= 0xFF;
                                        itemp2 = *(g_ptr2 + OFFSEG + g_count3);
                                        itemp2 &= 0xFF;
                                        itemp += itemp2 + carry;
                                        *(g_ptr2 + ADDRSEG + g_count3) = itemp;
                                        nextseg[g_count3] = itemp;
                                        if ((itemp & 0x100) == 0x100) {
                                            carry = 1;
                                        } else {
                                            carry = 0;
                                        }
                                    }
                                    /* Address */
                                    carry = 0;
                                    for (g_count3 = 0; g_count3 != 10; g_count3++) {
                                        if ((sectp[FLAGS] & 2) == 0) {
                                            itemp = nextaddr[g_count3];
                                        } else {
                                            itemp = loadaddr[g_count3];
                                        }
                                        itemp &= 0xFF;
                                        *(g_ptr2 + LOAD + g_count3) = itemp;
                                        itemp = nextaddr[g_count3];
                                        itemp &= 0xFF;
                                        itemp2 = *(g_ptr2 + OFFSET + g_count3);
                                        itemp2 &= 0xFF;
                                        itemp += itemp2 + carry;
                                        *(g_ptr2 + ADDR + g_count3) = itemp;
                                        if ((itemp & 0x100) == 0x100) {
                                            carry = 1;
                                        } else {
                                            carry = 0;
                                        }
                                    }
                                    /* End of the section */
                                    carry = 0;
                                    for (g_count3 = 0; g_count3 != 10; g_count3++) {
                                        itemp = *(g_ptr2 + ADDR + g_count3);
                                        itemp &= 0xFF;
                                        itemp2 = *(g_ptr2 + SIZE + g_count3);
                                        itemp2 &= 0xFF;
                                        itemp += itemp2 + carry;
                                        nextaddr[g_count3] = itemp;
                                        if ((itemp & 0x100) == 0x100) {
                                            carry = 1;
                                        } else {
                                            carry = 0;
                                        }
                                    }
                                    if (sectp[FLAGS] & 2) {
                                        /* End of the section in the separate address range */
                                        carry = 0;
                                        for (g_count3 = 0; g_count3 != 10; g_count3++) {
                                            itemp = loadaddr[g_count3];
                                            itemp &= 0xFF;
                                            itemp2 = *(g_ptr2 + SIZE + g_count3);
                                            itemp2 &= 0xFF;
                                            itemp += itemp2 + carry;
                                            loadaddr[g_count3] = itemp;
                                            if ((itemp & 0x100) == 0x100) {
                                                carry = 1;
                                            } else {
                                                carry = 0;
                                            }
                                        }
                                    }
                                }
                                g_ptr2[DONE] = 1;
                                g_ptr = g_ptr2;
                                lastfile = g_index;
                                differs = 1;
                            }
                        }
                    }
                }
            }
            sectp += SECTSIZE;
        }
    }
    sectno++;
    return 0;
}

/* Add the name of input file n to the line buffer. Returns its length */
int putfname(n)
int n;
{
    int i;

    for (i = 0; i != NAMELEN && *(filename + n * NAMELEN + i) != 0; i++) {
        *lineptr++ = *(filename + n * NAMELEN + i);
    }
    return i;
}

/* Hexadecimal digit of a value from 0 to 15 */
char hexchar(c)
char c;
{
    c += '0';
    if (c > '9') {
        c += 7;
    }
    return c;
}

/* Value of a hexadecimal digit in upper case */
char hexval(c)
char c;
{
    c -= '0';
    if (c > 9) {
        c -= 7;
    }
    return c;
}
