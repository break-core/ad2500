// Made by port/translate.py from src/m68k/line.c
// Changes belong in that file

#include "lattice.h"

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
DATA i8 t_line_1[] = {83, 121, 109, 98, 111, 108, 32, 84, 97, 98, 108, 101, 32, 66, 117, 102, 102, 101, 114, 32, 83, 101, 99, 116, 105, 111, 110, 32, 79, 118, 101, 114, 102, 108, 111, 119, 10, 10, 0};
DATA i8 t_line_2[] = {76, 65, 66, 69, 76, 32, 87, 65, 83, 32, 78, 79, 84, 32, 68, 69, 70, 73, 78, 69, 68, 32, 79, 78, 32, 80, 65, 83, 83, 32, 49, 46, 32, 40, 77, 73, 71, 72, 84, 32, 67, 65, 85, 83, 69, 32, 79, 84, 72, 69, 82, 32, 69, 82, 82, 79, 82, 83, 41, 0};

i16 x_asmlines(void)
{
    L_next:;
    if ((i16)((i16)(x_flag1611) != 0)) {
        {
            goto L_done;
        }
    }
    if ((i16)((i16)(x_pass) == 1)) {
        {
            (x_fcarry = 0);
            (x_itemp = (u16)((i16)(((i32)LOW(x_codeptr) - (i32)LOW(x_codebuf)) / 1)));
            if ((i16)(x_itemp != 0)) {
                {
                    (x_flag3294 = 1);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count)))));
                            (x_itemp2 = (u16)((u16)((u16)(x_itemp & 255) + (u16)(x_itemp2 & 255)) + x_fcarry));
                            ((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count))) = (i8)(x_itemp2));
                            if ((i16)((u16)(x_itemp2 & 256) == 256)) {
                                {
                                    (x_fcarry = 1);
                                }
                            }
                            else {
                                {
                                    (x_fcarry = 0);
                                }
                            }
                            (x_itemp = 0);
                        }
                    }
                }
            }
        }
    }
    else {
        {
            ({ x_objrec(); (i16)0; });
            if ((i16)(x_objerror == 1)) {
                {
                    goto L_done;
                }
            }
            if ((i16)((i16)(x_lstreloc) != 0)) {
                {
                    (x_g_ptr = AD(x_relmark));
                    for ((x_g_count = 0); (i16)(x_g_count != 255); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                        }
                    }
                }
            }
        }
    }
    (x_codeptr = x_codebuf);
    (x_relptr = x_relbeg);
    (x_extptr = x_extbeg);
    (x_p1end = x_p1beg);
    (x_p5end = x_p5beg);
    ({ i8 r1_ = (x_lineerr = 0); x_nolist = r1_; });
    if ((i16)((i16)(x_macexp) == 1)) {
        {
            x_macread();
            if ((i16)(x_objerror == 1)) {
                {
                    goto L_done;
                }
            }
        }
    }
    else {
        {
            ({ x_getsrc(); (i16)0; });
            if ((i16)((i16)(x_srceof) == 1)) {
                {
                    goto L_done;
                }
            }
        }
    }
    if ((i16)(x_objerror == 1)) {
        {
            goto L_done;
        }
    }
    (x_lineptr = x_srcline);
    ({ u16 *v_ = &x_lineno; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
    (x_hdrptr = x_hdrbuf);
    if ((i16)((i16)(x_commend) == 1)) {
        {
            ({ i8 r2_ = (x_incomm = 0); x_commend = r2_; });
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 7); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_isext), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symflag), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_oplow), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_ophigh), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_opupper), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symb2d), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symb32), x_g_count))) = 0);
        }
    }
    ({ i8 r26_ = ({ i8 r25_ = ({ i8 r24_ = ({ i8 r23_ = ({ i8 r22_ = ({ i8 r21_ = ({ i8 r20_ = ({ i8 r19_ = ({ i8 r18_ = ({ i8 r17_ = ({ i8 r16_ = ({ i8 r15_ = ({ i8 r14_ = ({ i8 r13_ = ({ i8 r12_ = ({ i8 r11_ = ({ i8 r10_ = ({ i8 r9_ = ({ i8 r8_ = ({ i8 r7_ = ({ i8 r6_ = ({ i8 r5_ = ({ i8 r4_ = ({ i8 r3_ = (x_nocode = 0); x_noaddr = r3_; }); x_flag327a = r4_; }); x_bytefmt = r5_; }); x_wordfmt = r6_; }); x_noopnd = r7_; }); x_formfeed = r8_; }); x_tryhex = r9_; }); x_flag327f = r10_; }); x_showequ = r11_; }); x_condline = r12_; }); x_flag3282 = r13_; }); x_signok = r14_; }); x_flag3293 = r15_; }); x_haslabel = r16_; }); x_xrefoff = r17_; }); x_flag32ab = r18_; }); x_opstart = r19_; }); x_flag32b5 = r20_; }); x_flag32b6 = r21_; }); x_namflag = r22_; }); x_flag32c8 = r23_; }); x_macline = r24_; }); x_flag32cd = r25_; }); (*(i8 *)A(NEAR(AD(x_label), 0))) = r26_; });
    (x_opnum = 1);
    (x_linebeg = x_lineptr);
    x_lineinit();
    ({ x_lsthead(); (i16)0; });
    if ((i16)((i16)((i16)(x_kbstop) & 255) == 255)) {
        {
            goto L_done;
        }
    }
    if ((i16)((i16)(x_macdef) == 1)) {
        {
            x_macstore();
            goto L_lineend;
        }
    }
    (x_g_ptr2 = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))));
    (x_g_ptr = NEAR(x_g_ptr2, 32));
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locctr), x_g_count))));
        }
    }
    (x_g_ptr = NEAR(x_g_ptr2, 42));
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locseg), x_g_count))));
            ((*(i8 *)A(NEAR(AD(x_valseg), x_g_count))) = (*(i8 *)A(NEAR(AD(x_locseg), x_g_count))));
        }
    }
    ((*(i8 *)A(NEAR(x_g_ptr2, 44))) = (i8)(x_cursect));
    if ((i16)((i16)(x_incomm) == 1)) {
        {
            while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                {
                    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == (i16)(x_commch))) {
                        {
                            (x_commend = 1);
                            goto L_comment;
                        }
                    }
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            goto L_comment;
        }
    }
    (x_g_ptr = AD(x_value));
    (x_g_count = 0);
    (x_g_index2 = (i16)((*(i8 *)A(x_lineptr))));
    switch (x_g_index2) {
        {
            case 46:;
            goto L_operatn;
            case 32:;
            case 9:;
            break;
            default:;
            goto L_column1;
        }
    }
    x_skipws();
    (x_g_count = 33);
    L_nextch:;
    (x_g_index2 = (i16)((*(i8 *)A(x_lineptr))));
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    switch (x_g_index2) {
        {
            case 32:;
            case 9:;
            case 42:;
            case 59:;
            case 10:;
            (x_lineptr = x_linebeg);
            goto L_operatn;
            case 58:;
            x_addsym();
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_done;
                }
            }
            else {
                {
                    goto L_operatn;
                }
            }
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_index2));
    if ((i16)(({ i16 r28_ = 1; i16 *l27_ = &x_g_count; *l27_ = (i16)(*l27_ - r28_); }) != 0)) {
        {
            goto L_nextch;
        }
    }
    else {
        {
            (x_g_index = 0);
            while ((i16)(x_g_index != 1)) {
                {
                    (x_g_char = (*(i8 *)A(x_lineptr)));
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    if ((i16)((i16)((i16)((i16)((i16)(x_g_char) == 9) || (i16)((i16)(x_g_char) == 10)) || (i16)((i16)(x_g_char) == 59)) || (i16)((i16)(x_g_char) == 32))) {
                        {
                            (x_g_index = 1);
                        }
                    }
                }
            }
            ({ i16 r30_ = 2; ptr *l29_ = &x_lineptr; *l29_ = NEAR(*l29_, -(r30_)); });
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 58)) {
                {
                    (x_lineptr = x_linebeg);
                    goto L_operatn;
                }
            }
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_addsym();
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_done;
                }
            }
            else {
                {
                    goto L_operatn;
                }
            }
        }
    }
    L_column1:;
    (x_g_ptr = AD(x_value));
    (x_g_char = (*(i8 *)A(x_lineptr)));
    if ((i16)((i16)(x_g_char) == 10)) {
        {
            (x_noaddr = 1);
            goto L_lineend;
        }
    }
    if ((i16)((i16)(x_g_char) == 42)) {
        {
            goto L_comment;
        }
    }
    if ((i16)((i16)(x_g_char) == 59)) {
        {
            goto L_comment;
        }
    }
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    goto L_labchar;
    L_comment:;
    (x_noaddr = 1);
    (x_lineptr = x_linebeg);
    goto L_listing;
    L_labchar:;
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    if ((i16)(x_g_count == 33)) {
        {
            (x_g_index = 0);
            while ((i16)(x_g_index != 1)) {
                {
                    (x_g_char = (*(i8 *)A(x_lineptr)));
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    if ((i16)((i16)(x_g_char) == 58)) {
                        {
                            x_addsym();
                            if ((i16)(x_memerr == 1)) {
                                {
                                    goto L_done;
                                }
                            }
                            goto L_operatn;
                        }
                    }
                    if ((i16)((i16)((i16)((i16)((i16)(x_g_char) == 9) || (i16)((i16)(x_g_char) == 10)) || (i16)((i16)(x_g_char) == 59)) || (i16)((i16)(x_g_char) == 32))) {
                        {
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                            x_addsym();
                            if ((i16)(x_memerr == 1)) {
                                {
                                    goto L_done;
                                }
                            }
                            goto L_operatn;
                        }
                    }
                }
            }
        }
    }
    (x_g_char = (*(i8 *)A(x_lineptr)));
    if ((i16)((i16)((i16)((i16)(x_g_char) == 32) || (i16)((i16)(x_g_char) == 9)) || (i16)((i16)(x_g_char) == 10))) {
        {
            x_addsym();
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_done;
                }
            }
            goto L_operatn;
        }
    }
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    if ((i16)((i16)(x_g_char) != 58)) {
        {
            goto L_labchar;
        }
    }
    x_addsym();
    if ((i16)(x_memerr == 1)) {
        {
            goto L_done;
        }
    }
    L_operatn:;
    (x_g_ptr = AD(x_value));
    x_skipws();
    (x_g_char = (*(i8 *)A(x_lineptr)));
    if ((i16)((i16)(x_g_char) == 10)) {
        {
            goto L_labonly;
        }
    }
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    if ((i16)((i16)(x_g_char) == 42)) {
        {
            goto L_remark;
        }
    }
    if ((i16)((i16)(x_g_char) == 59)) {
        {
            L_remark:;
            (x_noaddr = 1);
            L_labonly:;
            (x_g_char = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1)));
            if ((i16)((i16)(x_g_char) != 0)) {
                {
                    goto L_listing;
                }
            }
            if ((i16)((i16)((i16)(x_haslabel) != 0) && (i16)((i16)(x_flag32c6) != 0))) {
                {
                    x_alignpc(1);
                }
            }
            if ((i16)((i16)(x_lstreloc) == 0)) {
                {
                    goto L_listing;
                }
            }
            (x_macline = 1);
            goto L_listing;
        }
    }
    (x_g_count = 0);
    L_opchar:;
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    if ((i16)(x_g_count == 33)) {
        {
            (x_g_index = 0);
            while ((i16)(x_g_index != 1)) {
                {
                    (x_g_char = (*(i8 *)A(x_lineptr)));
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    if ((i16)((i16)((i16)((i16)((i16)(x_g_char) == 9) || (i16)((i16)(x_g_char) == 10)) || (i16)((i16)(x_g_char) == 59)) || (i16)((i16)(x_g_char) == 32))) {
                        {
                            (x_g_index = 1);
                        }
                    }
                }
            }
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
            goto L_pad;
        }
    }
    (x_g_char = (*(i8 *)A(x_lineptr)));
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    if ((i16)((i16)((i16)((i16)(x_g_char) == 32) || (i16)((i16)(x_g_char) == 9)) || (i16)((i16)(x_g_char) == 59))) {
        {
            goto L_pad;
        }
    }
    if ((i16)((i16)(x_g_char) != 10)) {
        {
            goto L_opchar;
        }
    }
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
    L_pad:;
    (x_g_count = (i16)(60 - (i16)(((i32)LOW(x_g_ptr) - (i32)LOW(AD(x_value))) / 1)));
    while ((i16)(x_g_count != 0)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_mnemonic), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
        }
    }
    x_skipws();
    (x_linepos = x_lineptr);
    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r31_ = x_letter((i8)((i16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))))); (*(i8 *)A(NEAR(AD(x_value), x_g_count))) = r31_; });
        }
    }
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1) == 1)) {
        {
            goto L_direct;
        }
    }
    if ((i16)((i16)(x_macfirst) == 0)) {
        {
            ({ i16 r32_ = x_findop(); x_g_count = r32_; });
            if ((i16)(x_g_count == 1)) {
                {
                    if ((i16)((i16)(x_flag329e) != 1)) {
                        {
                            goto L_lineend;
                        }
                    }
                    (x_flag329e = 0);
                    x_clrval();
                    goto L_operatn;
                }
            }
            ({ i16 r33_ = x_maccall(); x_g_count = r33_; });
            if ((i16)(x_g_count == 1)) {
                {
                    (x_macline = 1);
                    goto L_lineend;
                }
            }
        }
    }
    else {
        {
            ({ i16 r34_ = x_maccall(); x_g_count = r34_; });
            if ((i16)(x_g_count == 1)) {
                {
                    (x_macline = 1);
                    goto L_lineend;
                }
            }
            ({ i16 r35_ = x_findop(); x_g_count = r35_; });
            if ((i16)(x_g_count == 1)) {
                {
                    if ((i16)((i16)(x_flag329e) != 1)) {
                        {
                            goto L_lineend;
                        }
                    }
                    (x_flag329e = 0);
                    x_clrval();
                    goto L_operatn;
                }
            }
        }
    }
    L_direct:;
    ({ i16 r36_ = x_finddir(); x_g_count = r36_; });
    if ((i16)(x_g_count == 0)) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1) == 0)) {
                {
                    (x_symok = 1);
                    (x_g_ptr = AD(x_mnemonic));
                    if ((i16)((i16)((*(i8 *)A(x_g_ptr))) == 46)) {
                        {
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    ({ i16 r37_ = x_lookup(x_g_ptr); x_g_count = r37_; });
                    if ((i16)((i16)(x_g_count == 1) && (i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f2d) & 32))) {
                        {
                            (x_cursym2 = x_cursym);
                            x_setsect();
                        }
                    }
                    else {
                        {
                            x_errmnem();
                        }
                    }
                }
            }
            else {
                {
                    ({ i8 r38_ = (x_noopnd = 1); x_noaddr = r38_; });
                }
            }
        }
    }
    if ((i16)((i16)(x_flag1616) != 0)) {
        {
            return 0;
        }
    }
    L_lineend:;
    if ((i16)((i16)(x_noopnd) != 0)) {
        {
            (x_g_char = (*(i8 *)A(x_lineptr)));
            if ((i16)((i16)((i16)((i16)((i16)(x_g_char) == 9) || (i16)((i16)(x_g_char) == 10)) || (i16)((i16)(x_g_char) == 59)) || (i16)((i16)(x_g_char) == 32))) {
                {
                    goto L_listing;
                }
            }
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
            (x_g_char = (*(i8 *)A(x_lineptr)));
            if ((i16)((i16)((i16)((i16)((i16)(x_g_char) != 9) && (i16)((i16)(x_g_char) != 10)) && (i16)((i16)(x_g_char) != 59)) && (i16)((i16)(x_g_char) != 32))) {
                {
                    x_errextra();
                }
            }
        }
    }
    (x_g_char = (*(i8 *)A(x_lineptr)));
    if ((i16)((i16)((i16)((i16)((i16)(x_g_char) != 9) && (i16)((i16)(x_g_char) != 10)) && (i16)((i16)(x_g_char) != 59)) && (i16)((i16)(x_g_char) != 32))) {
        {
            x_errextra();
        }
    }
    L_listing:;
    if ((i16)((i16)(x_codeptr != x_codebuf) && (i16)((i16)(x_secttype) & 24))) {
        {
            x_errnoc();
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)((i16)(x_lineerr) == 1) && (i16)((i16)(x_pass) == 1)) && (i16)((i16)(x_quiet) == 0)) || (i16)((i16)((i16)(x_lineerr) == 1) && (i16)((i16)(x_pass) == 2))) || (i16)((i16)(x_flag1611) != 0))) {
        {
            goto L_list;
        }
    }
    if ((i16)((i16)((i16)(x_nolist) == 0) && (i16)((i16)((i16)(x_flag327a) == 1) || (i16)((i16)(x_lstflags) != 0)))) {
        {
            if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1))) {
                {
                    goto L_list;
                }
            }
            if ((i16)((i16)(x_condlst) == 1)) {
                {
                    goto L_list;
                }
            }
            else {
                {
                    ;
                }
            }
        }
    }
    while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    (x_g_long = (i32)((i16)(((i32)LOW(x_codeptr) - (i32)LOW(x_codebuf)) / 1)));
    x_addval(AD(x_locctr), x_g_long, 10);
    goto L_next;
    L_list:;
    x_putlno();
    x_putaddr();
    (x_morecode = 0);
    (x_colsleft = x_codecols);
    if ((i16)((i16)(x_condline) == 1)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 91);
            x_puthex((i8)(x_iflevel));
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 93);
            ({ i16 r40_ = 4; i16 *l39_ = &x_colsleft; *l39_ = (i16)(*l39_ - r40_); });
            while ((i16)(x_colsleft != 0)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                    ({ i16 *v_ = &x_colsleft; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                }
            }
        }
    }
    x_putcode();
    (x_lineptr = x_linebeg);
    while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
        {
            ((*(i8 *)A(x_hdrptr)) = (*(i8 *)A(x_lineptr)));
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    if ((i16)((i16)(x_lineerr) == 1)) {
        {
            (x_g_ptr = AD(x_errpre));
            while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
                {
                    ((*(i8 *)A(x_hdrptr)) = (*(i8 *)A(x_g_ptr)));
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            while ((i16)((i16)((*(i8 *)A(x_errmsg))) != 0)) {
                {
                    ((*(i8 *)A(x_hdrptr)) = (*(i8 *)A(x_errmsg)));
                    ({ ptr *v_ = &x_errmsg; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            (x_g_ptr = AD(x_errpost));
            while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
                {
                    ((*(i8 *)A(x_hdrptr)) = (*(i8 *)A(x_g_ptr)));
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            if ((i16)((i16)(x_flag15f6) != 0)) {
                {
                    ({ x_abortasm(); (i16)0; });
                }
            }
        }
    }
    ((*(i8 *)A(x_hdrptr)) = 0);
    if ((i16)((i16)(x_flag1611) != 0)) {
        {
            (x_lstflags = 1);
            (x_lstmode = 2);
        }
    }
    ({ x_lstline(x_hdrbuf); (i16)0; });
    if ((i16)((i16)((i16)((i16)((i16)(x_lineerr) == 1) && (i16)((i16)(x_pass) == 2)) && (i16)!((i16)((i16)(x_lstflags) & 6))) && (i16)((i16)((i16)(x_lstmode) == 1) || (i16)((i16)(x_lstmode) == 2)))) {
        {
            ({ x_readline(AD(x_cmdline)); (i16)0; });
            (x_lstflags = 1);
        }
    }
    if ((i16)((i16)(x_morecode) == 0)) {
        {
            goto L_next;
        }
    }
    if ((i16)((i16)((i16)(x_bytefmt) != 0) && (i16)((i16)(x_asclst) == 0))) {
        {
            (x_g_long = (i32)(x_nbytes));
            x_addval(AD(x_locctr), x_g_long, 10);
            goto L_next;
        }
    }
    x_putmore();
    if ((i16)((i16)((i16)(x_kbstop) & 255) == 255)) {
        {
            goto L_done;
        }
    }
    else {
        {
            goto L_next;
        }
    }
    L_done:;
    if ((i16)((i16)(x_iflevel != 0) && (i16)((i16)((i16)(x_kbstop) & 255) != 255))) {
        {
            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_errpre), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_errpre), x_g_count))));
                }
            }
            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgcond), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgcond), x_g_count))));
                }
            }
            for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_errpost), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_errpost), x_g_count))));
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            (x_lineerr = 1);
            ({ x_lstline(x_hdrbuf); (i16)0; });
            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_lineerr = 0);
        }
    }
    else {
        if ((i16)((i16)((i16)(x_macdef) != 0) || (i16)((i16)(x_macexp) != 0))) {
            {
                for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_errpre), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_errpre), x_g_count))));
                    }
                }
                for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgendm), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgendm), x_g_count))));
                    }
                }
                for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_errpost), x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_errpost), x_g_count))));
                    }
                }
                ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                (x_lineerr = 1);
                ({ x_lstline(x_hdrbuf); (i16)0; });
                ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                (x_lineerr = 0);
            }
        }
    }
    return 0;
}

i16 x_addsym(void)
{
    i16 l_i;
    i16 l_hash;
    ptr l_p;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1)) {
        {
            goto L_out;
        }
    }
    (x_isvar = 0);
    (x_lastch = (*(i8 *)A(NEAR(x_g_ptr, -1))));
    (l_i = (i16)(60 - (i16)(((i32)LOW(x_g_ptr) - (i32)LOW(AD(x_value))) / 1)));
    while ((i16)(l_i != 0)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    (l_p = AD(x_value));
    x_skipws();
    (x_g_ptr = x_lineptr);
    if ((i16)((i16)(x_flag3293) != 1)) {
        {
            if ((i16)((i16)((*(i8 *)A(x_g_ptr))) == 46)) {
                {
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 223) == 77) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) & 223) == 65)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 2)))) & 223) == 67)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 3)))) & 223) == 82)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 4)))) & 223) == 79)) && (i16)(x_endword((i8)((i16)((*(i8 *)A(NEAR(x_g_ptr, 5)))))) == 1))) {
                {
                    for ((l_i = 0); (i16)(l_i != 32); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_label), l_i))) = (*(i8 *)A(NEAR(AD(x_value), l_i))));
                        }
                    }
                    goto L_out;
                }
            }
        }
    }
    (x_haslabel = 1);
    (x_g_ptr = NEAR(AD(x_value), 32));
    for ((l_i = 0); (i16)(l_i != 10); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locctr), l_i))));
        }
    }
    (x_g_ptr = NEAR(AD(x_value), 42));
    for ((l_i = 0); (i16)(l_i != 2); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locseg), l_i))));
        }
    }
    ((*(i8 *)A(NEAR(AD(x_value), 44))) = (i8)(x_cursect));
    if ((i16)((i16)(x_absmode) != 1)) {
        {
            ({ i16 r42_ = 1; i8 *l41_ = &(*(i8 *)A(NEAR(AD(x_value), 45))); *l41_ = (i8)((i16)((i16)(*l41_) | r42_)); });
        }
    }
    ((*(i8 *)A(NEAR(AD(x_value), 46))) = x_secttype);
    ((*(i8 *)A(NEAR(AD(x_value), 54))) = (i8)(x_lineno));
    ((*(i8 *)A(NEAR(AD(x_value), 55))) = (i8)(SHR_u16(x_lineno, (u16)(8))));
    ((*(i8 *)A(NEAR(AD(x_value), 56))) = (i8)(x_symcount));
    ((*(i8 *)A(NEAR(AD(x_value), 57))) = (i8)(SHR_u16(x_symcount, (u16)(8))));
    ({ i16 r44_ = 4; i8 *l43_ = &(*(i8 *)A(NEAR(AD(x_value), 50))); *l43_ = (i8)((i16)((i16)(*l43_) | r44_)); });
    ({ u16 *v_ = &x_symcount; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
    if ((i16)((i16)((i16)((*(i8 *)A(l_p))) == 36) && (i16)((i16)((*(i8 *)A(NEAR(l_p, 1)))) == 0))) {
        {
            (x_cursym2 = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))));
            goto L_out;
        }
    }
    (x_g_ptr = x_lineptr);
    if ((i16)((i16)(x_flag3293) != 1)) {
        {
            if ((i16)((i16)((*(i8 *)A(x_g_ptr))) == 46)) {
                {
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 223) == 86) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) & 223) == 65)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 2)))) & 223) == 82)) && (i16)(x_endword((i8)((i16)((*(i8 *)A(NEAR(x_g_ptr, 3)))))) == 1))) {
                {
                    goto L_variable;
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 223) == 68) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) & 223) == 69)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 2)))) & 223) == 70)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 3)))) & 223) == 76)) && (i16)(x_endword((i8)((i16)((*(i8 *)A(NEAR(x_g_ptr, 4)))))) == 1))) {
                {
                    goto L_variable;
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)((i16)(x_flag32ad) == 0) && (i16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 223) == 83)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) & 223) == 69)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 2)))) & 223) == 84)) && (i16)(x_endword((i8)((i16)((*(i8 *)A(NEAR(x_g_ptr, 3)))))) == 1))) {
                {
                    goto L_variable;
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 223) == 83) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) & 223) == 69)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 2)))) & 223) == 67)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 3)))) & 223) == 84)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 4)))) & 223) == 73)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 5)))) & 223) == 79)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 6)))) & 223) == 78)) && (i16)(x_endword((i8)((i16)((*(i8 *)A(NEAR(x_g_ptr, 7)))))) == 1))) {
                {
                    goto L_variable;
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 223) == 69) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) & 223) == 78)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 2)))) & 223) == 68)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 3)))) & 223) == 83)) && (i16)(x_endword((i8)((i16)((*(i8 *)A(NEAR(x_g_ptr, 4)))))) == 1))) {
                {
                    (x_haslabel = 0);
                    goto L_out;
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)(x_opt15d5) == 1) || (i16)((i16)(x_opt15d6) == 1)) || (i16)((i16)(x_opt15d7) == 1)) || (i16)((i16)(x_opt15d8) == 1)) && (i16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 223) == 83)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) & 223) == 69)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 2)))) & 223) == 71)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 3)))) & 223) == 77)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 4)))) & 223) == 69)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 5)))) & 223) == 78)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 6)))) & 223) == 84)) && (i16)(x_endword((i8)((i16)((*(i8 *)A(NEAR(x_g_ptr, 7)))))) == 1))) {
                {
                    goto L_variable;
                }
            }
        }
    }
    goto L_enter;
    L_variable:;
    (x_isvar = 1);
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == (i16)(x_locchar)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) != 0)) || (i16)((i16)((i16)(x_lastch) == (i16)(x_locchar)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) != 0)))) {
        {
            x_errlocal();
            goto L_out;
        }
    }
    (x_xrefoff = 1);
    (x_symok = 1);
    (x_opnum = 0);
    (x_keepf30 = 1);
    ({ i16 r45_ = x_lookup(AD(x_value)); l_i = r45_; });
    (x_keepf30 = 0);
    (x_opnum = 1);
    (x_xrefoff = 0);
    (x_cursym2 = x_cursym);
    if ((i16)((i16)(l_i != 0) && (i16)((i16)(x_pass) == 1))) {
        {
            goto L_out;
        }
    }
    if ((i16)((i16)(x_pass) == 2)) {
        {
            (l_hash = (i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(l_p, 0)))) + (i16)((*(i8 *)A(NEAR(l_p, 1))))) + (i16)((*(i8 *)A(NEAR(l_p, 3))))) + (i16)((*(i8 *)A(NEAR(l_p, 5))))) + (i16)((*(i8 *)A(NEAR(l_p, 7))))) + (i16)((*(i8 *)A(NEAR(l_p, 9))))) & 63));
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_line), 0)))) != (i16)((*(i8 *)A(NEAR(AD(x_value), 54))))) || (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_line), 1)))) != (i16)((*(i8 *)A(NEAR(AD(x_value), 55))))))) {
                {
                    goto L_out;
                }
            }
            if ((i16)((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_last2 == 5)) {
                {
                    ({ i16 r46_ = ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_nblk2; (*v_) = (i16)((*v_) + 1); }); l_i = r46_; });
                    ((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_last2 = 0);
                    ((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_next = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_blk), (l_i) * 4))));
                }
            }
            (x_cursym2 = (*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_next);
            ((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_next = NEAR(x_cursym2, 59));
            ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_last2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            goto L_out;
        }
    }
    L_enter:;
    if ((i16)((i16)((i16)((i16)((i16)(x_isvar) == 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == (i16)(x_locchar))) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) != 0)) || (i16)((i16)((i16)(x_lastch) == (i16)(x_locchar)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) != 0)))) {
        {
            (x_haslocal = 1);
            if ((i16)((i16)(x_pass) == 1)) {
                {
                    if ((i16)(x_locnext == x_locend)) {
                        {
                            ((*(i8 *)A(x_locnext)) = 127);
                            ({ ptr r47_ = x_alloc((x_g_long = 5971)); x_g_ptr = r47_; });
                            if ((i16)(x_memerr != 0)) {
                                {
                                    goto L_out;
                                }
                            }
                            (x_g_long = (i32)(x_g_ptr));
                            ((*(i32 *)A(x_locnew)) = x_g_long);
                            ({ ptr r48_ = (x_locnew = x_g_ptr); x_loctop = r48_; });
                            (x_locend = NEAR(x_locnew, 5908));
                            (x_g_long = 0);
                            ((*(i32 *)A(x_locnew)) = x_g_long);
                            (x_locnext = NEAR(x_locnew, 8));
                        }
                    }
                    (x_cursym2 = x_locnext);
                    ({ i16 r50_ = 59; ptr *l49_ = &x_locnext; *l49_ = NEAR(*l49_, r50_); });
                    ((*(i8 *)A(x_locnext)) = 126);
                    (x_locok = 1);
                    goto L_store;
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_locnext))) == 127)) {
                {
                    (x_g_long = (*(i32 *)A(x_locnew)));
                    ({ ptr r51_ = (x_locnew = (ptr)(x_g_long)); x_loctop = r51_; });
                    (x_locnext = NEAR(x_locnew, 8));
                }
            }
            (x_cursym2 = x_locnext);
            ({ i16 r53_ = 59; ptr *l52_ = &x_locnext; *l52_ = NEAR(*l52_, r53_); });
            goto L_check;
        }
    }
    (x_g_ptr = AD(x_value));
    (x_g_char = (*(i8 *)A(l_p)));
    if ((i16)((i16)(x_g_char) < 36)) {
        {
            x_erridch();
            (x_haslabel = 0);
            goto L_out;
        }
    }
    if ((i16)((i16)(x_flag1613) == 0)) {
        {
            if ((i16)((i16)((i16)(x_g_char) > 36) && (i16)((i16)(x_g_char) < 65))) {
                {
                    x_erridch();
                    (x_haslabel = 0);
                    goto L_out;
                }
            }
        }
    }
    else {
        {
            if ((i16)((i16)((i16)(x_g_char) > 36) && (i16)((i16)(x_g_char) < 64))) {
                {
                    x_erridch();
                    (x_haslabel = 0);
                    goto L_out;
                }
            }
        }
    }
    if ((i16)((i16)((i16)(x_g_char) > 90) && (i16)((i16)(x_g_char) < 95))) {
        {
            x_erridch();
            (x_haslabel = 0);
            goto L_out;
        }
    }
    if ((i16)((i16)((i16)(x_g_char) > 95) && (i16)((i16)(x_g_char) < 97))) {
        {
            x_erridch();
            (x_haslabel = 0);
            goto L_out;
        }
    }
    if ((i16)((i16)(x_g_char) > 122)) {
        {
            x_erridch();
            (x_haslabel = 0);
            goto L_out;
        }
    }
    (l_hash = (i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(l_p, 0)))) + (i16)((*(i8 *)A(NEAR(l_p, 1))))) + (i16)((*(i8 *)A(NEAR(l_p, 3))))) + (i16)((*(i8 *)A(NEAR(l_p, 5))))) + (i16)((*(i8 *)A(NEAR(l_p, 7))))) + (i16)((*(i8 *)A(NEAR(l_p, 9))))) & 63));
    (x_cursym2 = (*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_next);
    if ((i16)((i16)(x_pass) == 1)) {
        {
            if ((i16)((i16)(x_isvar) == 0)) {
                {
                    (x_locok = 0);
                }
            }
            if ((i16)((i16)((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_last == 5) || (i16)((i16)((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_last == 0) && (i16)((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_nblk == (-1))))) {
                {
                    ({ ptr r54_ = x_alloc((x_g_long = 295)); x_cursym2 = r54_; });
                    if ((i16)(x_memerr == 1)) {
                        {
                            goto L_out;
                        }
                    }
                    ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_nblk; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    if ((i16)((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_nblk == 35)) {
                        {
                            x_printf(AD(t_line_1), (const u16[]){0, 0});
                            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            (x_objerror = 1);
                            goto L_out;
                        }
                    }
                    (x_g_index = (*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_nblk);
                    ((*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_blk), (x_g_index) * 4))) = x_cursym2);
                    ((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_last = 0);
                }
            }
            ((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_next = NEAR(x_cursym2, 59));
            ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_last; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            if ((i16)((i16)(x_isvar) != 0)) {
                {
                    goto L_store;
                }
            }
            if ((i16)((i16)(x_haslocal) == 0)) {
                {
                    (x_g_ptr = NEAR(NEAR(x_locnext, -59), 1));
                    (x_itemp = (u16)((*(i8 *)A(x_g_ptr))));
                    ({ i16 r56_ = 255; u16 *l55_ = &x_itemp; *l55_ = (u16)(*l55_ & 255); });
                    ({ u16 *v_ = &x_itemp; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp));
                    if ((u16)(x_itemp & 256)) {
                        {
                            ((*(i8 *)A(x_g_ptr)) = (i8)((i16)((i16)((*(i8 *)A(x_g_ptr))) + 1)));
                        }
                    }
                    goto L_store;
                }
            }
            if ((i16)(x_locnext == x_locend)) {
                {
                    ((*(i8 *)A(x_locnext)) = 127);
                    ({ ptr r57_ = x_alloc((x_g_long = 5971)); x_g_ptr = r57_; });
                    if ((i16)(x_memerr != 0)) {
                        {
                            goto L_out;
                        }
                    }
                    (x_g_long = (i32)(x_g_ptr));
                    ((*(i32 *)A(x_locnew)) = x_g_long);
                    ({ ptr r58_ = (x_locnew = x_g_ptr); x_loctop = r58_; });
                    (x_locend = NEAR(x_locnew, 5908));
                    (x_g_long = 0);
                    ((*(i32 *)A(x_locnew)) = x_g_long);
                    (x_locnext = NEAR(x_locnew, 8));
                    (x_locblk = x_locnew);
                }
            }
            ((*(i8 *)A(x_locnext)) = 126);
            ({ i8 r59_ = ((*(i8 *)A(NEAR(x_locnext, 1))) = 0); (*(i8 *)A(NEAR(x_locnext, 2))) = r59_; });
            ({ i16 r61_ = 59; ptr *l60_ = &x_locnext; *l60_ = NEAR(*l60_, r61_); });
            ((*(i8 *)A(x_locnext)) = 126);
            (x_locfirst = x_locnext);
            (x_locblk = x_loctop);
            (x_haslocal = 0);
            goto L_store;
        }
    }
    if ((i16)((i16)(x_pass) == 2)) {
        {
            (x_locok = 0);
            if ((i16)((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_last2 == 5)) {
                {
                    ({ i16 r62_ = ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_nblk2; (*v_) = (i16)((*v_) + 1); }); l_i = r62_; });
                    ((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_last2 = 0);
                    ((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_next = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_blk), (l_i) * 4))));
                }
            }
            (x_cursym2 = (*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_next);
            ((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_next = NEAR(x_cursym2, 59));
            ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_last2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            if ((i16)((i16)(x_haslocal) == 0)) {
                {
                    (x_g_ptr = NEAR(NEAR(x_locnext, -59), 1));
                    (x_itemp = (u16)((*(i8 *)A(x_g_ptr))));
                    ({ i16 r64_ = 255; u16 *l63_ = &x_itemp; *l63_ = (u16)(*l63_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_g_ptr, 1)))));
                    ({ i16 r66_ = 255; u16 *l65_ = &x_itemp2; *l65_ = (u16)(*l65_ & 255); });
                    ({ u16 r68_ = SHL_u16(x_itemp2, (u16)(8)); u16 *l67_ = &x_itemp; *l67_ = (u16)(*l67_ | r68_); });
                    if ((i16)(x_itemp == 0)) {
                        {
                            (x_locok = 1);
                            (x_locblk = x_loctop);
                            goto L_check;
                        }
                    }
                    ({ u16 *v_ = &x_itemp; u16 o_ = (*v_); (*v_) = (u16)((*v_) - 1); o_; });
                    ((*(i8 *)A(x_g_ptr)) = (i8)(x_itemp));
                    ((*(i8 *)A(NEAR(x_g_ptr, 1))) = (i8)(SHR_u16(x_itemp, (u16)(8))));
                    goto L_check;
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_locnext))) == 127)) {
                {
                    (x_g_long = (*(i32 *)A(x_locnew)));
                    ({ ptr r69_ = (x_locnew = (ptr)(x_g_long)); x_loctop = r69_; });
                    (x_locend = NEAR(x_locnew, 5908));
                    (x_locnext = NEAR(x_locnew, 8));
                    (x_locblk = x_locnew);
                }
            }
            (x_g_ptr = NEAR(x_locnext, 1));
            (x_itemp = (u16)((*(i8 *)A(x_g_ptr))));
            ({ i16 r71_ = 255; u16 *l70_ = &x_itemp; *l70_ = (u16)(*l70_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_g_ptr, 1)))));
            ({ i16 r73_ = 255; u16 *l72_ = &x_itemp2; *l72_ = (u16)(*l72_ & 255); });
            ({ u16 r75_ = SHL_u16(x_itemp2, (u16)(8)); u16 *l74_ = &x_itemp; *l74_ = (u16)(*l74_ | r75_); });
            if ((i16)(x_itemp == 0)) {
                {
                    (x_locok = 1);
                    (x_locblk = x_loctop);
                }
            }
            else {
                {
                    ({ u16 *v_ = &x_itemp; u16 o_ = (*v_); (*v_) = (u16)((*v_) - 1); o_; });
                    ((*(i8 *)A(x_g_ptr)) = (i8)(x_itemp));
                    ((*(i8 *)A(NEAR(x_g_ptr, 1))) = (i8)(SHR_u16(x_itemp, (u16)(8))));
                }
            }
            ({ i16 r77_ = 59; ptr *l76_ = &x_locnext; *l76_ = NEAR(*l76_, r77_); });
            (x_haslocal = 0);
            (x_locfirst = x_locnext);
            goto L_check;
        }
    }
    L_store:;
    (x_symp = x_cursym2);
    if ((i16)((i16)((i16)((i16)(x_haslocal) == 0) && (i16)((i16)(x_flag1606) != 0)) && (i16)((i16)(x_flag3293) == 0))) {
        {
            ({ i16 r79_ = 16; i8 *l78_ = &(*(i8 *)A(NEAR(AD(x_value), 45))); *l78_ = (i8)((i16)((i16)(*l78_) | r79_)); });
            ({ i16 *v_ = &x_cnt1622; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    for ((l_i = 0); (i16)(l_i != 59); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(x_symp)) = (*(i8 *)A(l_p)));
            ({ ptr *v_ = &l_p; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ({ ptr *v_ = &x_symp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    goto L_out;
    L_check:;
    (x_xrefoff = 1);
    (x_opnum = 0);
    (x_keepf30 = 1);
    ({ i16 r80_ = x_lookup(AD(x_value)); l_i = r80_; });
    (x_keepf30 = 0);
    if ((i16)(l_i == 0)) {
        {
            x_errpass1();
            ({ ptr r81_ = (x_cursym2 = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0)))); x_cursym = r81_; });
            goto L_out;
        }
    }
    (x_opnum = 1);
    (x_xrefoff = 0);
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 54)))) != (i16)((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_line), 0)))))) {
        {
            x_errmult();
            goto L_out;
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 55)))) != (i16)((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_line), 1)))))) {
        {
            x_errmult();
            goto L_out;
        }
    }
    if ((i16)((i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f2d) & 38) || (i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f32) & 1))) {
        {
            goto L_out;
        }
    }
    (x_g_ptr = NEAR(AD(x_value), 32));
    (x_g_ptr2 = AD((*(struct S_sym *)A(x_cursym)).m_val));
    for ((l_i = 0); (i16)(l_i != 10); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            if (({ i8 a82_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 b83_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (i16)((i16)(a82_) != (i16)(b83_)); })) {
                {
                    x_errphase();
                    goto L_out;
                }
            }
        }
    }
    (x_g_ptr = NEAR(AD(x_value), 42));
    (x_g_ptr2 = AD((*(struct S_sym *)A(x_cursym)).m_seg));
    for ((l_i = 0); (i16)(l_i != 2); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            if (({ i8 a84_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 b85_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (i16)((i16)(a84_) != (i16)(b85_)); })) {
                {
                    x_errphase();
                    goto L_out;
                }
            }
        }
    }
    L_out:;
    (x_labsym = x_cursym2);
    return 0;
}

i16 x_alignpc(i16 l_mask)
{
    i16 l_i;
    i32 l_n;
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_locctr), 0)))) & l_mask) != 0)) {
        {
            (l_n = (i32)((i16)((i16)(l_mask + 1) - (i16)((i16)((*(i8 *)A(NEAR(AD(x_locctr), 0)))) & l_mask))));
            x_addval(AD(x_locctr), l_n, 10);
            for ((l_i = 0); (i16)(l_i != 7); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)(x_flag15cf) | (i16)(x_opt15d0)) | (i16)(x_opt15d5)) | (i16)(x_opt15d6)) | (i16)(x_opt15d8))) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 94);
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            for ((l_i = 0); (i16)((i32)(l_i) != l_n); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                }
            }
            (x_fcarry = (u16)(l_n));
            for ((l_i = 0); (i16)(l_i != 10); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_sectoff), l_i)))));
                    ({ i16 r87_ = 255; u16 *l86_ = &x_itemp; *l86_ = (u16)(*l86_ & 255); });
                    ({ u16 r89_ = x_fcarry; u16 *l88_ = &x_itemp; *l88_ = (u16)(*l88_ + r89_); });
                    ((*(i8 *)A(NEAR(AD(x_sectoff), l_i))) = (i8)(x_itemp));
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
            if ((i16)((i16)(x_pass) == 2)) {
                {
                    ({ x_objrec(); (i16)0; });
                }
            }
            (x_codeptr = x_codebuf);
            (x_flag3294 = 1);
            (x_g_ptr = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))));
            (x_fcarry = (u16)(l_n));
            for ((l_i = 0); (i16)(l_i != 10); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr, 32), l_i)))));
                    ({ i16 r91_ = 255; u16 *l90_ = &x_itemp; *l90_ = (u16)(*l90_ & 255); });
                    ({ u16 r93_ = x_fcarry; u16 *l92_ = &x_itemp; *l92_ = (u16)(*l92_ + r93_); });
                    ((*(i8 *)A(NEAR(NEAR(x_g_ptr, 32), l_i))) = (i8)(x_itemp));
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
            if ((i16)((i16)((i16)(x_pass) == 1) && (i16)((i16)(x_haslabel) != 0))) {
                {
                    (x_fcarry = (u16)(l_n));
                    for ((l_i = 0); (i16)(l_i != 10); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym2, 32), l_i)))));
                            ({ i16 r95_ = 255; u16 *l94_ = &x_itemp; *l94_ = (u16)(*l94_ & 255); });
                            ({ u16 r97_ = x_fcarry; u16 *l96_ = &x_itemp; *l96_ = (u16)(*l96_ + r97_); });
                            ((*(i8 *)A(NEAR(NEAR(x_cursym2, 32), l_i))) = (i8)(x_itemp));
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
                    ((*(i8 *)A(NEAR(x_cursym2, 50))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 50)))) | 1)));
                }
            }
        }
    }
    return 0;
}

i16 x_errpass1(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_line_2));
        }
    }
    return 0;
}

void setup_line(void)
{
}
