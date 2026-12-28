/*
 * DOS services: files, memory blocks, the source reader, the printer,
 * the date, the keyboard escape commands and the listing page header.
 *
 * The assembler and the linker share this file. The code and the data are the
 * same in both, at 03DD:000A in the assembler and at 00B9:000E in the linker.
 */

#include <stdio.h>
#include <stdlib.h>
#include <dos.h>
#include <fcntl.h>
#include "dosvars.h"

extern char *getenv();
extern char *strcat();
extern char *strcpy();
extern int kbhit();
extern int getch();
extern upcase();
extern readline();
extern lstline();

void lstopen();
void lsthelp();
void prtputc();

/* Separates folders in a path */
char dirsep = '\\';

/* Prompts for the listing destination, one per listing mode */
/* clang-format off */
char lstask[] = "Listing Destination  (N, T, D, E, L, P, <CR> = N) : ";
char errask[] = "Error Only Listing Destination  (T, D, P, <CR> = T) : ";
char onoffask[] = "LIST ON/OFF Listing Destination  (T, D, P, <CR> = T) : ";
/* clang-format on */

/*
 * Set up the I/O state.
 */
void initio()
{
    hostdos = 1;
    memleft = 0;
}

void setlong()
{
    if (nerrors == 0) {
        exitcode = 0;
    } else {
        exitcode = 1;
    }
}

/*
 * Open a file in raw mode.
 */
int openraw(name, mode)
char *name;
int mode;
{
    int fd; /* never used, but the frame has room for it */

    return open(name, mode | O_RAW);
}

/*
 * Open a file for reading.
 */
int openrd(name)
char *name;
{
    return open(name, O_RDONLY);
}

void nullfn2()
{
}

void nullfn3()
{
}

/*
 * Create a file in raw mode, emptying it if it exists.
 */
int creatraw(name)
char *name;
{
    return open(name, O_RAW | O_TRUNC | O_CREAT, 0600);
}

/*
 * Send one character to the printer (DOS function 5).
 */
void prtputc(c)
char c;
{
    union REGS out;
    union REGS in;
    struct SREGS segs;

    segread(&segs);
    in.x.ax = 0x500;
    in.x.dx = c;
    intdosx(&in, &out, &segs);
}

/*
 * End a printer line.
 */
void prtnl()
{
    prtputc('\r');
    prtputc('\n');
}

void setdefa()
{
    tmpext[0] = 0;
    tmpchr[1] = tmpchr[0] = 'A';
}

/*
 * Copy the next source line into srcline, from the include file when one
 * is open, otherwise from the main source. Each file is read 8K at a time,
 * and an end-of-file mark (1A) after the data tells when to read more.
 */
void getsrc()
{
    char c;

    g_ptr = srcline;
    if (incflag == 1) {
        if (eofflag != 0) {
            *g_ptr = '\n';
            close(incfd);
            eofflag = incflag = 0;
            goto done;
        }
    incnext:
        c = *incptr;
        switch (c) {
        case 0x1A:
            g_count = read(incfd, incbuf, 0x2000);
            if (g_count == 0) {
                incflag = 0;
                *g_ptr = '\n';
                close(incfd);
                goto done;
            }
            if (g_count != 0x2000) {
                g_count--;
                while (incbuf[g_count] == 0x1A) {
                    g_count--;
                }
                g_count++;
                incbuf[g_count] = '\n';
                g_count++;
            }
            incbuf[g_count] = 0x1A;
            incptr = incbuf;
            if ((c = *incptr) == '\n') {
                incptr++;
                *(g_ptr - 1) = c;
                goto done;
            }
        default:
            *g_ptr++ = c;
            incptr++;
            goto incnext;

        case '\n':
            if (*(g_ptr - 1) == '\r') {
                *(g_ptr - 1) = '\n';
                incptr++;
            } else {
                *g_ptr = '\n';
                incptr++;
            }
            break;
        }
    } else {
        if (srceof != 0) {
            goto done;
        }
        if (eofflag != 0) {
            srceof = 1;
            eofflag = 0;
            goto done;
        }
    srcnext:
        c = *srcptr;
        switch (c) {
        case 0x1A:
            g_count = srcread = read(srcfd, srcbuf, 0x2000);
            if (srcread == 0) {
                srceof = 1;
                eofflag = 0;
                goto done;
            }
            if (srcread != 0x2000) {
                g_count--;
                while (srcbuf[g_count] == 0x1A) {
                    g_count--;
                }
                g_count++;
                srcbuf[g_count] = '\n';
                g_count++;
            }
            srcbuf[g_count] = 0x1A;
            srcpos = lseek(srcfd, 0L, 1);
            srcptr = srcbuf;
            if ((c = *srcptr) == '\n') {
                srcptr++;
                *(g_ptr - 1) = c;
                goto done;
            }
        default:
            *g_ptr++ = c;
            srcptr++;
            goto srcnext;

        case '\n':
            if (*(g_ptr - 1) == '\r') {
                *(g_ptr - 1) = '\n';
                srcptr++;
            } else {
                *g_ptr = '\n';
                srcptr++;
            }
            break;
        }
    }
done:;
}

/*
 * Give a file name ending in a newline the extension e1 e2 e3, unless it
 * already has one.
 */
int setext(name, e1, e2, e3)
char *name;
char e1;
char e2;
char e3;
{
    char *start;
    char *end;
    int result;

    result = 0;
    start = name;
    while (*name != '\n') {
        name++;
    }
    end = name;
    while (*name != '.' && *name != dirsep && name != start) {
        name--;
    }
    if (*name == '\\') {
        while (*name != '\n') {
            name++;
        }
    }
    if (*name != '.') {
        end[0] = '.';
        end[1] = e1;
        end[2] = e2;
        end[3] = e3;
        end[4] = 0;
    } else {
        *end = 0;
    }
    return result;
}

/*
 * Get a memory block of its own for a request too big to share one.
 */
char *getblk(size)
long size;
{
    char *block;
    unsigned length;

    memerr = 0;
    length = (size | 3) + 1;
    blocks[nblocks] = malloc(length);
    if ((block = blocks[nblocks++]) == 0) {
        memerr = 1;
    }
    return block;
}

/*
 * Allocate size bytes plus a 4-byte header, rounded up to 4. Small
 * requests share 7FFF-byte blocks.
 */
char *alloc(size)
long size;
{
    char *block;
    unsigned length;

    memerr = 0;
    length = size;
    length = (length | 3) + 1;
    if (memleft >= length + 4) {
        block = memptr;
        memptr = memptr + length + 4;
        memleft -= length + 4;
    } else if (length & 0x8000) {
        block = getblk(size);
    } else {
        blocks[nblocks] = malloc(0x7FFF);
        if ((block = memptr = blocks[nblocks++]) == 0) {
            memerr = 1;
        }
        memptr = memptr + length + 4;
        memleft = 0x7FFF - (length + 4);
    }
    return block;
}

/*
 * End a disk listing line. Returns the number of bytes stored.
 */
int lstcrlf(p)
char *p;
{
    p[0] = '\r';
    p[1] = '\n';
    return 2;
}

/*
 * Put the date and time in datestr as "Ddd Mmm dd yyyy hh:mm".
 */
void getdate()
{
    unsigned n;
    union REGS in;
    union REGS out;
    struct SREGS segs;

    segread(&segs);
    in.x.ax = 0x2A00;
    intdosx(&in, &out, &segs);
    switch (n = out.x.ax & 0xFF) {
    case 0:
        datestr[0] = 'S';
        datestr[1] = 'u';
        datestr[2] = 'n';
        break;

    case 1:
        datestr[0] = 'M';
        datestr[1] = 'o';
        datestr[2] = 'n';
        break;

    case 2:
        datestr[0] = 'T';
        datestr[1] = 'u';
        datestr[2] = 'e';
        break;

    case 3:
        datestr[0] = 'W';
        datestr[1] = 'e';
        datestr[2] = 'd';
        break;

    case 4:
        datestr[0] = 'T';
        datestr[1] = 'h';
        datestr[2] = 'u';
        break;

    case 5:
        datestr[0] = 'F';
        datestr[1] = 'r';
        datestr[2] = 'i';
        break;

    case 6:
        datestr[0] = 'S';
        datestr[1] = 'a';
        datestr[2] = 't';
        break;

    default:
        goto done;
    }
    datestr[3] = ' ';
    switch (n = (out.x.dx >> 8) & 0xFF) {
    case 1:
        datestr[4] = 'J';
        datestr[5] = 'a';
        datestr[6] = 'n';
        break;

    case 2:
        datestr[4] = 'F';
        datestr[5] = 'e';
        datestr[6] = 'b';
        break;

    case 3:
        datestr[4] = 'M';
        datestr[5] = 'a';
        datestr[6] = 'r';
        break;

    case 4:
        datestr[4] = 'A';
        datestr[5] = 'p';
        datestr[6] = 'r';
        break;

    case 5:
        datestr[4] = 'M';
        datestr[5] = 'a';
        datestr[6] = 'y';
        break;

    case 6:
        datestr[4] = 'J';
        datestr[5] = 'u';
        datestr[6] = 'n';
        break;

    case 7:
        datestr[4] = 'J';
        datestr[5] = 'u';
        datestr[6] = 'l';
        break;

    case 8:
        datestr[4] = 'A';
        datestr[5] = 'u';
        datestr[6] = 'g';
        break;

    case 9:
        datestr[4] = 'S';
        datestr[5] = 'e';
        datestr[6] = 'p';
        break;

    case 10:
        datestr[4] = 'O';
        datestr[5] = 'c';
        datestr[6] = 't';
        break;

    case 11:
        datestr[4] = 'N';
        datestr[5] = 'o';
        datestr[6] = 'v';
        break;

    case 12:
        datestr[4] = 'D';
        datestr[5] = 'e';
        datestr[6] = 'c';
        break;

    default:
        goto done;
    }
    datestr[7] = ' ';
    if ((n = out.x.dx & 0xFF) > 9) {
        datestr[8] = n / 10 + '0';
        datestr[9] = n % 10 + '0';
    } else {
        datestr[8] = ' ';
        datestr[9] = n + '0';
    }
    datestr[10] = ' ';
    n = out.x.cx;
    datestr[11] = n / 1000 + '0';
    n = n % 1000;
    datestr[12] = n / 100 + '0';
    n = n % 100;
    datestr[13] = n / 10 + '0';
    datestr[14] = n % 10 + '0';
    datestr[15] = ' ';
    in.x.ax = 0x2C00;
    segread(&segs);
    intdosx(&in, &out, &segs);
    n = (out.x.cx >> 8) & 0xFF;
    datestr[16] = n / 10 + '0';
    datestr[17] = n % 10 + '0';
    datestr[18] = ':';
    n = out.x.cx & 0xFF;
    datestr[19] = n / 10 + '0';
    datestr[20] = n % 10 + '0';
    datestr[21] = 0;
done:;
}

void kbclear()
{
    kbstop = 0;
}

/*
 * Ask for a run time selection after Esc and carry it out.
 */
void escape()
{
    kbstop = 0;
    printf("\n\nEnter Run Time Selection : ");
    readline(cmdline);
    printf("\n");
    upcase(cmdline);
    switch (cmdline[0]) {
    case 'C':
        kbstop = 0xFF;
        close(objfd);
        unlink(objfile);
        if (lstopnd == 1) {
            close(lstfd);
            unlink(lstfile);
        }
        printf("Assembly Terminated By Operator\n\n");
        break;

    case 'P':
        lstmode = lstfcond = lstflags = 2;
        kbmask = 0;
        lsterror = 1;
        break;

    case 'N':
        lstfcond = lstflags = 0;
        lstmode = 1;
        lsterror = 0;
        kbmask = 0x20;
        lsthelp();
        break;

    case 'T':
        lstfcond = lstflags = 1;
        lstmode = 2;
        kbmask = 0;
        lsterror = 1;
        break;

    case 'D':
        lstopen();
        lstfcond = lstflags = 4;
        lstmode = 2;
        lsterror = 1;
        kbmask = 0x20;
        lsthelp();
        break;

    case 'M':
        lstopen();
        lstfcond = lstflags = 5;
        lstmode = 2;
        kbmask = 0;
        lsterror = 1;
        break;
    }
}

/*
 * Create the disk listing file if it isn't open yet.
 */
void lstopen()
{
    if (lstopnd == 0) {
        if ((lstfd = creat(lstfile, 0x1FF)) == -1) {
            printf("Can't Create Disk Listing File\n");
            kbstop = 0xFF;
        }
        lstopnd = 1;
    }
}

/*
 * Set kbstop when Esc was pressed.
 */
void kbcheck()
{
    char c;

    if (lineno & kbmask) {
        return;
    }
    if ((g_count = kbhit()) != 0) {
        if ((c = getch()) == 0x1B) {
            kbstop = 1;
        } else {
            kbstop = 0;
        }
    } else {
        kbstop = 0;
    }
}

/*
 * Show the keys that work during assembly.
 */
void lsthelp()
{
    if (quiet == 0) {
        printf("\n                         ***** Active Commands *****\n\n");
        printf("                           Ctrl S = Stop Output\n");
        printf("                           Ctrl Q = Start Output\n");
        printf("                           Esc  C = Stop Assembly\n");
        printf("                           Esc  T = Terminal Output\n");
        printf("                           Esc  P = Printer Output\n");
        printf("                           Esc  D = Disk Output\n");
        printf("                           Esc  M = Multiple Output\n");
        printf("                           Esc  N = No Output\n\n");
    }
}

/*
 * Delete a file.
 */
void delfile(name)
char *name;
{
    unlink(name);
}

/*
 * Copy a file and delete the original. Returns 1 on error.
 */
int copyfile(from, to)
char *from;
char *to;
{
    int error;
    int in;
    int out;

    error = 0;
    if ((in = openraw(from, 0)) != -1 && (out = creatraw(to, 0x1FF)) != -1) {
        for (g_count = -1; g_count != 0;) {
            if ((g_count = read(in, srcbuf, 0x2000)) != 0) {
                write(out, srcbuf, g_count);
            }
        }
        close(out);
        close(in);
        unlink(from);
    } else {
        printf("Rename File Error\n");
        error = 1;
    }
    return error;
}

int always1()
{
    return 1;
}

/*
 * Start a new listing page when the current one is full: form feed, top
 * margin, date, page number, title and subtitle.
 */
void lsthead()
{
    kbcheck();
    if (kbstop != 0) {
        escape();
        if ((kbstop & 0xFF) == 0xFF) {
            goto done;
        }
    }
    if (lstflags != 0 && lstlines >= pagelen) {
        if (pageno > 1 || formfeed != 0) {
            *hdrptr++ = '\f';
            formfeed = 0;
        }
        for (g_count = lstlines = 0; g_count != topmarg; g_count++) {
            *hdrptr++ = '\n';
        }
        for (g_count = 0; g_count != 2; g_count++) {
            *hdrptr++ = ' ';
        }
        for (g_ptr = datestr; *g_ptr != 0; g_count++) {
            *hdrptr++ = *g_ptr++;
        }
        while (g_count != lstwidth - 11) {
            *hdrptr++ = ' ';
            g_count++;
        }
        sprintf(hdrptr, "Page %4u", pageno);
        while (*hdrptr != 0) {
            hdrptr++;
        }
        *hdrptr++ = '\n';
        *hdrptr++ = '\n';
        if (lstflags != 0) {
            for (g_count = 0; title[g_count] != '\n'; g_count++) {
                *hdrptr++ = title[g_count];
            }
            *hdrptr++ = '\n';
            for (g_count = 0; subttl[g_count] != '\n'; g_count++) {
                *hdrptr++ = subttl[g_count];
            }
            *hdrptr++ = '\n';
            *hdrptr++ = '\n';
            *hdrptr = 0;
            pageno++;
            lstline(hdrbuf);
            hdrptr = hdrbuf;
        }
    }
done:;
}

/*
 * Find an include file, first as named, then in each folder of the LIB
 * environment variable. The name found is left in incname.
 */
int findinc(name)
char *name;
{
    int i;
    int found;
    char *path;
    char sep;

    sep = ':';
    if ((found = exists(name, 0)) < 0) {
        path = getenv("LIB");
        if (hostdos) {
            sep = ';';
        }
        if (path != 0 && name != 0) {
            while (found < 0 && *path != 0) {
                i = 0;
                while (*path != 0 && *path != sep) {
                    incname[i++] = *path++;
                }
                if (*path == sep) {
                    path++;
                }
                if (incname[i - 1] != dirsep && *name != dirsep) {
                    incname[i] = dirsep;
                    i++;
                }
                incname[i] = 0;
                strcat(incname, name);
                found = exists(incname, 0);
            }
        }
    } else {
        strcpy(incname, name);
    }
    return found;
}

/*
 * Return 1 if the file can be opened, otherwise open's negative result.
 */
int exists(name, mode)
char *name;
int mode;
{
    int fd;

    if ((fd = open(name, mode)) >= 0) {
        close(fd);
        fd = 1;
    }
    return fd;
}

/*
 * Stop the assembly and delete the output files.
 */
void abortasm()
{
    kbstop = 0xFF;
    close(objfd);
    unlink(objfile);
    if (lstopnd == 1) {
        close(lstfd);
        unlink(lstfile);
    }
    quiet = 1;
}
