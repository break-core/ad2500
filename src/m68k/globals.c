/*
 * Definitions of the globals that the modules share.
 *
 * The headers describe each one. The order gives the addresses. Names that
 * start with "gap" are variables that no code uses, named by address.
 */

#include "stdio.h"
#include "globals.h"

#define NOPND 7     /* operands of an expression result */
#define VALLEN 10   /* bytes of a value */
#define NAMELEN 50  /* file names */
#define TITLELEN 90 /* title and subtitle */

/* Memory left in the current block */
unsigned memleft;

/* Characters and flags */
char g_char;
char g_char2;
char g_char3;
char g_char4;
char flag3266;
char flag3267;
char flag3268;
char flag3269;
char flag326a;
char flag326b;
char asknames;
char lstlast;
char commch;
char symok;
char condflag;
char incomm;
char commend;
char signok;
char pass;
char condlst;
char lstmac;
char lineerr;
char nocode;
char noaddr;
char flag327a;
char bytefmt;
char wordfmt;
char noopnd;
char tryhex;
char flag327f;
char showequ;
char condline;
char flag3282;
char firstseg;
char morecode;
char nolist;
char lstflags;
char lstfcond;
char lstfsave;
char lstmode;
char lstmode2;
char lsterror;
char srceof;
char absmode;
char dblstar;
char flag328f;
char flag3290;
char signchk;
char wsflag;
char flag3293;
char flag3294;
char incflag;
char lowfirst;
char macfirst;
char macdef;
char macexp;
char enttype;
char entsect;
char hasentry;
char haslabel;
char flag329e;
char flag329f;
char secttype;
char xrefon;
char xrefoff;
char refid1;
char refid2;
char reffirst;
char refend;
char flag32a7;
char kbstop;
char flag32a9;
char flag32aa;
char flag32ab;
char callcond;
char flag32ad;
char xrefcols;
char refcol;
char opstart;
char asclst;
char eofflag;
char modopen;
char modmore;
char flag32b5;
char flag32b6;
char flag32b7;
char delim1;
char delim2;
char delimset;
char gap32bb[2];
char fpkind;
char gap32be[2];
char locchar;
char haslocal;
char locok;
char lastch;
char isvar;
char lsdirsep;
char flag32c6;
char autoeven;
char flag32c8;
char andmask;
char ormask;
char hadopt;
char sectflag;
char flag32cd;

/* Command line, file names and texts */
char cmdline[80];
char linkopts[40];
char srcname[NAMELEN];
char lstdir[NAMELEN];
char objfile[NAMELEN];
char pakname[NAMELEN];
char lstfile[NAMELEN];
char equseg[2];
char equval[VALLEN];
char valstk[160];
char tokbuf[300];
char opname[8];
char strbuf[300];

/* Conditional levels, one bit each */
char condstk[31];

/* Values, one byte per digit pair, and names */
char value[VALSIZE];
char symbuf[VALSIZE];
char pcadj[VALLEN];
char mnemonic[VALSIZE];
char label[SYMLEN + 1];
char modname[SYMLEN + 1];

/* Results of an expression, one entry per operand */
char isext[NOPND];
char extlo[NOPND];
char exthi[NOPND];
char symflag[NOPND];
char flag38a2[NOPND];
char gap38a9[7];
char symkind[NOPND];
char undefd[NOPND];
char symbit1[NOPND];
char symb20[NOPND];
char gap38cc[7];
char undef1[NOPND];
char undef2[NOPND];
char symbit8[NOPND];
char symb10[NOPND];
char symb32[NOPND];

/* Location counter, sections and values of ten bytes */
char locctr[VALLEN];
char locseg[2];
char altaddr[VALLEN];
char valseg[2];
int stack[STKLEN];
char sectoff[VALLEN];
char oplow[NOPND];
char ophigh[NOPND];
char opupper[NOPND];
char oplost1[NOPND];
char oplost2[NOPND];
char entval[VALLEN];
char entseg[2];
char xrefbeg[8];
char symb2d[NOPND];
char datestr[NAMELEN];
char title[TITLELEN];
char subttl[TITLELEN];
char symb31[4];
char tmpext[8];
char tmpchr[2];
char symtype[NOPND];
char gap3ab5[204];
char recname[81];
char incname[1];
char relmark[255];

/* Pointers */
char *g_ptr;
char *g_ptr2;
char *symp;
char *g_ptr3;
char *lstbuf;
char *lstptr;
char *lstend;
char *hdrbuf;
char *hdrptr;
char *memptr;
char *srcbuf;
char *srcptr;
char *incbuf;
char *incptr;
char *codebuf;
char *objbuf;
char *objptr;
char *objend;
char *relbeg;
char *relptr;
char *extbeg;
char *extptr;
char *p1beg;
char *p1end;
char *p2beg;
char *p2end;
char *textblk;
char *textend;
char *textptr;
char *parmlist;
char *parmend;
char *parmptr;
char *macprev;
char *macsave1;
char *macsave2;
char *macblk;
char *mactext;
char *macframe;
char *macfram0;
char *macargp;
char *macspmin;
char *macsptop;
char *macsp;
char *lineptr;
char *codeptr;
char *regstart;
char *tokstart;
char *linebeg;
char *linecode;
char *srcline;
struct sym *cursym;
struct sym *cursym2;
struct sym *labsym;
char *errmsg;
char *valsp;
char *tokp;
char *linepos;
char *numptr;
int *stkptr;
char *gap3dbe;
char *wordbeg;
char *wordnext;
char *nameblk;
char *wordbuf;
char *wordlim;
char *wordptr;
char *symname;
struct sym *symp2;
char *gap3de2;
char *xrefptr;
char *xreflast;
char *codemark;
char *lineend;
char *argp;
char *gap3dfa;
char *lstcode;
char *locnew;
char *locend;
char *locnext;
char *locbeg;
char *loctop;
char *locblk;
char *locfirst;
char *p5beg;
char *p5end;
char *gap3e26[30];
char *blocks[30];
char *mactab[27];
char *mactab2[27];
char **argvec;
char **envvec;

/* Counters and numbers */
int g_count;
int g_index;
int g_index2;
int g_index3;
int g_spaces;
int opfound;
int differs;
int symfound;
int cursect;
int nsect;
int nterms;
int opidx;
int colsleft;
int nerrors;
int nexts;
int extnext;
int opnum;
int objerror;
int memerr;
int srcfd;
int objfd;
int incfd;
int lstfd;
int parens;
int defradix;
int radix;
int tokidx;
int macfull;
int wordend;
int parmnum;
int nomore;
int blkidx;
int nblk;
int isabove;
int isbelow;
int xrefleft;
int exprret;
int gap4040;
int argcnt;
int kbmask;
int gap4046;
int srcread;
int bytepos;
int opstk[OPSTKLEN];

/* Stack of sections */
unsigned *sectto;
unsigned *sectfrom;
int *opsp;
unsigned *sectbase;
unsigned *secttop;
unsigned *sectsp;
char *gap4104;

/* Long numbers and file positions */
long g_long;
long g_long2;
long gap4110;
long endpos;
long modsize;
long extpos;
long sectpos;
long sympos;
FILE *memfp;
long modbeg;
long modnext;
long srcpos;
long lstpos;

/* Scratch integers and counts */
unsigned itemp;
unsigned itemp2;
unsigned fbyte;
unsigned fshift;
int gap4144;
unsigned fcarry;
unsigned carryx2;
unsigned carryx8;
unsigned carrysum;
unsigned borrow;
unsigned work1;
unsigned work2;
unsigned iflevel;
unsigned elslevel;
unsigned lineno;
int refline;
unsigned symcount;
int reclen;
unsigned nbytes;
unsigned lstlines;
int lstcol;
unsigned pageno;
unsigned blkcount;
int maccount;
unsigned curmac;
unsigned callif;
unsigned callels;
int opsect[NOPND];

/* Tables */
struct bucket *hashtab;
struct sect *secttab;
FILE *srcfp;
char *gap418c;
int olddel;
int gap4192[2];
