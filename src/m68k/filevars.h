/*
 * Files, memory blocks, command line and the section stack.
 *
 * Kept apart from globals.h because the compiler runs out of memory when a
 * large module declares every global.
 */

extern char incname[];     /* 3BD2, include file name with its folder */
extern char *memptr;       /* 3CF6, next free byte in the current block */
extern unsigned memleft;   /* 3260, bytes left in the current block */
extern int memerr;         /* 401A, the last allocation failed */
extern int nblocks;        /* 161E */
extern char *blocks[];     /* 3E9E */
extern char lstfile[];     /* 340E, disk listing file name */
extern int kbmask;         /* 4044 guess */
extern char lstask[];      /* 12D9 */
extern char errask[];      /* 130E */
extern char onoffask[];    /* 1345 */
extern char dirsep;        /* 12D8, '\\' */
extern int srcfd;          /* 401C */
extern char hostdos;       /* 15EE, the host is MS-DOS: CR LF line ends, ';' between LIB folders */
extern char tmpext[];      /* 3AA4, suffix of temporary files, only the linker uses it */
extern char tmpchr[];      /* 3AAC, letters of the next temporary file */
extern unsigned pageno;    /* 4166 */
extern char *hdrbuf;       /* 3CEE */
extern char *hdrptr;       /* 3CF2 */
extern char cmdline[];     /* 32CE */
extern char quiet;         /* 15F5, don't show the command keys */
extern char lstopnd;       /* 15F7, the disk listing file is open */
extern char **envvec;      /* 3FF2 */
extern int argcnt;         /* 4042 */
extern char banner[];      /* 008E, printed when the program starts */
extern int nsect;          /* 4008, number of sections */
extern unsigned *sectbase; /* 40F8, last entry of the stack */
extern unsigned *sectto;   /* 40EC */
extern unsigned *sectfrom; /* 40F0 */
extern int extnext;        /* 4014, next external symbol number */
