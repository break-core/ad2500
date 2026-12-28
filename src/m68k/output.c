/*
 * Listing and object file output.
 *
 * Module at 073C:0003 (linear 073C3) in the target.
 */

#include <stdio.h>
#include "globals.h"
#include "outvars.h"

extern int write();
extern prtputc();
extern prtnl();
extern int lstcrlf();
extern objrec2();

void lstout();

/*
 * Send one source line to the listing, expanding tabs and wrapping long
 * lines. Lines go to stdout when listing is on, otherwise to the printer
 * and disk listing when the line is forced or has an error.
 */
void lstline(line)
char *line;
{
    g_ptr = line;
    if ((lstflags & 1) || lineerr == 1 || (lsterror == 1 && (lstflags & 1))) {
        lstcol = 0;
        lstlast = '\n';
        for (g_char = *g_ptr++;; g_char = *g_ptr++) {
            switch (g_char) {
            case '\t':
                if (lstlast == '\t') {
                    putc(' ', stdout);
                    lstcol++;
                }
                g_count = lstcol;
                while (g_count > 0) {
                    g_count -= 8;
                }
                if (g_count == 0) {
                    g_count = -8;
                }
                while (g_count != 0) {
                    putc(' ', stdout);
                    lstcol++;
                    g_count++;
                }
                lstlast = '\t';
                break;

            case 0:
                goto done;

            default:
                if (g_char == '\f') {
                    putc('\n', stdout);
                } else {
                    putc(g_char, stdout);
                    lstcol++;
                    lstlast = g_char;
                }
                if (g_char == '\n') {
                    lstcol = 0;
                }
                if (lstcol >= lstwidth) {
                    putc('\n', stdout);
                    for (g_spaces = lstindnt; g_spaces != 0; g_spaces--) {
                        putc(' ', stdout);
                    }
                    lstcol = lstindnt;
                }
                break;
            }
        }
    }
done:
    if (((lstflags & 6) && (pass == 2 || lsterror == 1)) ||
        ((lstmode == 3 || lstmode == 4) && (lstfcond & 6) && pass == 2)) {
        if (lineerr != 0) {
            lstfsave = lstflags;
            if (lstfcond & 4) {
                lstflags |= 4;
            }
            if (lstfcond & 2) {
                lstflags |= 2;
            }
        }
        lstout(g_ptr = line);
        if (lineerr != 0) {
            lstflags = lstfsave;
        }
    }
}

/*
 * Write one line to the printer and the disk listing buffer.
 */
void lstout(line)
char *line;
{
    lstcol = 0;
    lstlast = '\n';
    while ((g_char = *line++) != 0) {
        if (g_char == '\t') {
            if (lstlast == '\t') {
                if (lstflags & 2) {
                    prtputc(' ');
                }
                lstcol++;
            }
            g_count = lstcol;
            while (g_count > 0) {
                g_count -= 8;
            }
            if (g_count == 0) {
                g_count = -8;
            }
            while (g_count != 0) {
                if (lstflags & 2) {
                    prtputc(' ');
                }
                lstcol++;
                g_count++;
            }
            if (lstflags & 4) {
                *lstptr++ = g_char;
            }
            lstlast = g_char;
        } else if (g_char == '\n') {
            if (lstflags & 4) {
                g_spaces = lstcrlf(lstptr);
                lstptr += g_spaces;
            }
            if (lstflags & 2) {
                prtnl();
            }
            lstcol = 0;
            lstlast = '\n';
            lstlines++;
        } else {
            if (lstflags & 2) {
                prtputc(g_char);
            }
            if (lstflags & 4) {
                *lstptr++ = g_char;
            }
            lstlast = g_char;
            lstcol++;
        }
        if (lstcol >= lstwidth) {
            if (lstflags & 2) {
                prtnl();
            }
            if (lstflags & 4) {
                g_spaces = lstcrlf(lstptr);
                lstptr += g_spaces;
            }
            lstlines++;
            for (g_spaces = lstindnt; g_spaces != 0; g_spaces--) {
                if (lstflags & 2) {
                    prtputc(' ');
                }
                if (lstflags & 4) {
                    *lstptr++ = ' ';
                }
            }
            lstcol = lstindnt;
        }
        if (lstptr >= lstend) {
            write(lstfd, lstbuf, lstptr - lstbuf);
            lstptr = lstbuf;
        }
    }
}

/*
 * Write out what is left in the disk listing buffer.
 */
void lstflush()
{
    if (lstptr != lstbuf) {
        write(lstfd, lstbuf, lstptr - lstbuf);
        lstptr = lstbuf;
    }
}

/*
 * Build one object record from the parts of the current line and copy the
 * line's code bytes into it. Format 2 has its own writer.
 */
void objrec()
{
    int i;
    int count;

    if (objfmt == 1) {
        itemp = codeptr - codebuf;
        reclen = itemp & 0xFF;
        for (g_ptr = p1beg; g_ptr != p1end;) {
            *objptr++ = *g_ptr++;
        }
        if (optflag != 0) {
            *objptr++ = 8;
            *objptr++ = optbyte;
        } else if (namflag != 0) {
            *objptr++ = 9;
            for (i = 0; recname[i] != 0; i++) {
                *objptr++ = recname[i];
            }
            *objptr++ = 0;
        }
        if (reclen != 0) {
            for (g_ptr = p2beg; g_ptr != p2end;) {
                *objptr++ = *g_ptr++;
            }
            p2end = p2beg;
        }
        if (reclen) {
            *objptr++ = 1;
            *objptr++ = reclen;
            for (g_ptr = codebuf; g_ptr != codeptr; g_ptr++) {
                *objptr = *g_ptr;
                if (objend <= objptr) {
                    i = write(objfd, objbuf, count = objptr - objbuf + 1);
                    if (i != count) {
                        objerror = 1;
                        goto done;
                    }
                    objptr = objbuf;
                } else {
                    objptr++;
                }
            }
            for (g_ptr = relbeg; g_ptr != relptr;) {
                *objptr++ = *g_ptr;
                g_ptr++;
            }
            for (g_ptr = extbeg; g_ptr != extptr;) {
                *objptr++ = *g_ptr;
                g_ptr++;
            }
        }
        for (g_ptr = p5beg; g_ptr != p5end;) {
            *objptr++ = *g_ptr++;
        }
    } else if (objfmt == 2) {
        objrec2();
    }
done:;
}

/*
 * Copy the line's code bytes into the object buffer, writing the buffer
 * out each time it fills.
 */
void objcode()
{
    int result;

    for (g_ptr = codebuf; g_ptr != codeptr;) {
        *objptr++ = *g_ptr++;
        if (objptr == objend) {
            if ((result = write(objfd, objbuf, 0x2000)) != 0x2000) {
                objerror = 1;
                break;
            }
            objptr = objbuf;
        }
    }
}

/*
 * Same as objcode, starting from codemark. Nothing calls it.
 */
void objmark()
{
    for (g_ptr = codemark; g_ptr != codeptr;) {
        *objptr++ = *g_ptr++;
        if (objptr == objend) {
            if ((g_count = write(objfd, objbuf, 0x2000)) != 0x2000) {
                objerror = 1;
                break;
            }
            objptr = objbuf;
        }
    }
}

/*
 * Write out what is left in the object buffer.
 */
void objflush()
{
    int length;
    int result;

    if ((length = objptr - objbuf) != 0) {
        if ((result = write(objfd, objbuf, length)) != length) {
            objerror = 1;
        }
        objptr = objbuf;
    }
}

/*
 * Read a line from stdin into line without its blanks and tabs, ending it
 * with a newline.
 */
void readline(line)
char *line;
{
    for (;;) {
        g_char = getc(stdin);
        switch (g_char) {
        default:
            *line++ = g_char;
            break;

        case '\t':
        case ' ':
            break;

        case '\n':
            goto done;
        }
    }
done:
    line[0] = '\n';
    line[1] = 0;
}
