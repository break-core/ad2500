/*
 * The assembly run: names of the listing file, tables and buffers, the object
 * file header, both passes and the summary.
 *
 * Module at 07CC:0006 (linear 07CC6) in the target.
 */

#include <stdio.h>
#include "globals.h"
#include "evalvars.h"
#include "linevars.h"
#include "macvars.h"
#include "runvars.h"
#include "symptr.h"
#include "outvars.h"
#include "filevars.h"

/* Set to 1 for a report of the symbol table's size in MEMORY.USE */
#define MEMUSE 0

extern addval();
extern char *alloc();
extern asmlines();
extern close();
extern int copyfile();
extern int creatraw();
extern free();
extern char *getblk();
extern int getargs();
extern getdate();
extern initio();
extern initpas1();
extern initpas2();
extern initpass();
extern kbclear();
extern int lookup();
extern long lseek();
extern lstflush();
extern lsthead();
extern lsthelp();
extern lstline();
extern objcode();
extern objend2();
extern objflush();
extern objrec();
extern objsym2();
extern int openraw();
extern int read();
extern sectinit();
extern sectpas2();
extern sectrst();
extern int setext();
extern setlong();
extern symlist();
extern int write();

/* Text of the listing heading and the summary */
/* clang-format off */
char headsrc[] = "                       Input  Filename : ";
char headobj[] = "                       Output Filename : ";
char headmod[] = "                       Module Name     : ";
char sumlines[] = "\n\n\n           Lines Assembled :  ";
char sumerrs[] = "             Assembly Errors :  ";
/* clang-format on */

/* Assemble the source, once for each module in it */
assemble()
{
    struct sym *sp;
    int left;
    int bucket;
    int found;

nextmod:
    modopen = 0;
    modmore = 0;
    memerr = 0;
    objerror = 0;
    nblocks = 0;
    for (g_count = 0; g_count != MODNMLEN; g_count++) {
        modname[g_count] = 0;
    }
    initio();
    flag3269 = flag3268 >> 1;
    flag326b = flag326a >> 1;
    if (MEMUSE) {
        printf("\nMemory Usage Enabled\n");
    }

    if (ismodule == 0) {
        g_count = getargs();
        if (g_count != 0) {
            if (g_count == 1) {
                goto fatal;
            }
            if (g_count == 2) {
                goto diskerr;
            }
            if (g_count == 3) {
                goto nomem;
            }
        }

        /* Name the listing after the object file */
        g_index = 0;
        if (haslsdir == 1) {
            /* In the folder from the command line */
            lsdirsep = 0;
            g_index = 0;
            while (lstdir[g_index] != 0 && lstdir[g_index] != '\n') {
                lstfile[g_index] = lstdir[g_index];
                if (hostvms != 0 && lstdir[g_index] == dirsep) {
                    lsdirsep = 1;
                }
                g_index++;
            }
            if (hostvms == 0 && lsdirsep == 0) {
                if (lstfile[g_index - 1] != dirsep) {
                    lstfile[g_index] = dirsep;
                    g_index++;
                }
            } else if (lsdirsep != 0 && lstfile[g_index - 1] != dirsep &&
                       lstfile[g_index - 1] != ']') {
                lstfile[g_index] = dirsep;
                g_index++;
            }

            /* Find the extension, then the start of the name */
            found = g_count = 0;
            while (found == 0) {
                while (objfile[g_count] != '.' && objfile[g_count] != 0) {
                    if (hostvms != 0 && objfile[g_count] == '[') {
                        while (objfile[g_count] != ']') {
                            g_count++;
                        }
                    }
                    g_count++;
                }
                found = 1;
                if (objfile[g_count] == '.') {
                    g_index2 = g_count;
                    while (objfile[g_index2] != 0) {
                        if (objfile[g_index2] == dirsep) {
                            found = 0;
                            g_count++;
                        }
                        g_index2++;
                    }
                }
            }
            while (g_count != -1 && objfile[g_count] != ':' && objfile[g_count] != dirsep &&
                   objfile[g_count] != ']') {
                g_count--;
            }
            g_count++;
            while (objfile[g_count] != '.' && objfile[g_count] != 0) {
                if (hostvms != 0 && objfile[g_count] == '[') {
                    while (objfile[g_count] != ']') {
                        lstfile[g_index] = objfile[g_count];
                        g_index++;
                        g_count++;
                    }
                }
                lstfile[g_index] = objfile[g_count];
                g_index++;
                g_count++;
            }
        } else {
            found = g_count = 0;
            while (found == 0) {
                while (objfile[g_count] != '.' && objfile[g_count] != 0) {
                    if (hostvms != 0 && objfile[g_count] == '[') {
                        while (objfile[g_count] != ']') {
                            lstfile[g_index++] = objfile[g_count++];
                        }
                    }
                    lstfile[g_index] = objfile[g_count];
                    g_index++;
                    g_count++;
                }
                found = 1;
                if (objfile[g_count] == '.') {
                    g_index2 = g_count;
                    while (objfile[g_index2] != 0) {
                        if (objfile[g_index2] == dirsep) {
                            found = 0;
                            lstfile[g_index] = objfile[g_count];
                            g_index++;
                            g_count++;
                        }
                        g_index2++;
                    }
                }
            }
        }
        lstfile[g_index] = '\n';
        g_count = setext(lstfile, 'l', 's', 't');
        if (lstflags & 4) {
            lstfd = creatraw(lstfile, 0777);
            if (lstfd == -1) {
                printf("Can't Create Disk Listing File\n");
                goto diskerr;
            }
            close(lstfd);
            lstfd = openraw(lstfile, 2);
            lstopnd = 1;
        }
        lstfcond = lstflags;
        lstmode2 = lstmode;
    }

    /* Tables and buffers */
    lstflags = 0;
    lstmode = lstmode2;
    kbmask = 0x20;
    g_ptr = getblk(g_long = NBUCKETS * sizeof(struct bucket));
    if (memerr == 1) {
        goto nomem;
    }
    hashtab = g_ptr;
    g_ptr = getblk(g_long = MAXSECT * sizeof(struct sect));
    if (memerr == 1) {
        goto nomem;
    }
    secttab = g_ptr;
    srcbuf = alloc(g_long = 0x200A);
    if (memerr == 1) {
        goto nomem;
    }
    incbuf = alloc(g_long = 0x200A);
    if (memerr == 1) {
        goto nomem;
    }
    codebuf = alloc(g_long = 0xFF);
    if (memerr == 1) {
        goto nomem;
    }
    if (opt15d5 == 1 || opt15d6 == 1 || opt15d7 == 1) {
        codemark = alloc(g_long = 0xFF);
        if (memerr == 1) {
            goto nomem;
        }
    }
    objbuf = alloc(g_long = OBJLEN + 200);
    if (memerr == 1) {
        goto nomem;
    }
    objend = objbuf + OBJLEN;
    relbeg = alloc(g_long = 200);
    if (memerr == 1) {
        goto nomem;
    }
    relptr = relbeg;
    extbeg = alloc(g_long = 200);
    if (memerr == 1) {
        goto nomem;
    }
    extptr = extbeg;
    p1beg = alloc(g_long = 50);
    if (memerr == 1) {
        goto nomem;
    }
    p1end = p1beg;
    p2beg = alloc(g_long = 50);
    if (memerr == 1) {
        goto nomem;
    }
    p2end = p2beg;
    p5beg = alloc(g_long = 0x505);
    if (memerr == 1) {
        goto nomem;
    }
    p5end = p5beg;
    lstbuf = alloc(g_long = LSTLEN + 50);
    if (memerr == 1) {
        goto nomem;
    }
    lstptr = lstbuf;
    lstend = lstbuf + LSTLEN - 1;
    if (xrefon == 1) {
        xrefptr = alloc(g_long = 0x101E);
        if (memerr == 1) {
            goto nomem;
        }
        g_long = (long)xrefptr;
        *(long *)xrefbeg = g_long;
        *(long *)xrefptr = 0;
        xreflast = xrefptr;
        xrefptr += 8;
        xrefleft = 0x400;
    }
    srcline = alloc(g_long = 0x200);
    if (memerr == 1) {
        goto nomem;
    }
    hdrbuf = alloc(g_long = 0x200);
    if (memerr == 1) {
        goto nomem;
    }
    textblk = alloc(g_long = TEXTLEN);
    if (memerr == 1) {
        goto nomem;
    }
    textend = textblk + TEXTLEN;
    parmlist = alloc(g_long = FRAMELEN);
    if (memerr == 1) {
        goto nomem;
    }
    parmend = parmlist + FRAMELEN;
    macframe = alloc(g_long = FRAMELEN);
    if (memerr == 1) {
        goto nomem;
    }
    macfram0 = macframe;
    wordbuf = alloc(g_long = WORDLEN);
    if (memerr == 1) {
        goto nomem;
    }
    wordlim = wordbuf + WORDLEN;
    macspmin = alloc(g_long = MACSPLEN);
    if (memerr == 1) {
        goto nomem;
    }
    macsptop = macspmin + MACSPLEN;
    sectbase = alloc(g_long = 0x400) + 8;
    if (memerr == 1) {
        goto nomem;
    }
    g_ptr = sectbase;
    g_ptr += 0x3F0;
    secttop = g_ptr;
    loctop = locnew = alloc(g_long = LOCBLKSZ);
    locbeg = locnew;
    if (memerr == 1) {
        goto nomem;
    }
    g_long = 0;
    *(long *)locnew = g_long;
    locnext = locnew + LOCHDR;
    locblk = locnew;
    locfirst = locnext;
    *locnext = LOCSTOP;
    hashtab['$'].blk[0] = alloc(g_long = SYMPERBLK * sizeof(struct sym));
    if (memerr == 1) {
        goto nomem;
    }
    initpas1();
    initpass();
    sectinit();
    sectrst();
    *locfirst = LOCSTOP;

    /* Header of the object file, with room for the numbers known at the end */
    codeptr = codebuf;
    *codeptr++ = 'Z';
    *codeptr++ = flag3266;
    *codeptr++ = flag3268;
    *codeptr++ = flag326a;
    for (g_count = 0; g_count != 12; g_count++) {
        *codeptr++ = 0;
    }
    codeptr++;
    codeptr++;
    codeptr++;
    for (g_count = 0; g_count != 40; g_count++) {
        *codeptr++ = 0;
    }
    objcode();
    if (objerror == 1) {
        goto diskerr;
    }
    codeptr = codebuf;
    for (g_count = 0; g_count != 4; g_count++) {
        *codeptr++ = 0;
    }
    for (g_count = 0; g_count != 4; g_count++) {
        *codeptr++ = 0;
    }
    for (g_count = 0; g_count != 4; g_count++) {
        *codeptr++ = 0;
    }
    for (g_count = 0; g_count != 32; g_count++) {
        *codeptr++ = 0;
    }
    for (g_count = 0; g_count != 212; g_count++) {
        *codeptr++ = 0;
    }
    objcode();
    if (objerror == 1) {
        goto diskerr;
    }
    codeptr = codebuf;
    codeptr += 2;
    objcode();
    if (objerror == 1) {
        goto diskerr;
    }
    codeptr = codebuf;
    if (ismodule == 0) {
        lsthelp();
    }

    /* Pass 1 */
    asmlines();
    *hdrbuf = 0;
    hdrptr = hdrbuf;
    if (objerror == 1) {
        goto diskerr;
    }
    if (memerr == 1) {
        goto nomem;
    }
    if (flag1611 != 0) {
        goto fatal;
    }
    if ((kbstop & 0xFF) == 0xFF) {
        goto done;
    }
    if (flag1616 != 0) {
        goto done;
    }
    if (modopen != 0 && modmore == 0) {
        printf("\nMissing 'ENDMOD' directive detected at end of file.  Assembly Terminated.\n\n");
        goto fatal;
    }

    /* The packed object file has the same name with the extension PAK */
    g_count = 0;
    while (objfile[g_count] != 0) {
        pakname[g_count] = objfile[g_count];
        g_count++;
    }
    while (pakname[g_count] != '.') {
        g_count--;
    }
    g_count++;
    pakname[g_count++] = 'p';
    pakname[g_count++] = 'a';
    pakname[g_count++] = 'k';
    pakname[g_count] = 0;
    if (ismodule != 0 && modmore == 0) {
        quiet = 1;
        lstmode = 1;
    }
    if (fromcmd != 0 && ismodule != 0 && nolstopt != 0) {
        lstmode2 = 1;
        lstmode = 1;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        secttab[cursect].loc[g_count] = locctr[g_count];
        secttab[cursect].off[g_count] = sectoff[g_count];
    }
    secttab[cursect].f43 = flag3294;

    /* Write the sections */
    if (objfmt == 1) {
        objflush();
        if (objerror == 1) {
            goto diskerr;
        }
        sectpos = lseek(objfd, 0L, 1);
        *codeptr++ = nsect;
        for (g_count = 0; g_count != nsect; g_count++) {
            if (flag32c6 != 0 || autoeven != 0) {
                if (secttab[g_count].off[0] & 1) {
                    g_long = 1;
                    addval(secttab[g_count].loc, g_long, 10);
                    fcarry = 1;
                    for (g_index = 0; g_index != 10; g_index++) {
                        itemp = secttab[g_count].off[g_index];
                        itemp &= 0xFF;
                        itemp += fcarry;
                        secttab[g_count].off[g_index] = itemp;
                        if ((itemp & 0x100) == 0x100) {
                            fcarry = 1;
                        } else {
                            fcarry = 0;
                        }
                    }
                }
            }
            for (g_index2 = 0; g_index2 != SYMLEN; g_index2++) {
                *codeptr++ = secttab[g_count].name[g_index2];
            }
            for (g_index2 = 0; g_index2 != 10; g_index2++) {
                *codeptr++ = secttab[g_count].val[g_index2];
            }
            for (g_index2 = 0; g_index2 != 2; g_index2++) {
                *codeptr++ = secttab[g_count].seg[g_index2];
            }
            g_index3 = 0;
            for (g_index2 = 0; g_index2 != 10; g_index2++) {
                *codeptr++ = secttab[g_count].off[g_index2];
                g_index3 |= secttab[g_count].off[g_index2];
            }
            if (g_index3 != 0) {
                secttab[g_count].flags |= 1;
            }
            *codeptr++ = secttab[g_count].flags;
            objcode();
            if (objerror == 1) {
                goto diskerr;
            }
            codeptr = codebuf;
        }
        codeptr = codebuf;
        *codeptr++ = 4;
        *codeptr++ = 0;
        objcode();
        if (objerror == 1) {
            goto diskerr;
        }
        codeptr = codebuf;
        p2end = p2beg;
        *p2end++ = 5;
        for (g_count = 0; g_count != 2; g_count++) {
            *p2end++ = 0;
        }
        for (g_count = 0; g_count != 10; g_count++) {
            *p2end++ = 0;
        }
        objrec();
        codeptr = codebuf;
    } else if (objfmt == 2) {
        objsym2();
    }
    if (lstreloc != 0) {
        /* Tell the linker the name of the listing */
        p5end = p5beg;
        *p5end++ = 10;
        g_count = 0;
        while (lstfile[g_count] != 0) {
            *p5end++ = lstfile[g_count];
            g_count++;
        }
        *p5end++ = 0;
        objrec();
        p5end = p5beg;
    }

    /* Heading of the listing */
    if (lstmode == 1) {
        lstflags = 0;
    } else {
        lstflags = lstfcond & 0xFE;
    }
    kbmask = 1;
    hdrptr = hdrbuf;
    lstlines = pagelen + 1;
    pass = 2;
    pageno = 1;
    lsthead();
    lstflags = lstfcond | 1;
    g_ptr = lsttitle;
    while (*g_ptr != 0) {
        *hdrptr++ = *g_ptr++;
    }
    g_ptr = lstrule;
    while (*g_ptr != 0) {
        *hdrptr++ = *g_ptr++;
    }
    g_ptr = headsrc;
    while (*g_ptr != 0) {
        *hdrptr++ = *g_ptr++;
    }
    g_ptr = srcname;
    while (*g_ptr != 0) {
        *hdrptr++ = *g_ptr++;
    }
    *hdrptr++ = '\n';
    g_ptr = headobj;
    while (*g_ptr != 0) {
        *hdrptr++ = *g_ptr++;
    }
    if (ismodule == 0) {
        g_ptr = objfile;
    } else {
        g_ptr = pakname;
    }
    while (*g_ptr != 0) {
        *hdrptr++ = *g_ptr++;
    }
    *hdrptr++ = '\n';
    if (ismodule != 0) {
        g_ptr = headmod;
        while (*g_ptr != 0) {
            *hdrptr++ = *g_ptr++;
        }
        g_ptr = modname;
        while (*g_ptr != 0) {
            *hdrptr++ = *g_ptr++;
        }
        *hdrptr++ = '\n';
    }
    if (lstreloc != 0) {
        *hdrptr = 0;
        if (quiet != 0) {
            lstflags &= 0xFE;
        }
        lstline(hdrbuf);
        hdrptr = hdrbuf;
        lstflush();
        lstpos = lseek(lstfd, 0L, 1);
        *p5end++ = 13;
        g_long = lstpos;
        for (g_index = 0; g_index != 4; g_index++) {
            *p5end++ = g_long;
            g_long >>= 8;
        }
        for (g_count = 0; g_count != 80; g_count++) {
            *hdrptr++ = ' ';
        }
        *hdrptr++ = '\n';
    }
    *hdrptr++ = '\n';
    *hdrptr++ = '\n';
    *hdrptr = 0;
    if (quiet != 0) {
        lstflags &= 0xFE;
    }
    lstline(hdrbuf);
    if (lstmode == 2) {
        lstflags = lstfcond;
        kbmask = 1;
    } else {
        lstflags = 0;
        kbmask = 1;
    }

    /* Pass 2 */
    initpas2();
    initpass();
    sectpas2();
    sectrst();
    lstlines = topmarg + 15;
    if (lstreloc != 0) {
        lstlines++;
    }
    asmlines();
    *hdrbuf = 0;
    hdrptr = hdrbuf;
    if (objerror == 1) {
        goto diskerr;
    }
    if (memerr == 1) {
        goto nomem;
    }
    if (flag1611 != 0) {
        goto fatal;
    }
    if ((kbstop & 0xFF) == 0xFF) {
        goto done;
    }
    if (flag1616 != 0) {
        goto done;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        secttab[cursect].loc[g_count] = locctr[g_count];
        secttab[cursect].off[g_count] = sectoff[g_count];
    }
    secttab[cursect].f43 = flag3294;
    relptr = relbeg;
    extptr = extbeg;

    /* Pad sections to an even length */
    if (flag32c6 != 0 || autoeven != 0) {
        for (g_count = 0; g_count != nsect; g_count++) {
            if (secttab[g_count].loc[0] & 1) {
                codeptr = codebuf;
                p1end = p1beg;
                p2end = p2beg;
                *p1end++ = 4;
                *p1end++ = g_count;
                *p2end++ = 5;
                for (g_index = 0; g_index != 2; g_index++) {
                    *p2end++ = secttab[g_count].locseg[g_index];
                }
                for (g_index = 0; g_index != 10; g_index++) {
                    *p2end++ = secttab[g_count].loc[g_index];
                }
                g_long = 1;
                addval(secttab[g_count].loc, g_long, 10);
                fcarry = 1;
                for (g_index = 0; g_index != 10; g_index++) {
                    itemp = secttab[g_count].off[g_index];
                    itemp &= 0xFF;
                    itemp += fcarry;
                    secttab[g_count].off[g_index] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        fcarry = 1;
                    } else {
                        fcarry = 0;
                    }
                }
                *codeptr++ = 0;
                objrec();
            }
        }
    }

    /* Write the entry address and the external symbols */
    if (objfmt == 1) {
        if (hasentry == 1) {
            *objptr++ = 6;
            for (g_count = 0; g_count != 2; g_count++) {
                *objptr++ = entseg[g_count];
            }
            for (g_count = 0; g_count != 10; g_count++) {
                *objptr++ = entval[g_count];
            }
            *objptr++ = enttype;
            if (enttype == 2) {
                *objptr++ = entsect;
            }
        }
        if (lstreloc != 0 && xrefon != 0) {
            *objptr++ = 15;
        }
        *objptr++ = 0x7E;
        objflush();
        if (objerror == 1) {
            goto diskerr;
        }
        codeptr = codebuf;
        extpos = lseek(objfd, 0L, 1);
        nexts += cnt1622;
        *codeptr++ = nexts;
        *codeptr++ = nexts >> 8;
        objcode();
        if (objerror == 1) {
            goto diskerr;
        }
        codeptr = codebuf;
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
                    if (sp->f2d & 0x10) {
                        for (g_index2 = 0; g_index2 != sizeof(struct sym); g_index2++) {
                            *codeptr++ = sp->name[g_index2];
                        }
                        objcode();
                        if (objerror == 1) {
                            goto diskerr;
                        }
                        codeptr = codebuf;
                    }
                    sp++;
                } while ((left -= 1) != 0);
            }
        }
        objflush();
        if (objerror == 1) {
            goto diskerr;
        }
        codeptr = codebuf;
    }
    symlist();
    if ((kbstop & 0xFF) == 0xFF) {
        goto done;
    }

    /* Fill in the header */
    if (objfmt == 1) {
        *codeptr++ = 0x7F;
        objcode();
        objflush();
        endpos = lseek(objfd, 0L, 1);
        if (objerror == 1) {
            goto diskerr;
        }
        codeptr = codebuf;
        lseek(objfd, hdrpos + 4, 0);
        *codeptr++ = extpos;
        *codeptr++ = extpos >> 8;
        *codeptr++ = extpos >> 16;
        *codeptr++ = extpos >> 24;
        *codeptr++ = sectpos;
        *codeptr++ = sectpos >> 8;
        *codeptr++ = sectpos >> 16;
        *codeptr++ = sectpos >> 24;
        if (symsout != 0) {
            *codeptr++ = sympos;
            *codeptr++ = sympos >> 8;
            *codeptr++ = sympos >> 16;
            *codeptr++ = sympos >> 24;
        } else {
            *codeptr++ = 0;
            *codeptr++ = 0;
            *codeptr++ = 0;
            *codeptr++ = 0;
        }
        *codeptr++ = flag3267;
        *codeptr++ = recsize;
        *codeptr++ = fillchar;
        for (g_count = 0; g_count != 40; g_count++) {
            *codeptr++ = linkopts[g_count];
        }
        g_index = codeptr - codebuf;
        g_count = write(objfd, codebuf, g_index);
        if (g_count != g_index) {
            goto diskerr;
        }
        lseek(objfd, hdrpos + 0x13B, 0);
        codebuf[0] = extnext & 0xFF;
        codebuf[1] = extnext >> 8;
        g_count = write(objfd, codebuf, 2);
        if (g_count != 2) {
            goto diskerr;
        }

        /* Write the external symbols again with their final values */
        xrefoff = 1;
        keepf30 = 1;
        for (g_count = 0; g_count != extnext; g_count++) {
            g_index = read(objfd, codebuf, sizeof(struct sym));
            if (g_index != sizeof(struct sym)) {
                goto diskerr;
            }
            g_ptr = codebuf;
            for (g_index = 0; g_index != sizeof(struct sym); g_index++) {
                value[g_index] = *g_ptr++;
            }
            value[g_index] = 0;
            isext[opnum] = 0;
            g_index = lookup(value);
            lseek(objfd, -59L, 1);
            g_index = write(objfd, cursym, sizeof(struct sym));
            if (g_index != sizeof(struct sym)) {
                goto diskerr;
            }
        }
    } else if (objfmt == 2) {
        objend2();
        g_index = objptr - objbuf;
        g_count = write(objfd, objbuf, g_index);
        if (g_count != g_index) {
            goto diskerr;
        }
    }

    /* Summary */
    lstmode = 2;
    lstflags |= 1;
    if (lstopnd == 1) {
        lstflags |= 4;
    }
    if (lstfcond & 2) {
        lstflags |= 2;
    }
    if (quiet != 0) {
        lstflags &= 0xFE;
    }
    hdrptr = hdrbuf;
    if (lstlines >= pagelen) {
        *hdrptr++ = '\f';
        *hdrptr++ = '\n';
        *hdrptr++ = '\n';
        pageno++;
    }
    g_ptr = sumlines;
    while (*g_ptr != 0) {
        *hdrptr++ = *g_ptr++;
    }
    sprintf(hdrptr, "%u", lineno);
    while (*hdrptr != 0) {
        hdrptr++;
    }
    g_ptr = sumerrs;
    while (*g_ptr != 0) {
        *hdrptr++ = *g_ptr++;
    }
    sprintf(hdrptr, "%d", nerrors);
    while (*hdrptr != 0) {
        hdrptr++;
    }
    for (g_count = 0; g_count != 3; g_count++) {
        *hdrptr++ = '\n';
    }
    *hdrptr = 0;
    lstline(hdrbuf);
    if (ismodule != 0) {
        hdrptr = hdrbuf;
        modnerr += nerrors;
        sprintf(hdrptr, "           Total Assembly Error Count :  %d", modnerr);
        while (*hdrptr != 0) {
            hdrptr++;
        }
        for (g_count = 0; g_count != 3; g_count++) {
            *hdrptr++ = '\n';
        }
        *hdrptr = 0;
        lstline(hdrbuf);
    }

    /* An even number of pages keeps the next listing on the front of a sheet */
    hdrptr = hdrbuf;
    *hdrptr++ = '\f';
    if (lstflags & 6) {
        if ((pageno & 1) == 0) {
            *hdrptr++ = '\f';
        }
    }
    *hdrptr = 0;
    lstline(hdrbuf);
    if (lstopnd == 1) {
        if (lstptr != lstbuf) {
            write(lstfd, lstbuf, lstptr - lstbuf);
        }
    }
    if (MEMUSE) {
        /* Only the texts of this block are left in the target, so its code is a reconstruction */
        memfp = fopen("memory.use", "w");
        if (memfp == NULL) {
            printf("Can't Create File 'memory_usage'\n");
        } else {
            for (g_count = 0; g_count != NBUCKETS; g_count++) {
                fprintf(
                    memfp,
                    "Table Index = %5u, Buffers Allocated = %5u, Symbols in Last Buffer = %5u\n",
                    g_count, hashtab[g_count].nblk, hashtab[g_count].last);
            }
            fclose(memfp);
        }
    }
    goto done;

nomem:
    printf("\n\nNot Enough Memory\n\n");
    goto fatal;

diskerr:
    printf("\nSystem Error.  Disk May Be Full\n\n");
    goto fatal;

done:
    setlong();
    if (modmore != 0 && ismodule != 0) {
        /* Finish the module and go on with the next one */
        if (hostvms == 0) {
            lseek(srcfd, modnext, 0);
        } else {
            fseek(srcfp, modnext, 0);
        }
        modsize = endpos - hdrpos;
        lseek(objfd, hdrpos, 0);
        *codebuf = '\\';
        g_count = write(objfd, codebuf, 1);
        if (g_count != 1) {
            goto diskerr;
        }
        lseek(objfd, hdrpos + 0x3F, 0);
        codebuf[0] = endpos;
        codebuf[1] = endpos >> 8;
        codebuf[2] = endpos >> 16;
        codebuf[3] = endpos >> 24;
        codebuf[4] = modsize;
        codebuf[5] = modsize >> 8;
        codebuf[6] = modsize >> 16;
        codebuf[7] = modsize >> 24;
        for (g_count = 0; g_count != MODNMLEN; g_count++) {
            *(codebuf + 8 + g_count) = modname[g_count];
        }
        g_count = write(objfd, codebuf, 40);
        if (g_count != 40) {
            goto diskerr;
        }
        hdrpos = endpos;
        lseek(objfd, endpos, 0);
        for (g_count = 0; g_count != nblocks; g_count++) {
            free(blocks[g_count]);
        }
        goto nextmod;
    }
    close(lstfd);
    close(objfd);
    if (ismodule != 0) {
        g_count = copyfile(objfile, pakname);
        if (g_count != 0) {
            goto diskerr;
        }
    }
    return;

fatal:
    nerrors = 1;
    setlong();
}

/* Set up the tables for pass 1 */
initpas1()
{
    pass = 1;
    for (g_count = 0; g_count != NBUCKETS; g_count++) {
        hashtab[g_count].last2 = hashtab[g_count].last = 0;
        hashtab[g_count].nblk = -1;
    }

    /* Enter the symbol $ */
    g_ptr = hashtab['$'].blk[0];
    for (g_count = 0; g_count != sizeof(struct sym); g_count++) {
        value[g_count] = 0;
    }
    value[0] = '$';
    for (g_count = 0; g_count != sizeof(struct sym); g_count++) {
        *g_ptr++ = value[g_count];
    }
    hashtab['$'].nblk++;
    hashtab['$'].last++;
    hashtab['$'].last2++;
    hashtab['$'].next = hashtab['$'].blk[0] + 1;

    /* First range of local labels */
    loctop = locnew = locbeg;
    locend = locnew + LOCEND;
    locnext = locnew + LOCHDR;
    *locnext = LOCSTOP;
    locnext[1] = 0;
    locnext[2] = 0;
    locnext += sizeof(struct sym);
    locblk = locnew;
    locfirst = locnext;

    objptr = objbuf;
    extnext = 0;
    for (g_count = 0; g_count != NMACTAB; g_count++) {
        mactab[g_count] = 0;
        mactab2[g_count] = 0;
    }
    macfull = 0;
    hasentry = 0;
    getdate();
    kbclear();
    for (g_count = 0; g_count != 40; g_count++) {
        linkopts[g_count] = 0;
    }
    for (g_count = 0; g_count != 7; g_count++) {
        symbit8[g_count] = 0;
        symb10[g_count] = 0;
    }
    pageno = 1;
}

/* Set the state both passes start with */
initpass()
{
    g_ptr = hashtab['$'].blk[0];
    g_ptr[SYMF2D] = g_ptr[SYMF2D] | 1;
    for (g_count = 0; g_count != 31; g_count++) {
        condstk[g_count] = 0;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        locctr[g_count] = 0;
        sectoff[g_count] = 0;
        entval[g_count] = 0;
    }
    for (g_count = 0; g_count != 2; g_count++) {
        locseg[g_count] = 0;
        entseg[g_count] = 0;
    }
    flag32c6 = 0;
    autoeven = 0;
    enttype = 1;
    entsect = 0;
    cursect = 0;
    secttype = 0;
    sectflag = 0;
    srceof = 0;
    *srcbuf = 0x1A;
    srcptr = srcbuf;
    relptr = relbeg;
    extptr = extbeg;
    macsp = macsptop;
    sectsp = secttop;
    *sectsp = cursect;
    sectsp--;

    /* The frame below the first macro call */
    g_ptr = macframe;
    *(long *)g_ptr = 0;
    g_ptr += 8;
    *(long *)g_ptr = 0;
    g_ptr += 8;
    *(long *)g_ptr = 0;
    g_ptr += 8;
    *(long *)g_ptr = 0;
    g_ptr += 8;
    *(long *)g_ptr = 0;
    g_ptr += 8;
    *g_ptr++ = 0;
    *g_ptr++ = 0;
    *g_ptr++ = 0;
    *g_ptr++ = 0;
    *g_ptr++ = 0;
    *g_ptr++ = 0;
    *g_ptr++ = 0;
    *g_ptr = '\n';
    mactext = 0;
    textptr = textblk + 8;
    iflevel = 0;
    elslevel = 0;
    condflag = 0;
    incomm = 0;
    commend = 0;
    signok = 0;
    defradix = 0;
    radix = 0;
    flag3290 = 0;
    lineno = 0;
    nerrors = 0;
    absmode = 0;
    incflag = 0;
    macfirst = 0;
    macdef = 0;
    macexp = 0;
    maccount = 0;
    flag329e = 0;
    lsterror = 0;
    eofflag = 0;
    modmore = 0;
    condlst = 1;
    asclst = 1;
    symcount = 1;
    lstmac = 1;
    lstlines = 0;
    formfeed = 0;
    delim1 = 0;
    delim2 = 0;
    delimset = 0;
    haslocal = 0;
    locok = 0;
    title[0] = '\n';
    subttl[0] = '\n';
    g_ptr = relmark;
    for (g_count = 0; g_count != 0xFF; g_count++) {
        *g_ptr++ = 0;
    }
}

/* Go back to the start of the source, or of the module, for pass 2 */
initpas2()
{
    if (hostvms == 0) {
        if (modmore != 0 && ismodule != 0) {
            /* Search backwards for the line before MODULE */
            g_long = lseek(srcfd, modbeg, 0);
            while (g_long != 0) {
                read(srcfd, &g_char, 1);
                if (g_char == '\n') {
                    if (hostdos == 0) {
                        lseek(srcfd, -1L, 1);
                        goto tables;
                    }
                    lseek(srcfd, -2L, 1);
                    goto tables;
                }
                g_long = lseek(srcfd, -2L, 1);
            }
        } else if (modmore == 0 && ismodule != 0) {
            lseek(srcfd, modnext, 0);
        } else {
            lseek(srcfd, 0L, 0);
        }
    } else {
        if (modmore != 0 && ismodule != 0) {
            g_count = 150;
            fseek(srcfp, modbeg, 0);
            while (g_count != 0) {
                fread(&g_char, 1, 1, srcfp);
                if (g_char == '\n') {
                    fseek(srcfp, -1L, 1);
                    goto tables;
                }
                fseek(srcfp, -2L, 1);
                g_count--;
            }
        } else if (modmore == 0 && ismodule != 0) {
            fseek(srcfp, modnext, 0);
        } else {
            fseek(srcfp, 0L, 0);
        }
    }

tables:
    for (g_count = 0; g_count != NBUCKETS; g_count++) {
        hashtab[g_count].nblk2 = hashtab[g_count].last2 = 0;
        hashtab[g_count].next = hashtab[g_count].blk[0];
    }
    hashtab['$'].last2++;
    hashtab['$'].next = hashtab['$'].blk[0] + 1;
    loctop = locnew = locbeg;
    locend = locnew + LOCEND;
    locnext = locnew + LOCHDR;
    itemp = locnext[1];
    itemp &= 0xFF;
    itemp2 = locnext[2];
    itemp2 &= 0xFF;
    itemp2 <<= 8;
    itemp |= itemp2;
    itemp--;
    locnext[1] = itemp;
    locnext[2] = itemp >> 8;
    locnext += sizeof(struct sym);
    locblk = locnew;
    locfirst = locnext;
    nexts = 0;
    xrefcols = (lstwidth - (flag3268 + 32 + flag326a + 15)) / 7;
}
