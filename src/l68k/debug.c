/*
 * Walk through the symbols in alphabetical order, and the file with debug
 * information.
 *
 * Module at 16DE:000B (linear 16DEB) in the target.
 */

#include "globals.h"
#include "dbgvars.h"

extern char hexchar();
extern char letter();
extern printf();
extern int write();

char msgwrerr[] = "\nError Writing Debug Information  -  Disk May Be Full\n";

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
                    cmpcol = isbelow = isabove = 0;
                    while (isabove == 0 && isbelow == 0 && cmpcol != SYMLEN) {
                        c = letter(*sp);
                        if (*best < c) {
                            isabove = 1;
                        } else if (*best > c) {
                            isbelow = 1;
                        } else {
                            best++;
                            sp++;
                        }
                        cmpcol++;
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
        symfound = 0;
    } else {
        symfound = 1;
        cursym[SYMF30] = cursym[SYMF30] | LISTED;
    }
    return symfound;
}

/* Add a byte to the debug file. Writes the buffer when it is full */
putdbg(c)
char c;
{
    int n;

    if (dbgptr == dbgend) {
        n = write(dbgfd, dbgbuf, DBGLEN);
        if (n != DBGLEN) {
            printf(msgwrerr);
            wrerr = 1;
            goto done;
        }
        dbgptr = dbgbuf;
    }
    *dbgptr++ = c;
done:;
}

/* Write what is left in the buffer of the debug file */
flushdbg()
{
    g_count = dbgptr - dbgbuf;
    if (g_count != 0) {
        g_index = write(dbgfd, dbgbuf, g_count);
        if (g_index != g_count) {
            printf(msgwrerr);
            wrerr = 1;
        } else {
            dbgptr = dbgbuf;
        }
    }
}

/* Add a byte to the debug file as two hexadecimal digits */
dbghex(c)
char c;
{
    putdbg(hexchar((c >> 4) & 15));
    putdbg(hexchar(c & 15));
}

/*
 * Type of a symbol for the debug file, from its flag bytes in symb2d to
 * symb32. The meaning of most types isn't known yet.
 */
char dbgtype()
{
    char type;

    if (symb2f & 1) {
        type = 1;
    } else if (symb2f & 2) {
        type = 2;
    } else if (symb2f & 4) {
        type = 3;
    } else if (symb31 & 2) {
        type = 4;
    } else if (symb31 & 4) {
        type = 5;
    } else if (symb2e & 0x10) {
        type = 6;
    } else if (symb2e & 8) {
        type = 7;
    } else if (symb2e & 0x40) {
        type = 8;
    } else if (symb2d & 0xC) {
        /* Defined with EQU or the like */
        if (symb2d & 1) {
            type = 0;
        } else {
            type = 9;
        }
    } else {
        type = 0;
    }
    return type;
}
