/*
 * Definitions of the globals that the modules share.
 *
 * The headers describe each one. The order gives the addresses. Names that
 * start with "gap" are variables that no code uses, named by address.
 */

#include "stdio.h"
#include "globals.h"
#include "sections.h"

#define LINESIZE 312 /* input lines */
#define VALLEN 10    /* bytes of an address */
#define SEGLEN 2     /* bytes of a segment */
#define CODELEN 255  /* most code in one record */
#define OPTLEN 40    /* options from the source */
#define NRECBLK 40   /* blocks of map records */
#define NMEMBLK 30   /* blocks of memory */

/* Memory left in the current block */
unsigned memleft;

/* Characters and flags */
char g_byte;
char g_byte2;
char g_byte3;
char g_char;
char recsum;
char hidigit;
char fillchar;
char libsdone;
char asking;
char hascolon;
char lstflags;
char savcode;
char ext1;
char ext2;
char ext3;
char mapsect;
char kbstop;
char lstfcond;
char lstmode;
char lsterror;
char lstopnd;
char mapmore;
char fromargs;
char fromfile;
char optmic;
char optext;
char optzax;
char quiet;
char nocode;
char fromrec;
char skipofs;
char isfirst;
char gotfirst;
char incflag;
char srceof;
char topmarg;
char hexfull;
char recsize;
char eofflag;
char isneg;
char dirpage;
char ishead;
char lstreloc;
char symb2d;
char symb2e;
char symb2f;
char symb30;
char symb31;
char symb32;

/* Lines and names */
char linkopts[OPTLEN];
char cmdline[LINESIZE];
char nosym[sizeof(struct sym)];
char tmpext[7];
char tmpchr[2];

/* Addresses, low byte first */
char gapsize[VALLEN];
char orgsize[VALLEN];
char curseg[SEGLEN];
char curadr[VALLEN];

/* Flags of the sections by name, see mksect */
char hasaddr[MAXSECT];
char sectf58[MAXSECT];
char sectf21[MAXSECT];
char sectflg[MAXSECT];

/* Addresses, low byte first */
char nextaddr[VALLEN];
char nextseg[SEGLEN];
char loadaddr[VALLEN];
char loadseg[VALLEN];
char lastadr[VALLEN];
char hexaddr[VALLEN];
char hexseg[SEGLEN];
char newaddr[VALLEN];
char newseg[SEGLEN];
char mapseg[SEGLEN];
char mapstart[VALLEN];
char mapend[VALLEN];
char mapsize[VALLEN];
char recseg[SEGLEN];
char recadr[VALLEN];
char wantadr[VALLEN];
char entryadr[VALLEN];
char entryseg[SEGLEN];

/* Start of each output section */
char startadr[MAXSECT][VALLEN];
char startseg[MAXSECT][SEGLEN];

/* File names */
char outname[NAMELEN];
char lstname[NAMELEN];
char dbgname[NAMELEN];

/* Flags of the output sections */
char filemark[MAXFILES];
char secdone[MAXSECT];

/* Texts of the page header and file names */
char datestr[NAMELEN];
char objfile[NAMELEN];
char lstfile[NAMELEN];
char cmdfile[NAMELEN];

/* Values being worked out */
char adjust[VALLEN];
char fieldpc[VALLEN];
char field[VALLEN];

/* Title, subtitle and the other names */
char title[1];
char subttl[1];
char incname[LINESIZE];
char relname[NAMELEN];

/* Code being relocated */
char posbyte[4];
char codelst[CODELEN];

/* Output sections */
char tempname[MAXSECT][TEMPLEN];
char sectaddr[MAXSECT][VALLEN];
char codeloc[MAXSECT][VALLEN];
char sectload[MAXSECT][VALLEN];
char sectseg[MAXSECT][SEGLEN];

/* Pointers */
char *g_ptr;
char *g_ptr2;
char *text1;
char *text2;
char *sectp;
char *relsect;
char *codesect;
char *filename;
char (*libname)[NAMELEN];
char *linebuf;
char *lineptr;
char *memptr;
char *cursym;
struct sym *newsym;
char *symname;
struct sym *symp;
char *lstptr;
char *lstbuf;
char *lstend;
char *extlist;
char *extp;
char *inbuf;
char *inend;
char *inptr;
char *outbuf;
char *outend;
char *outptr;
char *codebuf;
char *codeend;
char *recptr;
char *savptr;
char *hexbuf;
char *hexptr;
char *fmtname;
char *dbgbuf;
char *dbgend;
char *dbgptr;
char *argp;
char *cmdptr;
char *srcline;
char *incbuf;
char *srcptr;
char *incptr;
char *srcbuf;
char *hdrbuf;
char *hdrptr;
char *newsect;

/* Tables of pointers */
char *sectlist[MAXFILES];
char *tempbuf[MAXSECT];
char *tempptr[MAXSECT];
char *recblk[NRECBLK];
char *blocks[NMEMBLK];

/* Command line */
char **argvec;
char **envvec;

/* Counters and flags */
int g_count;
int g_index;
int g_index2;
int g_count2;
int g_count3;
int g_count4;
int inread;
int g_index3;
int g_index4;
int rectype;
int gap99b8;
int curfd;
int wrerr;
int notzero;
int hash;
int cputype;
int outfmt;
int segdigs;
int adrdigs;
int outsdigs;
int outadigs;
int segbytes;
int addrlen;
int outsbyte;
int outabyte;
int memerr;
int filenum;
int nerrors;
int lastfile;
int nfiles;
int symfound;
int differs;
int blkidx;
int nblk;
int nglobs;
int nexts;
int lstfd;
int dbgfd;
int outfd;
int infd;
int inlast;
int cursect;
int cursec;
int prevsec;
int secchg;
int secnew;
int secfirst;
int sectno;
int nstarted;
int codedone;
int lowsect;
int gapleft;
int atorg;
int noout;
int extres;
int ineof;
int ineof2;
int outerr;
int firstout;
int hexcnt;
int segcnt;
int hexend;
int hasentry;
int recleft;
int savleft;
int recnum;
int savnum;
int mapopen;
int cmpcol;
int isabove;
int isbelow;
int optlist;
int optsym;
int optabbr;
int atend;
int gap9a3a;
int objfd;
int argcnt;
int cmdfd;
int srcread;
int incfd;
int srcfd;
int kbmask;
int libnum;
int nlibs;
int libfd;
int relfd;
int lstoff;

/* Tables by section and file */
int tempfd[MAXSECT];
int filefd[MAXFILES];
int sectcnt[MAXFILES];
int filelib[MAXFILES];

/* Numbers being worked out */
unsigned itemp;
unsigned itemp2;
unsigned itemp3;
unsigned itemp4;
unsigned itemp5;
unsigned carry;
int borrow;
int recline;
int codeoff;
unsigned relno;
unsigned lstwidth;
unsigned pageno;
unsigned pagelen;
unsigned lstlines;
unsigned lineno;
unsigned instaddr;
unsigned destaddr;
unsigned reladdr;
unsigned codeaddr;
long ltemp;
long dbgpos;
long sectpos;
long exitcode;
long srcpos;
long ltemp2;
long lstadr;

/* Places in the object files */
long extpos[MAXFILES];
long globpos[MAXFILES];
long codepos[MAXFILES];
long allpos[MAXFILES];
long temppos[MAXSECT];

/* Tables and long numbers */
struct bucket *hashtab;
struct sect *secttab;
FILE *cmdfp;
int gapb6a2[4];
long ltemp3;
