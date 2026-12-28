/*
 * Variables of the assembler and the linker that dosio.c uses. The headers of
 * each program declare them too, with their addresses.
 */

extern char *g_ptr;
extern int g_count;
extern char lstflags; /* bit 0 terminal, bit 1 printer, bit 2 disk */
extern char lstfcond; /* flags used inside false conditionals */
extern char lstmode;
extern char lsterror; /* line has an error */
extern unsigned lstlines;
extern unsigned lstwidth;
extern unsigned pagelen; /* lines per page */
extern int lstfd;
extern char *srcline; /* the line being assembled */
extern char incflag;  /* reading an include file */
extern char eofflag;  /* end of file reached, close it on the next read */
extern int incfd;
extern char *incbuf; /* 8K read buffer */
extern char *incptr;
extern char srceof;
extern char *srcbuf; /* 8K read buffer, also used to copy files */
extern char *srcptr;
extern int srcread;     /* bytes in the last read */
extern long srcpos;     /* file position after the last read */
extern char objfile[];  /* object file name */
extern char kbstop;     /* 1 after Esc, FF to stop the assembly */
extern unsigned lineno; /* number of the current source line */
extern char datestr[];
extern char formfeed; /* start the next page with a form feed */
extern char topmarg;  /* blank lines above the header */
extern char title[];  /* ends with '\n' */
extern char subttl[]; /* ends with '\n' */
extern int nerrors;   /* number of errors found */
extern long exitcode; /* exit code of the program */
extern int objfd;
extern char incname[];   /* include file name with its folder */
extern char *memptr;     /* next free byte in the current block */
extern unsigned memleft; /* bytes left in the current block */
extern int memerr;       /* the last allocation failed */
extern int nblocks;
extern char *blocks[];
extern char lstfile[]; /* disk listing file name */
extern int kbmask;
extern int srcfd;
extern char hostdos;  /* the host is MS-DOS: CR LF line ends, ';' between LIB folders */
extern char tmpext[]; /* text after the letters of a temporary file name */
extern char tmpchr[]; /* letters of the next temporary file, TEMP.AA and up */
extern unsigned pageno;
extern char *hdrbuf;
extern char *hdrptr;
extern char cmdline[];
extern char quiet;   /* don't show the command keys */
extern char lstopnd; /* the disk listing file is open */
