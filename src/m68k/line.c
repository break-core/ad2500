/*
 * Main line loop and labels.
 *
 * Module at 0A52:000E (linear 0A52E) in the target.
 */

#include "globals.h"
#include "evalvars.h"
#include "linevars.h"
#include "symptr.h"
#include "outvars.h"
#include "filevars.h"

extern abortasm();
extern addval();
extern char *alloc();
extern clrval();
extern int endword();
extern errextra();
extern erridch();
extern errlocal();
extern errmnem();
extern errmult();
extern errnoc();
extern errphase();
extern int finddir();
extern int findop();
extern getsrc();
extern char letter();
extern lineinit();
extern int lookup();
extern lsthead();
extern lstline();
extern int maccall();
extern macread();
extern macstore();
extern objrec();
extern printf();
extern putaddr();
extern putcode();
extern puthex();
extern putlno();
extern putmore();
extern readline();
extern int setsect();
extern skipws();

/* Assemble lines until the end of the source */
asmlines()
{
next:
    if (flag1611 != 0) {
        goto done;
    }

    /* Finish the line before this one. Pass 1 counts its code, pass 2 writes it */
    if (pass == 1) {
        fcarry = 0;
        itemp = codeptr - codebuf;
        if (itemp != 0) {
            flag3294 = 1;
            for (g_count = 0; g_count != 10; g_count++) {
                itemp2 = sectoff[g_count];
                itemp2 = (itemp & 0xFF) + (itemp2 & 0xFF) + fcarry;
                sectoff[g_count] = itemp2;
                if ((itemp2 & 0x100) == 0x100) {
                    fcarry = 1;
                } else {
                    fcarry = 0;
                }
                itemp = 0;
            }
        }
    } else {
        objrec();
        if (objerror == 1) {
            goto done;
        }
        if (lstreloc != 0) {
            g_ptr = relmark;
            for (g_count = 0; g_count != 0xFF; g_count++) {
                *g_ptr++ = 0;
            }
        }
    }
    codeptr = codebuf;
    relptr = relbeg;
    extptr = extbeg;
    p1end = p1beg;
    p5end = p5beg;

    /* Get the next line */
    nolist = lineerr = 0;
    if (macexp == 1) {
        macread();
        if (objerror == 1) {
            goto done;
        }
    } else {
        getsrc();
        if (srceof == 1) {
            goto done;
        }
    }
    if (objerror == 1) {
        goto done;
    }
    lineptr = srcline;
    lineno++;
    hdrptr = hdrbuf;
    if (commend == 1) {
        commend = incomm = 0;
    }
    for (g_count = 0; g_count != 7; g_count++) {
        isext[g_count] = 0;
        symflag[g_count] = 0;
        oplow[g_count] = 0;
        ophigh[g_count] = 0;
        opupper[g_count] = 0;
        symb2d[g_count] = 0;
        symb32[g_count] = 0;
    }
    label[0] = flag32cd = macline = flag32c8 = namflag = flag32b6 = flag32b5 = opstart = flag32ab =
        xrefoff = haslabel = flag3293 = signok = flag3282 = condline = showequ = flag327f = tryhex =
            formfeed = noopnd = wordfmt = bytefmt = flag327a = noaddr = nocode = 0;
    opnum = 1;
    linebeg = lineptr;
    lineinit();
    lsthead();
    if ((kbstop & 0xFF) == 0xFF) {
        goto done;
    }
    if (macdef == 1) {
        macstore();
        goto lineend;
    }

    /* The symbol $ holds the location of the line */
    g_ptr2 = (char *)hashtab['$'].blk[0];
    g_ptr = g_ptr2 + SYMLEN;
    for (g_count = 0; g_count != 10; g_count++) {
        *g_ptr++ = locctr[g_count];
    }
    g_ptr = g_ptr2 + SYMSEG;
    for (g_count = 0; g_count != 2; g_count++) {
        *g_ptr++ = locseg[g_count];
        valseg[g_count] = locseg[g_count];
    }
    g_ptr2[SYMSECT] = cursect;

    /* Inside a COMMENT block, look for the character that ends it */
    if (incomm == 1) {
        while (*lineptr != '\n') {
            if (*lineptr == commch) {
                commend = 1;
                goto comment;
            }
            lineptr++;
        }
        goto comment;
    }

    g_ptr = value;
    g_count = 0;
    g_index2 = *lineptr;
    switch (g_index2) {
    case '.':
        goto operatn;
    case ' ':
    case '\t':
        break;
    default:
        goto column1;
    }

    /* The line starts with a blank. A name with a colon is still a label */
    skipws();
    g_count = SYMLEN + 1;
nextch:
    g_index2 = *lineptr;
    lineptr++;
    switch (g_index2) {
    case ' ':
    case '\t':
    case '*':
    case ';':
    case '\n':
        lineptr = linebeg;
        goto operatn;
    case ':':
        addsym();
        if (memerr == 1) {
            goto done;
        } else {
            goto operatn;
        }
    }
    *g_ptr++ = g_index2;
    if ((g_count -= 1) != 0) {
        goto nextch;
    } else {
        /* Too long, look for the colon behind the name */
        g_index = 0;
        while (g_index != 1) {
            g_char = *lineptr;
            lineptr++;
            if (g_char == '\t' || g_char == '\n' || g_char == ';' || g_char == ' ') {
                g_index = 1;
            }
        }
        lineptr -= 2;
        if (*lineptr != ':') {
            lineptr = linebeg;
            goto operatn;
        }
        lineptr++;
        addsym();
        if (memerr == 1) {
            goto done;
        } else {
            goto operatn;
        }
    }

/* A name in the first column is a label */
column1:
    g_ptr = value;
    g_char = *lineptr;
    if (g_char == '\n') {
        noaddr = 1;
        goto lineend;
    }
    if (g_char == '*') {
        goto comment;
    }
    if (g_char == ';') {
        goto comment;
    }
    lineptr++;
    goto labchar;

comment:
    noaddr = 1;
    lineptr = linebeg;
    goto listing;

labchar:
    *g_ptr++ = g_char;
    g_count++;
    if (g_count == SYMLEN + 1) {
        /* Too long, skip the rest of the name */
        g_index = 0;
        while (g_index != 1) {
            g_char = *lineptr;
            lineptr++;
            if (g_char == ':') {
                addsym();
                if (memerr == 1) {
                    goto done;
                }
                goto operatn;
            }
            if (g_char == '\t' || g_char == '\n' || g_char == ';' || g_char == ' ') {
                lineptr--;
                addsym();
                if (memerr == 1) {
                    goto done;
                }
                goto operatn;
            }
        }
    }
    g_char = *lineptr;
    if (g_char == ' ' || g_char == '\t' || g_char == '\n') {
        addsym();
        if (memerr == 1) {
            goto done;
        }
        goto operatn;
    }
    lineptr++;
    if (g_char != ':') {
        goto labchar;
    }
    addsym();
    if (memerr == 1) {
        goto done;
    }

/* The mnemonic, macro name or directive */
operatn:
    g_ptr = value;
    skipws();
    g_char = *lineptr;
    if (g_char == '\n') {
        goto labonly;
    }
    lineptr++;
    if (g_char == '*') {
        goto remark;
    }
    if (g_char == ';') {
    remark:
        noaddr = 1;
    labonly:
        g_char = condstk[0] & 1;
        if (g_char != 0) {
            goto listing;
        }
        if (haslabel != 0 && flag32c6 != 0) {
            alignpc(1);
        }
        if (lstreloc == 0) {
            goto listing;
        }
        macline = 1;
        goto listing;
    }
    g_count = 0;
opchar:
    *g_ptr++ = g_char;
    g_count++;
    if (g_count == SYMLEN + 1) {
        g_index = 0;
        while (g_index != 1) {
            g_char = *lineptr;
            lineptr++;
            if (g_char == '\t' || g_char == '\n' || g_char == ';' || g_char == ' ') {
                g_index = 1;
            }
        }
        lineptr--;
        goto pad;
    }
    g_char = *lineptr;
    lineptr++;
    if (g_char == ' ' || g_char == '\t' || g_char == ';') {
        goto pad;
    }
    if (g_char != '\n') {
        goto opchar;
    }
    lineptr--;
pad:
    g_count = 60 - (g_ptr - value);
    while (g_count != 0) {
        *g_ptr++ = 0;
        g_count--;
    }
    for (g_count = 0; g_count != SYMLEN; g_count++) {
        mnemonic[g_count] = value[g_count];
    }
    skipws();
    linepos = lineptr;
    for (g_count = 0; value[g_count] != 0; g_count++) {
        value[g_count] = letter(value[g_count]);
    }
    if ((condstk[0] & 1) == 1) {
        goto direct;
    }
    if (macfirst == 0) {
        g_count = findop();
        if (g_count == 1) {
            if (flag329e != 1) {
                goto lineend;
            }
            flag329e = 0;
            clrval();
            goto operatn;
        }
        g_count = maccall();
        if (g_count == 1) {
            macline = 1;
            goto lineend;
        }
    } else {
        g_count = maccall();
        if (g_count == 1) {
            macline = 1;
            goto lineend;
        }
        g_count = findop();
        if (g_count == 1) {
            if (flag329e != 1) {
                goto lineend;
            }
            flag329e = 0;
            clrval();
            goto operatn;
        }
    }

direct:
    g_count = finddir();
    if (g_count == 0) {
        if ((condstk[0] & 1) == 0) {
            /* The name of a section selects it */
            symok = 1;
            g_ptr = mnemonic;
            if (*g_ptr == '.') {
                g_ptr++;
            }
            g_count = lookup(g_ptr);
            if (g_count == 1 && (cursym->f2d & 0x20)) {
                cursym2 = cursym;
                setsect();
            } else {
                errmnem();
            }
        } else {
            noaddr = noopnd = 1;
        }
    }
    if (flag1616 != 0) {
        return;
    }

/* Only a comment may follow the operands */
lineend:
    if (noopnd != 0) {
        g_char = *lineptr;
        if (g_char == '\t' || g_char == '\n' || g_char == ';' || g_char == ' ') {
            goto listing;
        }
        lineptr--;
        g_char = *lineptr;
        if (g_char != '\t' && g_char != '\n' && g_char != ';' && g_char != ' ') {
            errextra();
        }
    }
    g_char = *lineptr;
    if (g_char != '\t' && g_char != '\n' && g_char != ';' && g_char != ' ') {
        errextra();
    }

listing:
    if (codeptr != codebuf && (secttype & 0x18)) {
        errnoc();
    }
    if ((lineerr == 1 && pass == 1 && quiet == 0) || (lineerr == 1 && pass == 2) || flag1611 != 0) {
        goto list;
    }
    if (nolist == 0 && (flag327a == 1 || lstflags != 0)) {
        if (!(condstk[0] & 1)) {
            goto list;
        }
        if (condlst == 1) {
            goto list;
        } else {
            ;
        }
    }

    /* The line isn't listed, so only move the location counter */
    while (*lineptr != '\n') {
        lineptr++;
    }
    lineptr++;
    g_long = codeptr - codebuf;
    addval(locctr, g_long, 10);
    goto next;

list:
    putlno();
    putaddr();
    morecode = 0;
    colsleft = codecols;
    if (condline == 1) {
        /* Show the nesting level of the conditional */
        *hdrptr++ = '[';
        puthex(iflevel);
        *hdrptr++ = ']';
        colsleft -= 4;
        while (colsleft != 0) {
            *hdrptr++ = ' ';
            colsleft--;
        }
    }
    putcode();
    lineptr = linebeg;
    while (*lineptr != '\n') {
        *hdrptr = *lineptr;
        lineptr++;
        hdrptr++;
    }
    *hdrptr++ = '\n';
    if (lineerr == 1) {
        g_ptr = errpre;
        while (*g_ptr != 0) {
            *hdrptr = *g_ptr;
            g_ptr++;
            hdrptr++;
        }
        while (*errmsg != 0) {
            *hdrptr = *errmsg;
            errmsg++;
            hdrptr++;
        }
        g_ptr = errpost;
        while (*g_ptr != 0) {
            *hdrptr = *g_ptr;
            g_ptr++;
            hdrptr++;
        }
        *hdrptr++ = '\n';
        nerrors++;
        if (flag15f6 != 0) {
            abortasm();
        }
    }
    *hdrptr = 0;
    if (flag1611 != 0) {
        lstflags = 1;
        lstmode = 2;
    }
    lstline(hdrbuf);
    if (lineerr == 1 && pass == 2 && !(lstflags & 6) && (lstmode == 1 || lstmode == 2)) {
        /* Wait for a key after an error on the terminal */
        readline(cmdline);
        lstflags = 1;
    }
    if (morecode == 0) {
        goto next;
    }
    if (bytefmt != 0 && asclst == 0) {
        g_long = nbytes;
        addval(locctr, g_long, 10);
        goto next;
    }
    putmore();
    if ((kbstop & 0xFF) == 0xFF) {
        goto done;
    } else {
        goto next;
    }

done:
    if (iflevel != 0 && (kbstop & 0xFF) != 0xFF) {
        for (g_count = 0; errpre[g_count] != 0; g_count++) {
            *hdrptr++ = errpre[g_count];
        }
        for (g_count = 0; msgcond[g_count] != 0; g_count++) {
            *hdrptr++ = msgcond[g_count];
        }
        for (g_count = 0; errpost[g_count] != 0; g_count++) {
            *hdrptr++ = errpost[g_count];
        }
        *hdrptr++ = '\n';
        *hdrptr++ = 0;
        lineerr = 1;
        lstline(hdrbuf);
        nerrors++;
        lineerr = 0;
    } else if (macdef != 0 || macexp != 0) {
        for (g_count = 0; errpre[g_count] != 0; g_count++) {
            *hdrptr++ = errpre[g_count];
        }
        for (g_count = 0; msgendm[g_count] != 0; g_count++) {
            *hdrptr++ = msgendm[g_count];
        }
        for (g_count = 0; errpost[g_count] != 0; g_count++) {
            *hdrptr++ = errpost[g_count];
        }
        *hdrptr++ = '\n';
        *hdrptr++ = 0;
        lineerr = 1;
        lstline(hdrbuf);
        nerrors++;
        lineerr = 0;
    }
}

/*
 * Enter the label in value into the symbol table. Pass 1 adds it, pass 2
 * walks the table in the same order and checks that nothing has moved.
 */
addsym()
{
    int i;
    int hash;
    char *p;

    if (condstk[0] & 1) {
        goto out;
    }
    isvar = 0;
    lastch = *(g_ptr - 1);
    i = 60 - (g_ptr - value);
    while (i != 0) {
        *g_ptr++ = 0;
        i--;
    }
    p = value;
    skipws();
    g_ptr = lineptr;
    if (flag3293 != 1) {
        if (*g_ptr == '.') {
            g_ptr++;
        }
        if ((*g_ptr & 0xDF) == 'M' && (g_ptr[1] & 0xDF) == 'A' && (g_ptr[2] & 0xDF) == 'C' &&
            (g_ptr[3] & 0xDF) == 'R' && (g_ptr[4] & 0xDF) == 'O' && endword(g_ptr[5]) == 1) {
            /* The name of a macro is no symbol */
            for (i = 0; i != SYMLEN; i++) {
                label[i] = value[i];
            }
            goto out;
        }
    }

    haslabel = 1;
    /* Make the entry on top of the name in value */
    g_ptr = value + SYMVAL;
    for (i = 0; i != 10; i++) {
        *g_ptr++ = locctr[i];
    }
    g_ptr = value + SYMSEG;
    for (i = 0; i != 2; i++) {
        *g_ptr++ = locseg[i];
    }
    value[SYMSECT] = cursect;
    if (absmode != 1) {
        value[SYMF2D] |= 1;
    }
    value[SYMF2E] = secttype;
    value[SYMLINE] = lineno;
    value[SYMLINE + 1] = lineno >> 8;
    value[SYMID] = symcount;
    value[SYMID + 1] = symcount >> 8;
    value[SYMF32] |= 4;
    symcount++;
    if (*p == '$' && p[1] == 0) {
        cursym2 = hashtab['$'].blk[0];
        goto out;
    }

    /* A symbol set by one of these directives doesn't end the range of local labels */
    g_ptr = lineptr;
    if (flag3293 != 1) {
        if (*g_ptr == '.') {
            g_ptr++;
        }
        if ((*g_ptr & 0xDF) == 'V' && (g_ptr[1] & 0xDF) == 'A' && (g_ptr[2] & 0xDF) == 'R' &&
            endword(g_ptr[3]) == 1) {
            goto variable;
        }
        if ((*g_ptr & 0xDF) == 'D' && (g_ptr[1] & 0xDF) == 'E' && (g_ptr[2] & 0xDF) == 'F' &&
            (g_ptr[3] & 0xDF) == 'L' && endword(g_ptr[4]) == 1) {
            goto variable;
        }
        if (flag32ad == 0 && (*g_ptr & 0xDF) == 'S' && (g_ptr[1] & 0xDF) == 'E' &&
            (g_ptr[2] & 0xDF) == 'T' && endword(g_ptr[3]) == 1) {
            goto variable;
        }
        if ((*g_ptr & 0xDF) == 'S' && (g_ptr[1] & 0xDF) == 'E' && (g_ptr[2] & 0xDF) == 'C' &&
            (g_ptr[3] & 0xDF) == 'T' && (g_ptr[4] & 0xDF) == 'I' && (g_ptr[5] & 0xDF) == 'O' &&
            (g_ptr[6] & 0xDF) == 'N' && endword(g_ptr[7]) == 1) {
            goto variable;
        }
        if ((*g_ptr & 0xDF) == 'E' && (g_ptr[1] & 0xDF) == 'N' && (g_ptr[2] & 0xDF) == 'D' &&
            (g_ptr[3] & 0xDF) == 'S' && endword(g_ptr[4]) == 1) {
            haslabel = 0;
            goto out;
        }
        if ((opt15d5 == 1 || opt15d6 == 1 || opt15d7 == 1 || opt15d8 == 1) &&
            (*g_ptr & 0xDF) == 'S' && (g_ptr[1] & 0xDF) == 'E' && (g_ptr[2] & 0xDF) == 'G' &&
            (g_ptr[3] & 0xDF) == 'M' && (g_ptr[4] & 0xDF) == 'E' && (g_ptr[5] & 0xDF) == 'N' &&
            (g_ptr[6] & 0xDF) == 'T' && endword(g_ptr[7]) == 1) {
            goto variable;
        }
    }
    goto enter;

variable:
    isvar = 1;
    if ((value[0] == locchar && value[1] != 0) || (lastch == locchar && value[1] != 0)) {
        errlocal();
        goto out;
    }
    xrefoff = 1;
    symok = 1;
    opnum = 0;
    keepf30 = 1;
    i = lookup(value);
    keepf30 = 0;
    opnum = 1;
    xrefoff = 0;
    cursym2 = cursym;
    if (i != 0 && pass == 1) {
        goto out;
    }
    if (pass == 2) {
        /* Step over the entry only on the line that made it */
        hash = (p[0] + p[1] + p[3] + p[5] + p[7] + p[9]) & 0x3F;
        if (cursym->line[0] != value[SYMLINE] || cursym->line[1] != value[SYMLINE + 1]) {
            goto out;
        }
        if (hashtab[hash].last2 == SYMPERBLK) {
            i = ++hashtab[hash].nblk2;
            hashtab[hash].last2 = 0;
            hashtab[hash].next = hashtab[hash].blk[i];
        }
        cursym2 = hashtab[hash].next;
        hashtab[hash].next = SYM(cursym2) + 1;
        hashtab[hash].last2++;
        goto out;
    }

enter:
    if ((isvar == 0 && value[0] == locchar && value[1] != 0) ||
        (lastch == locchar && value[1] != 0)) {
        /* Local label */
        haslocal = 1;
        if (pass == 1) {
            if (locnext == locend) {
                *locnext = LOCNEXT;
                g_ptr = alloc(g_long = LOCBLKSZ);
                if (memerr != 0) {
                    goto out;
                }
                g_long = (long)g_ptr;
                *(long *)locnew = g_long;
                loctop = locnew = g_ptr;
                locend = locnew + LOCEND;
                g_long = 0;
                *(long *)locnew = g_long;
                locnext = locnew + LOCHDR;
            }
            cursym2 = locnext;
            locnext += sizeof(struct sym);
            *locnext = LOCSTOP;
            locok = 1;
            goto store;
        }
        if (*locnext == LOCNEXT) {
            g_long = *(long *)locnew;
            loctop = locnew = (char *)g_long;
            locnext = locnew + LOCHDR;
        }
        cursym2 = locnext;
        locnext += sizeof(struct sym);
        goto check;
    }

    /* Check the first character */
    g_ptr = value;
    g_char = *p;
    if (g_char < '$') {
        erridch();
        haslabel = 0;
        goto out;
    }
    if (flag1613 == 0) {
        if (g_char > '$' && g_char < 'A') {
            erridch();
            haslabel = 0;
            goto out;
        }
    } else {
        if (g_char > '$' && g_char < '@') {
            erridch();
            haslabel = 0;
            goto out;
        }
    }
    if (g_char > 'Z' && g_char < '_') {
        erridch();
        haslabel = 0;
        goto out;
    }
    if (g_char > '_' && g_char < 'a') {
        erridch();
        haslabel = 0;
        goto out;
    }
    if (g_char > 'z') {
        erridch();
        haslabel = 0;
        goto out;
    }
    hash = (p[0] + p[1] + p[3] + p[5] + p[7] + p[9]) & 0x3F;
    cursym2 = hashtab[hash].next;
    if (pass == 1) {
        if (isvar == 0) {
            locok = 0;
        }
        if (hashtab[hash].last == SYMPERBLK ||
            (hashtab[hash].last == 0 && hashtab[hash].nblk == -1)) {
            cursym2 = alloc(g_long = SYMPERBLK * sizeof(struct sym));
            if (memerr == 1) {
                goto out;
            }
            hashtab[hash].nblk++;
            if (hashtab[hash].nblk == MAXBLK) {
                printf("Symbol Table Buffer Section Overflow\n\n");
                nerrors++;
                objerror = 1;
                goto out;
            }
            g_index = hashtab[hash].nblk;
            hashtab[hash].blk[g_index] = cursym2;
            hashtab[hash].last = 0;
        }
        hashtab[hash].next = SYM(cursym2) + 1;
        hashtab[hash].last++;
        if (isvar != 0) {
            goto store;
        }
        if (haslocal == 0) {
            /* Count the global labels without local ones */
            g_ptr = locnext - sizeof(struct sym) + 1;
            itemp = *g_ptr;
            itemp &= 0xFF;
            itemp++;
            *g_ptr++ = itemp;
            if (itemp & 0x100) {
                *g_ptr = *g_ptr + 1;
            }
            goto store;
        }

        /* Start a new range of local labels */
        if (locnext == locend) {
            *locnext = LOCNEXT;
            g_ptr = alloc(g_long = LOCBLKSZ);
            if (memerr != 0) {
                goto out;
            }
            g_long = (long)g_ptr;
            *(long *)locnew = g_long;
            loctop = locnew = g_ptr;
            locend = locnew + LOCEND;
            g_long = 0;
            *(long *)locnew = g_long;
            locnext = locnew + LOCHDR;
            locblk = locnew;
        }
        *locnext = LOCSTOP;
        locnext[2] = locnext[1] = 0;
        locnext += sizeof(struct sym);
        *locnext = LOCSTOP;
        locfirst = locnext;
        locblk = loctop;
        haslocal = 0;
        goto store;
    }
    if (pass == 2) {
        locok = 0;
        if (hashtab[hash].last2 == SYMPERBLK) {
            i = ++hashtab[hash].nblk2;
            hashtab[hash].last2 = 0;
            hashtab[hash].next = hashtab[hash].blk[i];
        }
        cursym2 = hashtab[hash].next;
        hashtab[hash].next = SYM(cursym2) + 1;
        hashtab[hash].last2++;
        if (haslocal == 0) {
            g_ptr = locnext - sizeof(struct sym) + 1;
            itemp = *g_ptr;
            itemp &= 0xFF;
            itemp2 = g_ptr[1];
            itemp2 &= 0xFF;
            itemp |= itemp2 << 8;
            if (itemp == 0) {
                locok = 1;
                locblk = loctop;
                goto check;
            }
            itemp--;
            *g_ptr = itemp;
            g_ptr[1] = itemp >> 8;
            goto check;
        }
        if (*locnext == LOCNEXT) {
            g_long = *(long *)locnew;
            loctop = locnew = (char *)g_long;
            locend = locnew + LOCEND;
            locnext = locnew + LOCHDR;
            locblk = locnew;
        }
        g_ptr = locnext + 1;
        itemp = *g_ptr;
        itemp &= 0xFF;
        itemp2 = g_ptr[1];
        itemp2 &= 0xFF;
        itemp |= itemp2 << 8;
        if (itemp == 0) {
            locok = 1;
            locblk = loctop;
        } else {
            itemp--;
            *g_ptr = itemp;
            g_ptr[1] = itemp >> 8;
        }
        locnext += sizeof(struct sym);
        haslocal = 0;
        locfirst = locnext;
        goto check;
    }

/* Copy the new entry into the table */
store:
    symp = cursym2;
    if (haslocal == 0 && flag1606 != 0 && flag3293 == 0) {
        value[SYMF2D] |= 0x10;
        cnt1622++;
    }
    for (i = 0; i != sizeof(struct sym); i++) {
        *symp = *p;
        p++;
        symp++;
    }
    goto out;

/* Pass 2, compare with the entry from pass 1 */
check:
    xrefoff = 1;
    opnum = 0;
    keepf30 = 1;
    i = lookup(value);
    keepf30 = 0;
    if (i == 0) {
        errpass1();
        cursym = cursym2 = hashtab['$'].blk[0];
        goto out;
    }
    opnum = 1;
    xrefoff = 0;
    if (value[SYMLINE] != cursym->line[0]) {
        errmult();
        goto out;
    }
    if (value[SYMLINE + 1] != cursym->line[1]) {
        errmult();
        goto out;
    }
    if ((cursym->f2d & 0x26) || (cursym->f32 & 1)) {
        goto out;
    }
    g_ptr = value + SYMVAL;
    g_ptr2 = cursym->val;
    for (i = 0; i != 10; i++) {
        if (*g_ptr++ != *g_ptr2++) {
            errphase();
            goto out;
        }
    }
    g_ptr = value + SYMSEG;
    g_ptr2 = cursym->seg;
    for (i = 0; i != 2; i++) {
        if (*g_ptr++ != *g_ptr2++) {
            errphase();
            goto out;
        }
    }

out:
    labsym = cursym2;
}

/* Pad with zeros until the location is a multiple of mask + 1, and move the label there */
alignpc(mask)
int mask;
{
    int i;
    long n;

    if ((locctr[0] & mask) != 0) {
        n = mask + 1 - (locctr[0] & mask);
        addval(locctr, n, 10);
        for (i = 0; i != 7; i++) {
            *hdrptr++ = ' ';
        }
        if (flag15cf | opt15d0 | opt15d5 | opt15d6 | opt15d8) {
            *hdrptr++ = ' ';
        }
        *hdrptr++ = '^';
        *hdrptr++ = '\n';
        for (i = 0; i != n; i++) {
            *codeptr++ = 0;
        }
        fcarry = n;
        for (i = 0; i != 10; i++) {
            itemp = sectoff[i];
            itemp &= 0xFF;
            itemp += fcarry;
            sectoff[i] = itemp;
            if ((itemp & 0x100) == 0x100) {
                fcarry = 1;
            } else {
                fcarry = 0;
            }
        }
        if (pass == 2) {
            objrec();
        }
        codeptr = codebuf;
        flag3294 = 1;
        g_ptr = (char *)hashtab['$'].blk[0];
        fcarry = n;
        for (i = 0; i != 10; i++) {
            itemp = *(g_ptr + SYMLEN + i);
            itemp &= 0xFF;
            itemp += fcarry;
            *(g_ptr + SYMLEN + i) = itemp;
            if ((itemp & 0x100) == 0x100) {
                fcarry = 1;
            } else {
                fcarry = 0;
            }
        }
        if (pass == 1 && haslabel != 0) {
            fcarry = n;
            for (i = 0; i != 10; i++) {
                itemp = *(cursym2 + SYMLEN + i);
                itemp &= 0xFF;
                itemp += fcarry;
                *(cursym2 + SYMLEN + i) = itemp;
                if ((itemp & 0x100) == 0x100) {
                    fcarry = 1;
                } else {
                    fcarry = 0;
                }
            }
            cursym2[SYMF32] = cursym2[SYMF32] | 1;
        }
    }
}

errpass1()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "LABEL WAS NOT DEFINED ON PASS 1. (MIGHT CAUSE OTHER ERRORS)";
    }
}
