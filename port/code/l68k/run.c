// Made by port/translate.py from src/l68k/run.c
// Changes belong in that file

#include "lattice.h"

struct S__iobuf {
    i16 m_id;
};
_Static_assert(sizeof(struct S__iobuf) == 2, "layout");
struct S_sym {
    i8 m_name[32];
    i8 m_rest[29];
};
_Static_assert(sizeof(struct S_sym) == 61, "layout");
struct S_bucket {
    ptr m_blk[35];
    ptr m_next;
    i16 m_nblk;
    i16 m_f92;
    i16 m_last;
    i16 m_f96;
};
_Static_assert(sizeof(struct S_bucket) == 152, "layout");
struct S_sect {
    i8 m_name[32];
    i8 m_val[10];
    i8 m_seg[2];
    i8 m_f2c[12];
    i8 m_size[10];
    i8 m_flags;
    i8 m_unused[3];
};
_Static_assert(sizeof(struct S_sect) == 70, "layout");

extern i16 x_argcnt;
extern ptr x_argvec;
extern ptr x_envvec;
extern i16 x_nblocks;
extern i32 x_exitcode;
extern i16 x_nerrors;
extern i16 x_wrerr;
extern i8 x_fromargs;
extern i8 x_fromfile;
extern ptr x_argp;
extern ptr x_cmdptr;
extern i8 x_quiet;
extern i8 x_g_byte;
extern i8 x_g_byte2;
extern i8 x_g_byte3;
extern i8 x_g_char;
extern ptr x_g_ptr;
extern ptr x_g_ptr2;
extern ptr x_text1;
extern ptr x_text2;
extern i16 x_differs;
extern i16 x_g_count;
extern i16 x_g_index;
extern i16 x_g_index2;
extern i16 x_g_count2;
extern i16 x_g_count3;
extern i16 x_g_index3;
extern i16 x_g_index4;
extern u16 x_itemp;
extern u16 x_itemp2;
extern u16 x_itemp3;
extern u16 x_itemp4;
extern u16 x_itemp5;
extern u16 x_carry;
extern i32 x_ltemp;
extern i32 x_ltemp2;
extern i8 x_lstflags;
extern i16 x_lstfd;
extern ptr x_linebuf;
extern ptr x_lineptr;
extern ptr x_lstbuf;
extern ptr x_lstptr;
extern ptr x_lstend;
extern ptr x_hashtab;
extern ptr x_symname;
extern ptr x_symp;
extern ptr x_cursym;
extern i16 x_symfound;
extern i16 x_nblk;
extern i16 x_blkidx;
extern i16 x_nfiles;
extern i16 x_filenum;
extern i16 x_lastfile;
extern ptr x_filename;
extern i32 x_extpos[];
extern i16 x_infd;
extern i16 x_inread;
extern i16 x_inlast;
extern i16 x_ineof;
extern i16 x_ineof2;
extern ptr x_inbuf;
extern ptr x_inend;
extern ptr x_inptr;
extern ptr x_sectlist[];
extern i16 x_sectcnt[];
extern ptr x_sectp;
extern i16 x_sectno;
extern i8 x_sectload[][10];
extern i8 x_sectaddr[][10];
extern i8 x_sectseg[][2];
extern i8 x_tempname[][57];
extern i8 x_secdone[];
extern i8 x_nextaddr[];
extern i8 x_nextseg[];
extern i8 x_loadaddr[];
extern i8 x_loadseg[];
extern i8 x_tmpext[];
extern i8 x_tmpchr[];
extern ptr x_codebuf;
extern i8 x_codelst[];
extern i16 x_codeoff;
extern ptr x_relsect;
extern u16 x_relno;
extern i16 x_recline;
extern i16 x_cursect;
extern ptr x_codesect;
extern i8 x_adjust[];
extern i8 x_fieldpc[];
extern i8 x_field[];
extern i16 x_borrow;
extern u16 x_instaddr;
extern u16 x_destaddr;
extern u16 x_reladdr;
extern u16 x_codeaddr;
extern i8 x_curseg[];
extern i16 x_addrlen;
extern i16 x_cputype;
extern i8 x_msgfar[];
extern i8 x_linfar[];
extern ptr x_extlist;
extern ptr x_extp;
extern i8 x_nosym[];
extern i8 x_isneg;
extern i8 x_dirpage;
extern i8 x_cmdline[];
extern i8 x_xname[];
extern i8 x_xmsgseg2[];
extern i8 x_xextfile[];
extern i8 x_xmsgfar[];
extern i8 x_xmsglo[];
extern i8 x_xmsghi[];
extern i8 x_libsdone;
extern ptr x_libname;
extern i16 x_libnum;
extern i16 x_nlibs;
extern i16 x_libfd;
extern i16 x_filelib[];
extern i16 x_filefd[];
extern i32 x_globpos[];
extern i32 x_codepos[];
extern i32 x_allpos[];
extern i32 x_sectpos;
extern ptr x_newsym;
extern i16 x_nglobs;
extern i16 x_nexts;
extern i16 x_hash;
extern ptr x_secttab;
extern i8 x_hasaddr[];
extern i8 x_sectf58[];
extern i8 x_sectf21[];
extern i8 x_sectflg[];
extern i8 x_startadr[][10];
extern i8 x_startseg[][2];
extern ptr x_newsect;
extern i16 x_cmpcol;
extern i16 x_isabove;
extern i16 x_isbelow;
extern i16 x_dbgfd;
extern ptr x_dbgbuf;
extern ptr x_dbgend;
extern ptr x_dbgptr;
extern i32 x_dbgpos;
extern i8 x_symb2d;
extern i8 x_symb2e;
extern i8 x_symb2f;
extern i8 x_symb30;
extern i8 x_symb31;
extern i8 x_symb32;
extern i16 x_curfd;
extern i16 x_cmdfd;
extern ptr x_cmdfp;
extern i8 x_cmdfile[];
extern i8 x_linkopts[];
extern i8 x_lstname[];
extern i8 x_dbgname[];
extern i8 x_outname[];
extern i16 x_outfd;
extern i16 x_extres;
extern i8 x_ext1;
extern i8 x_ext2;
extern i8 x_ext3;
extern i8 x_asking;
extern i8 x_hascolon;
extern i8 x_skipofs;
extern i8 x_gotfirst;
extern i16 x_g_count4;
extern i16 x_outfmt;
extern i8 x_optmic;
extern i8 x_optext;
extern i8 x_optzax;
extern i16 x_optabbr;
extern i16 x_optsym;
extern i16 x_optlist;
extern i8 x_recsize;
extern i8 x_fillchar;
extern i16 x_segdigs;
extern i16 x_adrdigs;
extern i16 x_segbytes;
extern i16 x_outsdigs;
extern i16 x_outadigs;
extern i16 x_outsbyte;
extern i16 x_outabyte;
extern ptr x_fmtname;
extern ptr x_codeend;
extern ptr x_outbuf;
extern ptr x_outend;
extern ptr x_outptr;
extern ptr x_hexbuf;
extern ptr x_hexptr;
extern i16 x_hexcnt;
extern i8 x_hexfull;
extern i8 x_hexaddr[];
extern i8 x_hexseg[];
extern i8 x_newaddr[];
extern i8 x_newseg[];
extern i16 x_outerr;
extern ptr x_recptr;
extern ptr x_recblk[];
extern i16 x_recleft;
extern i16 x_recnum;
extern i16 x_cursec;
extern i16 x_prevsec;
extern i16 x_secchg;
extern i16 x_secnew;
extern i16 x_secfirst;
extern i16 x_nstarted;
extern i16 x_hasentry;
extern i16 x_atend;
extern i8 x_isfirst;
extern i8 x_ishead;
extern i16 x_codedone;
extern i8 x_filemark[];
extern i8 x_lstreloc;
extern i16 x_relfd;
extern i8 x_relname[];
extern i8 x_mapmore;
extern i8 x_mapsect;
extern ptr x_savptr;
extern i16 x_savleft;
extern i16 x_savnum;
extern i16 x_mapopen;
extern i8 x_lastadr[];
extern i8 x_mapseg[];
extern i8 x_mapstart[];
extern i8 x_mapend[];
extern i8 x_mapsize[];
extern i8 x_recseg[];
extern i8 x_recadr[];
extern i8 x_wantadr[];
extern i8 x_hostvms;
extern i8 x_flag03bd;
extern i8 x_nosymtab;
extern i8 x_banner[];
extern u16 x_memleft;
extern i16 x_memerr;
i16 x_nextsym(void);
i16 x_putdbg(i8);
i16 x_flushdbg(void);
i16 x_dbghex(i8);
i8 x_dbgtype(void);
i16 x_relextrn(void);
i16 x_ext0a(void);
i16 x_ext0b(void);
i16 x_ext01(void);
i16 x_ext02(void);
i16 x_ext0f(void);
i16 x_ext04(void);
i16 x_ext06(void);
i16 x_ext26(void);
i16 x_ext05(void);
i16 x_ext11(void);
i16 x_ext1c(void);
i16 x_ext08(void);
i16 x_ext09(void);
i16 x_ext0d(void);
i16 x_ext22(void);
i16 x_ext20(void);
i16 x_ext21(void);
i16 x_ext23(void);
i16 x_ext0c(void);
i16 x_ext27(void);
i16 x_asklibs(void);
i16 x_rdglobs(i16, i16);
i16 x_relsym(void);
i16 x_findmod(ptr);
i16 x_addmod(void);
i16 x_rdexts(i16);
i16 x_needmods(i16);
i16 x_rdsect(i16, i16);
i16 x_mksect(i16);
i16 x_main(i16, ptr, ptr);
i16 x_nullfn1(void);
i16 x_mapexe(void);
i16 x_maphex(void);
i16 x_mapxhex(void);
i16 x_putrec(i8);
i8 x_getrec(void);
i16 x_puthex(i8);
i16 x_outcode(i8);
i16 x_outflush(void);
i16 x_outclose(void);
i16 x_rdcode(void);
i16 x_rel06(void);
i16 x_rpcrel(void);
i16 x_rel07(void);
i16 x_rel23(void);
i16 x_rel05(void);
i16 x_rel1d(void);
i16 x_rel09(void);
i16 x_rlong(void);
i16 x_rel0e(void);
i16 x_rel0d(void);
i16 x_relocate(void);
i16 x_link(void);
i16 x_symlist(void);
i16 x_readline(ptr);
i16 x_upcase(ptr);
i8 x_letter(i8);
i16 x_skipws(ptr);
i16 x_lstline(ptr);
i16 x_lstout(ptr);
i16 x_lookup(ptr);
i8 x_readbyte(void);
i16 x_setaddrs(void);
i16 x_putfname(i16);
i8 x_hexchar(i8);
i8 x_hexval(i8);
void x_initio(void);
void x_setlong(void);
i16 x_openraw(ptr, i16);
i16 x_openrd(ptr);
void x_nullfn2(void);
void x_nullfn3(void);
i16 x_creatraw(ptr);
void x_prtputc(i8);
void x_prtnl(void);
void x_setdefa(void);
void x_getsrc(void);
i16 x_setext(ptr, i8, i8, i8);
ptr x_getblk(i32);
ptr x_alloc(i32);
i16 x_lstcrlf(ptr);
void x_getdate(void);
void x_kbclear(void);
void x_escape(void);
void x_lstopen(void);
void x_kbcheck(void);
void x_lsthelp(void);
void x_delfile(ptr);
i16 x_copyfile(ptr, ptr);
i16 x_always1(void);
void x_lsthead(void);
i16 x_findinc(ptr);
i16 x_exists(ptr, i16);
void x_abortasm(void);
DATA i8 t_run_1[] = {65, 115, 115, 101, 109, 98, 108, 101, 114, 32, 76, 105, 115, 116, 105, 110, 103, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 58, 32, 0};
DATA i8 t_run_2[] = {68, 105, 115, 107, 32, 76, 105, 115, 116, 105, 110, 103, 32, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_run_3[] = {83, 121, 109, 98, 111, 108, 32, 84, 97, 98, 108, 101, 32, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_run_4[] = {70, 111, 114, 109, 97, 116, 32, 32, 32, 58, 32, 0};
DATA i8 t_run_5[] = {76, 105, 110, 107, 101, 114, 32, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_run_6[] = {77, 105, 99, 114, 111, 116, 101, 107, 0};
DATA i8 t_run_7[] = {69, 120, 116, 101, 110, 100, 101, 100, 32, 77, 105, 99, 114, 111, 116, 101, 107, 0};
DATA i8 t_run_8[] = {90, 97, 120, 0};
DATA i8 t_run_9[] = {65, 98, 98, 114, 101, 118, 105, 97, 116, 101, 100, 32, 50, 53, 48, 48, 32, 65, 46, 68, 46, 0};
DATA i8 t_run_10[] = {50, 53, 48, 48, 32, 65, 46, 68, 46, 0};
DATA i8 t_run_11[] = {60, 78, 111, 110, 101, 32, 83, 112, 101, 99, 105, 102, 105, 101, 100, 62, 0};
DATA i8 t_run_12[] = {10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 107, 32, 69, 114, 114, 111, 114, 115, 32, 58, 32, 32, 0};
DATA i8 t_run_13[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 79, 117, 116, 112, 117, 116, 32, 70, 111, 114, 109, 97, 116, 32, 58, 32, 32, 0};
DATA i8 t_run_14[] = {69, 120, 101, 99, 117, 116, 97, 98, 108, 101, 0};
DATA i8 t_run_15[] = {73, 110, 116, 101, 108, 32, 72, 101, 120, 0};
DATA i8 t_run_16[] = {69, 120, 116, 101, 110, 100, 101, 100, 32, 73, 110, 116, 101, 108, 32, 72, 101, 120, 0};
DATA i8 t_run_17[] = {84, 101, 107, 116, 114, 111, 110, 105, 120, 32, 72, 101, 120, 0};
DATA i8 t_run_18[] = {77, 111, 116, 111, 114, 111, 108, 97, 32, 83, 49, 57, 0};
DATA i8 t_run_19[] = {77, 111, 116, 111, 114, 111, 108, 97, 32, 83, 50, 56, 0};
DATA i8 t_run_20[] = {77, 111, 116, 111, 114, 111, 108, 97, 32, 83, 51, 55, 0};
DATA i8 t_run_21[] = {10, 77, 101, 109, 111, 114, 121, 32, 85, 115, 97, 103, 101, 32, 69, 110, 97, 98, 108, 101, 100, 10, 0};
DATA i8 t_run_22[] = {67, 97, 110, 39, 116, 32, 70, 105, 110, 100, 32, 76, 105, 110, 107, 101, 114, 32, 68, 97, 116, 97, 32, 70, 105, 108, 101, 32, 58, 32, 37, 115, 10, 0};
DATA i8 t_run_23[] = {37, 115, 0};
DATA i8 t_run_24[] = {73, 110, 112, 117, 116, 32, 32, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_run_25[] = {10, 73, 110, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 69, 120, 99, 101, 101, 100, 115, 32, 77, 97, 120, 105, 109, 117, 109, 32, 78, 117, 109, 98, 101, 114, 32, 111, 102, 32, 67, 104, 97, 114, 97, 99, 116, 101, 114, 115, 32, 58, 32, 37, 100, 10, 0};
DATA i8 t_run_26[] = {67, 97, 110, 39, 116, 32, 70, 105, 110, 100, 32, 70, 105, 108, 101, 32, 32, 58, 32, 37, 115, 32, 10, 0};
DATA i8 t_run_27[] = {10, 39, 37, 115, 39, 32, 105, 115, 32, 97, 32, 83, 101, 114, 105, 101, 115, 32, 52, 32, 80, 97, 99, 107, 101, 100, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 32, 119, 104, 105, 99, 104, 32, 99, 97, 110, 32, 111, 110, 108, 121, 107, 10, 98, 101, 32, 117, 115, 101, 100, 32, 119, 105, 116, 104, 32, 116, 104, 101, 32, 83, 101, 114, 105, 101, 115, 32, 52, 32, 76, 105, 98, 114, 97, 114, 105, 97, 110, 46, 10, 10, 0};
DATA i8 t_run_28[] = {10, 39, 37, 115, 39, 32, 105, 115, 32, 97, 32, 83, 101, 114, 105, 101, 115, 32, 53, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 46, 10, 84, 104, 105, 115, 32, 102, 105, 108, 101, 32, 109, 117, 115, 116, 32, 98, 101, 32, 114, 101, 97, 115, 115, 101, 109, 98, 108, 101, 100, 32, 119, 105, 116, 104, 32, 97, 32, 83, 101, 114, 105, 101, 115, 32, 52, 32, 65, 115, 115, 101, 109, 98, 108, 101, 114, 10, 98, 101, 102, 111, 114, 101, 32, 105, 116, 32, 99, 97, 110, 32, 98, 101, 32, 117, 115, 101, 100, 32, 119, 105, 116, 104, 32, 116, 104, 101, 32, 83, 101, 114, 105, 101, 115, 32, 52, 32, 76, 105, 110, 107, 101, 114, 46, 10, 10, 0};
DATA i8 t_run_29[] = {10, 39, 37, 115, 39, 32, 105, 115, 32, 97, 32, 83, 101, 114, 105, 101, 115, 32, 53, 32, 80, 97, 99, 107, 101, 100, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 32, 119, 104, 105, 99, 104, 32, 99, 97, 110, 32, 111, 110, 108, 121, 10, 98, 101, 32, 117, 115, 101, 100, 32, 119, 105, 116, 104, 32, 116, 104, 101, 32, 83, 101, 114, 105, 101, 115, 32, 53, 32, 76, 105, 98, 114, 97, 114, 105, 97, 110, 46, 10, 10, 0};
DATA i8 t_run_30[] = {10, 39, 37, 115, 39, 32, 105, 115, 32, 105, 110, 32, 116, 104, 101, 32, 77, 105, 99, 114, 111, 115, 111, 102, 116, 32, 82, 101, 108, 111, 99, 97, 116, 105, 111, 110, 32, 70, 111, 114, 109, 97, 116, 46, 10, 0};
DATA i8 t_run_31[] = {85, 115, 101, 32, 116, 104, 101, 32, 77, 105, 99, 114, 111, 115, 111, 102, 116, 32, 76, 105, 110, 107, 101, 114, 32, 111, 114, 32, 80, 117, 116, 32, 116, 104, 101, 32, 39, 46, 79, 85, 84, 80, 85, 84, 32, 32, 50, 53, 48, 48, 65, 68, 39, 10, 0};
DATA i8 t_run_32[] = {68, 105, 114, 101, 99, 116, 105, 118, 101, 32, 105, 110, 32, 116, 104, 101, 32, 83, 111, 117, 114, 99, 101, 32, 70, 105, 108, 101, 46, 10, 10, 0};
DATA i8 t_run_33[] = {73, 108, 108, 101, 103, 97, 108, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 32, 58, 32, 37, 115, 32, 10, 10, 0};
DATA i8 t_run_34[] = {32, 32, 32, 32, 32, 32, 32, 32, 69, 110, 116, 101, 114, 32, 79, 102, 102, 115, 101, 116, 32, 70, 111, 114, 32, 39, 0};
DATA i8 t_run_35[] = {32, 58, 32, 0};
DATA i8 t_run_36[] = {32, 32, 32, 32, 32, 32, 32, 32, 73, 108, 108, 101, 103, 97, 108, 32, 65, 100, 100, 114, 101, 115, 115, 10, 0};
DATA i8 t_run_37[] = {10, 77, 97, 120, 105, 109, 117, 109, 32, 78, 117, 109, 98, 101, 114, 32, 111, 102, 32, 73, 110, 112, 117, 116, 32, 70, 105, 108, 101, 115, 32, 40, 37, 100, 41, 32, 69, 120, 99, 101, 101, 100, 101, 100, 46, 32, 32, 76, 105, 110, 107, 32, 84, 101, 114, 109, 105, 110, 97, 116, 101, 100, 46, 10, 10, 0};
DATA i8 t_run_38[] = {10, 0};
DATA i8 t_run_39[] = {10, 79, 117, 116, 112, 117, 116, 32, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_run_40[] = {10, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 69, 120, 99, 101, 101, 100, 115, 32, 77, 97, 120, 105, 109, 117, 109, 32, 78, 117, 109, 98, 101, 114, 32, 111, 102, 32, 67, 104, 97, 114, 97, 99, 116, 101, 114, 115, 32, 58, 32, 37, 100, 10, 0};
DATA i8 t_run_41[] = {85, 110, 107, 110, 111, 119, 110, 32, 76, 105, 110, 107, 101, 114, 32, 79, 112, 116, 105, 111, 110, 32, 58, 32, 37, 99, 10, 0};
DATA i8 t_run_42[] = {79, 112, 116, 105, 111, 110, 115, 32, 40, 68, 44, 32, 80, 44, 32, 83, 44, 32, 65, 44, 32, 77, 44, 32, 78, 44, 32, 90, 44, 32, 88, 44, 32, 72, 44, 32, 69, 44, 32, 84, 44, 32, 49, 44, 32, 50, 44, 32, 51, 44, 32, 32, 60, 67, 82, 62, 32, 61, 32, 68, 101, 102, 97, 117, 108, 116, 41, 32, 58, 32, 0};
DATA i8 t_run_43[] = {10, 10, 0};
DATA i8 t_run_44[] = {67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 32, 32, 45, 32, 32, 68, 105, 115, 107, 32, 77, 97, 121, 32, 66, 101, 32, 70, 117, 108, 108, 10, 0};
DATA i8 t_run_45[] = {67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 76, 105, 115, 116, 105, 110, 103, 32, 70, 105, 108, 101, 32, 32, 45, 32, 32, 68, 105, 115, 107, 32, 77, 97, 121, 32, 66, 101, 32, 70, 117, 108, 108, 10, 0};
DATA i8 t_run_46[] = {67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 32, 32, 45, 32, 32, 68, 105, 115, 107, 32, 77, 97, 121, 32, 66, 101, 32, 70, 117, 108, 108, 10, 0};
DATA i8 t_run_47[] = {37, 100, 0};
DATA i8 t_run_48[] = {10, 69, 114, 114, 111, 114, 32, 87, 114, 105, 116, 105, 110, 103, 32, 68, 105, 115, 107, 32, 76, 105, 115, 116, 105, 110, 103, 32, 70, 105, 108, 101, 32, 32, 45, 32, 32, 68, 105, 115, 107, 32, 77, 97, 121, 32, 66, 101, 32, 70, 117, 108, 108, 10, 10, 0};
DATA i8 t_run_49[] = {10, 69, 114, 114, 111, 114, 32, 87, 114, 105, 116, 105, 110, 103, 32, 68, 101, 98, 117, 103, 32, 70, 105, 108, 101, 32, 32, 45, 32, 32, 68, 105, 115, 107, 32, 77, 97, 121, 32, 66, 101, 32, 70, 117, 108, 108, 10, 10, 0};
DATA i8 t_run_50[] = {10, 69, 114, 114, 111, 114, 32, 87, 114, 105, 116, 105, 110, 103, 32, 76, 105, 110, 107, 101, 114, 32, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 32, 32, 45, 32, 32, 68, 105, 115, 107, 32, 77, 97, 121, 32, 66, 101, 32, 70, 117, 108, 108, 10, 10, 0};
DATA i8 t_run_51[] = {10, 78, 111, 116, 32, 69, 110, 111, 117, 103, 104, 32, 77, 101, 109, 111, 114, 121, 10, 10, 0};
DATA i8 t_run_52[] = {10, 66, 97, 100, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 32, 58, 32, 37, 115, 10, 10, 0};
DATA i8 t_run_53[] = {109, 101, 109, 111, 114, 121, 46, 117, 115, 101, 0};
DATA i8 t_run_54[] = {119, 0};
DATA i8 t_run_55[] = {67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 70, 105, 108, 101, 32, 39, 109, 101, 109, 111, 114, 121, 95, 117, 115, 97, 103, 101, 39, 10, 0};
DATA i8 t_run_56[] = {84, 97, 98, 108, 101, 32, 73, 110, 100, 101, 120, 32, 61, 32, 37, 53, 117, 44, 32, 66, 117, 102, 102, 101, 114, 115, 32, 65, 108, 108, 111, 99, 97, 116, 101, 100, 32, 61, 32, 37, 53, 117, 44, 32, 83, 121, 109, 98, 111, 108, 115, 32, 105, 110, 32, 76, 97, 115, 116, 32, 66, 117, 102, 102, 101, 114, 32, 61, 32, 37, 53, 117, 10, 0};
extern i8 x_msgreloc[31];
static const i8 first_msgreloc[31] = {65, 115, 115, 101, 109, 98, 108, 101, 114, 32, 76, 105, 115, 116, 105, 110, 103, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 58, 32, 0};
extern i8 x_msglist[26];
static const i8 first_msglist[26] = {68, 105, 115, 107, 32, 76, 105, 115, 116, 105, 110, 103, 32, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_msgsymf[26];
static const i8 first_msgsymf[26] = {83, 121, 109, 98, 111, 108, 32, 84, 97, 98, 108, 101, 32, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_msgform[12];
static const i8 first_msgform[12] = {70, 111, 114, 109, 97, 116, 32, 32, 32, 58, 32, 0};
extern i8 x_msgout[26];
static const i8 first_msgout[26] = {76, 105, 110, 107, 101, 114, 32, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_symmic[9];
static const i8 first_symmic[9] = {77, 105, 99, 114, 111, 116, 101, 107, 0};
extern i8 x_symxmic[18];
static const i8 first_symxmic[18] = {69, 120, 116, 101, 110, 100, 101, 100, 32, 77, 105, 99, 114, 111, 116, 101, 107, 0};
extern i8 x_symzax[4];
static const i8 first_symzax[4] = {90, 97, 120, 0};
extern i8 x_symabbr[22];
static const i8 first_symabbr[22] = {65, 98, 98, 114, 101, 118, 105, 97, 116, 101, 100, 32, 50, 53, 48, 48, 32, 65, 46, 68, 46, 0};
extern i8 x_sym2500[10];
static const i8 first_sym2500[10] = {50, 53, 48, 48, 32, 65, 46, 68, 46, 0};
extern i8 x_msgnone[17];
static const i8 first_msgnone[17] = {60, 78, 111, 110, 101, 32, 83, 112, 101, 99, 105, 102, 105, 101, 100, 62, 0};
extern i8 x_msgerrs[26];
static const i8 first_msgerrs[26] = {10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 107, 32, 69, 114, 114, 111, 114, 115, 32, 58, 32, 32, 0};
extern i8 x_msgofmt[27];
static const i8 first_msgofmt[27] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 79, 117, 116, 112, 117, 116, 32, 70, 111, 114, 109, 97, 116, 32, 58, 32, 32, 0};
extern i8 x_fmtexe[11];
static const i8 first_fmtexe[11] = {69, 120, 101, 99, 117, 116, 97, 98, 108, 101, 0};
extern i8 x_fmthex[10];
static const i8 first_fmthex[10] = {73, 110, 116, 101, 108, 32, 72, 101, 120, 0};
extern i8 x_fmtxhex[19];
static const i8 first_fmtxhex[19] = {69, 120, 116, 101, 110, 100, 101, 100, 32, 73, 110, 116, 101, 108, 32, 72, 101, 120, 0};
extern i8 x_fmttek[14];
static const i8 first_fmttek[14] = {84, 101, 107, 116, 114, 111, 110, 105, 120, 32, 72, 101, 120, 0};
extern i8 x_fmts19[13];
static const i8 first_fmts19[13] = {77, 111, 116, 111, 114, 111, 108, 97, 32, 83, 49, 57, 0};
extern i8 x_fmts28[13];
static const i8 first_fmts28[13] = {77, 111, 116, 111, 114, 111, 108, 97, 32, 83, 50, 56, 0};
extern i8 x_fmts37[13];
static const i8 first_fmts37[13] = {77, 111, 116, 111, 114, 111, 108, 97, 32, 83, 51, 55, 0};

i16 x_link(void)
{
    i32 l_pos;
    ({ x_initio(); (i16)0; });
    if (0) {
        {
            x_printf(AD(t_run_21), (const u16[]){0, 0});
        }
    }
    (x_ltemp = 12800);
    ({ ptr r1_ = x_getblk(x_ltemp); x_filename = r1_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_ltemp = 2500);
    ({ ptr r2_ = x_getblk(x_ltemp); x_libname = r2_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_ltemp = 17920);
    ({ ptr r3_ = x_getblk(x_ltemp); x_g_ptr = r3_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_secttab = x_g_ptr);
    (x_ltemp = 9728);
    ({ ptr r4_ = x_getblk(x_ltemp); x_g_ptr = r4_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_hashtab = x_g_ptr);
    for ((x_g_count = 0); (i16)(x_g_count != 64); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_last = 0);
            ((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_f96 = 0);
            ((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_nblk = (-1));
        }
    }
    (x_memleft = 0);
    (x_ltemp = (-128));
    ({ ptr r5_ = x_alloc(x_ltemp); x_extlist = r5_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_memleft = 0);
    (x_ineof2 = 0);
    (x_outerr = 0);
    (x_nerrors = 0);
    (x_nfiles = 0);
    (x_hasentry = 0);
    (x_optlist = 0);
    (x_optsym = 0);
    (x_optmic = 0);
    (x_optzax = 0);
    (x_optabbr = 0);
    (x_quiet = 0);
    (x_fromargs = 0);
    (x_fromfile = 0);
    (x_skipofs = 0);
    (x_gotfirst = 0);
    (x_dirpage = 0);
    (x_fillchar = (-1));
    (x_recsize = 16);
    (x_lstflags = 1);
    for ((x_g_count = 0); (i16)(x_g_count != 256); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_filemark), x_g_count))) = 0);
        }
    }
    ({ x_setdefa(); (i16)0; });
    ((*(i8 *)A(NEAR(AD(x_tmpchr), 0))) = 65);
    ((*(i8 *)A(NEAR(AD(x_tmpchr), 1))) = 65);
    (x_libsdone = 0);
    (x_filenum = 0);
    (x_libnum = 0);
    (x_nlibs = 0);
    if ((i16)(x_argcnt != 1)) {
        {
            ({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; });
            (x_argp = (*(ptr *)A(x_argvec)));
            ({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; });
            if ((i16)((i16)((i16)((*(i8 *)A(x_argp))) == 45) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_argp, 1)))) & 223) == 81))) {
                {
                    (x_quiet = 1);
                    (x_argp = (*(ptr *)A(x_argvec)));
                    ({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; });
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(x_argp))) == 45) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_argp, 1)))) & 223) == 67))) {
                {
                    (x_fromargs = 1);
                    (x_argp = (*(ptr *)A(x_argvec)));
                    ({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; });
                }
            }
            else {
                {
                    (x_fromfile = 1);
                    (x_g_count = 0);
                    while ((i16)((i16)((*(i8 *)A(x_argp))) != 0)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_cmdfile), x_g_count))) = (*(i8 *)A(x_argp)));
                            ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_cmdfile), x_g_count))) = 10);
                    ((*(i8 *)A(NEAR(AD(x_cmdfile), (i16)(x_g_count + 1)))) = 0);
                    ({ i16 r6_ = x_setext(AD(x_cmdfile), 108, 110, 107); x_g_count = r6_; });
                    if ((i16)((i16)(x_hostvms) == 0)) {
                        {
                            ({ i16 r7_ = x_openrd(AD(x_cmdfile)); x_cmdfd = r7_; });
                        }
                    }
                    else {
                        {
                            ({ i16 r8_ = ({ x_nullfn2(); (i16)0; }); x_cmdfd = r8_; });
                        }
                    }
                    if ((i16)((i16)(x_g_count != 0) || (i16)(x_cmdfd == (-1)))) {
                        {
                            x_printf(AD(t_run_22), (const u16[]){(u16)((u32)(AD(x_cmdfile))), (u16)((u32)(AD(x_cmdfile)) >> 16), 0, 0});
                            goto L_fail;
                        }
                    }
                    (x_cmdptr = x_extlist);
                    (x_itemp = 32767);
                    if ((i16)((i16)(x_hostvms) == 0)) {
                        {
                            ({ i16 r9_ = (i16)x_read(x_cmdfd, x_cmdptr, x_itemp); x_g_count = r9_; });
                        }
                    }
                    else {
                        {
                            ({ i16 r10_ = x_fread(x_cmdptr, 1, (i16)(x_itemp), x_cmdfp); x_g_count = r10_; });
                        }
                    }
                    for ((x_g_index = 0); (i16)(x_g_index != 256); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(NEAR(x_cmdptr, x_g_count), x_g_index))) = 10);
                        }
                    }
                    if ((i16)((i16)(x_hostvms) == 0)) {
                        {
                            x_close(x_cmdfd);
                        }
                    }
                    else {
                        {
                            x_fclose(x_cmdfp);
                        }
                    }
                }
            }
        }
    }
    (x_ltemp = 512);
    ({ ptr r11_ = x_alloc(x_ltemp); x_linebuf = r11_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_lineptr = x_linebuf);
    if ((i16)((i16)(x_quiet) == 0)) {
        {
            x_printf(AD(t_run_23), (const u16[]){(u16)((u32)(AD(x_banner))), (u16)((u32)(AD(x_banner)) >> 16), 0, 0});
        }
    }
    while ((i16)((i16)((i16)(x_libsdone) == 0) || (i16)(x_curfd == (-1)))) {
        {
            if ((i16)((i16)((i16)(x_fromargs) == 0) && (i16)((i16)(x_quiet) == 0))) {
                {
                    L_askfile:;
                    x_printf(AD(t_run_24), (const u16[]){0, 0});
                }
            }
            if ((i16)(x_filenum == 0)) {
                {
                    (x_ltemp = 16);
                    ({ ptr r12_ = x_alloc(x_ltemp); x_g_ptr = r12_; });
                    if ((i16)(x_memerr == 1)) {
                        {
                            goto L_nomem;
                        }
                    }
                }
            }
            x_readline(AD(x_cmdline));
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0)))) == 10)) {
                {
                    if ((i16)(x_filenum == 0)) {
                        {
                            goto L_askfile;
                        }
                    }
                    (x_libsdone = 1);
                    (x_curfd = 0);
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 50)))) != 0)) {
                {
                    x_printf(AD(t_run_25), (const u16[]){(u16)((u32)(49)), 0, 0});
                    goto L_fail;
                }
            }
            if ((i16)((i16)(x_libsdone) != 0)) {
                {
                    continue;
                }
            }
            ({ i16 r13_ = x_setext(AD(x_cmdline), 111, 98, 106); x_g_count = r13_; });
            if ((i16)(x_g_count != 0)) {
                {
                    continue;
                }
            }
            ((*(i8 *)A(x_g_ptr)) = 0);
            ({ i16 r14_ = x_openraw(AD(x_cmdline), 0); x_curfd = r14_; });
            if ((i16)(x_curfd == (-1))) {
                {
                    x_printf(AD(t_run_26), (const u16[]){(u16)((u32)(AD(x_cmdline))), (u16)((u32)(AD(x_cmdline)) >> 16), 0, 0});
                    if ((i16)((i16)(x_fromargs) == 1)) {
                        {
                            goto L_fail;
                        }
                    }
                    if ((i16)((i16)(x_fromfile) == 1)) {
                        {
                            goto L_fail;
                        }
                    }
                    continue;
                }
            }
            for ((x_g_index = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index)))) != 0); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_index))) = (*(i8 *)A(NEAR(AD(x_cmdline), x_g_index))));
                }
            }
            ((*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_index))) = 0);
            ({ i16 r15_ = (i16)x_read(x_curfd, AD(x_g_char), 1); x_g_index = r15_; });
            if ((i16)(x_g_index != 1)) {
                {
                    x_close(x_curfd);
                    goto L_badfile;
                }
            }
            (x_itemp = (u16)(x_g_char));
            ({ i16 r17_ = 255; u16 *l16_ = &x_itemp; *l16_ = (u16)(*l16_ & 255); });
            switch (x_itemp) {
                {
                    case 90:;
                    break;
                    case 92:;
                    x_close(x_curfd);
                    x_printf(AD(t_run_27), (const u16[]){(u16)((u32)(AD(x_cmdline))), (u16)((u32)(AD(x_cmdline)) >> 16), 0, 0});
                    return 1;
                    case 106:;
                    x_close(x_curfd);
                    x_printf(AD(t_run_28), (const u16[]){(u16)((u32)(AD(x_cmdline))), (u16)((u32)(AD(x_cmdline)) >> 16), 0, 0});
                    return 1;
                    case 108:;
                    x_close(x_curfd);
                    x_printf(AD(t_run_29), (const u16[]){(u16)((u32)(AD(x_cmdline))), (u16)((u32)(AD(x_cmdline)) >> 16), 0, 0});
                    return 1;
                    case 128:;
                    x_close(x_curfd);
                    x_printf(AD(t_run_30), (const u16[]){(u16)((u32)(AD(x_cmdline))), (u16)((u32)(AD(x_cmdline)) >> 16), 0, 0});
                    x_printf(AD(t_run_31), (const u16[]){0, 0});
                    x_printf(AD(t_run_32), (const u16[]){0, 0});
                    return 1;
                    default:;
                    x_close(x_curfd);
                    x_printf(AD(t_run_33), (const u16[]){(u16)((u32)(AD(x_cmdline))), (u16)((u32)(AD(x_cmdline)) >> 16), 0, 0});
                    return 1;
                }
            }
            ({ i16 r18_ = (i16)x_read(x_curfd, AD(x_cmdline), 3); x_g_index = r18_; });
            if ((i16)(x_g_index != 3)) {
                {
                    x_close(x_curfd);
                    goto L_badfile;
                }
            }
            (x_cputype = (i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0)))));
            ({ i16 r20_ = 255; i16 *l19_ = &x_cputype; *l19_ = (i16)(*l19_ & r20_); });
            (x_segdigs = (i16)((*(i8 *)A(NEAR(AD(x_cmdline), 1)))));
            ({ i16 r22_ = 255; i16 *l21_ = &x_segdigs; *l21_ = (i16)(*l21_ & r22_); });
            (x_segbytes = SHR_i16(x_segdigs, (u16)(1)));
            (x_adrdigs = (i16)((*(i8 *)A(NEAR(AD(x_cmdline), 2)))));
            ({ i16 r24_ = 255; i16 *l23_ = &x_adrdigs; *l23_ = (i16)(*l23_ & r24_); });
            (x_addrlen = SHR_i16(x_adrdigs, (u16)(1)));
            ({ i16 r25_ = (i16)x_read(x_curfd, AD(x_cmdline), 12); x_g_index = r25_; });
            if ((i16)(x_g_index != 12)) {
                {
                    x_close(x_curfd);
                    goto L_badfile;
                }
            }
            ((*(i32 *)A(NEAR(AD(x_globpos), (x_filenum) * 4))) = 0);
            (x_sectpos = 0);
            for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (l_pos = SHL_i32((*(i32 *)A(NEAR(AD(x_globpos), (x_filenum) * 4))), (u16)(8)));
                    ((*(i32 *)A(NEAR(AD(x_globpos), (x_filenum) * 4))) = l_pos);
                    (x_g_index4 = (i16)(3 - x_g_index));
                    ({ i16 r27_ = (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4)))) & 255); i32 *l26_ = &(*(i32 *)A(NEAR(AD(x_globpos), (x_filenum) * 4))); *l26_ = (i32)(*l26_ | (i32)(r27_)); });
                    (l_pos = SHL_i32(x_sectpos, (u16)(8)));
                    (x_sectpos = l_pos);
                    (x_g_index4 = (i16)(7 - x_g_index));
                    ({ i16 r29_ = (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4)))) & 255); i32 *l28_ = &x_sectpos; *l28_ = (i32)(*l28_ | (i32)(r29_)); });
                    (l_pos = SHL_i32((*(i32 *)A(NEAR(AD(x_allpos), (x_filenum) * 4))), (u16)(8)));
                    ((*(i32 *)A(NEAR(AD(x_allpos), (x_filenum) * 4))) = l_pos);
                    (x_g_index4 = (i16)(11 - x_g_index));
                    ({ i16 r31_ = (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4)))) & 255); i32 *l30_ = &(*(i32 *)A(NEAR(AD(x_allpos), (x_filenum) * 4))); *l30_ = (i32)(*l30_ | (i32)(r31_)); });
                }
            }
            ({ i16 r32_ = (i16)x_read(x_curfd, AD(x_cmdline), 3); x_g_index = r32_; });
            if ((i16)(x_g_index != 3)) {
                {
                    x_close(x_curfd);
                    goto L_badfile;
                }
            }
            (x_outfmt = (i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0)))));
            ({ i16 r34_ = 255; i16 *l33_ = &x_outfmt; *l33_ = (i16)(*l33_ & r34_); });
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 1)))) != 16)) {
                {
                    (x_recsize = (*(i8 *)A(NEAR(AD(x_cmdline), 1))));
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 2)))) & 255) != 255)) {
                {
                    (x_fillchar = (*(i8 *)A(NEAR(AD(x_cmdline), 2))));
                }
            }
            ({ i16 r35_ = (i16)x_read(x_curfd, AD(x_cmdline), 40); x_g_index = r35_; });
            if ((i16)(x_g_index != 40)) {
                {
                    x_close(x_curfd);
                    goto L_badfile;
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0)))) != 0)) {
                {
                    for ((x_g_index = 0); (i16)(x_g_index != 40); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_linkopts), x_g_index))) = (*(i8 *)A(NEAR(AD(x_cmdline), x_g_index))));
                        }
                    }
                }
            }
            ({ i16 r36_ = (i16)x_read(x_curfd, AD(x_cmdline), 212); x_g_index = r36_; });
            if ((i16)(x_g_index != 212)) {
                {
                    x_close(x_curfd);
                    goto L_badfile;
                }
            }
            ((*(i32 *)A(NEAR(AD(x_extpos), (x_filenum) * 4))) = 0);
            x_lseek(x_curfd, x_sectpos, 0);
            (x_g_char = 0);
            ({ i16 r37_ = (i16)x_read(x_curfd, AD(x_g_char), 1); x_g_index = r37_; });
            if ((i16)(x_g_index != 1)) {
                {
                    x_close(x_curfd);
                    goto L_badfile;
                }
            }
            ((*(i16 *)A(NEAR(AD(x_sectcnt), (x_filenum) * 2))) = (i16)(x_g_char));
            ({ i16 r39_ = 255; i16 *l38_ = &(*(i16 *)A(NEAR(AD(x_sectcnt), (x_filenum) * 2))); *l38_ = (i16)(*l38_ & r39_); });
            for ((x_g_count = 0); (i16)(x_g_count != (*(i16 *)A(NEAR(AD(x_sectcnt), (x_filenum) * 2)))); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i16 r40_ = x_rdsect(x_curfd, x_g_count); x_g_index = r40_; });
                    if ((i16)(x_g_index == 0)) {
                        {
                            x_close(x_curfd);
                            goto L_badfile;
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 0);
                    ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 0);
                    ((*(i8 *)A(NEAR(AD(x_sectf21), x_g_count))) = 0);
                    if ((i16)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_flags) & 2) != 0)) {
                        {
                            if ((i16)((i16)(x_filenum == 0) && (i16)(x_g_count == 0))) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 1);
                                    ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 0);
                                    ((*(i8 *)A(NEAR(AD(x_sectf21), x_g_count))) = 0);
                                    (x_gotfirst = 1);
                                }
                            }
                            else {
                                {
                                    if ((i16)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_flags) & 8) != 0)) {
                                        {
                                            ((*(i8 *)A(NEAR(AD(x_sectf21), x_g_count))) = 1);
                                        }
                                    }
                                    if ((i16)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_flags) & 4) != 0)) {
                                        {
                                            ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 1);
                                            if ((i16)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_flags) & 16) != 0)) {
                                                {
                                                    ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 2);
                                                    ((*(i8 *)A(NEAR(AD(x_sectf21), x_g_count))) = 0);
                                                }
                                            }
                                        }
                                    }
                                    else {
                                        {
                                            if ((i16)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_flags) & 16) != 0)) {
                                                {
                                                    ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 3);
                                                    ((*(i8 *)A(NEAR(AD(x_sectf21), x_g_count))) = 0);
                                                }
                                            }
                                            else {
                                                {
                                                    ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 1);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            for ((x_g_index2 = 0); (i16)(x_g_index2 != 2); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[2])A(NEAR(AD(x_startseg), (x_g_count) * 2)))), x_g_index2))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_seg), x_g_index2))));
                                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_seg), x_g_index2))) = 0);
                                }
                            }
                            for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_startadr), (x_g_count) * 10)))), x_g_index2))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_val), x_g_index2))));
                                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_val), x_g_index2))) = 0);
                                }
                            }
                        }
                    }
                    else {
                        if ((i16)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_flags) & 1) != 0)) {
                            {
                                (x_asking = 1);
                                while ((i16)((i16)(x_asking) == 1)) {
                                    {
                                        if ((i16)((i16)((i16)(x_fromargs) == 0) && (i16)((i16)(x_quiet) == 0))) {
                                            {
                                                x_printf(AD(t_run_34), (const u16[]){0, 0});
                                                for ((x_g_index2 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_name), x_g_index2)))) != 0); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                    {
                                                        x_fputc((i16)((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_name), x_g_index2)))), AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                                                    }
                                                }
                                                x_fputc(39, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                                                for (; (i16)(x_g_index2 < 24); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                    {
                                                        x_fputc(32, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                                                    }
                                                }
                                                x_printf(AD(t_run_35), (const u16[]){0, 0});
                                            }
                                        }
                                        if ((i16)((i16)((i16)(x_fromargs) == 1) && (i16)((i16)(x_skipofs) == 0))) {
                                            {
                                                if ((i16)((i16)((i16)(x_argp != 0) && (i16)((i16)((*(i8 *)A(NEAR(x_argp, 0)))) == 45)) && (i16)((i16)((*(i8 *)A(NEAR(x_argp, 1)))) == 108))) {
                                                    {
                                                        ({ i16 r42_ = 2; ptr *l41_ = &x_argp; *l41_ = NEAR(*l41_, r42_); });
                                                        (x_g_index4 = 0);
                                                        while ((i16)((i16)((*(i8 *)A(x_argp))) != 0)) {
                                                            {
                                                                ((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4))) = (*(i8 *)A(x_argp)));
                                                                ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                                ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                            }
                                                        }
                                                        ((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4))) = 10);
                                                        ((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_index4 + 1)))) = 0);
                                                        (x_argp = (*(ptr *)A(x_argvec)));
                                                        ({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; });
                                                    }
                                                }
                                                else {
                                                    {
                                                        ((*(i8 *)A(NEAR(AD(x_cmdline), 0))) = 10);
                                                        ((*(i8 *)A(NEAR(AD(x_cmdline), 1))) = 0);
                                                    }
                                                }
                                            }
                                        }
                                        else {
                                            {
                                                if ((i16)((i16)(x_skipofs) != 0)) {
                                                    {
                                                        ((*(i8 *)A(NEAR(AD(x_cmdline), 0))) = 10);
                                                        ((*(i8 *)A(NEAR(AD(x_cmdline), 1))) = 0);
                                                        x_fputc(10, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                                                    }
                                                }
                                                else {
                                                    {
                                                        x_readline(AD(x_cmdline));
                                                    }
                                                }
                                            }
                                        }
                                        if ((i16)((i16)(x_skipofs) == 0)) {
                                            {
                                                (x_g_index4 = 0);
                                                while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4)))) != 10)) {
                                                    {
                                                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4)))) == 59)) {
                                                            {
                                                                (x_skipofs = 1);
                                                                ((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4))) = 10);
                                                            }
                                                        }
                                                        ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                    }
                                                }
                                            }
                                        }
                                        (x_hascolon = 0);
                                        (x_asking = 0);
                                        for ((x_g_index2 = 0); (i16)(x_g_index2 != 2); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                            {
                                                ((*(i8 *)A(NEAR(AD((*(i8 (*)[2])A(NEAR(AD(x_startseg), (x_g_count) * 2)))), x_g_index2))) = 0);
                                            }
                                        }
                                        for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                            {
                                                ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_startadr), (x_g_count) * 10)))), x_g_index2))) = 0);
                                            }
                                        }
                                        if ((i16)((i16)(x_filenum == 0) && (i16)(x_g_count == 0))) {
                                            {
                                                ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 1);
                                                ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 0);
                                                ((*(i8 *)A(NEAR(AD(x_sectf21), x_g_count))) = 0);
                                                (x_gotfirst = 1);
                                            }
                                        }
                                        else {
                                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0)))) == 10)) {
                                                {
                                                    ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 0);
                                                    ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 1);
                                                    ((*(i8 *)A(NEAR(AD(x_sectf21), x_g_count))) = 0);
                                                    if ((i16)((i16)(x_skipofs) != 0)) {
                                                        {
                                                            ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count)))) | 4)));
                                                        }
                                                    }
                                                }
                                            }
                                            else {
                                                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0)))) == 45)) {
                                                    {
                                                        ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 0);
                                                        ((*(i8 *)A(NEAR(AD(x_sectf21), x_g_count))) = 1);
                                                        (x_g_index3 = 1);
                                                        while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3)))) == 32) || (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3)))) == 9))) {
                                                            {
                                                                ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                            }
                                                        }
                                                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3)))) == 10)) {
                                                            {
                                                                ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 1);
                                                                if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_sectflg), (i16)(x_g_count - 1))))) & 2) != 0)) {
                                                                    {
                                                                        ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count)))) | 2)));
                                                                    }
                                                                }
                                                            }
                                                        }
                                                        else {
                                                            {
                                                                ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 0);
                                                                ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 1);
                                                            }
                                                        }
                                                    }
                                                }
                                                else {
                                                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0)))) == 64)) {
                                                        {
                                                            ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 0);
                                                            ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 3);
                                                            (x_g_index3 = 1);
                                                            while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3)))) == 32) || (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3)))) == 9))) {
                                                                {
                                                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                                }
                                                            }
                                                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3)))) != 10)) {
                                                                {
                                                                    ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 2);
                                                                    ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 1);
                                                                }
                                                            }
                                                        }
                                                    }
                                                    else {
                                                        {
                                                            ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 1);
                                                            ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 0);
                                                            ((*(i8 *)A(NEAR(AD(x_sectf21), x_g_count))) = 0);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        (x_g_index2 = 0);
                                        while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index2)))) != 10)) {
                                            {
                                                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index2)))) == 58)) {
                                                    {
                                                        (x_hascolon = 1);
                                                    }
                                                }
                                                ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                            }
                                        }
                                        (x_g_index2 = 0);
                                        (x_g_count2 = 0);
                                        switch ((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0))))) {
                                            {
                                                case 64:;
                                                case 45:;
                                                ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                            }
                                        }
                                        if ((i16)((i16)(x_hascolon) == 1)) {
                                            {
                                                while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index2)))) != 58)) {
                                                    {
                                                        ({ i8 r43_ = x_letter((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index2)))))); x_g_byte = r43_; });
                                                        if ((i16)((i16)(x_g_byte) < 48)) {
                                                            {
                                                                (x_asking = 1);
                                                            }
                                                        }
                                                        ({ i16 r45_ = 48; i8 *l44_ = &x_g_byte; *l44_ = (i8)((i16)((i16)(*l44_) - r45_)); });
                                                        if ((i16)((i16)((i16)(x_g_byte) > 9) && (i16)((i16)(x_g_byte) < 17))) {
                                                            {
                                                                (x_asking = 1);
                                                            }
                                                        }
                                                        if ((i16)((i16)(x_g_byte) > 9)) {
                                                            {
                                                                ({ i16 r47_ = 7; i8 *l46_ = &x_g_byte; *l46_ = (i8)((i16)((i16)(*l46_) - r47_)); });
                                                            }
                                                        }
                                                        if ((i16)((i16)(x_g_byte) > 15)) {
                                                            {
                                                                (x_asking = 1);
                                                            }
                                                        }
                                                        for ((x_g_count4 = 0); (i16)(x_g_count4 != 4); ({ i16 *v_ = &x_g_count4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                            {
                                                                (x_itemp2 = 0);
                                                                for ((x_g_count3 = 0); (i16)(x_g_count3 != 2); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                    {
                                                                        (x_itemp = (u16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(i8 (*)[2])A(NEAR(AD(x_startseg), (x_g_count) * 2)))), x_g_count3)))) & 255)));
                                                                        (x_itemp = (u16)(SHL_u16(x_itemp, (u16)(1)) | x_itemp2));
                                                                        ((*(i8 *)A(NEAR(AD((*(i8 (*)[2])A(NEAR(AD(x_startseg), (x_g_count) * 2)))), x_g_count3))) = (i8)((u16)(x_itemp & 255)));
                                                                        if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                                            {
                                                                                (x_itemp2 = 1);
                                                                            }
                                                                        }
                                                                        else {
                                                                            {
                                                                                (x_itemp2 = 0);
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                        ({ i8 r49_ = x_g_byte; i8 *l48_ = &(*(i8 *)A(NEAR(AD((*(i8 (*)[2])A(NEAR(AD(x_startseg), (x_g_count) * 2)))), 0))); *l48_ = (i8)((i16)((i16)(*l48_) | (i16)(r49_))); });
                                                        ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                    }
                                                }
                                                ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                            }
                                        }
                                        while ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index2)))) != 10) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index2)))) != 104)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index2)))) != 72))) {
                                            {
                                                ({ i8 r50_ = x_letter((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index2)))))); x_g_byte = r50_; });
                                                if ((i16)((i16)(x_g_byte) < 48)) {
                                                    {
                                                        (x_asking = 1);
                                                    }
                                                }
                                                ({ i16 r52_ = 48; i8 *l51_ = &x_g_byte; *l51_ = (i8)((i16)((i16)(*l51_) - r52_)); });
                                                if ((i16)((i16)((i16)(x_g_byte) > 9) && (i16)((i16)(x_g_byte) < 17))) {
                                                    {
                                                        (x_asking = 1);
                                                    }
                                                }
                                                if ((i16)((i16)(x_g_byte) > 9)) {
                                                    {
                                                        ({ i16 r54_ = 7; i8 *l53_ = &x_g_byte; *l53_ = (i8)((i16)((i16)(*l53_) - r54_)); });
                                                    }
                                                }
                                                if ((i16)((i16)(x_g_byte) > 15)) {
                                                    {
                                                        (x_asking = 1);
                                                    }
                                                }
                                                for ((x_g_count4 = 0); (i16)(x_g_count4 != 4); ({ i16 *v_ = &x_g_count4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                    {
                                                        (x_itemp2 = 0);
                                                        for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                            {
                                                                (x_itemp = (u16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_startadr), (x_g_count) * 10)))), x_g_count3)))) & 255)));
                                                                (x_itemp = (u16)(SHL_u16(x_itemp, (u16)(1)) | x_itemp2));
                                                                ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_startadr), (x_g_count) * 10)))), x_g_count3))) = (i8)((u16)(x_itemp & 255)));
                                                                if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                                    {
                                                                        (x_itemp2 = 1);
                                                                    }
                                                                }
                                                                else {
                                                                    {
                                                                        (x_itemp2 = 0);
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                                ({ i8 r56_ = x_g_byte; i8 *l55_ = &(*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_startadr), (x_g_count) * 10)))), 0))); *l55_ = (i8)((i16)((i16)(*l55_) | (i16)(r56_))); });
                                                ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                            }
                                        }
                                        x_nullfn1();
                                        if ((i16)((i16)(x_asking) == 1)) {
                                            {
                                                x_printf(AD(t_run_36), (const u16[]){0, 0});
                                                if ((i16)((i16)(x_fromargs) == 1)) {
                                                    {
                                                        goto L_fail;
                                                    }
                                                }
                                                if ((i16)((i16)(x_fromfile) == 1)) {
                                                    {
                                                        goto L_fail;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            ({ i32 r57_ = x_lseek(x_curfd, 0, 1); x_ltemp = r57_; });
            ((*(i32 *)A(NEAR(AD(x_codepos), (x_filenum) * 4))) = x_ltemp);
            if ((i16)(x_curfd != (-1))) {
                {
                    if ((i16)(x_nfiles > 10)) {
                        {
                            x_close(x_curfd);
                        }
                    }
                    else {
                        {
                            ((*(i16 *)A(NEAR(AD(x_filefd), (x_filenum) * 2))) = x_curfd);
                        }
                    }
                    (x_ltemp = (i32)((i16)((*(i16 *)A(NEAR(AD(x_sectcnt), (x_filenum) * 2))) * 89)));
                    ({ ptr r58_ = x_alloc(x_ltemp); x_g_ptr = r58_; });
                    if ((i16)(x_memerr == 1)) {
                        {
                            goto L_nomem;
                        }
                    }
                    ((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))) = x_g_ptr);
                    (x_newsect = x_g_ptr);
                    for ((x_g_index = 0); (i16)(x_g_index != (*(i16 *)A(NEAR(AD(x_sectcnt), (x_filenum) * 2)))); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            x_mksect(x_g_index);
                        }
                    }
                    ({ i16 *v_ = &x_nfiles; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &x_filenum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    if ((i16)(x_filenum == 256)) {
                        {
                            x_printf(AD(t_run_37), (const u16[]){(u16)((u32)(256)), 0, 0});
                            goto L_fail;
                        }
                    }
                }
            }
        }
    }
    if ((i16)(x_nfiles > 10)) {
        {
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    x_close((*(i16 *)A(NEAR(AD(x_filefd), (x_g_count) * 2))));
                }
            }
        }
    }
    if ((i16)((i16)((i16)(x_fromargs) == 0) && (i16)((i16)(x_quiet) == 0))) {
        {
            if ((i16)((i16)(x_hostvms) != 0)) {
                {
                    x_printf(AD(t_run_38), (const u16[]){0, 0});
                }
            }
            x_printf(AD(t_run_39), (const u16[]){0, 0});
        }
    }
    if ((i16)((i16)(x_fromargs) == 1)) {
        {
            if ((i16)((i16)((i16)(x_argp != 0) && (i16)((i16)((*(i8 *)A(NEAR(x_argp, 0)))) == 45)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_argp, 1)))) & 223) == 79))) {
                {
                    ({ i16 r60_ = 2; ptr *l59_ = &x_argp; *l59_ = NEAR(*l59_, r60_); });
                    (x_g_index4 = 0);
                    while ((i16)((i16)((*(i8 *)A(x_argp))) != 0)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_outname), x_g_index4))) = (*(i8 *)A(x_argp)));
                            ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_outname), x_g_index4))) = 10);
                    ((*(i8 *)A(NEAR(AD(x_outname), (i16)(x_g_index4 + 1)))) = 0);
                    (x_argp = (*(ptr *)A(x_argvec)));
                    ({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; });
                }
            }
            else {
                {
                    ((*(i8 *)A(NEAR(AD(x_outname), 0))) = 10);
                    ((*(i8 *)A(NEAR(AD(x_outname), 1))) = 0);
                }
            }
        }
    }
    else {
        {
            x_readline(AD(x_outname));
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_outname), 50)))) != 0)) {
        {
            x_printf(AD(t_run_40), (const u16[]){(u16)((u32)(49)), 0, 0});
            goto L_fail;
        }
    }
    if ((i16)((i16)((i16)(x_fromargs) == 0) && (i16)((i16)(x_quiet) == 0))) {
        {
            x_printf(AD(t_run_38), (const u16[]){0, 0});
        }
    }
    ({ i16 r61_ = x_asklibs(); x_g_count = r61_; });
    if ((i16)(x_g_count == 0)) {
        {
            goto L_fail;
        }
    }
    if ((i16)((i16)((i16)(x_fromargs) == 0) && (i16)((i16)(x_quiet) == 0))) {
        {
            x_printf(AD(t_run_38), (const u16[]){0, 0});
        }
    }
    x_upcase(AD(x_linkopts));
    (x_g_ptr = AD(x_linkopts));
    x_skipws(x_g_ptr);
    while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
        {
            switch ((i16)((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))) {
                {
                    case 68:;
                    ({ i16 r63_ = 4; i8 *l62_ = &x_lstflags; *l62_ = (i8)((i16)((i16)(*l62_) | r63_)); });
                    (x_optlist = 1);
                    break;
                    case 83:;
                    (x_optabbr = 0);
                    (x_optmic = 0);
                    (x_optext = 0);
                    (x_optzax = 0);
                    (x_optsym = 1);
                    (x_optlist = 1);
                    break;
                    case 65:;
                    (x_optabbr = 1);
                    (x_optmic = 0);
                    (x_optext = 0);
                    (x_optzax = 0);
                    (x_optsym = 1);
                    (x_optlist = 1);
                    break;
                    case 77:;
                    (x_optabbr = 0);
                    (x_optmic = 1);
                    (x_optext = 0);
                    (x_optzax = 0);
                    (x_optsym = 1);
                    (x_optlist = 1);
                    break;
                    case 78:;
                    (x_optabbr = 0);
                    (x_optmic = 0);
                    (x_optext = 1);
                    (x_optzax = 0);
                    (x_optsym = 1);
                    (x_optlist = 1);
                    break;
                    case 90:;
                    (x_optabbr = 0);
                    (x_optmic = 0);
                    (x_optext = 0);
                    (x_optzax = 1);
                    (x_optsym = 1);
                    (x_optlist = 1);
                    break;
                    case 88:;
                    (x_outfmt = 1);
                    break;
                    case 72:;
                    (x_outfmt = 2);
                    break;
                    case 69:;
                    (x_outfmt = 3);
                    break;
                    case 84:;
                    (x_outfmt = 7);
                    break;
                    case 49:;
                    (x_outfmt = 4);
                    break;
                    case 50:;
                    (x_outfmt = 5);
                    break;
                    case 51:;
                    (x_outfmt = 6);
                    break;
                    case 80:;
                    (x_flag03bd = 1);
                    break;
                    default:;
                    x_printf(AD(t_run_41), (const u16[]){(u16)((u32)((i16)((*(i8 *)A(NEAR(x_g_ptr, -1)))))), 0, 0});
                    goto L_askopts;
                }
            }
        }
    }
    L_askopts:;
    (x_differs = 1);
    while ((i16)(x_differs == 1)) {
        {
            if ((i16)((i16)((i16)(x_fromargs) == 0) && (i16)((i16)(x_quiet) == 0))) {
                {
                    if ((i16)((i16)(x_hostvms) != 0)) {
                        {
                            x_printf(AD(t_run_38), (const u16[]){0, 0});
                        }
                    }
                    x_printf(AD(t_run_42), (const u16[]){0, 0});
                }
            }
            if ((i16)((i16)(x_fromargs) == 1)) {
                {
                    if ((i16)((i16)(x_argp != 0) && (i16)((i16)((*(i8 *)A(x_argp))) == 45))) {
                        {
                            ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            (x_g_index4 = 0);
                            while ((i16)((i16)((*(i8 *)A(x_argp))) != 0)) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4))) = (*(i8 *)A(x_argp)));
                                    ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4))) = 10);
                            ((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_index4 + 1)))) = 0);
                            (x_argp = (*(ptr *)A(x_argvec)));
                            ({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; });
                        }
                    }
                    else {
                        {
                            ((*(i8 *)A(NEAR(AD(x_cmdline), 0))) = 10);
                            ((*(i8 *)A(NEAR(AD(x_cmdline), 1))) = 0);
                        }
                    }
                }
            }
            else {
                {
                    x_readline(AD(x_cmdline));
                }
            }
            if ((i16)((i16)((i16)(x_fromargs) == 0) && (i16)((i16)(x_quiet) == 0))) {
                {
                    x_printf(AD(t_run_43), (const u16[]){0, 0});
                }
            }
            x_upcase(AD(x_cmdline));
            (x_differs = 0);
            (x_g_ptr = AD(x_cmdline));
            x_skipws(x_g_ptr);
            while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 10)) {
                {
                    switch ((i16)((*(i8 *)A(x_g_ptr)))) {
                        {
                            case 68:;
                            ({ i16 r65_ = 4; i8 *l64_ = &x_lstflags; *l64_ = (i8)((i16)((i16)(*l64_) | r65_)); });
                            (x_optlist = 1);
                            break;
                            case 83:;
                            (x_optabbr = 0);
                            (x_optmic = 0);
                            (x_optext = 0);
                            (x_optzax = 0);
                            (x_optsym = 1);
                            (x_optlist = 1);
                            break;
                            case 65:;
                            (x_optabbr = 1);
                            (x_optmic = 0);
                            (x_optext = 0);
                            (x_optzax = 0);
                            (x_optsym = 1);
                            (x_optlist = 1);
                            break;
                            case 77:;
                            (x_optabbr = 0);
                            (x_optmic = 1);
                            (x_optext = 0);
                            (x_optzax = 0);
                            (x_optsym = 1);
                            (x_optlist = 1);
                            break;
                            case 78:;
                            (x_optabbr = 0);
                            (x_optext = 1);
                            (x_optzax = 0);
                            (x_optsym = 1);
                            (x_optlist = 1);
                            break;
                            case 90:;
                            (x_optabbr = 0);
                            (x_optmic = 0);
                            (x_optext = 0);
                            (x_optzax = 1);
                            (x_optsym = 1);
                            (x_optlist = 1);
                            break;
                            case 88:;
                            (x_outfmt = 1);
                            break;
                            case 72:;
                            (x_outfmt = 2);
                            break;
                            case 69:;
                            (x_outfmt = 3);
                            break;
                            case 84:;
                            (x_outfmt = 7);
                            break;
                            case 49:;
                            (x_outfmt = 4);
                            break;
                            case 50:;
                            (x_outfmt = 5);
                            break;
                            case 51:;
                            (x_outfmt = 6);
                            break;
                            case 80:;
                            (x_flag03bd = 1);
                            break;
                            default:;
                            x_printf(AD(t_run_41), (const u16[]){(u16)((u32)((i16)((*(i8 *)A(x_g_ptr))))), 0, 0});
                            if ((i16)((i16)(x_fromargs) == 1)) {
                                {
                                    goto L_fail;
                                }
                            }
                            if ((i16)((i16)(x_fromfile) == 1)) {
                                {
                                    goto L_fail;
                                }
                            }
                            (x_differs = 1);
                            ((*(i8 *)A(NEAR(x_g_ptr, 1))) = 10);
                        }
                    }
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    x_skipws(x_g_ptr);
                    if ((i16)((i16)((*(i8 *)A(x_g_ptr))) == 44)) {
                        {
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            x_skipws(x_g_ptr);
                        }
                    }
                }
            }
        }
    }
    switch (x_outfmt) {
        {
            case 1:;
            (x_ext1 = 116);
            (x_ext2 = 115);
            (x_ext3 = 107);
            (x_outsdigs = x_segdigs);
            (x_outsbyte = x_segbytes);
            (x_outadigs = x_adrdigs);
            (x_outabyte = x_addrlen);
            (x_fmtname = AD(x_fmtexe));
            break;
            case 2:;
            (x_ext1 = 104);
            (x_ext2 = 101);
            (x_ext3 = 120);
            (x_outsdigs = x_segdigs);
            (x_outsbyte = x_segbytes);
            (x_outadigs = 4);
            (x_outabyte = 2);
            (x_fmtname = AD(x_fmthex));
            break;
            case 3:;
            (x_ext1 = 104);
            (x_ext2 = 101);
            (x_ext3 = 120);
            (x_outsdigs = 4);
            (x_outsbyte = 2);
            (x_outadigs = 4);
            (x_outabyte = 2);
            (x_fmtname = AD(x_fmtxhex));
            break;
            case 7:;
            (x_ext1 = 116);
            (x_ext2 = 101);
            (x_ext3 = 107);
            (x_outsdigs = x_segdigs);
            (x_outsbyte = x_segbytes);
            (x_outadigs = 4);
            (x_outabyte = 2);
            (x_fmtname = AD(x_fmttek));
            break;
            case 4:;
            (x_ext1 = 115);
            (x_ext2 = 49);
            (x_ext3 = 57);
            (x_outsdigs = x_segdigs);
            (x_outsbyte = x_segbytes);
            (x_outadigs = 4);
            (x_outabyte = 2);
            (x_fmtname = AD(x_fmts19));
            break;
            case 5:;
            (x_ext1 = 115);
            (x_ext2 = 50);
            (x_ext3 = 56);
            (x_outsdigs = x_segdigs);
            (x_outsbyte = x_segbytes);
            (x_outadigs = 6);
            (x_outabyte = 3);
            (x_fmtname = AD(x_fmts28));
            break;
            case 6:;
            (x_ext1 = 115);
            (x_ext2 = 51);
            (x_ext3 = 55);
            (x_outsdigs = x_segdigs);
            (x_outsbyte = x_segbytes);
            (x_outadigs = 8);
            (x_outabyte = 4);
            (x_fmtname = AD(x_fmts37));
            break;
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_outname), 0)))) == 10)) {
        {
            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(x_filename, x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    if ((i16)((i16)((i16)(x_hostvms) != 0) && (i16)((i16)((*(i8 *)A(NEAR(x_filename, x_g_count)))) == 91))) {
                        {
                            while ((i16)((i16)((*(i8 *)A(NEAR(x_filename, x_g_count)))) != 93)) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_outname), x_g_count))) = (*(i8 *)A(NEAR(x_filename, x_g_count))));
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_outname), x_g_count))) = (*(i8 *)A(NEAR(x_filename, x_g_count))));
                }
            }
            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_outname), x_g_count)))) != 46)) {
                {
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                }
            }
            ((*(i8 *)A(NEAR(AD(x_outname), x_g_count))) = 10);
        }
    }
    ({ i16 r66_ = x_setext(AD(x_outname), (i8)((i16)(x_ext1)), (i8)((i16)(x_ext2)), (i8)((i16)(x_ext3))); x_extres = r66_; });
    if ((i16)(x_extres == 1)) {
        {
            goto L_fail;
        }
    }
    ({ i16 r67_ = x_creatraw(AD(x_outname)); x_outfd = r67_; });
    if ((i16)(x_outfd == (-1))) {
        {
            x_printf(AD(t_run_44), (const u16[]){0, 0});
            goto L_fail;
        }
    }
    else {
        {
            x_close(x_outfd);
            ({ i16 r68_ = x_openraw(AD(x_outname), 2); x_outfd = r68_; });
        }
    }
    if ((i16)((i16)(x_lstflags) & 4)) {
        {
            (x_ltemp = 8192);
            ({ ptr r69_ = x_alloc(x_ltemp); x_lstbuf = r69_; });
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_nomem;
                }
            }
            (x_lstptr = x_lstbuf);
            (x_lstend = NEAR(NEAR(x_lstbuf, 8192), -1));
        }
    }
    if ((i16)((i16)(x_lstflags) & 4)) {
        {
            (x_g_count = 0);
            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_outname), x_g_count)))) != 0)) {
                {
                    if ((i16)((i16)((i16)(x_hostvms) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_outname), x_g_count)))) == 91))) {
                        {
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_outname), x_g_count)))) != 93)) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_lstname), x_g_count))) = (*(i8 *)A(NEAR(AD(x_outname), x_g_count))));
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_lstname), x_g_count))) = (*(i8 *)A(NEAR(AD(x_outname), x_g_count))));
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_lstname), x_g_count)))) != 46)) {
                {
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                }
            }
            ((*(i8 *)A(NEAR(AD(x_lstname), x_g_count))) = 10);
            (x_ext1 = 109);
            (x_ext2 = 97);
            (x_ext3 = 112);
            ({ i16 r70_ = x_setext(AD(x_lstname), (i8)((i16)(x_ext1)), (i8)((i16)(x_ext2)), (i8)((i16)(x_ext3))); x_wrerr = r70_; });
            if ((i16)(x_wrerr == 1)) {
                {
                    goto L_fail;
                }
            }
            ({ i16 r71_ = x_creatraw(AD(x_lstname)); x_lstfd = r71_; });
            if ((i16)(x_lstfd == (-1))) {
                {
                    x_printf(AD(t_run_45), (const u16[]){0, 0});
                    goto L_fail;
                }
            }
        }
    }
    if ((i16)(x_optsym == 1)) {
        {
            (x_ltemp = 1280);
            ({ ptr r72_ = x_alloc(x_ltemp); x_dbgbuf = r72_; });
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_nomem;
                }
            }
            (x_dbgptr = x_dbgbuf);
            (x_dbgend = NEAR(x_dbgbuf, 1280));
        }
    }
    if ((i16)(x_optsym == 1)) {
        {
            (x_g_count = 0);
            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_outname), x_g_count)))) != 0)) {
                {
                    if ((i16)((i16)((i16)(x_hostvms) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_outname), x_g_count)))) == 91))) {
                        {
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_outname), x_g_count)))) != 93)) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_dbgname), x_g_count))) = (*(i8 *)A(NEAR(AD(x_outname), x_g_count))));
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_dbgname), x_g_count))) = (*(i8 *)A(NEAR(AD(x_outname), x_g_count))));
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_dbgname), x_g_count)))) != 46)) {
                {
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                }
            }
            ((*(i8 *)A(NEAR(AD(x_dbgname), x_g_count))) = 10);
            (x_ext1 = 115);
            (x_ext2 = 121);
            (x_ext3 = 109);
            ({ i16 r73_ = x_setext(AD(x_dbgname), (i8)((i16)(x_ext1)), (i8)((i16)(x_ext2)), (i8)((i16)(x_ext3))); x_wrerr = r73_; });
            if ((i16)(x_wrerr == 1)) {
                {
                    goto L_fail;
                }
            }
            ({ i16 r74_ = x_creatraw(AD(x_dbgname)); x_dbgfd = r74_; });
            if ((i16)(x_dbgfd == (-1))) {
                {
                    x_printf(AD(t_run_46), (const u16[]){0, 0});
                    goto L_fail;
                }
            }
        }
    }
    for ((x_filenum = 0); (i16)(x_filenum != x_nfiles); ({ i16 *v_ = &x_filenum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            if ((i16)(x_nfiles > 10)) {
                {
                    ({ i16 r75_ = x_openraw(NEAR(x_filename, (i16)(x_filenum * 50)), 0); x_curfd = r75_; });
                }
            }
            else {
                {
                    (x_curfd = (*(i16 *)A(NEAR(AD(x_filefd), (x_filenum) * 2))));
                }
            }
            ({ i16 r76_ = x_rdglobs(x_curfd, x_filenum); x_g_count = r76_; });
            if ((i16)(x_g_count == 0)) {
                {
                    goto L_fail;
                }
            }
            if ((i16)(x_nfiles > 10)) {
                {
                    x_close(x_curfd);
                }
            }
        }
    }
    if ((i16)(x_nlibs != 0)) {
        {
            for ((x_filenum = 0); (i16)(x_filenum != x_nfiles); ({ i16 *v_ = &x_filenum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i16 r77_ = x_rdexts(x_filenum); x_g_count = r77_; });
                    if ((i16)(x_g_count == 0)) {
                        {
                            goto L_fail;
                        }
                    }
                    if ((i16)((*(i32 *)A(NEAR(AD(x_extpos), (x_filenum) * 4))) == 0)) {
                        {
                            if ((i16)(x_nfiles > 10)) {
                                {
                                    x_close(x_infd);
                                }
                            }
                            else {
                                {
                                    ((*(i16 *)A(NEAR(AD(x_filefd), (x_filenum) * 2))) = x_infd);
                                }
                            }
                        }
                    }
                    else {
                        {
                            x_close(x_infd);
                        }
                    }
                    ({ i16 r78_ = x_needmods(x_filenum); x_g_count = r78_; });
                    if ((i16)(x_g_count == 0)) {
                        {
                            goto L_fail;
                        }
                    }
                }
            }
        }
    }
    (x_ltemp = 512);
    ({ ptr r79_ = x_alloc(x_ltemp); x_codebuf = r79_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_codeend = x_codebuf);
    (x_ltemp = 8192);
    ({ ptr r80_ = x_alloc(x_ltemp); x_inbuf = r80_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_inend = NEAR(x_inbuf, 8192));
    if ((i16)((i16)((i16)((i16)((i16)((i16)(x_outfmt == 2) || (i16)(x_outfmt == 3)) || (i16)(x_outfmt == 7)) || (i16)(x_outfmt == 4)) || (i16)(x_outfmt == 5)) || (i16)(x_outfmt == 6))) {
        {
            (x_ltemp = 8692);
            ({ ptr r81_ = x_alloc(x_ltemp); x_outbuf = r81_; });
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_nomem;
                }
            }
            (x_outend = NEAR(x_outbuf, 8192));
            (x_outptr = x_outbuf);
            (x_hexcnt = 0);
            (x_hexfull = 0);
            (x_ltemp = 512);
            ({ ptr r82_ = x_alloc(x_ltemp); x_hexbuf = r82_; });
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_nomem;
                }
            }
            (x_hexptr = x_hexbuf);
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_hexseg), x_g_count))) = 0);
                    ((*(i8 *)A(NEAR(AD(x_newseg), x_g_count))) = 0);
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count))) = 0);
                    ((*(i8 *)A(NEAR(AD(x_newaddr), x_g_count))) = 0);
                }
            }
            (x_hexcnt = 0);
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)((i16)(x_outfmt == 2) || (i16)(x_outfmt == 3)) || (i16)(x_outfmt == 7)) || (i16)(x_outfmt == 4)) || (i16)(x_outfmt == 5)) || (i16)(x_outfmt == 6))) {
        {
            (x_ltemp = 1290);
            ({ ptr r83_ = x_alloc(x_ltemp); x_recptr = r83_; });
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_nomem;
                }
            }
            ((*(ptr *)A(NEAR(AD(x_recblk), 0))) = x_recptr);
            (x_recleft = 1280);
            (x_recnum = 0);
        }
    }
    ({ i16 r84_ = x_setaddrs(); x_g_count = r84_; });
    if ((i16)(x_g_count != 0)) {
        {
            goto L_fail;
        }
    }
    (x_cursec = 0);
    (x_prevsec = 0);
    (x_secfirst = 1);
    (x_isfirst = 1);
    (x_nstarted = 0);
    for ((x_g_count = 0); (i16)(x_g_count != 61); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_nosym), x_g_count))) = 0);
        }
    }
    for ((x_filenum = 0); (i16)(x_filenum != x_nfiles); ({ i16 *v_ = &x_filenum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_ishead = 0);
            (x_lstreloc = 0);
            if ((i16)((i16)((i16)((i16)((i16)((i16)(x_outfmt == 2) || (i16)(x_outfmt == 3)) || (i16)(x_outfmt == 7)) || (i16)(x_outfmt == 4)) || (i16)(x_outfmt == 5)) || (i16)(x_outfmt == 6))) {
                {
                    (x_g_byte = 1);
                    x_putrec((i8)((i16)(x_g_byte)));
                    (x_g_count = 0);
                    while ((i16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_count)))) != 0) && (i16)(x_g_count < 32))) {
                        {
                            x_putrec((i8)((i16)((*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_count))))));
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    x_putrec((i8)(const u16[]){(u16)((u32)(0)), (u16)((u32)(0) >> 16), 0, 0}[0]);
                    if ((i16)(x_memerr == 1)) {
                        {
                            goto L_nomem;
                        }
                    }
                }
            }
            ({ i16 r85_ = x_rdexts(x_filenum); x_g_count = r85_; });
            if ((i16)(x_g_count == 0)) {
                {
                    goto L_fail;
                }
            }
            (x_ltemp = (*(i32 *)A(NEAR(AD(x_codepos), (x_filenum) * 4))));
            x_lseek(x_infd, x_ltemp, 0);
            (x_inptr = x_inend);
            (x_cursect = 0);
            (x_secchg = 0);
            (x_secnew = 0);
            (x_inlast = 0);
            (x_codedone = 0);
            (x_mapsect = 0);
            (x_atend = 0);
            while ((i16)(x_codedone == 0)) {
                {
                    ({ i16 r86_ = x_rdcode(); x_wrerr = r86_; });
                    if ((i16)(x_wrerr != 0)) {
                        {
                            switch (x_ineof) {
                                {
                                    case 1:;
                                    goto L_badfile;
                                    case 2:;
                                    goto L_diskerr;
                                    case 3:;
                                    goto L_nomem;
                                    case 4:;
                                    goto L_quit;
                                    default:;
                                    goto L_badfile;
                                }
                            }
                        }
                    }
                }
            }
            if ((i16)((*(i32 *)A(NEAR(AD(x_extpos), (x_filenum) * 4))) == 0)) {
                {
                    if ((i16)(x_nfiles > 10)) {
                        {
                            x_close(x_infd);
                        }
                    }
                    else {
                        {
                            ((*(i16 *)A(NEAR(AD(x_filefd), (x_filenum) * 2))) = x_infd);
                        }
                    }
                }
            }
            else {
                {
                    x_close(x_infd);
                }
            }
            if ((i16)((i16)(x_lstreloc) != 0)) {
                {
                    x_close(x_relfd);
                    if ((i16)((i16)(x_quiet) == 0)) {
                        {
                            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgreloc), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgreloc), x_g_count))));
                                }
                            }
                            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_count))));
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(x_lineptr)) = 0);
                            x_lstline(x_linebuf);
                            (x_lineptr = x_linebuf);
                        }
                    }
                }
            }
        }
    }
    (x_g_ptr = x_codebuf);
    while ((i16)(x_g_ptr != x_codeend)) {
        {
            x_outcode((i8)((i16)((*(i8 *)A(x_g_ptr)))));
            if ((i16)(x_outerr != 0)) {
                {
                    goto L_diskerr;
                }
            }
            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    x_outflush();
    if ((i16)(x_outerr != 0)) {
        {
            goto L_diskerr;
        }
    }
    x_outclose();
    if ((i16)(x_outerr != 0)) {
        {
            goto L_diskerr;
        }
    }
    x_close(x_outfd);
    if ((i16)((i16)((i16)((i16)((i16)((i16)(x_outfmt == 2) || (i16)(x_outfmt == 3)) || (i16)(x_outfmt == 7)) || (i16)(x_outfmt == 4)) || (i16)(x_outfmt == 5)) || (i16)(x_outfmt == 6))) {
        {
            (x_g_byte = 127);
            x_putrec((i8)((i16)(x_g_byte)));
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_nomem;
                }
            }
        }
    }
    if ((i16)(x_optlist == 1)) {
        {
            x_symlist();
            if ((i16)(x_wrerr == 1)) {
                {
                    goto L_fail;
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 12);
        }
    }
    if ((i16)((i16)((i16)(x_quiet) != 0) || (i16)((i16)(x_flag03bd) == 0))) {
        {
            ({ i16 r88_ = 254; i8 *l87_ = &x_lstflags; *l87_ = (i8)((i16)((i16)(*l87_) & r88_)); });
        }
    }
    if ((i16)(x_outfmt == 1)) {
        {
            x_mapexe();
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)(x_outfmt == 2) || (i16)(x_outfmt == 7)) || (i16)(x_outfmt == 4)) || (i16)(x_outfmt == 5)) || (i16)(x_outfmt == 6))) {
        {
            x_maphex();
        }
    }
    if ((i16)(x_outfmt == 3)) {
        {
            x_mapxhex();
        }
    }
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    if ((i16)(x_wrerr == 1)) {
        {
            goto L_fail;
        }
    }
    if ((i16)((i16)(x_quiet) == 0)) {
        {
            ({ i16 r90_ = 1; i8 *l89_ = &x_lstflags; *l89_ = (i8)((i16)((i16)(*l89_) | r90_)); });
        }
    }
    if ((i16)((i16)(x_nosymtab) != 0)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 18); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
        }
    }
    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgout), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgout), x_g_count))));
        }
    }
    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_outname), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_outname), x_g_count))));
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    for ((x_g_count = 0); (i16)(x_g_count != 18); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
        }
    }
    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msglist), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msglist), x_g_count))));
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_lstname), 0)))) == 0)) {
        {
            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgnone), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgnone), x_g_count))));
                }
            }
        }
    }
    else {
        {
            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_lstname), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_lstname), x_g_count))));
                }
            }
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    for ((x_g_count = 0); (i16)(x_g_count != 18); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
        }
    }
    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgsymf), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgsymf), x_g_count))));
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_dbgname), 0)))) == 0)) {
        {
            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgnone), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgnone), x_g_count))));
                }
            }
        }
    }
    else {
        {
            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_dbgname), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_dbgname), x_g_count))));
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                }
            }
            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgform), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgform), x_g_count))));
                }
            }
            if ((i16)((i16)(x_optmic) != 0)) {
                {
                    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_symmic), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_symmic), x_g_count))));
                        }
                    }
                }
            }
            else {
                if ((i16)((i16)(x_optext) != 0)) {
                    {
                        for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_symxmic), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_symxmic), x_g_count))));
                            }
                        }
                    }
                }
                else {
                    if ((i16)((i16)(x_optzax) != 0)) {
                        {
                            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_symzax), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_symzax), x_g_count))));
                                }
                            }
                        }
                    }
                    else {
                        if ((i16)(x_optabbr != 0)) {
                            {
                                for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_symabbr), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                    {
                                        ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_symabbr), x_g_count))));
                                    }
                                }
                            }
                        }
                        else {
                            if ((i16)(x_optsym != 0)) {
                                {
                                    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_sym2500), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_sym2500), x_g_count))));
                                        }
                                    }
                                }
                            }
                            else {
                                {
                                    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgnone), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgnone), x_g_count))));
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgerrs), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgerrs), x_g_count))));
        }
    }
    x_sprintf(x_lineptr, AD(t_run_47), (const u16[]){(u16)((u32)(x_nerrors)), 0, 0});
    while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 0)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    switch (x_outfmt) {
        {
            case 1:;
            case 2:;
            for ((x_g_count = 0); (i16)(x_g_count != 7); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                }
            }
            break;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                }
            }
            break;
        }
    }
    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgofmt), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgofmt), x_g_count))));
        }
    }
    while ((i16)((i16)((*(i8 *)A(x_fmtname))) != 0)) {
        {
            ({ i8 r92_ = (*(i8 *)A(({ ptr *v_ = &x_fmtname; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l91_ = &(*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l91_ = r92_; });
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 12);
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    if ((i16)((i16)(x_lstflags) & 4)) {
        {
            if ((i16)(x_lstptr != x_lstbuf)) {
                {
                    (x_g_count = (i16)(((i32)LOW(x_lstptr) - (i32)LOW(x_lstbuf)) / 1));
                    ({ i16 r93_ = (i16)x_write(x_lstfd, x_lstbuf, (u16)(x_g_count)); x_g_index = r93_; });
                    if ((i16)(x_g_index != x_g_count)) {
                        {
                            x_printf(AD(t_run_48), (const u16[]){0, 0});
                            goto L_fail;
                        }
                    }
                }
            }
            x_close(x_lstfd);
        }
    }
    if ((i16)(x_optsym == 1)) {
        {
            if ((i16)(x_dbgptr != x_dbgbuf)) {
                {
                    (x_g_count = (i16)(((i32)LOW(x_dbgptr) - (i32)LOW(x_dbgbuf)) / 1));
                    ({ i16 r94_ = (i16)x_write(x_dbgfd, x_dbgbuf, (u16)(x_g_count)); x_g_index = r94_; });
                    if ((i16)(x_g_index != x_g_count)) {
                        {
                            x_printf(AD(t_run_49), (const u16[]){0, 0});
                            goto L_fail;
                        }
                    }
                }
            }
            x_close(x_dbgfd);
        }
    }
    goto L_done;
    L_fail:;
    (x_nerrors = 1);
    goto L_done;
    L_diskerr:;
    if ((i16)(x_outerr == 2)) {
        {
            goto L_nomem;
        }
    }
    if ((i16)(x_outerr == 3)) {
        {
            (x_nerrors = 1);
            goto L_done;
        }
    }
    x_printf(AD(t_run_50), (const u16[]){0, 0});
    (x_nerrors = 1);
    L_nomem:;
    x_printf(AD(t_run_51), (const u16[]){0, 0});
    (x_nerrors = 1);
    goto L_done;
    L_badfile:;
    x_printf(AD(t_run_52), (const u16[]){(u16)((u32)(NEAR(x_filename, (i16)(x_filenum * 50)))), (u16)((u32)(NEAR(x_filename, (i16)(x_filenum * 50))) >> 16), 0, 0});
    (x_nerrors = 1);
    goto L_done;
    L_quit:;
    (x_nerrors = 1);
    L_done:;
    if (0) {
        {
            ({ ptr r95_ = (ptr)x_fopen(AD(t_run_53), AD(t_run_54)); x_cmdfp = r95_; });
            if ((i16)(x_cmdfp == 0)) {
                {
                    x_printf(AD(t_run_55), (const u16[]){0, 0});
                }
            }
            else {
                {
                    for ((x_g_count = 0); (i16)(x_g_count != 64); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            x_fprintf(x_cmdfp, AD(t_run_56), (const u16[]){(u16)((u32)(x_g_count)), (u16)((u32)((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_nblk)), (u16)((u32)((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_last)), 0, 0});
                        }
                    }
                    x_fclose(x_cmdfp);
                }
            }
        }
    }
    ({ i16 r97_ = x_wrerr; i16 *l96_ = &x_nerrors; *l96_ = (i16)(*l96_ | r97_); });
    ({ x_setlong(); (i16)0; });
    return 0;
}

void setup_run(void)
{
    memcpy(&x_msgreloc, &first_msgreloc, sizeof first_msgreloc);
    memcpy(&x_msglist, &first_msglist, sizeof first_msglist);
    memcpy(&x_msgsymf, &first_msgsymf, sizeof first_msgsymf);
    memcpy(&x_msgform, &first_msgform, sizeof first_msgform);
    memcpy(&x_msgout, &first_msgout, sizeof first_msgout);
    memcpy(&x_symmic, &first_symmic, sizeof first_symmic);
    memcpy(&x_symxmic, &first_symxmic, sizeof first_symxmic);
    memcpy(&x_symzax, &first_symzax, sizeof first_symzax);
    memcpy(&x_symabbr, &first_symabbr, sizeof first_symabbr);
    memcpy(&x_sym2500, &first_sym2500, sizeof first_sym2500);
    memcpy(&x_msgnone, &first_msgnone, sizeof first_msgnone);
    memcpy(&x_msgerrs, &first_msgerrs, sizeof first_msgerrs);
    memcpy(&x_msgofmt, &first_msgofmt, sizeof first_msgofmt);
    memcpy(&x_fmtexe, &first_fmtexe, sizeof first_fmtexe);
    memcpy(&x_fmthex, &first_fmthex, sizeof first_fmthex);
    memcpy(&x_fmtxhex, &first_fmtxhex, sizeof first_fmtxhex);
    memcpy(&x_fmttek, &first_fmttek, sizeof first_fmttek);
    memcpy(&x_fmts19, &first_fmts19, sizeof first_fmts19);
    memcpy(&x_fmts28, &first_fmts28, sizeof first_fmts28);
    memcpy(&x_fmts37, &first_fmts37, sizeof first_fmts37);
}
