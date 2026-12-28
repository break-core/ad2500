/*
 * Macro definitions and calls.
 *
 * Kept apart from globals.h because the compiler runs out of memory when a
 * large module declares every global.
 */

/* Macro definitions */
extern char macdef;    /* 3298, a definition is being stored */
extern char *mactab[]; /* 3F16, name blocks by first letter, the last entry for other characters */
extern char *textblk;  /* 3D3A, text block being filled */
extern char *textend;  /* 3D3E */
extern char *textptr;  /* 3D42, next free byte */
extern char *parmlist; /* 3D46, parameter names of the definition */
extern char *parmptr;  /* 3D4E */
extern int parmnum;    /* 4030 */
extern int differs;    /* 4002, the word is not the parameter being compared */
extern int macfull;    /* 402C, no memory left for the text */
extern char *nameblk;  /* 3DCA, name block being searched */
extern int nomore;     /* 4032, all name blocks were searched */

/* Macro calls */
extern char macexp;      /* 3299, a macro is being expanded */
extern char *mactext;    /* 3D62, next byte of the text */
extern char *macblk;     /* 3D5E, its block */
extern char *macprev;    /* 3D52, block before it */
extern char *macsave1;   /* 3D56, only saved and restored */
extern char *macsave2;   /* 3D5A, only saved and restored */
extern char *macframe;   /* 3D66, frame of the current call */
extern char *macargp;    /* 3D6E, position in the frame */
extern char *macspmin;   /* 3D72, lowest address of the frame stack */
extern char *macsp;      /* 3D7A, frame stack pointer, grows down */
extern int maccount;     /* 416A, number of calls so far */
extern unsigned curmac;  /* 416C, number of the current call */
extern unsigned callif;  /* 416E, iflevel at the call */
extern unsigned callels; /* 4170, elslevel at the call */
extern char callcond;    /* 32AC, condflag at the call */
extern char fewparms;    /* 1614 guess, missing arguments are allowed */
extern char lstmac;      /* 3276, macro expansions are listed */
extern char delim1;      /* 32B8, character that opens a delimited argument */
extern char delim2;      /* 32B9, character that closes it */

/* Words of a macro line */
extern char *wordbuf;  /* 3DCE */
extern char *wordptr;  /* 3DD6 */
extern char *wordbeg;  /* 3DC2 */
extern char *wordnext; /* 3DC6, after the word and its separator */
extern int wordend;    /* 402E, the end of the word was found */
extern char *lineend;  /* 3DF2 */
