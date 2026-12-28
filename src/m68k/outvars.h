/*
 * Listing, object file buffers and parts of an object record.
 *
 * Kept apart from globals.h because the compiler runs out of memory when a
 * large module declares every global.
 */

extern char *lstbuf;    /* 3CE2 */
extern char *lstptr;    /* 3CE6 */
extern char *lstend;    /* 3CEA */
extern int lstindnt;    /* 008C, columns to skip after a wrapped line */
extern char lstfsave;   /* 3288 */
extern char lstlast;    /* 326D */
extern int reclen;      /* 415E, itemp & 0xFF */
extern int g_spaces;    /* 3FFE */
extern int objfd;       /* 401E */
extern char *objbuf;    /* 3D0E */
extern char *objptr;    /* 3D12 */
extern char *objend;    /* 3D16 */
extern char *codemark;  /* 3DEE guess */
extern char *p1beg;     /* 3D2A */
extern char *p1end;     /* 3D2E */
extern char *p5beg;     /* 3E1E */
extern char *p5end;     /* 3E22 */
extern char *relbeg;    /* 3D1A, start of the section relocations */
extern char *relptr;    /* 3D1E, next free byte */
extern char *extbeg;    /* 3D22, start of the external references */
extern char *extptr;    /* 3D26, next free byte */
extern char relmark[];  /* 3BD3, code bytes the linker will patch, marked in the listing */
extern int codecols;    /* 008A, width of the code column */
extern char *lstcode;   /* 3DFE, next code byte to list */
extern char *linecode;  /* 3D92, first code byte of a continuation line */
extern unsigned nbytes; /* 4160, code bytes left to list */
extern int colsleft;    /* 400E, columns left before the source text */
extern int bytepos;     /* 404A, offset of the byte in the code of the line */
extern char nocode;     /* 3278, no code column */
extern char morecode;   /* 3284, the code needs another line */
extern char pcadj[];    /* 37F5, offset of the PC in a relative instruction */
extern char lsttitle[]; /* 010C, first heading line of a listing page */
extern char lstrule[];  /* 014F, line under the heading */
extern char xrefhead[]; /* 0190, heading of the cross reference */
extern char errpre[];   /* 0D90 */
extern char errpost[];  /* 0D9F */
extern long lstpos;     /* 4138, position in the listing file */
