/*
 * The load map. It lists the sections of each file with their first and last
 * address and size. For the executable format this comes from the section
 * lists. The other formats keep records of what was written.
 *
 * Module at 1311:000B (linear 1311B) in the target.
 */

#include "stdio.h"
#include "globals.h"
#include "relvars.h"
#include "runvars.h"
#include "mapvars.h"
#include "sections.h"

extern char *alloc();
extern char hexchar();
extern lstline();
extern int putfname();

extern int memerr; /* 99D6, the last allocation failed */

char getrec();

/* Show the sections of all files from the section lists, for the executable format */
mapexe()
{
    *lineptr++ = '\n';
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
    /* clang-format off */
    lstline("*                             L O A D      M A P                             *\n");
    /* clang-format on */
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
    /* clang-format off */
    lstline("*    Section Name              Starting Address    Ending Address    Size    *\n");
    /* clang-format on */
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr++ = 0;
    lstline(linebuf);

    for (filenum = 0; filenum != nfiles; filenum++) {
        *lineptr++ = '*';
        *lineptr++ = ' ';
        *lineptr = 0;
        lstline(linebuf);
        g_index2 = putfname(filenum);
        while (g_index2 < 75) {
            *lineptr++ = ' ';
            g_index2++;
        }
        *lineptr++ = '*';
        *lineptr++ = '\n';
        *lineptr = 0;
        lstline(linebuf);
        sectp = sectlist[filenum];
        for (g_count = 0; g_count != sectcnt[filenum]; g_count++) {
            /* Empty sections are left out */
            g_count2 = 0;
            for (g_index = 0; g_index != 10; g_index++) {
                g_count2 |= *(sectp + SIZE + g_index);
            }
            if (g_count2 != 0) {
                *lineptr++ = '*';
                for (g_index2 = 0; g_index2 != 3; g_index2++) {
                    *lineptr++ = ' ';
                }
                if (sectp[NOCODE] == 1) {
                    *lineptr++ = '-';
                } else {
                    *lineptr++ = ' ';
                }
                for (g_index2 = 0; *(sectp + g_index2) != 0; g_index2++) {
                    *lineptr++ = *(sectp + g_index2);
                }
                while (32 - outabyte + 2 > g_index2) {
                    *lineptr++ = ' ';
                    g_index2++;
                }
                for (g_index2 = 0; g_index2 != outabyte; g_index2++) {
                    puthex(*(sectp + ADDR + (outabyte - g_index2 - 1)));
                }
                for (g_index2 = 0; g_index2 != 19 - outadigs; g_index2++) {
                    *lineptr++ = ' ';
                }

                /* The last byte is at the address plus the size minus one */
                carry = 0;
                for (g_index2 = 0; g_index2 != 10; g_index2++) {
                    itemp = *(sectp + ADDR + g_index2);
                    itemp2 = *(sectp + SIZE + g_index2);
                    itemp = (itemp & 0xFF) + (itemp2 & 0xFF) + carry;
                    lastadr[g_index2] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        carry = 1;
                    } else {
                        carry = 0;
                    }
                }
                borrow = 1;
                for (g_index2 = 0; g_index2 != 10; g_index2++) {
                    itemp = lastadr[g_index2];
                    itemp = (itemp & 0xFF) - borrow;
                    lastadr[g_index2] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        borrow = 1;
                    } else {
                        borrow = 0;
                    }
                }
                for (g_index2 = 0; g_index2 != outabyte; g_index2++) {
                    puthex(lastadr[outabyte - g_index2 - 1]);
                }
                for (g_index2 = 0; g_index2 != 13 - outadigs; g_index2++) {
                    *lineptr++ = ' ';
                }
                for (g_index2 = 0; g_index2 != outabyte; g_index2++) {
                    puthex(*(sectp + SIZE + (outabyte - g_index2 - 1)));
                }
                for (g_index2 = 0; g_index2 != 6 - outabyte; g_index2++) {
                    *lineptr++ = ' ';
                }
                *lineptr++ = '*';
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
            }
            sectp += SECTSIZE;
        }
    }
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
}

/* Show the sections from the records, for the formats without segments */
maphex()
{
    *lineptr++ = '\n';
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
    /* clang-format off */
    lstline("*                             L O A D      M A P                             *\n");
    /* clang-format on */
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
    /* clang-format off */
    lstline("*    Section Name              Starting Address    Ending Address    Size    *\n");
    /* clang-format on */
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr++ = 0;
    lstline(linebuf);

    /* Each file is gone through once for every section number it has */
    recnum = 0;
    recptr = recblk[0];
    recleft = RECLEN;
    mapmore = 1;
    g_index3 = 0;
    while (mapmore == 1) {
        mapmore = 0;
        while (g_index3 != RECDONE) {
            g_index3 = getrec();
            g_index3 &= 0xFF;
            switch (g_index3) {
            case RECFILE:
                if (mapmore != 0) {
                    /* The file before has more sections, so go back to it */
                    g_index3 = RECDONE;
                    break;
                }
                g_index = 0;
                *lineptr++ = '*';
                *lineptr++ = ' ';
                do {
                    g_byte = getrec();
                    *lineptr++ = g_byte;
                    g_index++;
                } while (g_byte != 0);
                lineptr--;
                g_index--;
                while (g_index != 75) {
                    *lineptr++ = ' ';
                    g_index++;
                }
                *lineptr++ = '*';
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                mapsect = 0;
                savptr = recptr;
                savleft = recleft;
                savnum = recnum;
                break;
            case RECSECT:
                g_byte = getrec();
                if (g_byte != mapsect) {
                    itemp = g_byte;
                    itemp &= 0xFF;
                    itemp2 = mapsect;
                    itemp2 &= 0xFF;
                    if (itemp > itemp2) {
                        mapmore = 1;
                    }
                    g_byte = 0xFF;
                    while (g_byte != 0) {
                        g_byte = getrec();
                    }
                    g_byte = getrec();
                    if (g_byte != RECSTART) {
                        goto bad;
                    }
                    g_index = 0;
                    while (g_index != outabyte) {
                        g_byte = getrec();
                        g_index++;
                    }
                    g_byte = getrec();
                    if (g_byte != RECEND) {
                        goto bad;
                    }
                    g_index = 0;
                    while (g_index != outabyte) {
                        g_byte = getrec();
                        g_index++;
                    }
                    break;
                }
                g_index = 0;
                *lineptr++ = '*';
                *lineptr++ = ' ';
                *lineptr++ = ' ';
                *lineptr++ = ' ';
                g_byte = getrec();
                if (g_byte == '-') {
                    *lineptr++ = '-';
                } else {
                    *lineptr++ = ' ';
                    *lineptr++ = g_byte;
                    g_index++;
                }
                do {
                    g_byte = getrec();
                    *lineptr++ = g_byte;
                    g_index++;
                } while (g_byte != 0);
                lineptr--;
                g_index--;
                while (32 - outabyte + 2 > g_index) {
                    *lineptr++ = ' ';
                    g_index++;
                }
                g_byte = getrec();
                if (g_byte != RECSTART) {
                    goto bad;
                }
                for (g_index = 0; g_index != outabyte; g_index++) {
                    mapstart[outabyte - 1 - g_index] = getrec();
                }
                g_byte = getrec();
                if (g_byte != RECEND) {
                    goto bad;
                }
                for (g_index = 0; g_index != outabyte; g_index++) {
                    mapend[outabyte - 1 - g_index] = getrec();
                }

                /* Join the records of this section that follow each other */
                g_index4 = 0;
                while (g_index4 != RECDONE && g_index4 != RECFILE) {
                    g_index4 = getrec();
                    g_index4 &= 0xFF;
                    switch (g_index4) {
                    case RECFILE:
                        break;
                    case RECDONE:
                        break;
                    case RECSTART:
                        g_index = 0;
                        while (g_index != outabyte) {
                            g_byte2 = getrec();
                            g_index++;
                        }
                        break;
                    case RECEND:
                        g_index = 0;
                        while (g_index != outabyte) {
                            g_byte2 = getrec();
                            g_index++;
                        }
                        break;
                    case RECSECT:
                        g_byte2 = getrec();
                        g_byte3 = 0xFF;
                        while (g_byte3 != 0) {
                            g_byte3 = getrec();
                        }
                        g_byte3 = getrec();
                        if (g_byte3 != RECSTART) {
                            goto bad;
                        }
                        for (g_index = 0; g_index != outabyte; g_index++) {
                            recadr[outabyte - 1 - g_index] = getrec();
                        }
                        if (g_byte2 == mapsect) {
                            carry = 1;
                            for (g_index = 0; g_index != outabyte; g_index++) {
                                itemp = mapend[g_index];
                                itemp &= 0xFF;
                                itemp += carry;
                                wantadr[g_index] = itemp;
                                if ((itemp & 0x100) == 0x100) {
                                    carry = 1;
                                } else {
                                    carry = 0;
                                }
                            }
                            g_byte2 = getrec();
                            if (g_byte2 != RECEND) {
                                goto bad;
                            }
                            differs = 0;
                            for (g_index = 0; g_index != outabyte; g_index++) {
                                if (recadr[g_index] != wantadr[g_index]) {
                                    differs = 1;
                                }
                            }
                            if (differs == 0) {
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    mapend[outabyte - 1 - g_index] = getrec();
                                }
                            } else {
                                /* A gap, so show what there is and start again */
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    puthex(mapstart[outabyte - 1 - g_index]);
                                }
                                for (g_index = 0; g_index != 19 - outadigs; g_index++) {
                                    *lineptr++ = ' ';
                                }
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    puthex(mapend[outabyte - 1 - g_index]);
                                }
                                for (g_index = 0; g_index != 13 - outadigs; g_index++) {
                                    *lineptr++ = ' ';
                                }
                                /* Size is the end minus the start plus one */
                                borrow = 0;
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    itemp = mapstart[g_index];
                                    itemp &= 0xFF;
                                    itemp2 = mapend[g_index];
                                    itemp2 &= 0xFF;
                                    itemp = itemp2 - itemp - borrow;
                                    mapsize[g_index] = itemp;
                                    if ((itemp & 0x100) == 0x100) {
                                        borrow = 1;
                                    } else {
                                        borrow = 0;
                                    }
                                }
                                carry = 1;
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    itemp = mapsize[g_index];
                                    itemp &= 0xFF;
                                    itemp += carry;
                                    mapsize[g_index] = itemp;
                                    if ((itemp & 0x100) == 0x100) {
                                        carry = 1;
                                    } else {
                                        carry = 0;
                                    }
                                }
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    puthex(mapsize[outabyte - 1 - g_index]);
                                }
                                for (g_index = 0; g_index != 6 - outabyte; g_index++) {
                                    *lineptr++ = ' ';
                                }
                                *lineptr++ = '*';
                                *lineptr++ = '\n';
                                *lineptr++ = 0;
                                lstline(linebuf);
                                *lineptr++ = '*';
                                for (g_index = 0; g_index != 38 - outabyte; g_index++) {
                                    *lineptr++ = ' ';
                                }
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    mapstart[g_index] = recadr[g_index];
                                }
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    mapend[outabyte - 1 - g_index] = getrec();
                                }
                            }
                        }
                        break;
                    }
                }
                for (g_index = 0; g_index != outabyte; g_index++) {
                    puthex(mapstart[outabyte - 1 - g_index]);
                }
                for (g_index = 0; g_index != 19 - outadigs; g_index++) {
                    *lineptr++ = ' ';
                }
                for (g_index = 0; g_index != outabyte; g_index++) {
                    puthex(mapend[outabyte - 1 - g_index]);
                }
                for (g_index = 0; g_index != 13 - outadigs; g_index++) {
                    *lineptr++ = ' ';
                }
                /* Size is the end minus the start plus one */
                borrow = 0;
                for (g_index = 0; g_index != outabyte; g_index++) {
                    itemp = mapstart[g_index];
                    itemp &= 0xFF;
                    itemp2 = mapend[g_index];
                    itemp2 &= 0xFF;
                    itemp = itemp2 - itemp - borrow;
                    mapsize[g_index] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        borrow = 1;
                    } else {
                        borrow = 0;
                    }
                }
                carry = 1;
                for (g_index = 0; g_index != outabyte; g_index++) {
                    itemp = mapsize[g_index];
                    itemp &= 0xFF;
                    itemp += carry;
                    mapsize[g_index] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        carry = 1;
                    } else {
                        carry = 0;
                    }
                }
                for (g_index = 0; g_index != outabyte; g_index++) {
                    puthex(mapsize[outabyte - 1 - g_index]);
                }
                for (g_index = 0; g_index != 6 - outabyte; g_index++) {
                    *lineptr++ = ' ';
                }
                *lineptr++ = '*';
                *lineptr++ = '\n';
                *lineptr++ = 0;
                lstline(linebuf);

                /* Back to the start of the file for the next section */
                mapsect += 1;
                recptr = savptr;
                recleft = savleft;
                recnum = savnum;
                break;
            case RECDONE:
                break;
            }
            if (memerr == 1) {
                goto done;
            }
        }
        if (mapmore == 1) {
            mapsect += 1;
            recptr = savptr;
            recleft = savleft;
            recnum = savnum;
            g_index3 = 0;
        }
    }
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
    goto done;

bad:
    printf("Bad Load Map Data\n");
    nerrors++;
    ineof = 1;

done:;
}

/* The same for Extended Intel Hex, with segments */
mapxhex()
{
    *lineptr++ = '\n';
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
    /* clang-format off */
    lstline("*                             L O A D      M A P                             *\n");
    /* clang-format on */
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
    /* clang-format off */
    lstline("*    Section Name              Starting Address    Ending Address    Size    *\n");
    /* clang-format on */
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr++ = 0;
    lstline(linebuf);

    /* Each file is gone through once for every section number it has */
    recnum = 0;
    recptr = recblk[0];
    recleft = RECLEN;
    mapmore = 1;
    g_index3 = 0;
    while (mapmore == 1) {
        mapmore = 0;
        while (g_index3 != RECDONE) {
            g_index3 = getrec();
            g_index3 &= 0xFF;
            switch (g_index3) {
            case RECFILE:
                if (mapmore != 0) {
                    /* The file before has more sections, so go back to it */
                    g_index3 = RECDONE;
                    break;
                }
                g_index = 0;
                *lineptr++ = '*';
                *lineptr++ = ' ';
                do {
                    g_byte = getrec();
                    *lineptr++ = g_byte;
                    g_index++;
                } while (g_byte != 0);
                lineptr--;
                g_index--;
                while (g_index != 75) {
                    *lineptr++ = ' ';
                    g_index++;
                }
                *lineptr++ = '*';
                *lineptr++ = '\n';
                *lineptr = 0;
                lstline(linebuf);
                mapsect = 0;
                savptr = recptr;
                savleft = recleft;
                savnum = recnum;
                break;
            case RECSECT:
                g_byte = getrec();
                if (g_byte != mapsect) {
                    itemp = g_byte;
                    itemp &= 0xFF;
                    itemp2 = mapsect;
                    itemp2 &= 0xFF;
                    if (itemp > itemp2) {
                        mapmore = 1;
                    }
                    g_byte = 0xFF;
                    while (g_byte != 0) {
                        g_byte = getrec();
                    }
                    g_byte = getrec();
                    if (g_byte != RECSTART) {
                        goto bad;
                    }
                    g_index = 0;
                    while (g_index != outabyte + outsbyte) {
                        g_byte = getrec();
                        g_index++;
                    }
                    g_byte = getrec();
                    if (g_byte != RECEND) {
                        goto bad;
                    }
                    g_index = 0;
                    while (g_index != outabyte) {
                        g_byte = getrec();
                        g_index++;
                    }
                    break;
                }
                g_index = 0;
                *lineptr++ = '*';
                *lineptr++ = ' ';
                *lineptr++ = ' ';
                *lineptr++ = ' ';
                g_byte = getrec();
                if (g_byte == '-') {
                    *lineptr++ = '-';
                } else {
                    *lineptr++ = ' ';
                    *lineptr++ = g_byte;
                    g_index++;
                }
                do {
                    g_byte = getrec();
                    *lineptr++ = g_byte;
                    g_index++;
                } while (g_byte != 0);
                lineptr--;
                g_index--;
                while (32 - (outabyte + outsbyte) + 2 > g_index) {
                    *lineptr++ = ' ';
                    g_index++;
                }
                g_byte = getrec();
                if (g_byte != RECSTART) {
                    goto bad;
                }
                for (g_index = 0; g_index != outsbyte; g_index++) {
                    mapseg[outsbyte - 1 - g_index] = getrec();
                }
                for (g_index = 0; g_index != outabyte; g_index++) {
                    mapstart[outabyte - 1 - g_index] = getrec();
                }
                g_byte = getrec();
                if (g_byte != RECEND) {
                    goto bad;
                }
                for (g_index = 0; g_index != outabyte; g_index++) {
                    mapend[outabyte - 1 - g_index] = getrec();
                }

                /* Join the records of this section that follow each other */
                g_index4 = 0;
                while (g_index4 != RECDONE && g_index4 != RECFILE) {
                    g_index4 = getrec();
                    g_index4 &= 0xFF;
                    switch (g_index4) {
                    case RECFILE:
                        break;
                    case RECDONE:
                        break;
                    case RECSTART:
                        g_index = 0;
                        while (g_index != outabyte + outsbyte) {
                            g_byte2 = getrec();
                            g_index++;
                        }
                        break;
                    case RECEND:
                        g_index = 0;
                        while (g_index != outabyte) {
                            g_byte2 = getrec();
                            g_index++;
                        }
                        break;
                    case RECSECT:
                        g_byte2 = getrec();
                        g_byte3 = 0xFF;
                        while (g_byte3 != 0) {
                            g_byte3 = getrec();
                        }
                        g_byte3 = getrec();
                        if (g_byte3 != RECSTART) {
                            goto bad;
                        }
                        for (g_index = 0; g_index != outsbyte; g_index++) {
                            recseg[outsbyte - 1 - g_index] = getrec();
                        }
                        for (g_index = 0; g_index != outabyte; g_index++) {
                            recadr[outabyte - 1 - g_index] = getrec();
                        }
                        if (g_byte2 == mapsect) {
                            carry = 1;
                            for (g_index = 0; g_index != outabyte; g_index++) {
                                itemp = mapend[g_index];
                                itemp &= 0xFF;
                                itemp += carry;
                                wantadr[g_index] = itemp;
                                if ((itemp & 0x100) == 0x100) {
                                    carry = 1;
                                } else {
                                    carry = 0;
                                }
                            }
                            g_byte2 = getrec();
                            if (g_byte2 != RECEND) {
                                goto bad;
                            }
                            differs = 0;
                            for (g_index = 0; g_index != outsbyte; g_index++) {
                                if (recseg[g_index] != mapseg[g_index]) {
                                    differs = 1;
                                }
                            }
                            for (g_index = 0; g_index != outabyte; g_index++) {
                                if (recadr[g_index] != wantadr[g_index]) {
                                    differs = 1;
                                }
                            }
                            if (differs == 0) {
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    mapend[outabyte - 1 - g_index] = getrec();
                                }
                            } else {
                                /* A gap, so show what there is and start again */
                                for (g_index = 0; g_index != outsbyte; g_index++) {
                                    puthex(mapseg[outsbyte - 1 - g_index]);
                                }
                                *lineptr++ = ':';
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    puthex(mapstart[outabyte - 1 - g_index]);
                                }
                                for (g_index = 0; g_index != 17 - (outadigs + outsdigs);
                                     g_index++) {
                                    *lineptr++ = ' ';
                                }
                                for (g_index = 0; g_index != outsbyte; g_index++) {
                                    puthex(mapseg[outsbyte - 1 - g_index]);
                                }
                                *lineptr++ = ':';
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    puthex(mapend[outabyte - 1 - g_index]);
                                }
                                for (g_index = 0; g_index != 15 - (outadigs + outsdigs);
                                     g_index++) {
                                    *lineptr++ = ' ';
                                }
                                /* Size is the end minus the start plus one */
                                borrow = 0;
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    itemp = mapstart[g_index];
                                    itemp &= 0xFF;
                                    itemp2 = mapend[g_index];
                                    itemp2 &= 0xFF;
                                    itemp = itemp2 - itemp - borrow;
                                    mapsize[g_index] = itemp;
                                    if ((itemp & 0x100) == 0x100) {
                                        borrow = 1;
                                    } else {
                                        borrow = 0;
                                    }
                                }
                                carry = 1;
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    itemp = mapsize[g_index];
                                    itemp &= 0xFF;
                                    itemp += carry;
                                    mapsize[g_index] = itemp;
                                    if ((itemp & 0x100) == 0x100) {
                                        carry = 1;
                                    } else {
                                        carry = 0;
                                    }
                                }
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    puthex(mapsize[outabyte - 1 - g_index]);
                                }
                                for (g_index = 0; g_index != 6 - outabyte; g_index++) {
                                    *lineptr++ = ' ';
                                }
                                *lineptr++ = '*';
                                *lineptr++ = '\n';
                                *lineptr++ = 0;
                                lstline(linebuf);
                                *lineptr++ = '*';
                                for (g_index = 0; g_index != 38 - (outabyte + outsbyte);
                                     g_index++) {
                                    *lineptr++ = ' ';
                                }
                                for (g_index = 0; g_index != outsbyte; g_index++) {
                                    mapseg[g_index] = recseg[g_index];
                                }
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    mapstart[g_index] = recadr[g_index];
                                }
                                for (g_index = 0; g_index != outabyte; g_index++) {
                                    mapend[outabyte - 1 - g_index] = getrec();
                                }
                            }
                        }
                        break;
                    }
                }
                for (g_index = 0; g_index != outsbyte; g_index++) {
                    puthex(mapseg[outsbyte - 1 - g_index]);
                }
                *lineptr++ = ':';
                for (g_index = 0; g_index != outabyte; g_index++) {
                    puthex(mapstart[outabyte - 1 - g_index]);
                }
                for (g_index = 0; g_index != 17 - (outadigs + outsdigs); g_index++) {
                    *lineptr++ = ' ';
                }
                for (g_index = 0; g_index != outsbyte; g_index++) {
                    puthex(mapseg[outsbyte - 1 - g_index]);
                }
                *lineptr++ = ':';
                for (g_index = 0; g_index != outabyte; g_index++) {
                    puthex(mapend[outabyte - 1 - g_index]);
                }
                for (g_index = 0; g_index != 15 - (outadigs + outsdigs); g_index++) {
                    *lineptr++ = ' ';
                }
                /* Size is the end minus the start plus one */
                borrow = 0;
                for (g_index = 0; g_index != outabyte; g_index++) {
                    itemp = mapstart[g_index];
                    itemp &= 0xFF;
                    itemp2 = mapend[g_index];
                    itemp2 &= 0xFF;
                    itemp = itemp2 - itemp - borrow;
                    mapsize[g_index] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        borrow = 1;
                    } else {
                        borrow = 0;
                    }
                }
                carry = 1;
                for (g_index = 0; g_index != outabyte; g_index++) {
                    itemp = mapsize[g_index];
                    itemp &= 0xFF;
                    itemp += carry;
                    mapsize[g_index] = itemp;
                    if ((itemp & 0x100) == 0x100) {
                        carry = 1;
                    } else {
                        carry = 0;
                    }
                }
                for (g_index = 0; g_index != outabyte; g_index++) {
                    puthex(mapsize[outabyte - 1 - g_index]);
                }
                for (g_index = 0; g_index != 6 - outabyte; g_index++) {
                    *lineptr++ = ' ';
                }
                *lineptr++ = '*';
                *lineptr++ = '\n';
                *lineptr++ = 0;
                lstline(linebuf);

                /* Back to the start of the file for the next section */
                mapsect += 1;
                recptr = savptr;
                recleft = savleft;
                recnum = savnum;
                break;
            case RECDONE:
                break;
            }
            if (memerr == 1) {
                goto done;
            }
        }
        if (mapmore == 1) {
            mapsect += 1;
            recptr = savptr;
            recleft = savleft;
            recnum = savnum;
            g_index3 = 0;
        }
    }
    for (g_count = 0; g_count != MAPWIDTH; g_count++) {
        *lineptr++ = '*';
    }
    *lineptr++ = '\n';
    *lineptr++ = '\n';
    *lineptr = 0;
    lstline(linebuf);
    goto done;

bad:
    printf("Bad Load Map Data\n");
    nerrors++;
    ineof = 1;

done:;
}

/* Add a byte to the records */
putrec(c)
char c;
{
    if (recleft == 0) {
        ltemp = RECLEN + 10;
        recptr = alloc(ltemp);
        if (memerr == 1) {
            goto nomem;
        }
        recnum++;
        recblk[recnum] = recptr;
        recleft = RECLEN;
    }
    *recptr++ = c;
    recleft--;

nomem:;
}

/* Read the next byte of the records */
char getrec()
{
    char c;

    c = *recptr++;
    recleft--;
    if (recleft == 0) {
        recnum++;
        recptr = recblk[recnum];
        recleft = RECLEN;
    }
    return c;
}

/* Put a byte into the line as two hex digits */
puthex(c)
char c;
{
    *lineptr++ = hexchar((c >> 4) & 15);
    *lineptr++ = hexchar(c & 15);
}
