/*
 * Macros.
 *
 * Module at 1816:000A (linear 1816A) in the target.
 *
 * A macro definition is stored as text in blocks of 8K. While it is
 * stored, each use of a parameter is replaced by one byte, 0x80 plus the
 * parameter's number, so parameter names are only compared once. The
 * text ends with a line that holds just 0x7F.
 *
 * A call builds a frame that starts with five pointers and the state of the
 * conditionals, followed by the arguments of the call. The frame of
 * the macro being expanded is always at macframe. A nested call pushes
 * the old frame on a stack that grows down, and ENDM pops it again.
 */

#include "globals.h"
#include "opvars.h"
#include "macvars.h"
#include "evalvars.h"
#include "filevars.h"

/* Pointers are stored in 8 bytes, of which only 4 are used */
#define PTRSLOT 8

/* An entry of a macro name block. The block starts with a link to the next block */
#define MACNAME 0x10 /* the name, after the pointers to the text and its block */
#define MACENTRY 0x38
#define MACPERBL 10
#define NAMEBLK 0x271L

/* A text block starts with a link to the next block */
#define TEXTBLK 0x200AL
#define TEXTEND 0x2000

/* End of a name block or a text block */
#define ENDMARK 0xFE

/* Set when # ends a word */
char hashsep;

/* Start of the arguments in a call frame */
#define ARGS 0x2F

/* Bit of a parameter's number in the stored text */
#define PARM 0x80

extern char *alloc();
extern char letter();
extern int isoper();
extern int iswordop();
extern skipws();
extern exprval2();
extern condpop();
extern errsyn();
extern errname();
extern errparm();
extern errdelim();
extern errstack();
extern char macpop();

/* MACRO directive. Enter the name and keep the parameter list */
macstart()
{
    macdef = 1;
    if (label[0] == 0) {
        errname();
    }
    if (pass == 2) {
        while (*lineptr != '\n') {
            lineptr++;
        }
        goto done;
    }

    /* Names are grouped by first letter. Others share the last group */
    g_count = letter(label[0]);
    if (g_count >= 'A' && g_count <= 'Z') {
        g_count -= 'A';
    } else {
        g_count = 26;
    }

    /* Find room for the name */
    g_ptr2 = mactab[g_count];
    if (g_ptr2 == 0) {
        g_ptr2 = alloc(g_long = NAMEBLK);
        if (memerr == 1) {
            objerror = 1;
            goto done;
        }
        mactab[g_count] = g_ptr2;
        *(long *)g_ptr2 = 0;
        g_ptr2 += PTRSLOT;
    } else {
        while (g_ptr2 != 0) {
            g_ptr = g_ptr2;
            g_long2 = *(long *)g_ptr;
            g_ptr2 = (char *)g_long2;
        }
        g_ptr2 = g_ptr;
        g_index3 = MACPERBL;
        symp = g_ptr2;
        g_ptr2 += PTRSLOT;
        while ((g_ptr2[MACNAME] & 0xFE) != ENDMARK && g_index3 != 0) {
            g_ptr2 += MACENTRY;
            g_index3--;
        }
        if (g_index3 == 0) {
            g_ptr2 = alloc(g_long = NAMEBLK);
            if (memerr == 1) {
                objerror = 1;
                goto done;
            }
            g_long2 = (long)g_ptr2;
            *(long *)symp = g_long2;
            *(long *)g_ptr2 = 0;
            g_ptr2 += PTRSLOT;
        }
    }

    /* Fill in the entry and mark the end of the list */
    g_ptr3 = g_ptr2;
    g_long2 = (long)textptr;
    *(long *)g_ptr2 = g_long2;
    g_ptr2 += PTRSLOT;
    g_long2 = (long)textblk;
    *(long *)g_ptr2 = g_long2;
    g_ptr2 += PTRSLOT;
    for (g_index = 0; g_index != SYMLEN; g_index++) {
        *g_ptr2++ = label[g_index];
    }
    g_ptr3 += MACENTRY;
    g_ptr3[MACNAME] = ENDMARK;

    /* Copy the parameter list */
    parmptr = parmlist;
    g_char = *lineptr;
    if (g_char == '\n') {
        *parmptr = g_char;
        goto done;
    }
    while (g_char != '\n' && g_char != ';') {
        *parmptr++ = g_char;
        lineptr++;
        g_char = *lineptr;
    }
    /* Meant to keep only ;; comments, but both tests read the same semicolon */
    if (g_char == ';' && *lineptr == ';') {
        while (g_char != '\n') {
            *parmptr++ = g_char;
            lineptr++;
            g_char = *lineptr;
        }
    }
    *parmptr = '\n';
done:
    noaddr = 1;
}

/* Store a line of a macro definition, up to ENDM or MACEND */
macstore()
{
    hashsep = 1;

    /* Step over a label and look for the end of the macro */
    g_ptr = lineptr;
    skipws();
    if (g_ptr == lineptr && *lineptr != '.') {
        while (*lineptr != '\n' && *lineptr != ' ' && *lineptr != '\t' && *lineptr != ':') {
            lineptr++;
        }
        if (*lineptr == ':') {
            lineptr++;
            skipws();
        }
    }
    if (*lineptr == '.') {
        lineptr++;
    }
    if ((lineptr[0] & 0xDF) == 'E' && (lineptr[1] & 0xDF) == 'N' && (lineptr[2] & 0xDF) == 'D' &&
        (lineptr[3] & 0xDF) == 'M') {
        g_char = lineptr[4];
        if (g_char == ' ' || g_char == '\t' || g_char == ';' || g_char == '\n') {
            macdef = 0;
        }
    } else if ((lineptr[0] & 0xDF) == 'M' && (lineptr[1] & 0xDF) == 'A' &&
               (lineptr[2] & 0xDF) == 'C' && (lineptr[3] & 0xDF) == 'E' &&
               (lineptr[4] & 0xDF) == 'N' && (lineptr[5] & 0xDF) == 'D') {
        g_char = lineptr[6];
        if (g_char == ' ' || g_char == '\t' || g_char == ';' || g_char == '\n') {
            macdef = 0;
        }
    }
    lineptr = g_ptr;
    if (pass == 2) {
        while (*lineptr != '\n') {
            lineptr++;
        }
        goto done;
    }

    if (*parmlist == '\n') {
        /* No parameters, so keep the line as it is */
        while (*lineptr != '\n') {
            macputc(*lineptr++);
            if (macfull == 1) {
                objerror = 1;
                goto endline;
            }
        }
    } else {
    nextword:
        if (*lineptr == '\n') {
            goto endline;
        }

        /* Drop a comment that starts with two semicolons */
        if (lineptr[0] == ';' && lineptr[1] == ';') {
            while (*lineptr != '\n') {
                macputc(*lineptr++);
                if (macfull == 1) {
                    objerror = 1;
                    goto endline;
                }
            }
            goto endline;
        }

        /* Copy the next word */
        wordptr = wordbuf;
        while (*lineptr == ' ' || *lineptr == '\t') {
            macputc(*lineptr++);
            if (macfull == 1) {
                objerror = 1;
                goto done;
            }
        }
        wordbeg = lineptr;
        macword();
        while (lineptr != wordbeg) {
            *wordptr++ = *wordbeg++;
        }
        *wordptr = 0;

        /* Look for it in the parameter list */
        if (*wordbuf != 0) {
            differs = 0;
            wordptr = wordbuf;
            parmptr = parmlist;
            parmnum = 0;
            while (*parmptr != '\n') {
                if (*wordptr != 0 && *wordptr != *parmptr) {
                    differs = 1;
                }
                if (differs == 0 && *wordptr == 0 &&
                    (*parmptr == ',' || *parmptr == '\n' || *parmptr == ';' || *parmptr == ' ' ||
                     *parmptr == '\t')) {
                    goto found;
                }
                if (differs == 0 && *wordptr == 0 && *parmptr != ',' && *parmptr != '\n' &&
                    *parmptr != ';' && *parmptr != ' ' && *parmptr != '\t') {
                    differs = 1;
                }
                if (differs == 0) {
                    wordptr++;
                    parmptr++;
                } else {
                    while (*parmptr != ',' && *parmptr != '\n' && *parmptr != ';') {
                        parmptr++;
                    }
                    if (*parmptr == '\n' || *parmptr == ';') {
                        goto copy;
                    } else {
                        parmptr++;
                        while (*parmptr == ' ' || *parmptr == '\t') {
                            parmptr++;
                        }
                        parmnum++;
                        wordptr = wordbuf;
                        differs = 0;
                    }
                }
            }
            if (*parmptr == '\n' && *wordptr == 0) {
                goto found;
            }
            goto copy;
        found:
            macputc(parmnum & 0xFF | PARM);
            if (macfull == 1) {
                objerror = 1;
                goto done;
            }
            goto next;
        }
    copy:
        wordptr = wordbuf;
        while (*wordptr != 0) {
            macputc(*wordptr++);
            if (macfull == 1) {
                objerror = 1;
                goto done;
            }
        }
    next:
        /* Copy the separator after the word */
        if (*lineptr != '\n') {
            while (wordnext != lineptr) {
                macputc(*lineptr++);
                if (macfull == 1) {
                    objerror = 1;
                    goto done;
                }
            }
        }
        goto nextword;
    }
endline:
    g_char = '\n';
    macputc(g_char);
    if (macfull == 1) {
        objerror = 1;
    }
    if (macdef == 0) {
        g_char = 0x7F;
        macputc(g_char);
        g_char = '\n';
        macputc(g_char);
        if (macfull == 1) {
            objerror = 1;
        }
    }
done:
    noaddr = 1;
}

/* Start a macro call if the mnemonic is a macro. Returns 1 if it is */
int maccall()
{
    int found;

    nomore = 0;
    found = 0;
    g_count = value[0];
    if (g_count >= 'A' && g_count <= 'Z') {
        g_count -= 'A';
    } else {
        g_count = 26;
    }
    g_ptr = mactab[g_count];
    nameblk = g_ptr;
    if (g_ptr == 0) {
        goto done;
    }
    g_ptr += PTRSLOT;
    while (found == 0 && nomore == 0) {
        symp = g_ptr + MACNAME;
        g_ptr2 = mnemonic;
        g_char = *symp++;
        g_char2 = *g_ptr2++;
        while (g_char == g_char2 && g_char != 0) {
            g_char = *symp++;
            g_char2 = *g_ptr2++;
        }
        if (g_char == 0 && g_char2 == 0) {
            found = 1;
        } else {
            g_ptr += MACENTRY;
            if ((g_ptr[MACNAME] & 0xFE) == ENDMARK) {
                g_long = *(long *)nameblk;
                g_ptr = (char *)g_long;
                if (g_ptr == 0) {
                    nomore = 1;
                }
                nameblk = g_ptr;
                g_ptr += PTRSLOT;
            }
        }
    }

    if (found == 1) {
        /* Push the frame of the current macro */
        macargp = macframe;
        g_long = (long)mactext;
        *(long *)macargp = g_long;
        macargp += PTRSLOT;
        g_long = (long)macblk;
        *(long *)macargp = g_long;
        macargp += PTRSLOT;
        g_long = (long)macprev;
        *(long *)macargp = g_long;
        macargp += PTRSLOT;
        g_long = (long)macsave1;
        *(long *)macargp = g_long;
        macargp += PTRSLOT;
        g_long = (long)macsave2;
        *(long *)macargp = g_long;
        macargp += ARGS - 4 * PTRSLOT;
        while (*macargp != '\n') {
            macargp++;
        }
        while (macframe != macargp) {
            macpush(*macargp--);
        }
        macpush(*macargp);

        /* Build the new one */
        macexp = 1;
        maccount++;
        curmac = maccount;
        macargp = macframe;
        g_long = *(long *)g_ptr;
        *(long *)macargp = g_long;
        macargp += PTRSLOT;
        mactext = (char *)g_long;
        g_ptr += PTRSLOT;
        g_long = *(long *)g_ptr;
        macblk = (char *)g_long;
        *(long *)macargp = g_long;
        macargp += PTRSLOT;
        macargp += PTRSLOT;
        macargp += PTRSLOT;
        macargp += PTRSLOT;
        *macargp++ = curmac;
        *macargp++ = curmac >> 8 & 0xFF;
        callif = iflevel;
        *macargp++ = callif;
        *macargp++ = callif >> 8 & 0xFF;
        callels = elslevel;
        *macargp++ = callels;
        *macargp++ = callels >> 8 & 0xFF;
        callcond = condflag;
        *macargp++ = callcond;

        /* Copy the arguments */
        g_char = *lineptr++;
        while (g_char != '\n' && g_char != ';') {
            if (g_char == '\'') {
                *macargp++ = g_char;
                g_char = *lineptr++;
                while (g_char != '\'' && g_char != '\n') {
                    *macargp++ = g_char;
                    g_char = *lineptr++;
                }
                if (g_char == '\n') {
                    errsyn();
                } else {
                    *macargp++ = g_char;
                    g_char = *lineptr++;
                }
            } else if (g_char == '"') {
                *macargp++ = g_char;
                g_char = *lineptr++;
                while (g_char != '"' && g_char != '\n') {
                    *macargp++ = g_char;
                    g_char = *lineptr++;
                }
                if (g_char == '\n') {
                    errsyn();
                } else {
                    *macargp++ = g_char;
                    g_char = *lineptr++;
                }
            } else if (g_char == delim1) {
                while (g_char != delim2 && g_char != '\n') {
                    *macargp++ = g_char;
                    g_char = *lineptr++;
                }
            } else {
                *macargp++ = g_char;
                g_char = *lineptr++;
            }
        }
        *macargp++ = '\n';
        lineptr--;
    }
done:
    return found;
}

/* Expand the next line of the macro into the source line */
macread()
{
    char ended; /* the arguments ran out */
    char *start;

    g_ptr = srcline;
    g_char = 0;
    while (g_char != '\n') {
        ended = 0;
        g_char = *mactext++;
        if ((g_char & 0xFE) == ENDMARK) {
            macprev = macblk;
            g_long = *(long *)macblk;
            mactext = (char *)g_long;
            macblk = mactext;
            mactext += PTRSLOT;
            g_char = *mactext++;
        }
        if ((g_char & PARM) == PARM) {
            /* Find the argument */
            g_count = g_char & 0x7F;
            g_index = 0;
            macargp = macframe + ARGS;
            while (g_index != g_count) {
                g_char2 = *macargp++;
                if (g_char2 == '\'') {
                    if (*macargp != '\'') {
                        macargp++;
                    }
                    g_char2 = *macargp++;
                quote1:
                    while (g_char2 != '\'' && g_char2 != '\n') {
                        g_char2 = *macargp++;
                    }
                    if (g_char2 == '\'' && *macargp == '\'') {
                        macargp++;
                        g_char2 = *macargp++;
                        goto quote1;
                    }
                    g_char2 = *macargp++;
                    while (g_char2 != ',' && g_char2 != '\n' && g_char2 != ';' && g_char2 != ' ' &&
                           g_char2 != '\t') {
                        g_char2 = *macargp++;
                    }
                    if (g_char2 == '\n') {
                        ended = 1;
                        if ((condstk[0] & 1) == 0 && fewparms == 0) {
                            errparm();
                        }
                        macargp--;
                        g_char2 = *macargp;
                    }
                } else if (g_char2 == '"') {
                    if (*macargp != '"') {
                        macargp++;
                    }
                    g_char2 = *macargp++;
                quote2:
                    while (g_char2 != '"' && g_char2 != '\n') {
                        g_char2 = *macargp++;
                    }
                    if (g_char2 == '"' && *macargp == '"') {
                        macargp++;
                        g_char2 = *macargp++;
                        goto quote2;
                    }
                    g_char2 = *macargp++;
                    while (g_char2 != ',' && g_char2 != '\n' && g_char2 != ';' && g_char2 != ' ' &&
                           g_char2 != '\t') {
                        g_char2 = *macargp++;
                    }
                    if (g_char2 == '\n') {
                        ended = 1;
                        if ((condstk[0] & 1) == 0 && fewparms == 0) {
                            errparm();
                        }
                        macargp--;
                        g_char2 = *macargp;
                    }
                } else {
                    while (g_char2 != ',' && g_char2 != '\n') {
                        if (g_char2 == delim1) {
                            macargp++;
                            while (g_char2 != delim2 && g_char2 != '\n') {
                                g_char2 = *macargp++;
                            }
                            if (g_char2 == '\n') {
                                errdelim();
                                macargp--;
                            }
                        }
                        g_char2 = *macargp++;
                    }
                    if (g_char2 == '\n') {
                        ended = 1;
                        if ((condstk[0] & 1) == 0 && fewparms == 0) {
                            errparm();
                        }
                        macargp--;
                        g_char2 = *macargp;
                    }
                    if (g_char2 == ',') {
                        g_char2 = *macargp++;
                        while (g_char2 == ' ' || g_char2 == '\t') {
                            g_char2 = *macargp++;
                        }
                        macargp--;
                    }
                }
                g_index++;
            }
            g_char2 = *macargp;
            if (g_char2 == '\n') {
                ended = 1;
                macargp--;
                if (*macargp == ',') {
                    macargp++;
                } else if ((condstk[0] & 1) == 0 && fewparms == 0) {
                    errparm();
                }
                g_char2 = *macargp;
            }

            /* Copy it */
            if (g_char2 == '\'') {
                macargp++;
                *g_ptr++ = g_char2;
                g_char2 = *macargp++;
            quote3:
                while (g_char2 != '\'' && g_char2 != '\n') {
                    *g_ptr++ = g_char2;
                    g_char2 = *macargp++;
                }
                if (g_char2 == '\'' && *macargp == '\'') {
                    *g_ptr++ = g_char2;
                    *g_ptr++ = g_char2;
                    macargp++;
                    g_char2 = *macargp++;
                    goto quote3;
                }
                *g_ptr++ = g_char2;
                g_char2 = *macargp++;
                while (g_char2 != ',' && g_char2 != '\n' && g_char2 != ';' && g_char2 != ' ' &&
                       g_char2 != '\t' && g_char2 != 0) {
                    *g_ptr++ = g_char2;
                    g_char2 = *macargp++;
                }
            } else if (g_char2 == '"') {
                macargp++;
                *g_ptr++ = g_char2;
                g_char2 = *macargp++;
            quote4:
                while (g_char2 != '"' && g_char2 != '\n') {
                    *g_ptr++ = g_char2;
                    g_char2 = *macargp++;
                }
                if (g_char2 == '"' && *macargp == '"') {
                    *g_ptr++ = g_char2;
                    *g_ptr++ = g_char2;
                    macargp++;
                    g_char2 = *macargp++;
                    goto quote4;
                }
                *g_ptr++ = g_char2;
                g_char2 = *macargp++;
                while (g_char2 != ',' && g_char2 != '\n' && g_char2 != ';' && g_char2 != ' ' &&
                       g_char2 != '\t' && g_char2 != 0) {
                    *g_ptr++ = g_char2;
                    g_char2 = *macargp++;
                }
            } else if (g_char2 == delim1) {
                macargp++;
                while (g_char2 != delim2 && g_char2 != '\n') {
                    g_char2 = *macargp++;
                    *g_ptr++ = g_char2;
                }
                if (g_char2 == '\n') {
                    errdelim();
                    macargp--;
                }
                g_ptr--;
            } else if (g_char2 == ',') {
                g_char2 = *macargp;
                *g_ptr = g_char2;
            } else {
                while (g_char2 != ',' && g_char2 != '\n' && g_char2 != ';' && g_char2 != ' ' &&
                       g_char2 != '\t') {
                    g_char2 = *macargp++;
                    *g_ptr++ = g_char2;
                }
                if (ended) {
                    while (*(g_ptr - 1) == '\n' && fewparms == 1) {
                        g_ptr--;
                    }
                    if (*(g_ptr - 1) != ' ' && *(g_ptr - 1) != '\t' && *(g_ptr - 1) != ',') {
                        g_ptr--;
                    }
                } else {
                    g_ptr--;
                }
            }
        } else if (g_char != '|') {
            *g_ptr++ = g_char;
        } else if (*mactext == '<') {
            /* |<expression> is replaced by its value in decimal */
            mactext++;
            start = g_ptr;
            while (*mactext != '>' && *mactext != '\n') {
                if (*mactext & PARM) {
                    g_index3 = *mactext;
                    g_index3 &= 0x7F;
                    macargp = macframe + ARGS;
                    g_index2 = 0;
                    g_char2 = *macargp;
                    while (g_index2 != g_index3) {
                        g_index2++;
                        g_char2 = *macargp;
                        while (g_char2 != ',' && g_char2 != '\n') {
                            if (g_char2 == delim1) {
                                macargp++;
                                while (g_char2 != delim2 && g_char2 != '\n') {
                                    g_char2 = *macargp++;
                                }
                                if (g_char2 == '\n') {
                                    errdelim();
                                    macargp--;
                                }
                            }
                            g_char2 = *macargp++;
                        }
                        if (g_char2 == '\n') {
                            ended = 1;
                            if ((condstk[0] & 1) == 0 && fewparms == 0) {
                                errparm();
                            }
                            macargp--;
                            g_char2 = *macargp;
                        }
                        if (g_char2 == ',') {
                            g_char2 = *macargp++;
                            while (g_char2 == ' ' || g_char2 == '\t') {
                                g_char2 = *macargp++;
                            }
                            macargp--;
                        }
                    }
                    while (g_char2 != 0 && g_char2 != ',' && g_char2 != '\n' && g_char2 != ';' &&
                           g_char2 != ' ' && g_char2 != '\t') {
                        *g_ptr++ = *macargp++;
                        g_char2 = *macargp;
                    }
                    mactext++;
                } else {
                    *g_ptr++ = *mactext++;
                }
            }
            *g_ptr = '\n';
            lineptr = start;
            symok = 1;
            exprval2();
            g_long = 0;
            for (g_count = 9; g_count != -1; g_count--) {
                itemp = value[g_count];
                itemp &= 0xFF;
                g_long <<= 8;
                g_long |= itemp;
            }
            g_ptr = start;
            sprintf(g_ptr, "%ld", g_long);
            while (*g_ptr != 0) {
                g_ptr++;
            }
            if (*mactext == '\n') {
                errangle();
                g_char = '\n';
            } else {
                mactext++;
                g_char = 0;
            }
        }
    }
    *g_ptr = '\n';
    g_ptr[1] = 0;

    /* A # at the end of a word is replaced by the number of the call */
    lineend = g_ptr;
    lineptr = srcline;
    hashsep = 0;
    while (*lineptr != '\n' && *lineptr != ';') {
        macword();
        if (*(lineptr - 1) == '#' && *(lineptr - 2) != ' ' && *(lineptr - 2) != '\t' &&
            *(lineptr - 2) != ',' && *(lineptr - 2) != '"' && *(lineptr - 2) != '#' &&
            *(lineptr - 2) != '\'') {
            g_count = lineend - lineptr + 1;
            lineptr--;
            g_ptr2 = lineend;
            while (g_count != 0) {
                *(g_ptr2 + 3) = *g_ptr2;
                g_ptr2--;
                g_count--;
            }
            lineend += 4;
            sprintf(value, "%04d", curmac);
            g_ptr2 = value;
            while (*g_ptr2 != 0) {
                g_ptr2++;
            }
            *lineptr++ = *(g_ptr2 - 4);
            *lineptr++ = *(g_ptr2 - 3);
            *lineptr++ = *(g_ptr2 - 2);
            *lineptr++ = *(g_ptr2 - 1);
        } else if (*lineptr != '\n' && *lineptr != ';') {
            lineptr++;
        }
    }
    hashsep = 1;
    if (lstmac == 0) {
        nolist = 1;
    }
    if (*srcline == 0x7F) {
        printf("        ***** UNEXPECTED END OF MACRO DETECTED *****\n");
        objerror = 1;
    }
}

/* ENDM directive. Go back to the macro that made the call */
macend()
{
    if (macexp == 0) {
        errendm();
    } else {
        macargp = macframe;
        for (g_count = 0; g_count != PTRSLOT; g_count++) {
            g_char = macpop();
            *macargp++ = g_char;
        }
        for (g_count = 0; g_count != PTRSLOT; g_count++) {
            g_char = macpop();
            *macargp++ = g_char;
        }
        for (g_count = 0; g_count != PTRSLOT; g_count++) {
            g_char = macpop();
            *macargp++ = g_char;
        }
        for (g_count = 0; g_count != PTRSLOT; g_count++) {
            g_char = macpop();
            *macargp++ = g_char;
        }
        for (g_count = 0; g_count != PTRSLOT; g_count++) {
            g_char = macpop();
            *macargp++ = g_char;
        }
        itemp = macpop();
        itemp &= 0xFF;
        *macargp++ = itemp;
        itemp2 = macpop();
        itemp2 &= 0xFF;
        *macargp++ = itemp2;
        curmac = itemp2 << 8 | itemp;
        itemp = macpop();
        itemp &= 0xFF;
        *macargp++ = itemp;
        itemp2 = macpop();
        itemp2 &= 0xFF;
        *macargp++ = itemp2;
        callif = itemp2 << 8 | itemp;
        itemp = macpop();
        itemp &= 0xFF;
        *macargp++ = itemp;
        itemp2 = macpop();
        itemp2 &= 0xFF;
        *macargp++ = itemp2;
        callels = itemp2 << 8 | itemp;
        callcond = macpop();
        *macargp++ = callcond;
        g_char = 0;
        while (g_char != '\n') {
            g_char = macpop();
            *macargp++ = g_char;
        }

        /* Continue reading where the outer macro stopped */
        g_ptr = macframe;
        g_long = *(long *)g_ptr;
        mactext = (char *)g_long;
        g_ptr += PTRSLOT;
        g_long = *(long *)g_ptr;
        macblk = (char *)g_long;
        g_ptr += PTRSLOT;
        g_long = *(long *)g_ptr;
        macprev = (char *)g_long;
        g_ptr += PTRSLOT;
        g_long = *(long *)g_ptr;
        macsave1 = (char *)g_long;
        g_ptr += PTRSLOT;
        g_long = *(long *)g_ptr;
        macsave2 = (char *)g_long;
        if (mactext == 0) {
            macexp = 0;
        }
        if (lstmac == 0) {
            nolist = 1;
        }
        macline = 1;
    }
}

/* Leave a macro early. Conditionals opened inside it are closed */
macexit()
{
    while (iflevel > callif) {
        condpop();
        iflevel--;
    }
    elslevel = callels;
    condflag = callcond;
    macargp = macframe;
    for (g_count = 0; g_count != PTRSLOT; g_count++) {
        g_char = macpop();
        *macargp++ = g_char;
    }
    for (g_count = 0; g_count != PTRSLOT; g_count++) {
        g_char = macpop();
        *macargp++ = g_char;
    }
    for (g_count = 0; g_count != PTRSLOT; g_count++) {
        g_char = macpop();
        *macargp++ = g_char;
    }
    for (g_count = 0; g_count != PTRSLOT; g_count++) {
        g_char = macpop();
        *macargp++ = g_char;
    }
    for (g_count = 0; g_count != PTRSLOT; g_count++) {
        g_char = macpop();
        *macargp++ = g_char;
    }
    itemp = macpop();
    itemp &= 0xFF;
    *macargp++ = itemp;
    itemp2 = macpop();
    itemp2 &= 0xFF;
    *macargp++ = itemp2;
    curmac = itemp2 << 8 | itemp;
    itemp = macpop();
    itemp &= 0xFF;
    *macargp++ = itemp;
    itemp2 = macpop();
    itemp2 &= 0xFF;
    *macargp++ = itemp2;
    callif = itemp2 << 8 | itemp;
    itemp = macpop();
    itemp &= 0xFF;
    *macargp++ = itemp;
    itemp2 = macpop();
    itemp2 &= 0xFF;
    *macargp++ = itemp2;
    callels = itemp2 << 8 | itemp;
    callcond = macpop();
    *macargp++ = callcond;
    condline = 1;
    g_char = 0;
    while (g_char != '\n') {
        g_char = macpop();
        *macargp++ = g_char;
    }

    /* Continue reading where the outer macro stopped */
    g_ptr = macframe;
    g_long = *(long *)g_ptr;
    mactext = (char *)g_long;
    g_ptr += PTRSLOT;
    g_long = *(long *)g_ptr;
    macblk = (char *)g_long;
    g_ptr += PTRSLOT;
    g_long = *(long *)g_ptr;
    macprev = (char *)g_long;
    g_ptr += PTRSLOT;
    g_long = *(long *)g_ptr;
    macsave1 = (char *)g_long;
    g_ptr += PTRSLOT;
    g_long = *(long *)g_ptr;
    macsave2 = (char *)g_long;
    if (mactext == 0) {
        macexp = 0;
    }
    if (lstmac == 0) {
        nolist = 1;
    }
}

/* Add a character to the macro text */
macputc(c)
char c;
{
    if (textptr == textend) {
        /* Start a new block and move the unfinished line to it */
        g_ptr = textblk;
        g_ptr2 = textend;
        symp = textptr;
        textblk = alloc(g_long = TEXTBLK);
        if (memerr == 1) {
            objerror = macfull = 1;
            goto done;
        }
        textptr = textblk + PTRSLOT;
        textend = textblk + TEXTEND;
        g_long2 = (long)textblk;
        *(long *)g_ptr = g_long2;
        symp--;
        while (*symp != '\n') {
            symp--;
        }
        symp++;
        g_ptr3 = symp;
        while (g_ptr2 != symp) {
            *textptr++ = *symp++;
        }
        *g_ptr3 = ENDMARK;
    }
    *textptr++ = c;
done:;
}

/* Find the end of the next word. lineptr is left there and wordnext after the separator */
macword()
{
    char *start;

    wordend = 0;
    skipws();
    linepos = lineptr;
    while (wordend == 0) {
        start = lineptr;
        g_char3 = *lineptr;
        if (g_char3 == '|' && lineptr[1] == '<') {
            lineptr++;
            wordnext = lineptr + 1;
            break;
        }
        if (g_char3 == '>') {
            wordnext = lineptr + 1;
            break;
        }
        if (g_char3 == delim1 || g_char3 == delim2) {
            wordnext = lineptr + 1;
            break;
        }
        if (g_char3 == '|' || g_char3 == ':') {
            wordnext = lineptr + 1;
            break;
        }
        if (g_char3 == '@') {
            wordnext = lineptr + 1;
            break;
        }
        if (hashsep != 0 && g_char3 == '#') {
            wordnext = lineptr + 1;
            break;
        }
        if (g_char3 == ' ' || g_char3 == '\t' || g_char3 == ',' || g_char3 == ';') {
            lineptr++;
            skipws();
            wordnext = lineptr;
            break;
        }
        if (g_char3 == '\n') {
            wordnext = lineptr;
            break;
        }
        wordend = isoper();
        if (wordend == 1) {
            if (lineptr[0] == '*' && lineptr[1] == '*') {
                wordnext = lineptr + 2;
            } else {
                wordnext = lineptr + 1;
            }
        } else {
            regstart = lineptr;
            wordend = iswordop();
            if (wordend == 0) {
                lineptr = regstart;
                lineptr++;
            } else {
                wordnext = lineptr;
                lineptr = regstart;
            }
        }
    }
    lineptr = start;
}

/* Push a byte of a call frame */
macpush(c)
char c;
{
    if (macsp <= macspmin) {
        errstack();
        objerror = 1;
    } else {
        *macsp-- = c;
    }
}

/* Pop a byte of a call frame */
char macpop()
{
    return *++macsp;
}

errangle()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "MISSING RIGHT ANGLE BRACKET";
    }
}

errendm()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "'ENDM' OR 'MACEND' OUTSIDE OF A MACRO";
    }
}
