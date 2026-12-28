// Made by port/translate.py from src/m68k/run.c
// Changes belong in that file

#include "lattice.h"

struct S__iobuf {
    i16 m_id;
};
_Static_assert(sizeof(struct S__iobuf) == 2, "layout");
struct S_sym {
    i8 m_name[32];
    i8 m_val[10];
    i8 m_seg[2];
    i8 m_sect;
    i8 m_f2d;
    i8 m_f2e;
    i8 m_f2f;
    i8 m_f30;
    i8 m_f31;
    i8 m_f32;
    i8 m_f33[3];
    i8 m_line[2];
    i8 m_id[2];
    i8 m_f3a;
};
_Static_assert(sizeof(struct S_sym) == 59, "layout");
struct S_bucket {
    ptr m_blk[35];
    ptr m_next;
    i16 m_nblk;
    i16 m_nblk2;
    i16 m_last;
    i16 m_last2;
};
_Static_assert(sizeof(struct S_bucket) == 152, "layout");
struct S_sect {
    i8 m_name[32];
    i8 m_val[10];
    i8 m_seg[2];
    i8 m_loc[10];
    i8 m_locseg[2];
    i8 m_off[10];
    i8 m_flags;
    i8 m_f43;
    i8 m_type;
    i8 m_f45;
};
_Static_assert(sizeof(struct S_sect) == 70, "layout");
struct S_oper {
    i8 m_name[6];
    i16 m_prec;
    i16 m_stkprec;
    i16 m_num;
    ptr m_fn;
};
_Static_assert(sizeof(struct S_oper) == 16, "layout");
struct S_direct {
    i8 m_name[8];
    i8 m_f08;
    i8 m_skip;
    ptr m_fn;
};
_Static_assert(sizeof(struct S_direct) == 14, "layout");

extern ptr x_g_ptr;
extern i8 x_g_char;
extern i16 x_g_count;
extern i8 x_lstflags;
extern i8 x_lstfcond;
extern i8 x_lstmode;
extern i8 x_lineerr;
extern i8 x_lsterror;
extern i16 x_lstcol;
extern u16 x_lstlines;
extern u16 x_lstwidth;
extern u16 x_pagelen;
extern i16 x_lstfd;
extern i16 x_objerror;
extern i8 x_objfmt;
extern ptr x_codebuf;
extern ptr x_codeptr;
extern u16 x_itemp;
extern ptr x_p2beg;
extern ptr x_p2end;
extern i8 x_optflag;
extern i8 x_optbyte;
extern i8 x_namflag;
extern i8 x_recname[];
extern ptr x_srcline;
extern i8 x_incflag;
extern i8 x_eofflag;
extern i16 x_incfd;
extern ptr x_incbuf;
extern ptr x_incptr;
extern i8 x_srceof;
extern ptr x_srcbuf;
extern ptr x_srcptr;
extern i16 x_srcread;
extern i32 x_srcpos;
extern i8 x_objfile[];
extern i8 x_kbstop;
extern u16 x_lineno;
extern i8 x_datestr[];
extern i8 x_formfeed;
extern i8 x_topmarg;
extern i8 x_title[];
extern i8 x_subttl[];
extern i16 x_nerrors;
extern i32 x_exitcode;
extern ptr x_lineptr;
extern i16 x_opnum;
extern i8 x_value[];
extern i8 x_isext[];
extern i8 x_undef1[];
extern i8 x_undef2[];
extern i8 x_wsflag;
extern i8 x_pass;
extern i8 x_undefd[];
extern i16 x_opsect[];
extern i16 x_cursect;
extern i16 x_symfound;
extern i8 x_symok;
extern i8 x_locchar;
extern i32 x_g_long;
extern ptr x_hashtab;
extern i8 x_fpkind;
extern i8 x_hostvms;
extern u16 x_itemp2;
extern u16 x_fbyte;
extern u16 x_fshift;
extern u16 x_fcarry;
extern ptr x_errmsg;
extern i8 x_locctr[];
extern i16 x_g_index;
extern i8 x_symflag[];
extern i8 x_oplow[];
extern i8 x_ophigh[];
extern ptr x_g_ptr2;
extern ptr x_g_ptr3;
extern i8 x_g_char2;
extern i8 x_g_char3;
extern i16 x_g_index2;
extern i16 x_g_index3;
extern i32 x_g_long2;
extern i8 x_label[];
extern i8 x_mnemonic[];
extern i8 x_noaddr;
extern i8 x_nolist;
extern i8 x_macline;
extern i8 x_condstk[];
extern u16 x_iflevel;
extern u16 x_elslevel;
extern i8 x_condflag;
extern i8 x_condline;
extern i8 x_noopnd;
extern ptr x_argvec;
extern ptr x_secttab;
extern i8 x_locseg[];
extern i8 x_valseg[];
extern i8 x_sectoff[];
extern i8 x_secttype;
extern i8 x_sectflag;
extern ptr x_sectsp;
extern ptr x_secttop;
extern ptr x_labsym;
extern i8 x_haslabel;
extern i8 x_lstreloc;
extern i8 x_bytefmt;
extern i8 x_wordfmt;
extern i8 x_showequ;
extern i8 x_equval[];
extern i8 x_altaddr[];
extern i8 x_flag15cf;
extern i8 x_flag1604;
extern i8 x_lasthigh;
extern i8 x_flag3266;
extern i8 x_flag3267;
extern i8 x_flag326a;
extern i8 x_flag3290;
extern i8 x_flag3293;
extern i8 x_flag3294;
extern i8 x_lowfirst;
extern i8 x_flag329f;
extern i8 x_flag32a7;
extern i8 x_flag32aa;
extern i8 x_flag32ab;
extern i8 x_flag32ad;
extern i8 x_flag32c6;
extern i8 x_autoeven;
extern i8 x_andmask;
extern i8 x_ormask;
extern struct S_oper x_opertab[];
extern ptr x_dirtab[];
extern i8 x_extlo[];
extern i8 x_exthi[];
extern i8 x_symb32[];
extern i8 x_symbit1[];
extern i8 x_symbit8[];
extern i8 x_symb10[];
extern i8 x_symb20[];
extern i8 x_symb2d[];
extern i8 x_symtype[];
extern i8 x_symkind[];
extern i8 x_symb31[];
extern i8 x_opt15d5;
extern i8 x_opt15d6;
extern i8 x_opt15d7;
extern i8 x_opt15e2;
extern i8 x_opt15e3;
extern i8 x_opt15d8;
extern i8 x_xrefon;
extern i8 x_xrefoff;
extern ptr x_xrefptr;
extern i16 x_xrefleft;
extern ptr x_xreflast;
extern i16 x_exprret;
extern i8 x_signok;
extern i8 x_signchk;
extern i8 x_flag328f;
extern i8 x_chk32;
extern ptr x_symname;
extern ptr x_symp;
extern ptr x_symp2;
extern i8 x_locok;
extern i8 x_lastch;
extern ptr x_locblk;
extern ptr x_locfirst;
extern i16 x_nblk;
extern i16 x_blkidx;
extern i8 x_keepf30;
extern i8 x_hostbig;
extern i8 x_hostmbf2;
extern i8 x_hostle;
extern i8 x_oplost1[];
extern i8 x_oplost2[];
extern i8 x_opupper[];
extern ptr x_linepos;
extern ptr x_linebeg;
extern i8 x_macexp;
extern i8 x_macdef;
extern i8 x_macfirst;
extern i8 x_absmode;
extern i8 x_flag15f6;
extern i8 x_tryhex;
extern i8 x_opstart;
extern i8 x_commch;
extern i8 x_incomm;
extern i8 x_commend;
extern ptr x_cursym2;
extern i8 x_isvar;
extern i8 x_haslocal;
extern u16 x_symcount;
extern i16 x_cnt1622;
extern ptr x_locnew;
extern ptr x_locend;
extern ptr x_locnext;
extern ptr x_loctop;
extern i8 x_msgcond[];
extern i8 x_msgendm[];
extern i8 x_opt15d0;
extern i8 x_flag1606;
extern i8 x_flag1611;
extern i8 x_flag1613;
extern i8 x_flag1616;
extern i8 x_condlst;
extern i8 x_flag327a;
extern i8 x_flag327f;
extern i8 x_flag3282;
extern i8 x_flag329e;
extern i8 x_asclst;
extern i8 x_flag32b5;
extern i8 x_flag32b6;
extern i8 x_flag32c8;
extern i8 x_flag32cd;
extern ptr x_mactab[];
extern ptr x_textblk;
extern ptr x_textend;
extern ptr x_textptr;
extern ptr x_parmlist;
extern ptr x_parmptr;
extern i16 x_parmnum;
extern i16 x_differs;
extern i16 x_macfull;
extern ptr x_nameblk;
extern i16 x_nomore;
extern ptr x_mactext;
extern ptr x_macblk;
extern ptr x_macprev;
extern ptr x_macsave1;
extern ptr x_macsave2;
extern ptr x_macframe;
extern ptr x_macargp;
extern ptr x_macspmin;
extern ptr x_macsp;
extern i16 x_maccount;
extern u16 x_curmac;
extern u16 x_callif;
extern u16 x_callels;
extern i8 x_callcond;
extern i8 x_fewparms;
extern i8 x_lstmac;
extern i8 x_delim1;
extern i8 x_delim2;
extern ptr x_wordbuf;
extern ptr x_wordptr;
extern ptr x_wordbeg;
extern ptr x_wordnext;
extern i16 x_wordend;
extern ptr x_lineend;
extern i8 x_modopen;
extern i8 x_modmore;
extern i8 x_ismodule;
extern i8 x_modname[];
extern ptr x_memfp;
extern i32 x_modbeg;
extern i32 x_modnext;
extern i16 x_modnerr;
extern i8 x_srcname[];
extern i8 x_pakname[];
extern i8 x_lstdir[];
extern i8 x_haslsdir;
extern i8 x_lsdirsep;
extern ptr x_srcfp;
extern i32 x_hdrpos;
extern i32 x_endpos;
extern i32 x_modsize;
extern i32 x_extpos;
extern i32 x_sectpos;
extern i32 x_sympos;
extern i8 x_symsout;
extern i16 x_nexts;
extern i8 x_linkopts[];
extern i8 x_fillchar;
extern i8 x_recsize;
extern i8 x_hasentry;
extern i8 x_enttype;
extern i8 x_entsect;
extern i8 x_entseg[];
extern i8 x_entval[];
extern i8 x_lstmode2;
extern i8 x_fromcmd;
extern i8 x_nolstopt;
extern ptr x_parmend;
extern ptr x_macfram0;
extern ptr x_macsptop;
extern ptr x_wordlim;
extern ptr x_locbeg;
extern i8 x_xrefbeg[];
extern ptr x_mactab2[];
extern i8 x_delimset;
extern i8 x_flag3268;
extern i8 x_flag3269;
extern i8 x_flag326b;
extern i8 x_xrefcols;
extern i16 x_defradix;
extern i16 x_radix;
extern ptr x_cursym;
extern ptr x_lstbuf;
extern ptr x_lstptr;
extern ptr x_lstend;
extern i16 x_lstindnt;
extern i8 x_lstfsave;
extern i8 x_lstlast;
extern i16 x_reclen;
extern i16 x_g_spaces;
extern i16 x_objfd;
extern ptr x_objbuf;
extern ptr x_objptr;
extern ptr x_objend;
extern ptr x_codemark;
extern ptr x_p1beg;
extern ptr x_p1end;
extern ptr x_p5beg;
extern ptr x_p5end;
extern ptr x_relbeg;
extern ptr x_relptr;
extern ptr x_extbeg;
extern ptr x_extptr;
extern i8 x_relmark[];
extern i16 x_codecols;
extern ptr x_lstcode;
extern ptr x_linecode;
extern u16 x_nbytes;
extern i16 x_colsleft;
extern i16 x_bytepos;
extern i8 x_nocode;
extern i8 x_morecode;
extern i8 x_pcadj[];
extern i8 x_lsttitle[];
extern i8 x_lstrule[];
extern i8 x_xrefhead[];
extern i8 x_errpre[];
extern i8 x_errpost[];
extern i32 x_lstpos;
extern i8 x_incname[];
extern ptr x_memptr;
extern u16 x_memleft;
extern i16 x_memerr;
extern i16 x_nblocks;
extern ptr x_blocks[];
extern i8 x_lstfile[];
extern i16 x_kbmask;
extern i8 x_lstask[];
extern i8 x_errask[];
extern i8 x_onoffask[];
extern i8 x_dirsep;
extern i16 x_srcfd;
extern i8 x_hostdos;
extern i8 x_tmpext[];
extern i8 x_tmpchr[];
extern u16 x_pageno;
extern ptr x_hdrbuf;
extern ptr x_hdrptr;
extern i8 x_cmdline[];
extern i8 x_quiet;
extern i8 x_lstopnd;
extern ptr x_envvec;
extern i16 x_argcnt;
extern i8 x_banner[];
extern i16 x_nsect;
extern ptr x_sectbase;
extern ptr x_sectto;
extern ptr x_sectfrom;
extern i16 x_extnext;
i16 x_finddir(void);
i16 x_dirincl(void);
i16 x_dirlsthi(void);
i16 x_dirbyte(void);
i16 x_dirword(void);
i16 x_dirwswap(void);
i16 x_dirhibit(void);
i16 x_dirlong(void);
i16 x_dirsix(void);
i16 x_dirlong2(void);
i16 x_dirquad(void);
i16 x_dirfloat(void);
i16 x_dirdoubl(void);
i16 x_dirascii(void);
i16 x_dirfcc(void);
i16 x_dirdate(void);
i16 x_dirblkb(void);
i16 x_dirblkw(void);
i16 x_dirblkl(void);
i16 x_dirds(void);
i16 x_dirorg(void);
i16 x_dirend(void);
i16 x_direxit(void);
i16 x_direqu(void);
i16 x_dirset(void);
i16 x_dirglobs(void);
i16 x_dirspace(void);
i16 x_dirmcfst(void);
i16 x_direven(void);
i16 x_dirabs(void);
i16 x_dirrel(void);
i16 x_dirlead0(void);
i16 x_dir2char(void);
i16 x_dirllchr(void);
i16 x_dirlist(void);
i16 x_dircdlst(void);
i16 x_dirmclst(void);
i16 x_dirascls(void);
i16 x_dirpass1(void);
i16 x_dirsyms(void);
i16 x_dirfill(void);
i16 x_dirrecsz(void);
i16 x_dircomrc(void);
i16 x_diropt(void);
i16 x_dirlnkls(void);
i16 x_getonoff(void);
i16 x_dirradix(void);
i16 x_dirradx2(void);
i16 x_getradix(void);
i16 x_dirglob(void);
i16 x_dirif(void);
i16 x_dirifz(void);
i16 x_dirifdef(void);
i16 x_dirifnd(void);
i16 x_dirifext(void);
i16 x_dirifnex(void);
i16 x_dirifrel(void);
i16 x_dirifabs(void);
i16 x_dirifsam(void);
i16 x_dirifdif(void);
i16 x_dirifma(void);
i16 x_dirifnma(void);
i16 x_direlse(void);
i16 x_direndc(void);
i16 x_condnew(void);
i16 x_samestr(void);
i16 x_hasarg(void);
i16 x_condpush(void);
i16 x_condpop(void);
i16 x_dirpage(void);
i16 x_dirpl(void);
i16 x_dirpw(void);
i16 x_dirtop(void);
i16 x_dirtitle(void);
i16 x_dirsttl(void);
i16 x_dirask(void);
i16 x_askchar(void);
i16 x_askval(void);
i16 x_prtpass1(void);
i16 x_prtstop(void);
i16 x_dirends(void);
i16 x_dircomm(void);
i16 x_dirmcdel(void);
i16 x_dirmod(void);
i16 x_direndmd(void);
i16 x_dirmessg(void);
i16 x_dirmlist(void);
i16 x_dirmnlst(void);
i16 x_dirnolst(void);
i16 x_dirmask(void);
i16 x_dirargck(void);
i16 x_dirlngck(void);
i16 x_dirsquot(void);
i16 x_errmsrel(void);
i16 x_errexit(void);
i16 x_errorgof(void);
i16 x_errorgin(void);
i16 x_getea(void);
i16 x_expr(void);
i16 x_pushop(i16);
i16 x_popop(void);
i16 x_isrbrace(i8);
i16 x_iscolon(i8);
i16 x_isbar(i8);
i16 x_iscomma(i8);
i16 x_isplus(i8);
i16 x_isminus(i8);
i16 x_isclose(i8);
i16 x_isopen(i8);
i16 x_islbrack(i8);
i16 x_isrbrack(i8);
i16 x_isperiod(i8);
i16 x_isgt(i8);
i16 x_islt(i8);
i16 x_iscaret(i8);
i16 x_isdelim1(i8);
i16 x_isdelim2(i8);
i16 x_isdelim3(i8);
i16 x_isblank(i8);
i16 x_notquote(i8);
i16 x_applyop(i16);
i16 x_isoper(void);
i16 x_iswordop(void);
i16 x_opopen(void);
i16 x_opadd(void);
i16 x_opsub(void);
i16 x_opmul(void);
i16 x_opdiv(void);
i16 x_oppow(void);
i16 x_opplus(void);
i16 x_opneg(void);
i16 x_opnot(void);
i16 x_opand(void);
i16 x_opor(void);
i16 x_opxor(void);
i16 x_opeq(void);
i16 x_opgt(void);
i16 x_oplt(void);
i16 x_opugt(void);
i16 x_opult(void);
i16 x_opshr(void);
i16 x_opshl(void);
i16 x_opmod(void);
i16 x_ophibyte(void);
i16 x_oplobyte(void);
i16 x_opupbyte(void);
i16 x_opclose(void);
i16 x_popval(void);
i16 x_iszero(void);
i16 x_pushtrue(void);
i16 x_pushfals(void);
i16 x_getterm(void);
i16 x_getnum(void);
i16 x_getbin(void);
i16 x_getoct(void);
i16 x_gethex(void);
i16 x_getstr(void);
i16 x_getdec(void);
i16 x_getdec2(void);
i16 x_erradd(void);
i16 x_insnone(void);
i16 x_insclr(void);
i16 x_insjmp(void);
i16 x_insscc(void);
i16 x_inslea(void);
i16 x_insadd(void);
i16 x_insaddi(void);
i16 x_inscmp(void);
i16 x_insdbcc(void);
i16 x_inschk(void);
i16 x_insrtd(void);
i16 x_insexg(void);
i16 x_instas(void);
i16 x_insbcc(void);
i16 x_insext(void);
i16 x_insabcd(void);
i16 x_insaddx(void);
i16 x_insadda(void);
i16 x_insaddq(void);
i16 x_insbit(void);
i16 x_inslink(void);
i16 x_insstop(void);
i16 x_instrap(void);
i16 x_insswap(void);
i16 x_insunlk(void);
i16 x_insmovep(void);
i16 x_insmovec(void);
i16 x_insand(void);
i16 x_inseor(void);
i16 x_insshift(void);
i16 x_insmoves(void);
i16 x_insfbcc(void);
i16 x_insfpu(void);
i16 x_insfscc(void);
i16 x_insmovem(void);
i16 x_reglist(i16);
i16 x_listreg(void);
i16 x_regrange(ptr);
i16 x_maskreg(void);
i16 x_revmask(void);
i16 x_insfdbcc(void);
i16 x_insftrap(void);
i16 x_insfrest(void);
i16 x_insfnop(void);
i16 x_insfsave(void);
i16 x_insmoveq(void);
i16 x_insfmovr(void);
i16 x_insmove(void);
i16 x_insmul(void);
i16 x_asmlines(void);
i16 x_addsym(void);
i16 x_alignpc(i16);
i16 x_errpass1(void);
i16 x_macstart(void);
i16 x_macstore(void);
i16 x_maccall(void);
i16 x_macread(void);
i16 x_macend(void);
i16 x_macexit(void);
i16 x_macputc(i8);
i16 x_macword(void);
i16 x_macpush(i8);
i8 x_macpop(void);
i16 x_errangle(void);
i16 x_errendm(void);
i16 x_main(i16, ptr, ptr);
i16 x_sectinit(void);
i16 x_sectrst(void);
i16 x_sectpas2(void);
i16 x_lineinit(void);
i16 x_putaddr(void);
i16 x_putcode(void);
i16 x_putmore(void);
i16 x_putlno(void);
i16 x_pcdisp(void);
i16 x_dirnone(void);
i16 x_dirext(void);
i16 x_dirsect(void);
i16 x_setsect(void);
i16 x_aligni(void);
i16 x_alignl(void);
i16 x_alignf(void);
i16 x_alignd(void);
i16 x_alignp(void);
i16 x_skipbyt(i16);
i16 x_objsym2(void);
i16 x_objrec2(void);
i16 x_objend2(void);
i16 x_errreg(void);
i16 x_errsyn(void);
i16 x_errres(void);
i16 x_errmode(void);
i16 x_errarg(void);
i16 x_errmult(void);
i16 x_errmnem(void);
i16 x_errext(void);
i16 x_errhex(void);
i16 x_errbig(void);
i16 x_errundef(void);
i16 x_errrel(void);
i16 x_errascd(void);
i16 x_errextra(void);
i16 x_errdiv(void);
i16 x_errbase(void);
i16 x_errseg(void);
i16 x_errphase(void);
i16 x_errcond(void);
i16 x_errilext(void);
i16 x_errendm2(void);
i16 x_errparm(void);
i16 x_erridch(void);
i16 x_errextmx(void);
i16 x_errincl(void);
i16 x_errnoinc(void);
i16 x_errstack(void);
i16 x_errnest(void);
i16 x_unused2(void);
i16 x_errlabel(void);
i16 x_errnoc(void);
i16 x_objdat2(void);
i16 x_errname(void);
i16 x_errlocal(void);
i16 x_errnolbl(void);
i16 x_errnoend(void);
i16 x_errnomod(void);
i16 x_errmodin(void);
i16 x_errendin(void);
i16 x_errdelim(void);
i16 x_errrsize(void);
i16 x_errisize(void);
i16 x_errsize(void);
i16 x_errsame(void);
i16 x_errlong(void);
i16 x_errascii(void);
i16 x_errpage(void);
i16 x_comma(void);
i16 x_valcopy(ptr, ptr);
i16 x_valswap(ptr, ptr);
i16 x_skipop(void);
i16 x_chkdisp(void);
i16 x_valsize(void);
i16 x_datasize(void);
i16 x_brsize(void);
i16 x_findop(void);
i16 x_getreg(void);
i16 x_parenreg(void);
i16 x_emitea1(void);
i16 x_emitea2(void);
void x_lstline(ptr);
void x_lstout(ptr);
void x_lstflush(void);
void x_objrec(void);
void x_objcode(void);
void x_objmark(void);
void x_objflush(void);
void x_readline(ptr);
i16 x_isrel(i16);
i16 x_rel1c(i16);
i16 x_rel1b(i16);
i16 x_rel24(i16);
i16 x_rel25(i16);
i16 x_rel21(i16);
i16 x_rel07(i16);
i16 x_rel23(i16);
i16 x_rel13(i16);
i16 x_rel15(i16);
i16 x_rel16(i16);
i16 x_rel22(i16);
i16 x_rel17(i16);
i16 x_rel18(i16);
i16 x_rel19(i16);
i16 x_rimmb(i16);
i16 x_rdisp8(i16);
i16 x_rel08(i16);
i16 x_rabswu(i16);
i16 x_rabsw(i16);
i16 x_rdataw(i16);
i16 x_rimmw(i16);
i16 x_rdisp16(i16);
i16 x_rel06(i16, i16);
i16 x_rpcrel(i16, i16);
i16 x_rel1d(i16);
i16 x_rel09(i16);
i16 x_rlong(i16);
i16 x_rel0e(i16);
i16 x_rel0d(i16, i16);
i16 x_chkext(i16);
i16 x_ext19(i16);
i16 x_ext24(i16);
i16 x_ext28(i16);
i16 x_ext29(i16);
i16 x_ext06(i16);
i16 x_ext26(i16);
i16 x_ext12(i16);
i16 x_ext13(i16);
i16 x_ext14(i16);
i16 x_ext25(i16);
i16 x_ext15(i16);
i16 x_ext16(i16);
i16 x_ext17(i16);
i16 x_ximmb(i16);
i16 x_xdisp8(i16);
i16 x_ext07(i16);
i16 x_xabswu(i16);
i16 x_xabsw(i16);
i16 x_xdataw(i16);
i16 x_ximmw(i16);
i16 x_xdisp16(i16);
i16 x_ext05(i16, i16);
i16 x_xpcrel(i16, i16);
i16 x_ext1c(i16);
i16 x_ext08(i16);
i16 x_xlong(i16);
i16 x_ext22(i16);
i16 x_ext0d(i16);
i16 x_ext0c(i16, i16);
i16 x_ext27(i16, i16);
i16 x_ext21(i16);
i16 x_ext20(i16);
i16 x_ext23(i16);
i16 x_errreloc(void);
i16 x_assemble(void);
i16 x_initpas1(void);
i16 x_initpass(void);
i16 x_initpas2(void);
i16 x_getargs(void);
i16 x_symlist(void);
i16 x_nextref(void);
i16 x_nextsym(void);
i16 x_addval(ptr, i32, i16);
i16 x_upcase(ptr);
i8 x_letter(i8);
i16 x_skipws(void);
i16 x_clrval(void);
i16 x_puthex(i8);
i16 x_prthex(i16);
i16 x_hexdig(i16);
i16 x_putoct16(i8, i8);
i16 x_putoct8(i8);
i16 x_oldcomma(i8);
i16 x_oldplus(i8);
i16 x_oldminus(i8);
i16 x_oldclose(i8);
i16 x_oldopen(i8);
i16 x_olddot(i8);
i16 x_olddlm1(i8);
i16 x_olddlm2(i8);
i16 x_olddlm3(i8);
i16 x_endword(i8);
i16 x_oldquote(i8);
i16 x_prtlong(i32);
i8 x_hexchar(i8);
i16 x_askdir(void);
i16 x_argdir(void);
i16 x_lookup(ptr);
i16 x_unib(void);
i16 x_immnib(void);
i16 x_exprnib(void);
i16 x_ubyte(void);
i16 x_immbyte(void);
i16 x_exprbyte(void);
i16 x_uword(void);
i16 x_immword(void);
i16 x_exprword(void);
i16 x_uaddr(void);
i16 x_immaddr(void);
i16 x_expraddr(void);
i16 x_ulong(void);
i16 x_immlong(void);
i16 x_exprlong(void);
i16 x_exprval(void);
i16 x_exprval2(void);
i16 x_exprval3(void);
i16 x_getfloat(void);
i16 x_fpnull(f64);
i16 x_unknowno(void);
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
DATA i8 t_run_1[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 73, 110, 112, 117, 116, 32, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_run_2[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_run_3[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 77, 111, 100, 117, 108, 101, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 58, 32, 0};
DATA i8 t_run_4[] = {10, 10, 10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 115, 32, 65, 115, 115, 101, 109, 98, 108, 101, 100, 32, 58, 32, 32, 0};
DATA i8 t_run_5[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 65, 115, 115, 101, 109, 98, 108, 121, 32, 69, 114, 114, 111, 114, 115, 32, 58, 32, 32, 0};
DATA i8 t_run_6[] = {10, 77, 101, 109, 111, 114, 121, 32, 85, 115, 97, 103, 101, 32, 69, 110, 97, 98, 108, 101, 100, 10, 0};
DATA i8 t_run_7[] = {67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 68, 105, 115, 107, 32, 76, 105, 115, 116, 105, 110, 103, 32, 70, 105, 108, 101, 10, 0};
DATA i8 t_run_8[] = {10, 77, 105, 115, 115, 105, 110, 103, 32, 39, 69, 78, 68, 77, 79, 68, 39, 32, 100, 105, 114, 101, 99, 116, 105, 118, 101, 32, 100, 101, 116, 101, 99, 116, 101, 100, 32, 97, 116, 32, 101, 110, 100, 32, 111, 102, 32, 102, 105, 108, 101, 46, 32, 32, 65, 115, 115, 101, 109, 98, 108, 121, 32, 84, 101, 114, 109, 105, 110, 97, 116, 101, 100, 46, 10, 10, 0};
DATA i8 t_run_9[] = {37, 117, 0};
DATA i8 t_run_10[] = {37, 100, 0};
DATA i8 t_run_11[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 84, 111, 116, 97, 108, 32, 65, 115, 115, 101, 109, 98, 108, 121, 32, 69, 114, 114, 111, 114, 32, 67, 111, 117, 110, 116, 32, 58, 32, 32, 37, 100, 0};
DATA i8 t_run_12[] = {109, 101, 109, 111, 114, 121, 46, 117, 115, 101, 0};
DATA i8 t_run_13[] = {119, 0};
DATA i8 t_run_14[] = {67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 70, 105, 108, 101, 32, 39, 109, 101, 109, 111, 114, 121, 95, 117, 115, 97, 103, 101, 39, 10, 0};
DATA i8 t_run_15[] = {84, 97, 98, 108, 101, 32, 73, 110, 100, 101, 120, 32, 61, 32, 37, 53, 117, 44, 32, 66, 117, 102, 102, 101, 114, 115, 32, 65, 108, 108, 111, 99, 97, 116, 101, 100, 32, 61, 32, 37, 53, 117, 44, 32, 83, 121, 109, 98, 111, 108, 115, 32, 105, 110, 32, 76, 97, 115, 116, 32, 66, 117, 102, 102, 101, 114, 32, 61, 32, 37, 53, 117, 10, 0};
DATA i8 t_run_16[] = {10, 10, 78, 111, 116, 32, 69, 110, 111, 117, 103, 104, 32, 77, 101, 109, 111, 114, 121, 10, 10, 0};
DATA i8 t_run_17[] = {10, 83, 121, 115, 116, 101, 109, 32, 69, 114, 114, 111, 114, 46, 32, 32, 68, 105, 115, 107, 32, 77, 97, 121, 32, 66, 101, 32, 70, 117, 108, 108, 10, 10, 0};
extern i8 x_headsrc[42];
static const i8 first_headsrc[42] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 73, 110, 112, 117, 116, 32, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_headobj[42];
static const i8 first_headobj[42] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_headmod[42];
static const i8 first_headmod[42] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 77, 111, 100, 117, 108, 101, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 58, 32, 0};
extern i8 x_sumlines[34];
static const i8 first_sumlines[34] = {10, 10, 10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 115, 32, 65, 115, 115, 101, 109, 98, 108, 101, 100, 32, 58, 32, 32, 0};
extern i8 x_sumerrs[33];
static const i8 first_sumerrs[33] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 65, 115, 115, 101, 109, 98, 108, 121, 32, 69, 114, 114, 111, 114, 115, 32, 58, 32, 32, 0};

i16 x_assemble(void)
{
    ptr l_sp;
    i16 l_left;
    i16 l_bucket;
    i16 l_found;
    L_nextmod:;
    (x_modopen = 0);
    (x_modmore = 0);
    (x_memerr = 0);
    (x_objerror = 0);
    (x_nblocks = 0);
    for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_modname), x_g_count))) = 0);
        }
    }
    ({ x_initio(); (i16)0; });
    (x_flag3269 = (i8)(SHR_i16(x_flag3268, (u16)(1))));
    (x_flag326b = (i8)(SHR_i16(x_flag326a, (u16)(1))));
    if (0) {
        {
            x_printf(AD(t_run_6), (const u16[]){0, 0});
        }
    }
    if ((i16)((i16)(x_ismodule) == 0)) {
        {
            ({ i16 r1_ = x_getargs(); x_g_count = r1_; });
            if ((i16)(x_g_count != 0)) {
                {
                    if ((i16)(x_g_count == 1)) {
                        {
                            goto L_fatal;
                        }
                    }
                    if ((i16)(x_g_count == 2)) {
                        {
                            goto L_diskerr;
                        }
                    }
                    if ((i16)(x_g_count == 3)) {
                        {
                            goto L_nomem;
                        }
                    }
                }
            }
            (x_g_index = 0);
            if ((i16)((i16)(x_haslsdir) == 1)) {
                {
                    (x_lsdirsep = 0);
                    (x_g_index = 0);
                    while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_lstdir), x_g_index)))) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_lstdir), x_g_index)))) != 10))) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_lstfile), x_g_index))) = (*(i8 *)A(NEAR(AD(x_lstdir), x_g_index))));
                            if ((i16)((i16)((i16)(x_hostvms) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_lstdir), x_g_index)))) == (i16)(x_dirsep)))) {
                                {
                                    (x_lsdirsep = 1);
                                }
                            }
                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    if ((i16)((i16)((i16)(x_hostvms) == 0) && (i16)((i16)(x_lsdirsep) == 0))) {
                        {
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_lstfile), (i16)(x_g_index - 1))))) != (i16)(x_dirsep))) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_lstfile), x_g_index))) = x_dirsep);
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                        }
                    }
                    else {
                        if ((i16)((i16)((i16)((i16)(x_lsdirsep) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_lstfile), (i16)(x_g_index - 1))))) != (i16)(x_dirsep))) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_lstfile), (i16)(x_g_index - 1))))) != 93))) {
                            {
                                ((*(i8 *)A(NEAR(AD(x_lstfile), x_g_index))) = x_dirsep);
                                ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            }
                        }
                    }
                    ({ i16 r2_ = (x_g_count = 0); l_found = r2_; });
                    while ((i16)(l_found == 0)) {
                        {
                            while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 46) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 0))) {
                                {
                                    if ((i16)((i16)((i16)(x_hostvms) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) == 91))) {
                                        {
                                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 93)) {
                                                {
                                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                }
                                            }
                                        }
                                    }
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            (l_found = 1);
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) == 46)) {
                                {
                                    (x_g_index2 = x_g_count);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_index2)))) != 0)) {
                                        {
                                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_index2)))) == (i16)(x_dirsep))) {
                                                {
                                                    (l_found = 0);
                                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                }
                                            }
                                            ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                }
                            }
                        }
                    }
                    while ((i16)((i16)((i16)((i16)(x_g_count != (-1)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 58)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != (i16)(x_dirsep))) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 93))) {
                        {
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                        }
                    }
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 46) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 0))) {
                        {
                            if ((i16)((i16)((i16)(x_hostvms) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) == 91))) {
                                {
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 93)) {
                                        {
                                            ((*(i8 *)A(NEAR(AD(x_lstfile), x_g_index))) = (*(i8 *)A(NEAR(AD(x_objfile), x_g_count))));
                                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                }
                            }
                            ((*(i8 *)A(NEAR(AD(x_lstfile), x_g_index))) = (*(i8 *)A(NEAR(AD(x_objfile), x_g_count))));
                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                }
            }
            else {
                {
                    ({ i16 r3_ = (x_g_count = 0); l_found = r3_; });
                    while ((i16)(l_found == 0)) {
                        {
                            while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 46) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 0))) {
                                {
                                    if ((i16)((i16)((i16)(x_hostvms) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) == 91))) {
                                        {
                                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 93)) {
                                                {
                                                    ({ i8 r5_ = (*(i8 *)A(NEAR(AD(x_objfile), ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 *l4_ = &(*(i8 *)A(NEAR(AD(x_lstfile), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); *l4_ = r5_; });
                                                }
                                            }
                                        }
                                    }
                                    ((*(i8 *)A(NEAR(AD(x_lstfile), x_g_index))) = (*(i8 *)A(NEAR(AD(x_objfile), x_g_count))));
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            (l_found = 1);
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) == 46)) {
                                {
                                    (x_g_index2 = x_g_count);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_index2)))) != 0)) {
                                        {
                                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_index2)))) == (i16)(x_dirsep))) {
                                                {
                                                    (l_found = 0);
                                                    ((*(i8 *)A(NEAR(AD(x_lstfile), x_g_index))) = (*(i8 *)A(NEAR(AD(x_objfile), x_g_count))));
                                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                }
                                            }
                                            ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            ((*(i8 *)A(NEAR(AD(x_lstfile), x_g_index))) = 10);
            ({ i16 r6_ = x_setext(AD(x_lstfile), 108, 115, 116); x_g_count = r6_; });
            if ((i16)((i16)(x_lstflags) & 4)) {
                {
                    ({ i16 r7_ = x_creatraw(AD(x_lstfile)); x_lstfd = r7_; });
                    if ((i16)(x_lstfd == (-1))) {
                        {
                            x_printf(AD(t_run_7), (const u16[]){0, 0});
                            goto L_diskerr;
                        }
                    }
                    x_close(x_lstfd);
                    ({ i16 r8_ = x_openraw(AD(x_lstfile), 2); x_lstfd = r8_; });
                    (x_lstopnd = 1);
                }
            }
            (x_lstfcond = x_lstflags);
            (x_lstmode2 = x_lstmode);
        }
    }
    (x_lstflags = 0);
    (x_lstmode = x_lstmode2);
    (x_kbmask = 32);
    ({ ptr r9_ = x_getblk((x_g_long = 9728)); x_g_ptr = r9_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_hashtab = x_g_ptr);
    ({ ptr r10_ = x_getblk((x_g_long = 17920)); x_g_ptr = r10_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_secttab = x_g_ptr);
    ({ ptr r11_ = x_alloc((x_g_long = 8202)); x_srcbuf = r11_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    ({ ptr r12_ = x_alloc((x_g_long = 8202)); x_incbuf = r12_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    ({ ptr r13_ = x_alloc((x_g_long = 255)); x_codebuf = r13_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    if ((i16)((i16)((i16)((i16)(x_opt15d5) == 1) || (i16)((i16)(x_opt15d6) == 1)) || (i16)((i16)(x_opt15d7) == 1))) {
        {
            ({ ptr r14_ = x_alloc((x_g_long = 255)); x_codemark = r14_; });
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_nomem;
                }
            }
        }
    }
    ({ ptr r15_ = x_alloc((x_g_long = 8392)); x_objbuf = r15_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_objend = NEAR(x_objbuf, 8192));
    ({ ptr r16_ = x_alloc((x_g_long = 200)); x_relbeg = r16_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_relptr = x_relbeg);
    ({ ptr r17_ = x_alloc((x_g_long = 200)); x_extbeg = r17_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_extptr = x_extbeg);
    ({ ptr r18_ = x_alloc((x_g_long = 50)); x_p1beg = r18_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_p1end = x_p1beg);
    ({ ptr r19_ = x_alloc((x_g_long = 50)); x_p2beg = r19_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_p2end = x_p2beg);
    ({ ptr r20_ = x_alloc((x_g_long = 1285)); x_p5beg = r20_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_p5end = x_p5beg);
    ({ ptr r21_ = x_alloc((x_g_long = 8242)); x_lstbuf = r21_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_lstptr = x_lstbuf);
    (x_lstend = NEAR(NEAR(x_lstbuf, 8192), -1));
    if ((i16)((i16)(x_xrefon) == 1)) {
        {
            ({ ptr r22_ = x_alloc((x_g_long = 4126)); x_xrefptr = r22_; });
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_nomem;
                }
            }
            (x_g_long = (i32)(x_xrefptr));
            ((*(i32 *)A(AD(x_xrefbeg))) = x_g_long);
            ((*(i32 *)A(x_xrefptr)) = 0);
            (x_xreflast = x_xrefptr);
            ({ i16 r24_ = 8; ptr *l23_ = &x_xrefptr; *l23_ = NEAR(*l23_, r24_); });
            (x_xrefleft = 1024);
        }
    }
    ({ ptr r25_ = x_alloc((x_g_long = 512)); x_srcline = r25_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    ({ ptr r26_ = x_alloc((x_g_long = 512)); x_hdrbuf = r26_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    ({ ptr r27_ = x_alloc((x_g_long = 8192)); x_textblk = r27_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_textend = NEAR(x_textblk, 8192));
    ({ ptr r28_ = x_alloc((x_g_long = 300)); x_parmlist = r28_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_parmend = NEAR(x_parmlist, 300));
    ({ ptr r29_ = x_alloc((x_g_long = 300)); x_macframe = r29_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_macfram0 = x_macframe);
    ({ ptr r30_ = x_alloc((x_g_long = 512)); x_wordbuf = r30_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_wordlim = NEAR(x_wordbuf, 512));
    ({ ptr r31_ = x_alloc((x_g_long = 16384)); x_macspmin = r31_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_macsptop = NEAR(x_macspmin, 16384));
    ({ ptr r32_ = NEAR(x_alloc((x_g_long = 1024)), 8); x_sectbase = r32_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_g_ptr = x_sectbase);
    ({ i16 r34_ = 1008; ptr *l33_ = &x_g_ptr; *l33_ = NEAR(*l33_, r34_); });
    (x_secttop = x_g_ptr);
    ({ ptr r36_ = ({ ptr r35_ = x_alloc((x_g_long = 5971)); x_locnew = r35_; }); x_loctop = r36_; });
    (x_locbeg = x_locnew);
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    (x_g_long = 0);
    ((*(i32 *)A(x_locnew)) = x_g_long);
    (x_locnext = NEAR(x_locnew, 8));
    (x_locblk = x_locnew);
    (x_locfirst = x_locnext);
    ((*(i8 *)A(x_locnext)) = 126);
    ({ ptr r37_ = x_alloc((x_g_long = 295)); (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))) = r37_; });
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    x_initpas1();
    x_initpass();
    x_sectinit();
    x_sectrst();
    ((*(i8 *)A(x_locfirst)) = 126);
    (x_codeptr = x_codebuf);
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 90);
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_flag3266);
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_flag3268);
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_flag326a);
    for ((x_g_count = 0); (i16)(x_g_count != 12); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    ({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    ({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    ({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    for ((x_g_count = 0); (i16)(x_g_count != 40); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    ({ x_objcode(); (i16)0; });
    if ((i16)(x_objerror == 1)) {
        {
            goto L_diskerr;
        }
    }
    (x_codeptr = x_codebuf);
    for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 212); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    ({ x_objcode(); (i16)0; });
    if ((i16)(x_objerror == 1)) {
        {
            goto L_diskerr;
        }
    }
    (x_codeptr = x_codebuf);
    ({ i16 r39_ = 2; ptr *l38_ = &x_codeptr; *l38_ = NEAR(*l38_, r39_); });
    ({ x_objcode(); (i16)0; });
    if ((i16)(x_objerror == 1)) {
        {
            goto L_diskerr;
        }
    }
    (x_codeptr = x_codebuf);
    if ((i16)((i16)(x_ismodule) == 0)) {
        {
            ({ x_lsthelp(); (i16)0; });
        }
    }
    x_asmlines();
    ((*(i8 *)A(x_hdrbuf)) = 0);
    (x_hdrptr = x_hdrbuf);
    if ((i16)(x_objerror == 1)) {
        {
            goto L_diskerr;
        }
    }
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    if ((i16)((i16)(x_flag1611) != 0)) {
        {
            goto L_fatal;
        }
    }
    if ((i16)((i16)((i16)(x_kbstop) & 255) == 255)) {
        {
            goto L_done;
        }
    }
    if ((i16)((i16)(x_flag1616) != 0)) {
        {
            goto L_done;
        }
    }
    if ((i16)((i16)((i16)(x_modopen) != 0) && (i16)((i16)(x_modmore) == 0))) {
        {
            x_printf(AD(t_run_8), (const u16[]){0, 0});
            goto L_fatal;
        }
    }
    (x_g_count = 0);
    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 0)) {
        {
            ((*(i8 *)A(NEAR(AD(x_pakname), x_g_count))) = (*(i8 *)A(NEAR(AD(x_objfile), x_g_count))));
            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_pakname), x_g_count)))) != 46)) {
        {
            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ((*(i8 *)A(NEAR(AD(x_pakname), ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 112);
    ((*(i8 *)A(NEAR(AD(x_pakname), ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 97);
    ((*(i8 *)A(NEAR(AD(x_pakname), ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 107);
    ((*(i8 *)A(NEAR(AD(x_pakname), x_g_count))) = 0);
    if ((i16)((i16)((i16)(x_ismodule) != 0) && (i16)((i16)(x_modmore) == 0))) {
        {
            (x_quiet = 1);
            (x_lstmode = 1);
        }
    }
    if ((i16)((i16)((i16)((i16)(x_fromcmd) != 0) && (i16)((i16)(x_ismodule) != 0)) && (i16)((i16)(x_nolstopt) != 0))) {
        {
            (x_lstmode2 = 1);
            (x_lstmode = 1);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_loc), x_g_count))) = (*(i8 *)A(NEAR(AD(x_locctr), x_g_count))));
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_off), x_g_count))) = (*(i8 *)A(NEAR(AD(x_sectoff), x_g_count))));
        }
    }
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = x_flag3294);
    if ((i16)((i16)(x_objfmt) == 1)) {
        {
            ({ x_objflush(); (i16)0; });
            if ((i16)(x_objerror == 1)) {
                {
                    goto L_diskerr;
                }
            }
            ({ i32 r40_ = x_lseek(x_objfd, 0, 1); x_sectpos = r40_; });
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_nsect));
            for ((x_g_count = 0); (i16)(x_g_count != x_nsect); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    if ((i16)((i16)((i16)(x_flag32c6) != 0) || (i16)((i16)(x_autoeven) != 0))) {
                        {
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_off), 0)))) & 1)) {
                                {
                                    (x_g_long = 1);
                                    x_addval(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_loc), x_g_long, 10);
                                    (x_fcarry = 1);
                                    for ((x_g_index = 0); (i16)(x_g_index != 10); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_off), x_g_index)))));
                                            ({ i16 r42_ = 255; u16 *l41_ = &x_itemp; *l41_ = (u16)(*l41_ & 255); });
                                            ({ u16 r44_ = x_fcarry; u16 *l43_ = &x_itemp; *l43_ = (u16)(*l43_ + r44_); });
                                            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_off), x_g_index))) = (i8)(x_itemp));
                                            if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                {
                                                    (x_fcarry = 1);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_fcarry = 0);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    for ((x_g_index2 = 0); (i16)(x_g_index2 != 32); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_name), x_g_index2))));
                        }
                    }
                    for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_val), x_g_index2))));
                        }
                    }
                    for ((x_g_index2 = 0); (i16)(x_g_index2 != 2); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_seg), x_g_index2))));
                        }
                    }
                    (x_g_index3 = 0);
                    for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_off), x_g_index2))));
                            ({ i8 r46_ = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_off), x_g_index2))); i16 *l45_ = &x_g_index3; *l45_ = (i16)(*l45_ | (i16)(r46_)); });
                        }
                    }
                    if ((i16)(x_g_index3 != 0)) {
                        {
                            ({ i16 r48_ = 1; i8 *l47_ = &(*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_flags; *l47_ = (i8)((i16)((i16)(*l47_) | r48_)); });
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_flags);
                    ({ x_objcode(); (i16)0; });
                    if ((i16)(x_objerror == 1)) {
                        {
                            goto L_diskerr;
                        }
                    }
                    (x_codeptr = x_codebuf);
                }
            }
            (x_codeptr = x_codebuf);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 4);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ({ x_objcode(); (i16)0; });
            if ((i16)(x_objerror == 1)) {
                {
                    goto L_diskerr;
                }
            }
            (x_codeptr = x_codebuf);
            (x_p2end = x_p2beg);
            ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 5);
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                }
            }
            ({ x_objrec(); (i16)0; });
            (x_codeptr = x_codebuf);
        }
    }
    else {
        if ((i16)((i16)(x_objfmt) == 2)) {
            {
                x_objsym2();
            }
        }
    }
    if ((i16)((i16)(x_lstreloc) != 0)) {
        {
            (x_p5end = x_p5beg);
            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            (x_g_count = 0);
            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_lstfile), x_g_count)))) != 0)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_lstfile), x_g_count))));
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ({ x_objrec(); (i16)0; });
            (x_p5end = x_p5beg);
        }
    }
    if ((i16)((i16)(x_lstmode) == 1)) {
        {
            (x_lstflags = 0);
        }
    }
    else {
        {
            (x_lstflags = (i8)((i16)((i16)(x_lstfcond) & 254)));
        }
    }
    (x_kbmask = 1);
    (x_hdrptr = x_hdrbuf);
    (x_lstlines = (u16)(x_pagelen + 1));
    (x_pass = 2);
    (x_pageno = 1);
    ({ x_lsthead(); (i16)0; });
    (x_lstflags = (i8)((i16)((i16)(x_lstfcond) | 1)));
    (x_g_ptr = AD(x_lsttitle));
    while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
        {
            ({ i8 r50_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l49_ = &(*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l49_ = r50_; });
        }
    }
    (x_g_ptr = AD(x_lstrule));
    while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
        {
            ({ i8 r52_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l51_ = &(*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l51_ = r52_; });
        }
    }
    (x_g_ptr = AD(x_headsrc));
    while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
        {
            ({ i8 r54_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l53_ = &(*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l53_ = r54_; });
        }
    }
    (x_g_ptr = AD(x_srcname));
    while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
        {
            ({ i8 r56_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l55_ = &(*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l55_ = r56_; });
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    (x_g_ptr = AD(x_headobj));
    while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
        {
            ({ i8 r58_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l57_ = &(*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l57_ = r58_; });
        }
    }
    if ((i16)((i16)(x_ismodule) == 0)) {
        {
            (x_g_ptr = AD(x_objfile));
        }
    }
    else {
        {
            (x_g_ptr = AD(x_pakname));
        }
    }
    while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
        {
            ({ i8 r60_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l59_ = &(*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l59_ = r60_; });
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    if ((i16)((i16)(x_ismodule) != 0)) {
        {
            (x_g_ptr = AD(x_headmod));
            while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
                {
                    ({ i8 r62_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l61_ = &(*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l61_ = r62_; });
                }
            }
            (x_g_ptr = AD(x_modname));
            while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
                {
                    ({ i8 r64_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l63_ = &(*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l63_ = r64_; });
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
        }
    }
    if ((i16)((i16)(x_lstreloc) != 0)) {
        {
            ((*(i8 *)A(x_hdrptr)) = 0);
            if ((i16)((i16)(x_quiet) != 0)) {
                {
                    ({ i16 r66_ = 254; i8 *l65_ = &x_lstflags; *l65_ = (i8)((i16)((i16)(*l65_) & r66_)); });
                }
            }
            ({ x_lstline(x_hdrbuf); (i16)0; });
            (x_hdrptr = x_hdrbuf);
            ({ x_lstflush(); (i16)0; });
            ({ i32 r67_ = x_lseek(x_lstfd, 0, 1); x_lstpos = r67_; });
            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
            (x_g_long = x_lstpos);
            for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                    ({ i16 r69_ = 8; i32 *l68_ = &x_g_long; *l68_ = SHR_i32(*l68_, (u16)(r69_)); });
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 80); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_hdrptr)) = 0);
    if ((i16)((i16)(x_quiet) != 0)) {
        {
            ({ i16 r71_ = 254; i8 *l70_ = &x_lstflags; *l70_ = (i8)((i16)((i16)(*l70_) & r71_)); });
        }
    }
    ({ x_lstline(x_hdrbuf); (i16)0; });
    if ((i16)((i16)(x_lstmode) == 2)) {
        {
            (x_lstflags = x_lstfcond);
            (x_kbmask = 1);
        }
    }
    else {
        {
            (x_lstflags = 0);
            (x_kbmask = 1);
        }
    }
    x_initpas2();
    x_initpass();
    x_sectpas2();
    x_sectrst();
    (x_lstlines = (u16)((i16)((i16)(x_topmarg) + 15)));
    if ((i16)((i16)(x_lstreloc) != 0)) {
        {
            ({ u16 *v_ = &x_lstlines; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
        }
    }
    x_asmlines();
    ((*(i8 *)A(x_hdrbuf)) = 0);
    (x_hdrptr = x_hdrbuf);
    if ((i16)(x_objerror == 1)) {
        {
            goto L_diskerr;
        }
    }
    if ((i16)(x_memerr == 1)) {
        {
            goto L_nomem;
        }
    }
    if ((i16)((i16)(x_flag1611) != 0)) {
        {
            goto L_fatal;
        }
    }
    if ((i16)((i16)((i16)(x_kbstop) & 255) == 255)) {
        {
            goto L_done;
        }
    }
    if ((i16)((i16)(x_flag1616) != 0)) {
        {
            goto L_done;
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_loc), x_g_count))) = (*(i8 *)A(NEAR(AD(x_locctr), x_g_count))));
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_off), x_g_count))) = (*(i8 *)A(NEAR(AD(x_sectoff), x_g_count))));
        }
    }
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = x_flag3294);
    (x_relptr = x_relbeg);
    (x_extptr = x_extbeg);
    if ((i16)((i16)((i16)(x_flag32c6) != 0) || (i16)((i16)(x_autoeven) != 0))) {
        {
            for ((x_g_count = 0); (i16)(x_g_count != x_nsect); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_loc), 0)))) & 1)) {
                        {
                            (x_codeptr = x_codebuf);
                            (x_p1end = x_p1beg);
                            (x_p2end = x_p2beg);
                            ((*(i8 *)A(({ ptr *v_ = &x_p1end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 4);
                            ((*(i8 *)A(({ ptr *v_ = &x_p1end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_count));
                            ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 5);
                            for ((x_g_index = 0); (i16)(x_g_index != 2); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_locseg), x_g_index))));
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != 10); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_loc), x_g_index))));
                                }
                            }
                            (x_g_long = 1);
                            x_addval(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_loc), x_g_long, 10);
                            (x_fcarry = 1);
                            for ((x_g_index = 0); (i16)(x_g_index != 10); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_off), x_g_index)))));
                                    ({ i16 r73_ = 255; u16 *l72_ = &x_itemp; *l72_ = (u16)(*l72_ & 255); });
                                    ({ u16 r75_ = x_fcarry; u16 *l74_ = &x_itemp; *l74_ = (u16)(*l74_ + r75_); });
                                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_off), x_g_index))) = (i8)(x_itemp));
                                    if ((i16)((u16)(x_itemp & 256) == 256)) {
                                        {
                                            (x_fcarry = 1);
                                        }
                                    }
                                    else {
                                        {
                                            (x_fcarry = 0);
                                        }
                                    }
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                            ({ x_objrec(); (i16)0; });
                        }
                    }
                }
            }
        }
    }
    if ((i16)((i16)(x_objfmt) == 1)) {
        {
            if ((i16)((i16)(x_hasentry) == 1)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_objptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 6);
                    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_objptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_entseg), x_g_count))));
                        }
                    }
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_objptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_entval), x_g_count))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_objptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_enttype);
                    if ((i16)((i16)(x_enttype) == 2)) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_objptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_entsect);
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)(x_xrefon) != 0))) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_objptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 15);
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_objptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 126);
            ({ x_objflush(); (i16)0; });
            if ((i16)(x_objerror == 1)) {
                {
                    goto L_diskerr;
                }
            }
            (x_codeptr = x_codebuf);
            ({ i32 r76_ = x_lseek(x_objfd, 0, 1); x_extpos = r76_; });
            ({ i16 r78_ = x_cnt1622; i16 *l77_ = &x_nexts; *l77_ = (i16)(*l77_ + r78_); });
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_nexts));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(SHR_i16(x_nexts, (u16)(8))));
            ({ x_objcode(); (i16)0; });
            if ((i16)(x_objerror == 1)) {
                {
                    goto L_diskerr;
                }
            }
            (x_codeptr = x_codebuf);
            for ((l_bucket = 0); (i16)(l_bucket != 64); ({ i16 *v_ = &l_bucket; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_nblk = (*(struct S_bucket *)A(NEAR(x_hashtab, (l_bucket) * 152))).m_nblk);
                    (l_left = 0);
                    (x_blkidx = (-1));
                    while ((i16)((i16)(l_left == 0) && (i16)(x_blkidx != x_nblk))) {
                        {
                            ({ i16 *v_ = &x_blkidx; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            (l_sp = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, (l_bucket) * 152))).m_blk), (x_blkidx) * 4))));
                            if ((i16)(x_blkidx == x_nblk)) {
                                {
                                    (l_left = (*(struct S_bucket *)A(NEAR(x_hashtab, (l_bucket) * 152))).m_last);
                                }
                            }
                            else {
                                {
                                    (l_left = 5);
                                }
                            }
                            do {
                                {
                                    if ((i16)((i16)((*(struct S_sym *)A(l_sp)).m_f2d) & 16)) {
                                        {
                                            for ((x_g_index2 = 0); (i16)(x_g_index2 != 59); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(l_sp)).m_name), x_g_index2))));
                                                }
                                            }
                                            ({ x_objcode(); (i16)0; });
                                            if ((i16)(x_objerror == 1)) {
                                                {
                                                    goto L_diskerr;
                                                }
                                            }
                                            (x_codeptr = x_codebuf);
                                        }
                                    }
                                    ({ ptr *v_ = &l_sp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 59); o_; });
                                }
                            } while ((i16)(({ i16 r80_ = 1; i16 *l79_ = &l_left; *l79_ = (i16)(*l79_ - r80_); }) != 0));
                        }
                    }
                }
            }
            ({ x_objflush(); (i16)0; });
            if ((i16)(x_objerror == 1)) {
                {
                    goto L_diskerr;
                }
            }
            (x_codeptr = x_codebuf);
        }
    }
    x_symlist();
    if ((i16)((i16)((i16)(x_kbstop) & 255) == 255)) {
        {
            goto L_done;
        }
    }
    if ((i16)((i16)(x_objfmt) == 1)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 127);
            ({ x_objcode(); (i16)0; });
            ({ x_objflush(); (i16)0; });
            ({ i32 r81_ = x_lseek(x_objfd, 0, 1); x_endpos = r81_; });
            if ((i16)(x_objerror == 1)) {
                {
                    goto L_diskerr;
                }
            }
            (x_codeptr = x_codebuf);
            x_lseek(x_objfd, (i32)(x_hdrpos + 4), 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_extpos));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(SHR_i32(x_extpos, (u16)(8))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(SHR_i32(x_extpos, (u16)(16))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(SHR_i32(x_extpos, (u16)(24))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_sectpos));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(SHR_i32(x_sectpos, (u16)(8))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(SHR_i32(x_sectpos, (u16)(16))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(SHR_i32(x_sectpos, (u16)(24))));
            if ((i16)((i16)(x_symsout) != 0)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_sympos));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(SHR_i32(x_sympos, (u16)(8))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(SHR_i32(x_sympos, (u16)(16))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(SHR_i32(x_sympos, (u16)(24))));
                }
            }
            else {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_flag3267);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_recsize);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_fillchar);
            for ((x_g_count = 0); (i16)(x_g_count != 40); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_linkopts), x_g_count))));
                }
            }
            (x_g_index = (i16)(((i32)LOW(x_codeptr) - (i32)LOW(x_codebuf)) / 1));
            ({ i16 r82_ = (i16)x_write(x_objfd, x_codebuf, (u16)(x_g_index)); x_g_count = r82_; });
            if ((i16)(x_g_count != x_g_index)) {
                {
                    goto L_diskerr;
                }
            }
            x_lseek(x_objfd, (i32)(x_hdrpos + 315), 0);
            ((*(i8 *)A(NEAR(x_codebuf, 0))) = (i8)((i16)(x_extnext & 255)));
            ((*(i8 *)A(NEAR(x_codebuf, 1))) = (i8)(SHR_i16(x_extnext, (u16)(8))));
            ({ i16 r83_ = (i16)x_write(x_objfd, x_codebuf, 2); x_g_count = r83_; });
            if ((i16)(x_g_count != 2)) {
                {
                    goto L_diskerr;
                }
            }
            (x_xrefoff = 1);
            (x_keepf30 = 1);
            for ((x_g_count = 0); (i16)(x_g_count != x_extnext); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i16 r84_ = (i16)x_read(x_objfd, x_codebuf, 59); x_g_index = r84_; });
                    if ((i16)(x_g_index != 59)) {
                        {
                            goto L_diskerr;
                        }
                    }
                    (x_g_ptr = x_codebuf);
                    for ((x_g_index = 0); (i16)(x_g_index != 59); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r85_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (*(i8 *)A(NEAR(AD(x_value), x_g_index))) = r85_; });
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_index))) = 0);
                    ((*(i8 *)A(NEAR(AD(x_isext), x_opnum))) = 0);
                    ({ i16 r86_ = x_lookup(AD(x_value)); x_g_index = r86_; });
                    x_lseek(x_objfd, (-59), 1);
                    ({ i16 r87_ = (i16)x_write(x_objfd, x_cursym, 59); x_g_index = r87_; });
                    if ((i16)(x_g_index != 59)) {
                        {
                            goto L_diskerr;
                        }
                    }
                }
            }
        }
    }
    else {
        if ((i16)((i16)(x_objfmt) == 2)) {
            {
                x_objend2();
                (x_g_index = (i16)(((i32)LOW(x_objptr) - (i32)LOW(x_objbuf)) / 1));
                ({ i16 r88_ = (i16)x_write(x_objfd, x_objbuf, (u16)(x_g_index)); x_g_count = r88_; });
                if ((i16)(x_g_count != x_g_index)) {
                    {
                        goto L_diskerr;
                    }
                }
            }
        }
    }
    (x_lstmode = 2);
    ({ i16 r90_ = 1; i8 *l89_ = &x_lstflags; *l89_ = (i8)((i16)((i16)(*l89_) | r90_)); });
    if ((i16)((i16)(x_lstopnd) == 1)) {
        {
            ({ i16 r92_ = 4; i8 *l91_ = &x_lstflags; *l91_ = (i8)((i16)((i16)(*l91_) | r92_)); });
        }
    }
    if ((i16)((i16)(x_lstfcond) & 2)) {
        {
            ({ i16 r94_ = 2; i8 *l93_ = &x_lstflags; *l93_ = (i8)((i16)((i16)(*l93_) | r94_)); });
        }
    }
    if ((i16)((i16)(x_quiet) != 0)) {
        {
            ({ i16 r96_ = 254; i8 *l95_ = &x_lstflags; *l95_ = (i8)((i16)((i16)(*l95_) & r96_)); });
        }
    }
    (x_hdrptr = x_hdrbuf);
    if ((i16)(x_lstlines >= x_pagelen)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 12);
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            ({ u16 *v_ = &x_pageno; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
        }
    }
    (x_g_ptr = AD(x_sumlines));
    while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
        {
            ({ i8 r98_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l97_ = &(*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l97_ = r98_; });
        }
    }
    x_sprintf(x_hdrptr, AD(t_run_9), (const u16[]){(u16)((u32)(x_lineno)), 0, 0});
    while ((i16)((i16)((*(i8 *)A(x_hdrptr))) != 0)) {
        {
            ({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    (x_g_ptr = AD(x_sumerrs));
    while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
        {
            ({ i8 r100_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l99_ = &(*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l99_ = r100_; });
        }
    }
    x_sprintf(x_hdrptr, AD(t_run_10), (const u16[]){(u16)((u32)(x_nerrors)), 0, 0});
    while ((i16)((i16)((*(i8 *)A(x_hdrptr))) != 0)) {
        {
            ({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 3); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
        }
    }
    ((*(i8 *)A(x_hdrptr)) = 0);
    ({ x_lstline(x_hdrbuf); (i16)0; });
    if ((i16)((i16)(x_ismodule) != 0)) {
        {
            (x_hdrptr = x_hdrbuf);
            ({ i16 r102_ = x_nerrors; i16 *l101_ = &x_modnerr; *l101_ = (i16)(*l101_ + r102_); });
            x_sprintf(x_hdrptr, AD(t_run_11), (const u16[]){(u16)((u32)(x_modnerr)), 0, 0});
            while ((i16)((i16)((*(i8 *)A(x_hdrptr))) != 0)) {
                {
                    ({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 3); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                }
            }
            ((*(i8 *)A(x_hdrptr)) = 0);
            ({ x_lstline(x_hdrbuf); (i16)0; });
        }
    }
    (x_hdrptr = x_hdrbuf);
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 12);
    if ((i16)((i16)(x_lstflags) & 6)) {
        {
            if ((i16)((u16)(x_pageno & 1) == 0)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 12);
                }
            }
        }
    }
    ((*(i8 *)A(x_hdrptr)) = 0);
    ({ x_lstline(x_hdrbuf); (i16)0; });
    if ((i16)((i16)(x_lstopnd) == 1)) {
        {
            if ((i16)(x_lstptr != x_lstbuf)) {
                {
                    (i16)x_write(x_lstfd, x_lstbuf, (u16)((i16)(((i32)LOW(x_lstptr) - (i32)LOW(x_lstbuf)) / 1)));
                }
            }
        }
    }
    if (0) {
        {
            ({ ptr r103_ = (ptr)x_fopen(AD(t_run_12), AD(t_run_13)); x_memfp = r103_; });
            if ((i16)(x_memfp == 0)) {
                {
                    x_printf(AD(t_run_14), (const u16[]){0, 0});
                }
            }
            else {
                {
                    for ((x_g_count = 0); (i16)(x_g_count != 64); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            x_fprintf(x_memfp, AD(t_run_15), (const u16[]){(u16)((u32)(x_g_count)), (u16)((u32)((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_nblk)), (u16)((u32)((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_last)), 0, 0});
                        }
                    }
                    x_fclose(x_memfp);
                }
            }
        }
    }
    goto L_done;
    L_nomem:;
    x_printf(AD(t_run_16), (const u16[]){0, 0});
    goto L_fatal;
    L_diskerr:;
    x_printf(AD(t_run_17), (const u16[]){0, 0});
    goto L_fatal;
    L_done:;
    ({ x_setlong(); (i16)0; });
    if ((i16)((i16)((i16)(x_modmore) != 0) && (i16)((i16)(x_ismodule) != 0))) {
        {
            if ((i16)((i16)(x_hostvms) == 0)) {
                {
                    x_lseek(x_srcfd, x_modnext, 0);
                }
            }
            else {
                {
                    x_fseek(x_srcfp, x_modnext, 0);
                }
            }
            (x_modsize = (i32)(x_endpos - x_hdrpos));
            x_lseek(x_objfd, x_hdrpos, 0);
            ((*(i8 *)A(x_codebuf)) = 92);
            ({ i16 r104_ = (i16)x_write(x_objfd, x_codebuf, 1); x_g_count = r104_; });
            if ((i16)(x_g_count != 1)) {
                {
                    goto L_diskerr;
                }
            }
            x_lseek(x_objfd, (i32)(x_hdrpos + 63), 0);
            ((*(i8 *)A(NEAR(x_codebuf, 0))) = (i8)(x_endpos));
            ((*(i8 *)A(NEAR(x_codebuf, 1))) = (i8)(SHR_i32(x_endpos, (u16)(8))));
            ((*(i8 *)A(NEAR(x_codebuf, 2))) = (i8)(SHR_i32(x_endpos, (u16)(16))));
            ((*(i8 *)A(NEAR(x_codebuf, 3))) = (i8)(SHR_i32(x_endpos, (u16)(24))));
            ((*(i8 *)A(NEAR(x_codebuf, 4))) = (i8)(x_modsize));
            ((*(i8 *)A(NEAR(x_codebuf, 5))) = (i8)(SHR_i32(x_modsize, (u16)(8))));
            ((*(i8 *)A(NEAR(x_codebuf, 6))) = (i8)(SHR_i32(x_modsize, (u16)(16))));
            ((*(i8 *)A(NEAR(x_codebuf, 7))) = (i8)(SHR_i32(x_modsize, (u16)(24))));
            for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(NEAR(x_codebuf, 8), x_g_count))) = (*(i8 *)A(NEAR(AD(x_modname), x_g_count))));
                }
            }
            ({ i16 r105_ = (i16)x_write(x_objfd, x_codebuf, 40); x_g_count = r105_; });
            if ((i16)(x_g_count != 40)) {
                {
                    goto L_diskerr;
                }
            }
            (x_hdrpos = x_endpos);
            x_lseek(x_objfd, x_endpos, 0);
            for ((x_g_count = 0); (i16)(x_g_count != x_nblocks); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    x_free((*(ptr *)A(NEAR(AD(x_blocks), (x_g_count) * 4))));
                }
            }
            goto L_nextmod;
        }
    }
    x_close(x_lstfd);
    x_close(x_objfd);
    if ((i16)((i16)(x_ismodule) != 0)) {
        {
            ({ i16 r106_ = x_copyfile(AD(x_objfile), AD(x_pakname)); x_g_count = r106_; });
            if ((i16)(x_g_count != 0)) {
                {
                    goto L_diskerr;
                }
            }
        }
    }
    return 0;
    L_fatal:;
    (x_nerrors = 1);
    ({ x_setlong(); (i16)0; });
    return 0;
}

i16 x_initpas1(void)
{
    (x_pass = 1);
    for ((x_g_count = 0); (i16)(x_g_count != 64); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i16 r107_ = ((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_last = 0); (*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_last2 = r107_; });
            ((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_nblk = (-1));
        }
    }
    (x_g_ptr = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))));
    for ((x_g_count = 0); (i16)(x_g_count != 59); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
        }
    }
    ((*(i8 *)A(NEAR(AD(x_value), 0))) = 36);
    for ((x_g_count = 0); (i16)(x_g_count != 59); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
        }
    }
    ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_nblk; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_last; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_last2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_next = NEAR((*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))), 59));
    ({ ptr r108_ = (x_locnew = x_locbeg); x_loctop = r108_; });
    (x_locend = NEAR(x_locnew, 5908));
    (x_locnext = NEAR(x_locnew, 8));
    ((*(i8 *)A(x_locnext)) = 126);
    ((*(i8 *)A(NEAR(x_locnext, 1))) = 0);
    ((*(i8 *)A(NEAR(x_locnext, 2))) = 0);
    ({ i16 r110_ = 59; ptr *l109_ = &x_locnext; *l109_ = NEAR(*l109_, r110_); });
    (x_locblk = x_locnew);
    (x_locfirst = x_locnext);
    (x_objptr = x_objbuf);
    (x_extnext = 0);
    for ((x_g_count = 0); (i16)(x_g_count != 27); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(ptr *)A(NEAR(AD(x_mactab), (x_g_count) * 4))) = 0);
            ((*(ptr *)A(NEAR(AD(x_mactab2), (x_g_count) * 4))) = 0);
        }
    }
    (x_macfull = 0);
    (x_hasentry = 0);
    ({ x_getdate(); (i16)0; });
    ({ x_kbclear(); (i16)0; });
    for ((x_g_count = 0); (i16)(x_g_count != 40); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_linkopts), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 7); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_symbit8), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symb10), x_g_count))) = 0);
        }
    }
    (x_pageno = 1);
    return 0;
}

i16 x_initpass(void)
{
    (x_g_ptr = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))));
    ((*(i8 *)A(NEAR(x_g_ptr, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 45)))) | 1)));
    for ((x_g_count = 0); (i16)(x_g_count != 31); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_condstk), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_locctr), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_entval), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_locseg), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_entseg), x_g_count))) = 0);
        }
    }
    (x_flag32c6 = 0);
    (x_autoeven = 0);
    (x_enttype = 1);
    (x_entsect = 0);
    (x_cursect = 0);
    (x_secttype = 0);
    (x_sectflag = 0);
    (x_srceof = 0);
    ((*(i8 *)A(x_srcbuf)) = 26);
    (x_srcptr = x_srcbuf);
    (x_relptr = x_relbeg);
    (x_extptr = x_extbeg);
    (x_macsp = x_macsptop);
    (x_sectsp = x_secttop);
    ((*(u16 *)A(x_sectsp)) = (u16)(x_cursect));
    ({ ptr *v_ = &x_sectsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -2); o_; });
    (x_g_ptr = x_macframe);
    ((*(i32 *)A(x_g_ptr)) = 0);
    ({ i16 r112_ = 8; ptr *l111_ = &x_g_ptr; *l111_ = NEAR(*l111_, r112_); });
    ((*(i32 *)A(x_g_ptr)) = 0);
    ({ i16 r114_ = 8; ptr *l113_ = &x_g_ptr; *l113_ = NEAR(*l113_, r114_); });
    ((*(i32 *)A(x_g_ptr)) = 0);
    ({ i16 r116_ = 8; ptr *l115_ = &x_g_ptr; *l115_ = NEAR(*l115_, r116_); });
    ((*(i32 *)A(x_g_ptr)) = 0);
    ({ i16 r118_ = 8; ptr *l117_ = &x_g_ptr; *l117_ = NEAR(*l117_, r118_); });
    ((*(i32 *)A(x_g_ptr)) = 0);
    ({ i16 r120_ = 8; ptr *l119_ = &x_g_ptr; *l119_ = NEAR(*l119_, r120_); });
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(x_g_ptr)) = 10);
    (x_mactext = 0);
    (x_textptr = NEAR(x_textblk, 8));
    (x_iflevel = 0);
    (x_elslevel = 0);
    (x_condflag = 0);
    (x_incomm = 0);
    (x_commend = 0);
    (x_signok = 0);
    (x_defradix = 0);
    (x_radix = 0);
    (x_flag3290 = 0);
    (x_lineno = 0);
    (x_nerrors = 0);
    (x_absmode = 0);
    (x_incflag = 0);
    (x_macfirst = 0);
    (x_macdef = 0);
    (x_macexp = 0);
    (x_maccount = 0);
    (x_flag329e = 0);
    (x_lsterror = 0);
    (x_eofflag = 0);
    (x_modmore = 0);
    (x_condlst = 1);
    (x_asclst = 1);
    (x_symcount = 1);
    (x_lstmac = 1);
    (x_lstlines = 0);
    (x_formfeed = 0);
    (x_delim1 = 0);
    (x_delim2 = 0);
    (x_delimset = 0);
    (x_haslocal = 0);
    (x_locok = 0);
    ((*(i8 *)A(NEAR(AD(x_title), 0))) = 10);
    ((*(i8 *)A(NEAR(AD(x_subttl), 0))) = 10);
    (x_g_ptr = AD(x_relmark));
    for ((x_g_count = 0); (i16)(x_g_count != 255); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    return 0;
}

i16 x_initpas2(void)
{
    if ((i16)((i16)(x_hostvms) == 0)) {
        {
            if ((i16)((i16)((i16)(x_modmore) != 0) && (i16)((i16)(x_ismodule) != 0))) {
                {
                    ({ i32 r121_ = x_lseek(x_srcfd, x_modbeg, 0); x_g_long = r121_; });
                    while ((i16)(x_g_long != 0)) {
                        {
                            (i16)x_read(x_srcfd, AD(x_g_char), 1);
                            if ((i16)((i16)(x_g_char) == 10)) {
                                {
                                    if ((i16)((i16)(x_hostdos) == 0)) {
                                        {
                                            x_lseek(x_srcfd, (-1), 1);
                                            goto L_tables;
                                        }
                                    }
                                    x_lseek(x_srcfd, (-2), 1);
                                    goto L_tables;
                                }
                            }
                            ({ i32 r122_ = x_lseek(x_srcfd, (-2), 1); x_g_long = r122_; });
                        }
                    }
                }
            }
            else {
                if ((i16)((i16)((i16)(x_modmore) == 0) && (i16)((i16)(x_ismodule) != 0))) {
                    {
                        x_lseek(x_srcfd, x_modnext, 0);
                    }
                }
                else {
                    {
                        x_lseek(x_srcfd, 0, 0);
                    }
                }
            }
        }
    }
    else {
        {
            if ((i16)((i16)((i16)(x_modmore) != 0) && (i16)((i16)(x_ismodule) != 0))) {
                {
                    (x_g_count = 150);
                    x_fseek(x_srcfp, x_modbeg, 0);
                    while ((i16)(x_g_count != 0)) {
                        {
                            x_fread(AD(x_g_char), 1, 1, x_srcfp);
                            if ((i16)((i16)(x_g_char) == 10)) {
                                {
                                    x_fseek(x_srcfp, (-1), 1);
                                    goto L_tables;
                                }
                            }
                            x_fseek(x_srcfp, (-2), 1);
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                        }
                    }
                }
            }
            else {
                if ((i16)((i16)((i16)(x_modmore) == 0) && (i16)((i16)(x_ismodule) != 0))) {
                    {
                        x_fseek(x_srcfp, x_modnext, 0);
                    }
                }
                else {
                    {
                        x_fseek(x_srcfp, 0, 0);
                    }
                }
            }
        }
    }
    L_tables:;
    for ((x_g_count = 0); (i16)(x_g_count != 64); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i16 r123_ = ((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_last2 = 0); (*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_nblk2 = r123_; });
            ((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_next = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, (x_g_count) * 152))).m_blk), 0))));
        }
    }
    ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_last2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_next = NEAR((*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))), 59));
    ({ ptr r124_ = (x_locnew = x_locbeg); x_loctop = r124_; });
    (x_locend = NEAR(x_locnew, 5908));
    (x_locnext = NEAR(x_locnew, 8));
    (x_itemp = (u16)((*(i8 *)A(NEAR(x_locnext, 1)))));
    ({ i16 r126_ = 255; u16 *l125_ = &x_itemp; *l125_ = (u16)(*l125_ & 255); });
    (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_locnext, 2)))));
    ({ i16 r128_ = 255; u16 *l127_ = &x_itemp2; *l127_ = (u16)(*l127_ & 255); });
    ({ i16 r130_ = 8; u16 *l129_ = &x_itemp2; *l129_ = SHL_u16(*l129_, (u16)(r130_)); });
    ({ u16 r132_ = x_itemp2; u16 *l131_ = &x_itemp; *l131_ = (u16)(*l131_ | r132_); });
    ({ u16 *v_ = &x_itemp; u16 o_ = (*v_); (*v_) = (u16)((*v_) - 1); o_; });
    ((*(i8 *)A(NEAR(x_locnext, 1))) = (i8)(x_itemp));
    ((*(i8 *)A(NEAR(x_locnext, 2))) = (i8)(SHR_u16(x_itemp, (u16)(8))));
    ({ i16 r134_ = 59; ptr *l133_ = &x_locnext; *l133_ = NEAR(*l133_, r134_); });
    (x_locblk = x_locnew);
    (x_locfirst = x_locnext);
    (x_nexts = 0);
    (x_xrefcols = (i8)((u16)((u16)(x_lstwidth - (u16)((i16)((i16)((i16)((i16)(x_flag3268) + 32) + (i16)(x_flag326a)) + 15))) / 7)));
    return 0;
}

void setup_run(void)
{
    memcpy(&x_headsrc, &first_headsrc, sizeof first_headsrc);
    memcpy(&x_headobj, &first_headobj, sizeof first_headobj);
    memcpy(&x_headmod, &first_headmod, sizeof first_headmod);
    memcpy(&x_sumlines, &first_sumlines, sizeof first_sumlines);
    memcpy(&x_sumerrs, &first_sumerrs, sizeof first_sumerrs);
}
