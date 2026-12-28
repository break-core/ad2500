/*
 * Reading and writing of the library file, and reading of object files.
 *
 * Module at 0328:000D (linear 0328D) in the target.
 */

#include "globals.h"
#include "objfile.h"
#include "libfile.h"
#include "symbols.h"

#define NAMEMAX 32      /* longest name of a module */
#define SYMSIZE 0x3B    /* bytes of a symbol in a file */
#define SECTSIZE 0x37   /* bytes of a section in a file */
#define COPYSIZE 0x4000 /* bytes of code copied at a time */

extern char msgsave[];

extern long lseek();
extern struct module *newmod();
extern struct symbol *findsym();
extern struct symbol *addsym();

struct symbol *cursym; /* symbol being added */

/* Write the header of the library, with empty positions. Returns 0 on an error */
wrhead()
{
    int ok;

    ok = 1;
    g_byte = LIBFILE;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        ok = 0;
        goto out;
    }
    g_byte = cputype;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        ok = 0;
        goto out;
    }
    g_byte = segdig;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        ok = 0;
        goto out;
    }
    g_byte = addrdig;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        ok = 0;
        goto out;
    }

    /* Positions, filled in at the end */
    for (g_index = 0; g_index <= 11; g_index++) {
        g_byte = 0;
        g_count2 = write(outfd, &g_byte, 1);
        if (g_count2 != 1) {
            ok = 0;
            goto out;
        }
    }
    g_byte = g_1a38;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        ok = 0;
        goto out;
    }
    g_index = write(outfd, &recsize, 1);
    if (g_index != 1) {
        ok = 0;
        goto out;
    }
    g_index = write(outfd, &fillchar, 1);
    if (g_index != 1) {
        ok = 0;
        goto out;
    }
    for (g_index = 0; g_index <= 39; g_index++) {
        g_count2 = write(outfd, &linkopts[g_index], 1);
        if (g_count2 != 1) {
            ok = 0;
            goto out;
        }
    }
    for (g_index = 0; g_index <= 255; g_index++) {
        g_byte = 0;
        g_count2 = write(outfd, &g_byte, 1);
        if (g_count2 != 1) {
            ok = 0;
            goto out;
        }
    }
out:
    return ok;
}

/* Write the library to a temporary file. Every module is copied from the file it is in */
savelib()
{
    int ok;
    long left;
    struct module *mod;

    ok = 0;
    mod = firstmod;
    badname = libname;
    ask(msgsave, 5);
    outfd = newfile(tmpname, 0x1FF);
    if (outfd == -1) {
        errnew();
        goto done;
    }
    close(outfd);
    outfd = openfile(tmpname, 2);
    ok = wrhead();
    if (ok == 0) {
        errwrite(tmpname);
        goto done;
    }

    /* External symbols */
    g_byte = nexterns;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        errwrite(tmpname);
        goto done;
    }
    g_byte = nexterns >> 8;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        errwrite(tmpname);
        goto done;
    }
    for (;;) {
        if (mod == 0) {
            break;
        }
        if (mod->infile != 0) {
            infd = openfile(filetab[mod->num], 0);
        } else {
            infd = openfile(libname, 0);
        }
        if (infd < 0) {
            if (mod->infile != 0) {
                erropen(filetab[mod->num]);
            } else {
                erropen(libname);
            }
            goto done;
        }
        ltemp = extpos[mod->num];
        lseek(infd, ltemp, 0);
        ltemp = lseek(outfd, 0L, 1);
        extpos[mod->num] = ltemp;
        if (extcount[mod->num] != 0) {
            g_byte = extcount[mod->num];
            g_index = write(outfd, &g_byte, 1);
            if (g_index != 1) {
                errwrite(tmpname);
                goto fail;
            }
            g_byte = extcount[mod->num] >> 8;
            g_index = write(outfd, &g_byte, 1);
            if (g_index != 1) {
                errwrite(tmpname);
                goto fail;
            }
            g_count2 = extcount[mod->num] * SYMSIZE;
            bufptr = iobuf;
            if ((g_count2 & 0x8000) == 0) {
                g_index2 = read(infd, bufptr, g_count2);
                if (g_index2 != g_count2) {
                    errread(filetab[mod->num]);
                    goto fail;
                }
                g_index2 = write(outfd, bufptr, g_count2);
                if (g_index2 != g_count2) {
                    errwrite(tmpname);
                    goto fail;
                }
            } else {
                /* Too much for one read */
                g_count = 0x7FFF;
                g_index2 = read(infd, bufptr, g_count);
                if (g_index2 != g_count) {
                    errread(filetab[mod->num]);
                    goto fail;
                }
                g_index2 = write(outfd, bufptr, g_count);
                if (g_index2 != g_count) {
                    errwrite(tmpname);
                    goto fail;
                }
                bufptr += g_count;
                g_count = g_count2 - g_count;
                g_index2 = read(infd, bufptr, g_count);
                if (g_index2 != g_count) {
                    errread(filetab[mod->num]);
                    goto fail;
                }
                g_index2 = write(outfd, bufptr, g_count);
                if (g_index2 != g_count) {
                    errwrite(tmpname);
                    goto fail;
                }
            }
        } else {
            g_byte = 0;
            g_index = write(outfd, &g_byte, 1);
            if (g_index != 1) {
                errwrite(tmpname);
                goto fail;
            }
            g_index = write(outfd, &g_byte, 1);
            if (g_index != 1) {
                errwrite(tmpname);
                goto fail;
            }
        }
        close(infd);
        mod = mod->next;
    }

    /* Sections */
    libsects = lseek(outfd, 0L, 1);
    g_byte = nsects;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        errwrite(tmpname);
        goto done;
    }
    g_byte = nsects >> 8;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        errwrite(tmpname);
        goto done;
    }
    mod = firstmod;
    for (;;) {
        if (mod == 0) {
            break;
        }
        if (mod->infile != 0) {
            infd = openfile(filetab[mod->num], 0);
        } else {
            infd = openfile(libname, 0);
        }
        if (infd < 0) {
            if (mod->infile != 0) {
                erropen(filetab[mod->num]);
            } else {
                erropen(libname);
            }
            goto done;
        }
        ltemp = sectpos[mod->num];
        lseek(infd, ltemp, 0);
        ltemp = lseek(outfd, 0L, 1);
        sectpos[mod->num] = ltemp;
        g_byte = sectcnt[mod->num];
        g_index = write(outfd, &g_byte, 1);
        if (g_index != 1) {
            errwrite(tmpname);
            goto fail;
        }
        bufptr = iobuf;
        for (g_index = 0; g_index < sectcnt[mod->num]; g_index++) {
            g_count2 = SECTSIZE;
            g_index2 = read(infd, bufptr, g_count2);
            if (g_index2 != g_count2) {
                errread(filetab[mod->num]);
                goto fail;
            }
            g_index2 = write(outfd, bufptr, g_count2);
            if (g_index2 != g_count2) {
                errwrite(tmpname);
                goto fail;
            }
        }
        close(infd);
        mod = mod->next;
    }

    /* Code */
    mod = firstmod;
    for (;;) {
        if (mod == 0) {
            break;
        }
        if (mod->infile != 0) {
            infd = openfile(filetab[mod->num], 0);
        } else {
            infd = openfile(libname, 0);
        }
        if (infd < 0) {
            if (mod->infile != 0) {
                erropen(filetab[mod->num]);
            } else {
                erropen(libname);
            }
            goto done;
        }
        left = codepos[mod->num];
        ltemp = left;
        lseek(infd, ltemp, 0);
        ltemp = lseek(outfd, 0L, 1);
        codepos[mod->num] = ltemp;
        if (mod->infile != 0) {
            /* It ends at the count of the global symbols */
            left = globpos[mod->num] - left - 2;
            codelen[mod->num] = left;
        } else {
            left = codelen[mod->num];
        }
        while (left != 0) {
            if (left <= COPYSIZE) {
                g_count2 = left;
                g_index2 = read(infd, iobuf2, g_count2);
                if (g_index2 != g_count2) {
                    errread(filetab[mod->num]);
                    goto fail;
                }
                g_index2 = write(outfd, iobuf2, g_count2);
                if (g_index2 != g_count2) {
                    errwrite(tmpname);
                    goto fail;
                }
            } else {
                g_count2 = COPYSIZE;
                g_index2 = read(infd, iobuf2, g_count2);
                if (g_index2 != g_count2) {
                    errread(filetab[mod->num]);
                    goto fail;
                }
                g_index2 = write(outfd, iobuf2, g_count2);
                if (g_index2 != g_count2) {
                    errwrite(tmpname);
                    goto fail;
                }
            }
            left -= g_count2;
        }
        close(infd);
        mod = mod->next;
    }

    /* Global symbols */
    libglobs = lseek(outfd, 0L, 1);
    g_byte = nglobals;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        errwrite(tmpname);
        goto done;
    }
    g_byte = nglobals >> 8;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        errwrite(tmpname);
        goto done;
    }
    mod = firstmod;
    for (;;) {
        if (mod == 0) {
            break;
        }
        if (mod->infile != 0) {
            infd = openfile(filetab[mod->num], 0);
        } else {
            infd = openfile(libname, 0);
        }
        if (infd < 0) {
            if (mod->infile != 0) {
                erropen(filetab[mod->num]);
            } else {
                erropen(libname);
            }
            goto done;
        }
        ltemp = globpos[mod->num];
        lseek(infd, ltemp, 0);
        ltemp = lseek(outfd, 0L, 1);
        globpos[mod->num] = ltemp;
        if (globcnt[mod->num] != 0) {
            g_byte = globcnt[mod->num];
            g_index = write(outfd, &g_byte, 1);
            if (g_index != 1) {
                errwrite(tmpname);
                goto fail;
            }
            g_byte = globcnt[mod->num] >> 8;
            g_index = write(outfd, &g_byte, 1);
            if (g_index != 1) {
                errwrite(tmpname);
                goto fail;
            }
            g_count2 = globcnt[mod->num] * SYMSIZE;
            bufptr = iobuf;
            if ((g_count2 & 0x8000) == 0) {
                g_index2 = read(infd, bufptr, g_count2);
                if (g_index2 != g_count2) {
                    errread(filetab[mod->num]);
                    goto fail;
                }
                g_index2 = write(outfd, bufptr, g_count2);
                if (g_index2 != g_count2) {
                    errwrite(tmpname);
                    goto fail;
                }
            } else {
                /* Too much for one read */
                g_count = 0x7FFF;
                g_index2 = read(infd, bufptr, g_count);
                if (g_index2 != g_count) {
                    errread(filetab[mod->num]);
                    goto fail;
                }
                g_index2 = write(outfd, bufptr, g_count);
                if (g_index2 != g_count) {
                    errwrite(tmpname);
                    goto fail;
                }
                bufptr += g_count;
                g_count = g_count2 - g_count;
                g_index2 = read(infd, bufptr, g_count);
                if (g_index2 != g_count) {
                    errread(filetab[mod->num]);
                    goto fail;
                }
                g_index2 = write(outfd, bufptr, g_count);
                if (g_index2 != g_count) {
                    errwrite(tmpname);
                    goto fail;
                }
            }
        } else {
            g_byte = 0;
            g_index = write(outfd, &g_byte, 1);
            if (g_index != 1) {
                errwrite(tmpname);
                goto fail;
            }
            g_index = write(outfd, &g_byte, 1);
            if (g_index != 1) {
                errwrite(tmpname);
                goto fail;
            }
        }
        close(infd);
        mod = mod->next;
    }
    mod = firstmod;

    /* All symbols, and the list of the modules */
    libsyms = lseek(outfd, 0L, 1);
    g_index = wrsyms();
    if (g_index == 0) {
        goto done;
    }
    libmods = lseek(outfd, 0L, 1);
    g_index = wrmods();
    if (g_index == 0) {
        goto done;
    }

    /* Fill in the header */
    ltemp = lseek(outfd, 4L, 0);
    g_index = wrlong(libglobs);
    if (g_index == 0) {
        errwrite(tmpname);
        goto done;
    }
    g_index = wrlong(libsects);
    if (g_index == 0) {
        errwrite(tmpname);
        goto done;
    }
    g_index = wrlong(libsyms);
    if (g_index == 0) {
        errwrite(tmpname);
        goto done;
    }
    ltemp = 0x3B;
    ltemp = lseek(outfd, ltemp, 0);
    g_index = wrlong(libmods);
    if (g_index == 0) {
        errwrite(tmpname);
    }
    goto done;
fail:
    close(infd);
done:
    close(outfd);
}

/* Write the list of the modules. Returns 0 on an error */
wrmods()
{
    int ok;
    struct module *mod;

    ok = 1;
    mod = firstmod;
    g_byte = nmods;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        ok = 0;
        errwrite(tmpname);
        goto out;
    }
    g_byte = nmods >> 8;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        ok = 0;
        errwrite(tmpname);
        goto out;
    }
    for (;;) {
        if (mod == 0) {
            break;
        }
        for (g_index = 0; g_index < NAMEMAX; g_index++) {
            g_byte = mod->name[g_index];
            g_count2 = write(outfd, &g_byte, 1);
            if (g_count2 != 1) {
                ok = 0;
                errwrite(tmpname);
                goto out;
            }
        }
        for (g_index = 0; g_index < 8; g_index++) {
            g_byte = mod->date[g_index];
            g_count2 = write(outfd, &g_byte, 1);
            if (g_count2 != 1) {
                ok = 0;
                errwrite(tmpname);
                goto out;
            }
        }
        ltemp = extpos[mod->num];
        ok = wrlong(ltemp);
        if (ok == 0) {
            errwrite(tmpname);
            goto out;
        }
        ltemp = sectpos[mod->num];
        ok = wrlong(ltemp);
        if (ok == 0) {
            errwrite(tmpname);
            goto out;
        }
        ltemp = codelen[mod->num];
        ok = wrlong(ltemp);
        if (ok == 0) {
            errwrite(tmpname);
            goto out;
        }
        ltemp = codepos[mod->num];
        ok = wrlong(ltemp);
        if (ok == 0) {
            errwrite(tmpname);
            goto out;
        }
        ltemp = globpos[mod->num];
        ok = wrlong(ltemp);
        if (ok == 0) {
            errwrite(tmpname);
            goto out;
        }
        ltemp = symlen[mod->num];
        ok = wrlong(ltemp);
        if (ok == 0) {
            errwrite(tmpname);
            goto out;
        }
        ltemp = sympos[mod->num];
        ok = wrlong(ltemp);
        if (ok == 0) {
            errwrite(tmpname);
            goto out;
        }
        g_byte = mod->flags;
        g_index = write(outfd, &g_byte, 1);
        if (g_index != 1) {
            ok = 0;
            errwrite(tmpname);
            goto out;
        }
        g_byte = mod->flags >> 8;
        g_index = write(outfd, &g_byte, 1);
        if (g_index != 1) {
            ok = 0;
            errwrite(tmpname);
            goto out;
        }
        mod = mod->next;
    }
out:
    return ok;
}

/* Write a long, low byte first. Returns 0 on an error */
wrlong(n)
long n;
{
    int ok;

    ok = 1;
    g_byte = n;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        ok = 0;
        goto out;
    }
    g_byte = n >> 8;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        ok = 0;
        goto out;
    }
    g_byte = n >> 16;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        ok = 0;
        goto out;
    }
    g_byte = n >> 24;
    g_index = write(outfd, &g_byte, 1);
    if (g_index != 1) {
        ok = 0;
    }
out:
    return ok;
}

/*
 * Write all symbols of all modules. A record is a type, the length of the name,
 * the name, 7 bytes of flags and the value. SYMEND ends the records of a module.
 * Returns 0 on an error.
 */
wrsyms()
{
    int ok;
    int valsize;
    long len;
    struct module *mod;

    ok = 1;
    mod = firstmod;
    valsize = segdig / 2;
    valsize += addrdig / 2;
    while (mod != 0) {
        len = 0;
        bufptr = iobuf;
        if (sympos[mod->num] != 0) {
            if (mod->infile != 0) {
                infd = openfile(filetab[mod->num], 0);
            } else {
                infd = openfile(libname, 0);
            }
            if (infd < 0) {
                if (mod->infile != 0) {
                    erropen(filetab[mod->num]);
                } else {
                    erropen(libname);
                }
                goto out;
            }
            ltemp = sympos[mod->num];
            lseek(infd, ltemp, 0);
            ltemp = lseek(outfd, 0L, 1);
            sympos[mod->num] = ltemp;
            for (;;) {
                g_index = read(infd, &g_byte, 1);
                if (g_index != 1) {
                    errread(filetab[mod->num]);
                    ok = 0;
                    goto out;
                }
                len += 1;
                if (g_byte == SYMEND) {
                    g_index = write(outfd, &g_byte, 1);
                    if (g_index != 1) {
                        errwrite(tmpname);
                    }
                    break;
                }
                g_index = write(outfd, &g_byte, 1);
                if (g_index != 1) {
                    errwrite(tmpname);
                    ok = 0;
                    goto out;
                }
                g_index = read(infd, &g_byte, 1);
                if (g_index != 1) {
                    errread(filetab[mod->num]);
                    ok = 0;
                    goto out;
                }
                len += 1;
                g_index = write(outfd, &g_byte, 1);
                if (g_index != 1) {
                    errwrite(tmpname);
                    ok = 0;
                    goto out;
                }
                g_count2 = g_byte;
                g_count2 += valsize + 7;
                len += g_count2;
                g_index = read(infd, bufptr, g_count2);
                if (g_index != g_count2) {
                    errread(filetab[mod->num]);
                    ok = 0;
                    goto out;
                }
                g_index = write(outfd, bufptr, g_count2);
                if (g_index != g_count2) {
                    errwrite(tmpname);
                    ok = 0;
                    goto out;
                }
            }
            symlen[mod->num] = len;
            close(infd);
        } else {
            ltemp = lseek(outfd, 0L, 1);
            sympos[mod->num] = ltemp;
            g_byte = SYMEND;
            g_index = write(outfd, &g_byte, 1);
            if (g_index != 1) {
                errwrite(tmpname);
            }
            symlen[mod->num] = 1;
        }
        mod = mod->next;
    }
out:
    return ok;
}

/* Read the library's header, its counts and its modules */
loadlib()
{
    int fd;
    long pos;

    fd = -1;
    fd = openfile(libname, 0);
    if (fd == -1) {
        erropen(libname);
        goto bad;
    }
    g_count2 = read(fd, &recbyte, 1);
    if (g_count2 != 1) {
        errread(libname);
        goto bad;
    }
    if (recbyte != LIBFILE) {
        errobj(libname);
        goto bad;
    }
    g_count2 = read(fd, symbuf, 3);
    if (g_count2 != 3) {
        errread(libname);
        goto bad;
    }
    cputype = symbuf[0];
    cputype &= 0xFF;
    segdig = symbuf[1];
    segdig &= 0xFF;
    addrdig = symbuf[2];
    addrdig &= 0xFF;
    g_count2 = read(fd, symbuf, 12);
    if (g_count2 != 12) {
        errread(libname);
        goto bad;
    }
    libglobs = 0;
    libsects = 0;
    for (g_count2 = 0; g_count2 != 4; g_count2++) {
        pos = libglobs << 8;
        libglobs = pos;
        g_index3 = 3 - g_count2;
        libglobs |= symbuf[g_index3] & 0xFF;
        pos = libsects << 8;
        libsects = pos;
        g_index3 = 7 - g_count2;
        libsects |= symbuf[g_index3] & 0xFF;
        pos = libsyms << 8;
        libsyms = pos;
        g_index3 = 11 - g_count2;
        libsyms |= symbuf[g_index3] & 0xFF;
    }
    g_count2 = read(fd, symbuf, 3);
    if (g_count2 != 3) {
        errread(libname);
        goto bad;
    }
    g_1a38 = symbuf[0];
    g_1a38 &= 0xFF;
    recsize = symbuf[1];
    fillchar = symbuf[2];
    g_count2 = read(fd, symbuf, 40);
    if (g_count2 != 40) {
        errread(libname);
        goto bad;
    }
    for (g_count2 = 0; g_count2 != 40; g_count2++) {
        linkopts[g_count2] = symbuf[g_count2];
    }
    g_count2 = read(fd, symbuf, 256);
    if (g_count2 != 256) {
        errread(libname);
        goto bad;
    }
    libmods = 0;
    for (g_count2 = 0; g_count2 != 4; g_count2++) {
        pos = libmods << 8;
        libmods = pos;
        g_index3 = 3 - g_count2;
        libmods |= symbuf[g_index3] & 0xFF;
    }
    g_count2 = read(fd, &g_byte, 1);
    g_index2 = read(fd, &g_byte2, 1);
    if (g_count2 != 1 || g_index2 != 1) {
        errread(libname);
        goto bad;
    }
    itemp = g_byte;
    itemp &= 0xFF;
    itemp2 = g_byte2;
    itemp2 &= 0xFF;
    nexterns = (itemp2 << 8) | itemp;
    lseek(fd, libsects, 0);
    g_count2 = read(fd, &g_byte, 1);
    g_index2 = read(fd, &g_byte2, 1);
    if (g_count2 != 1 || g_index2 != 1) {
        errread(libname);
        goto bad;
    }
    itemp = g_byte;
    itemp &= 0xFF;
    itemp2 = g_byte2;
    itemp2 &= 0xFF;
    nsects = (itemp2 << 8) | itemp;
    ltemp = lseek(fd, libglobs, 0);
    g_count2 = read(fd, &g_byte, 1);
    g_index2 = read(fd, &g_byte2, 1);
    if (g_count2 != 1 || g_index2 != 1) {
        errread(libname);
        goto bad;
    }
    itemp = g_byte;
    itemp &= 0xFF;
    itemp2 = g_byte2;
    itemp2 &= 0xFF;
    nglobals = (itemp2 << 8) | itemp;
    ltemp = lseek(fd, libmods, 0);
    g_count2 = read(fd, &g_byte, 1);
    g_index2 = read(fd, &g_byte2, 1);
    if (g_count2 != 1 || g_index2 != 1) {
        errread(libname);
        goto bad;
    }
    itemp = g_byte;
    itemp &= 0xFF;
    itemp2 = g_byte2;
    itemp2 &= 0xFF;
    nmods = (itemp2 << 8) | itemp;
    rdmods(fd);
    goto done;
bad:
    corrupt = 1;
done:
    close(fd);
}

/* Read the list of the modules, and the counts and global symbols of each */
rdmods(fd)
int fd;
{
    int i;
    long pos;
    struct module *mod;

    for (i = 0; i < nmods; i++) {
        mod = newmod();
        if (mod == 0) {
            errmem();
        } else {
            mod->infile = 0;
            mod->num = nextnum;
            mod->flags = 0;
            mod->next = 0;
            mod->prev = 0;
            g_index = read(fd, mod->name, NAMEMAX);
            if (g_index != NAMEMAX) {
                errread(libname);
                free(mod);
                goto bad;
            }
            mod->name[NAMEMAX] = 0;
            g_index = read(fd, mod->date, 8);
            if (g_index != 8) {
                errread(libname);
                free(mod);
                goto bad;
            }
            g_count2 = read(fd, symbuf, 12);
            if (g_count2 != 12) {
                errread(libname);
                free(mod);
                goto bad;
            }
            extpos[mod->num] = 0;
            sectpos[mod->num] = 0;
            codelen[mod->num] = 0;
            for (g_count2 = 0; g_count2 != 4; g_count2++) {
                pos = extpos[mod->num] << 8;
                extpos[mod->num] = pos;
                g_index3 = 3 - g_count2;
                extpos[mod->num] |= symbuf[g_index3] & 0xFF;
                pos = sectpos[mod->num] << 8;
                sectpos[mod->num] = pos;
                g_index3 = 7 - g_count2;
                sectpos[mod->num] |= symbuf[g_index3] & 0xFF;
                pos = codelen[mod->num] << 8;
                codelen[mod->num] = pos;
                g_index3 = 11 - g_count2;
                codelen[mod->num] |= symbuf[g_index3] & 0xFF;
            }
            g_count2 = read(fd, symbuf, 12);
            if (g_count2 != 12) {
                errread(libname);
                free(mod);
                goto bad;
            }
            codepos[mod->num] = 0;
            globpos[mod->num] = 0;
            symlen[mod->num] = 0;
            for (g_count2 = 0; g_count2 != 4; g_count2++) {
                pos = codepos[mod->num] << 8;
                codepos[mod->num] = pos;
                g_index3 = 3 - g_count2;
                codepos[mod->num] |= symbuf[g_index3] & 0xFF;
                pos = globpos[mod->num] << 8;
                globpos[mod->num] = pos;
                g_index3 = 7 - g_count2;
                globpos[mod->num] |= symbuf[g_index3] & 0xFF;
                pos = symlen[mod->num] << 8;
                symlen[mod->num] = pos;
                g_index3 = 11 - g_count2;
                symlen[mod->num] |= symbuf[g_index3] & 0xFF;
            }
            g_count2 = read(fd, symbuf, 4);
            if (g_count2 != 4) {
                errread(libname);
                free(mod);
                goto bad;
            }
            sympos[mod->num] = 0;
            for (g_count2 = 0; g_count2 != 4; g_count2++) {
                pos = sympos[mod->num] << 8;
                sympos[mod->num] = pos;
                g_index3 = 3 - g_count2;
                sympos[mod->num] |= symbuf[g_index3] & 0xFF;
            }
            g_count2 = read(fd, &g_byte, 1);
            g_index2 = read(fd, &g_byte2, 1);
            if (g_count2 != 1 || g_index2 != 1) {
                errread(libname);
                free(mod);
                goto bad;
            }
            itemp = g_byte;
            itemp &= 0xFF;
            itemp2 = g_byte2;
            itemp2 &= 0xFF;
            mod->flags = (itemp2 << 8) | itemp;
            insmod(mod);
            showlist();

            pos = lseek(fd, 0L, 1);
            ltemp = lseek(fd, extpos[mod->num], 0);
            g_count2 = read(fd, &g_byte, 1);
            g_index2 = read(fd, &g_byte2, 1);
            if (g_count2 != 1 || g_index2 != 1) {
                errread(libname);
                free(mod);
                goto bad;
            }
            itemp = g_byte;
            itemp &= 0xFF;
            itemp2 = g_byte2;
            itemp2 &= 0xFF;
            extcount[mod->num] = (itemp2 << 8) | itemp;
            ltemp = lseek(fd, 0L, 1);
            extpos[mod->num] = ltemp;
            lseek(fd, sectpos[mod->num], 0);
            recbyte = 0;
            g_count2 = read(fd, &recbyte, 1);
            if (g_count2 != 1) {
                errread(libname);
                free(mod);
                goto bad;
            }
            sectcnt[mod->num] = recbyte;
            ltemp = lseek(fd, 0L, 1);
            sectpos[mod->num] = ltemp;
            ltemp = lseek(fd, globpos[mod->num], 0);
            g_count2 = read(fd, &g_byte, 1);
            g_index2 = read(fd, &g_byte2, 1);
            if (g_count2 != 1 || g_index2 != 1) {
                errread(libname);
                free(mod);
                goto bad;
            }
            itemp = g_byte;
            itemp &= 0xFF;
            itemp2 = g_byte2;
            itemp2 &= 0xFF;
            globcnt[mod->num] = (itemp2 << 8) | itemp;
            ltemp = lseek(fd, 0L, 1);
            globpos[mod->num] = ltemp;
            g_index2 = 0;
            while (g_index2 != globcnt[mod->num]) {
                g_count = read(fd, symbuf, SYMSIZE);
                if (g_count != SYMSIZE) {
                    errread(libname);
                    free(mod);
                    goto bad;
                }
                symbuf[SYMMOD] = mod->num & 0xFF;
                symbuf[SYMMOD + 1] = (mod->num >> 8) & 0xFF;
                cursym = findsym(symbuf);
                if (cursym != 0) {
                    g_count = 0;
                    while (symbuf[g_count] != 0 && g_count != NAMEMAX) {
                        argname[g_count] = symbuf[g_count];
                        g_count++;
                    }
                    argname[g_count] = 0;
                    strcat(argname, " in file ");
                    strcat(argname, libname);
                    errmult();
                    free(mod);
                    goto bad;
                }
                cursym = addsym(symbuf);
                if (cursym == 0) {
                    errmem();
                    free(mod);
                    goto bad;
                }
                g_index2++;
            }

            /* Back to the list */
            pos = lseek(fd, pos, 0);
            if (pos < 0) {
                errseek(libname);
                free(mod);
                goto bad;
            }
            nextnum++;
            nused++;
        }
    }
    goto done;
bad:
    corrupt = 1;
done:;
}

/* Read the header and the global symbols of an object file for module num */
readobj(fd, num)
int fd;
int num;
{
    int cpu;
    int addrs;
    int segs;
    long pos;

    g_count2 = read(fd, symbuf, 3);
    if (g_count2 != 3) {
        errread(filetab[num]);
        goto bad;
    }
    cpu = symbuf[0] & 0xFF;
    if (nmods == 0) {
        cputype = cpu;
    } else {
        if (cpu != cputype) {
            errobj(filetab[num]);
            goto bad;
        }
    }
    segs = symbuf[1] & 0xFF;
    addrs = symbuf[2] & 0xFF;
    if (nmods == 0) {
        addrdig = addrs;
        segdig = segs;
    }
    g_count2 = read(fd, symbuf, 12);
    if (g_count2 != 12) {
        errread(filetab[num]);
        goto bad;
    }
    globpos[num] = 0;
    sectpos[num] = 0;
    for (g_count2 = 0; g_count2 != 4; g_count2++) {
        pos = globpos[num] << 8;
        globpos[num] = pos;
        g_index3 = 3 - g_count2;
        globpos[num] |= symbuf[g_index3] & 0xFF;
        pos = sectpos[num] << 8;
        sectpos[num] = pos;
        g_index3 = 7 - g_count2;
        sectpos[num] |= symbuf[g_index3] & 0xFF;
        pos = sympos[num] << 8;
        sympos[num] = pos;
        g_index3 = 11 - g_count2;
        sympos[num] |= symbuf[g_index3] & 0xFF;
    }
    g_count2 = read(fd, symbuf, 3);
    if (g_count2 != 3) {
        errread(filetab[num]);
        goto bad;
    }
    g_1a38 = symbuf[0];
    g_1a38 &= 0xFF;
    if (symbuf[1] != 0x10) {
        recsize = symbuf[1];
    } else {
        recsize = 0x10;
    }
    if ((symbuf[2] & 0xFF) != 0xFF) {
        fillchar = symbuf[2];
    } else {
        fillchar = 0xFF;
    }
    g_count2 = read(fd, symbuf, 40);
    if (g_count2 != 40) {
        errread(filetab[num]);
        goto bad;
    }
    if (symbuf[0] != 0 && nmods == 0) {
        for (g_count2 = 0; g_count2 != 40; g_count2++) {
            linkopts[g_count2] = symbuf[g_count2];
        }
    }
    g_count2 = read(fd, symbuf, 256);
    if (g_count2 != 256) {
        errread(filetab[num]);
        goto bad;
    }
    if (isall) {
        nextpos = 0;
        for (g_count2 = 0; g_count2 != 4; g_count2++) {
            pos = nextpos << 8;
            nextpos = pos;
            g_index3 = 7 - g_count2;
            nextpos |= symbuf[g_index3] & 0xFF;
        }
    }
    g_count2 = read(fd, &g_byte, 1);
    g_index2 = read(fd, &g_byte2, 1);
    if (g_count2 != 1 || g_index2 != 1) {
        errread(filetab[num]);
        goto bad;
    }
    itemp = g_byte;
    itemp &= 0xFF;
    itemp2 = g_byte2;
    itemp2 &= 0xFF;
    extcount[num] = (itemp2 << 8) | itemp;
    nexterns += extcount[num];
    ltemp = lseek(fd, 0L, 1);
    extpos[num] = ltemp;
    lseek(fd, sectpos[num], 0);
    recbyte = 0;
    g_count2 = read(fd, &recbyte, 1);
    if (g_count2 != 1) {
        errread(filetab[num]);
        goto bad;
    }
    sectcnt[num] = recbyte;
    sectcnt[num] &= 0xFF;
    nsects += sectcnt[num];
    ltemp = lseek(fd, 0L, 1);
    sectpos[num] = ltemp;
    ltemp = sectcnt[num] * SECTSIZE;
    ltemp = lseek(fd, ltemp, 1);
    ltemp = lseek(fd, 0L, 1);
    codepos[num] = ltemp;
    ltemp = lseek(fd, globpos[num], 0);
    g_count2 = read(fd, &g_byte, 1);
    g_index2 = read(fd, &g_byte2, 1);
    if (g_count2 != 1 || g_index2 != 1) {
        errread(filetab[num]);
        goto bad;
    }
    itemp = g_byte;
    itemp &= 0xFF;
    itemp2 = g_byte2;
    itemp2 &= 0xFF;
    globcnt[num] = (itemp2 << 8) | itemp;
    nglobals += globcnt[num];
    ltemp = lseek(fd, 0L, 1);
    globpos[num] = ltemp;
    g_index2 = 0;
    while (g_index2 != globcnt[num]) {
        g_count = read(fd, symbuf, SYMSIZE);
        if (g_count != SYMSIZE) {
            errread(filetab[num]);
            goto bad;
        }
        symbuf[SYMMOD] = num & 0xFF;
        symbuf[SYMMOD + 1] = (num >> 8) & 0xFF;

        /*
         * A symbol that is the module's name with a character in front renames the
         * module. The flag only survives when it is the last symbol of the file.
         */
        prefixed = 0;
        if (ispacked == 0) {
            g_count = strncmp(modname, symbuf, NAMEMAX);
            if (g_count != 0) {
                g_ptr = symbuf;
                g_ptr++;
                g_count = strncmp(modname, g_ptr, NAMEMAX - 1);
                if (g_count == 0) {
                    prefixed = 1;
                    strncpy(modname, symbuf, NAMEMAX);
                }
            }
        }
        cursym = findsym(symbuf);
        if (cursym != 0) {
            if (exists == 0) {
                g_count = 0;
                while (symbuf[g_count] != 0 && g_count != NAMEMAX) {
                    argname[g_count] = symbuf[g_count];
                    g_count++;
                }
                argname[g_count] = 0;
                strcat(argname, " in file ");
                strcat(argname, filetab[num]);
                errmult();
                goto bad;
            } else {
                g_num = cursym->name[SYMMOD];
                g_num &= 0xFF;
                g_num |= cursym->name[SYMMOD + 1] << 8;
                if (g_num != num) {
                    g_count = 0;
                    while (symbuf[g_count] != 0 && g_count != NAMEMAX) {
                        argname[g_count] = symbuf[g_count];
                        g_count++;
                    }
                    argname[g_count] = 0;
                    strcat(argname, " in file ");
                    strcat(argname, filetab[num]);
                    errmult();
                    goto bad;
                }
            }
        }
        if (cursym == 0) {
            cursym = addsym(symbuf);
            if (cursym == 0) {
                errmem();
                goto bad;
            }
        } else {
            if (exists != 0) {
                copysym(symbuf, cursym);
            }
        }
        g_index2++;
    }
    goto done;
bad:
    isdup = 1;
done:;
}

/* Find module modname in a packed object file. Returns 0 when it isn't there */
findobj(fd)
int fd;
{
    int count;
    int ok;
    long pos;
    long next;

    ok = 0;
    lseek(fd, 0L, 0);
    while (ok == 0) {
        count = read(fd, &g_byte, 1);
        if (count != 1) {
            errread(argname);
            break;
        }
        if (g_byte == OBJFILE) {
            break;
        }
        ltemp = lseek(fd, 0L, 1);
        lseek(fd, 0x3EL, 1);
        count = read(fd, symbuf, 4);
        if (count != 4) {
            errread(argname);
            break;
        }
        next = 0;
        for (g_count2 = 0; g_count2 != 4; g_count2++) {
            pos = next << 8;
            next = pos;
            g_index3 = 3 - g_count2;
            next |= symbuf[g_index3] & 0xFF;
        }
        lseek(fd, 4L, 1);
        count = read(fd, symbuf, NAMEMAX);
        if (count != NAMEMAX) {
            errread(argname);
            break;
        }
        ok = strncmp(modname, symbuf, NAMEMAX);
        if (ok == 0) {
            ok = 1;
            lseek(fd, ltemp, 0);
        } else {
            ok = 0;
            lseek(fd, next, 0);
        }
    }
    return ok;
}

/* Go to the next module of a packed object file and get its name. Returns 0 at the end */
nextobj(fd, num)
int fd;
int num;
{
    int count;
    int ok;
    long pos;

    ok = 1;
    lseek(fd, nextpos, 0);
    count = read(fd, &recbyte, 1);
    if (count != 1) {
        ok = 0;
        errread(filetab[num]);
        goto out;
    }
    if (recbyte == OBJFILE) {
        ok = 0;
        goto out;
    }
    lseek(fd, 0x3EL, 1);
    count = read(fd, symbuf, 4);
    if (count != 4) {
        ok = 0;
        errread(filetab[num]);
        goto out;
    }
    ltemp = nextpos + 1;
    nextpos = 0;
    for (g_count2 = 0; g_count2 != 4; g_count2++) {
        pos = nextpos << 8;
        nextpos = pos;
        g_index3 = 3 - g_count2;
        nextpos |= symbuf[g_index3] & 0xFF;
    }
    lseek(fd, 4L, 1);
    count = read(fd, symbuf, NAMEMAX);
    if (count != NAMEMAX) {
        ok = 0;
        errread(filetab[num]);
    } else {
        strncpy(modname, symbuf, NAMEMAX);
    }
    lseek(fd, ltemp, 0);
out:
    return ok;
}

/* Get the name of the first module of a packed object file. Returns 0 on an error */
firstobj(fd)
int fd;
{
    int count;
    int ok;
    long pos;

    ok = 1;
    lseek(fd, 0x3EL, 1);
    count = read(fd, symbuf, 4);
    if (count != 4) {
        ok = 0;
        errread(argname);
        goto out;
    }
    nextpos = 0;
    for (g_count2 = 0; g_count2 != 4; g_count2++) {
        pos = nextpos << 8;
        nextpos = pos;
        g_index3 = 3 - g_count2;
        nextpos |= symbuf[g_index3] & 0xFF;
    }
    lseek(fd, 4L, 1);
    count = read(fd, symbuf, NAMEMAX);
    if (count != NAMEMAX) {
        ok = 0;
        errread(argname);
    } else {
        strncpy(modname, symbuf, NAMEMAX);
    }
    lseek(fd, 1L, 0);
out:
    return ok;
}
