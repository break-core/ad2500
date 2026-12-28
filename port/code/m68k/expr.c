// Made by port/translate.py from src/m68k/expr.c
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
extern i16 x_opstk[];
extern ptr x_opsp;
extern i16 x_opidx;
extern i16 x_opfound;
extern i8 x_opname[];
extern i8 x_dblstar;
extern i16 x_parens;
extern i8 x_opstart;
extern i8 x_valstk[];
extern ptr x_valsp;
extern i16 x_nterms;
extern i8 x_firstseg;
extern i8 x_tokbuf[];
extern ptr x_tokp;
extern ptr x_tokstart;
extern i8 x_symbuf[];
extern i8 x_strbuf[];
extern ptr x_numptr;
extern i8 x_tryhex;
extern i16 x_defradix;
extern i16 x_radix;
extern u16 x_borrow;
extern u16 x_work1;
extern u16 x_work2;
extern u16 x_carryx2;
extern u16 x_carryx8;
extern u16 x_carrysum;
extern i8 x_opt15d0;
extern i8 x_opt15d1;
extern i8 x_opt15d2;
extern i8 x_opt15d3;
extern i8 x_opt15de;
extern i8 x_opt15df;
extern i8 x_opt15e1;
extern i8 x_opt15e5;
extern i8 x_opt15e6;
extern i8 x_opt15e9;
extern i8 x_opt15ec;
extern i8 x_opt15f3;
extern i8 x_opt15f9;
extern i8 x_flag1603;
extern i8 x_flag1607;
extern i8 x_highbit;
extern i8 x_flag160d;
extern i8 x_flag3282;
extern i8 x_flag32a9;
extern i8 x_flag32b5;
extern i8 x_flag32b6;
extern i8 x_flag32b7;
extern i8 x_flag32cd;
extern i8 x_flag38a2[];
extern ptr x_cursym;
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
DATA i8 t_expr_1[] = {76, 73, 78, 75, 69, 82, 32, 87, 73, 76, 76, 32, 79, 78, 76, 89, 32, 39, 65, 68, 68, 39, 32, 84, 79, 32, 65, 78, 32, 69, 88, 84, 69, 82, 78, 65, 76, 0};
extern ptr x_divisor;
extern ptr x_dividend;
extern ptr x_quotient;
extern ptr x_tokend;
extern ptr x_savepos;
extern ptr x_multplr;
extern ptr x_multcand;
extern ptr x_product;
extern ptr x_powbase;
extern ptr x_powexp;
extern ptr x_powsp;
extern ptr x_shiftp;
extern i16 x_isdel;
extern i16 x_nquotes;
extern i16 x_quotes;
extern i16 x_needval;
extern i16 x_topop;
extern i16 x_topprec;
extern i16 x_opend;
extern i16 x_isword;
extern i16 x_divbytes;
extern i16 x_divbits;
extern i16 x_shifts;

i16 x_expr(void)
{
    i16 l_ret;
    (x_opsp = NEAR(NEAR(AD(x_opstk), 160), -4));
    (x_valsp = AD(x_valstk));
    x_pushop(255);
    x_pushop(255);
    (x_parens = 0);
    (x_dblstar = 0);
    (x_signchk = 0);
    (x_flag328f = 0);
    (x_flag32b7 = 0);
    (x_firstseg = 1);
    (x_nterms = 1);
    (x_needval = 1);
    L_next:;
    (x_opstart = 1);
    if ((i16)((i16)(x_wsflag) == 1)) {
        {
            x_skipws();
        }
    }
    (x_g_char = (*(i8 *)A(x_lineptr)));
    if ((i16)((i16)((i16)((i16)((i16)(x_g_char) >= 48) && (i16)((i16)(x_g_char) <= 57)) || (i16)((i16)((i16)(x_g_char) >= 65) && (i16)((i16)(x_g_char) <= 90))) || (i16)((i16)((i16)(x_g_char) >= 97) && (i16)((i16)(x_g_char) <= 122)))) {
        {
            goto L_operand;
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)(x_g_char) == 95) || (i16)((i16)(x_g_char) == 36)) || (i16)((i16)(x_g_char) == 39)) || (i16)((i16)(x_g_char) == 34))) {
        {
            goto L_operand;
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)(x_g_char) == 10) || (i16)((i16)(x_g_char) == 44)) || (i16)((i16)(x_g_char) == 9)) || (i16)((i16)(x_g_char) == 59))) {
        {
            goto L_finish;
        }
    }
    if ((i16)((i16)((i16)((i16)(x_opt15d3) != 0) && (i16)((i16)(x_opt15f9) == 2)) || (i16)((i16)((i16)(x_opt15e9) != 0) && (i16)((i16)(x_opt15f3) == 1)))) {
        {
            ({ i16 r1_ = x_isgt((i8)((i16)(x_g_char))); x_g_count = r1_; });
            if ((i16)(x_g_count == 1)) {
                {
                    goto L_finish;
                }
            }
        }
    }
    ({ i16 r2_ = x_isoper(); x_g_count = r2_; });
    if ((i16)(x_g_count == 1)) {
        {
            goto L_symop;
        }
    }
    (x_savepos = x_lineptr);
    ({ i16 r3_ = x_iswordop(); x_g_count = r3_; });
    if ((i16)(x_g_count != 0)) {
        {
            goto L_wordop;
        }
    }
    (x_lineptr = x_savepos);
    if ((i16)((i16)(x_flag1607) != 0)) {
        {
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 46)) {
                {
                    goto L_finish;
                }
            }
        }
    }
    if ((i16)((i16)((i16)(x_opt15d0) | (i16)(x_opt15de)) | (i16)(x_opt15e5))) {
        {
            ({ i16 r4_ = x_isrbrack((i8)((i16)(x_g_char))); x_g_count = r4_; });
            if ((i16)(x_g_count == 1)) {
                {
                    goto L_finish;
                }
            }
        }
    }
    if ((i16)((i16)(x_opt15d0) != 0)) {
        {
            ({ i16 r5_ = x_iscolon((i8)((i16)(x_g_char))); x_g_count = r5_; });
            if ((i16)(x_g_count == 1)) {
                {
                    goto L_finish;
                }
            }
            ({ i16 r6_ = x_isrbrace((i8)((i16)(x_g_char))); x_g_count = r6_; });
            if ((i16)(x_g_count == 1)) {
                {
                    goto L_finish;
                }
            }
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)(x_opt15d5) | (i16)(x_opt15d6)) | (i16)(x_opt15d7)) | (i16)(x_opt15df)) | (i16)(x_opt15d8))) {
        {
            ({ i16 r7_ = x_islbrack((i8)((i16)(x_g_char))); x_g_count = r7_; });
            if ((i16)(x_g_count == 1)) {
                {
                    goto L_finish;
                }
            }
            ({ i16 r8_ = x_isrbrack((i8)((i16)(x_g_char))); x_g_count = r8_; });
            if ((i16)(x_g_count == 1)) {
                {
                    goto L_finish;
                }
            }
        }
    }
    ({ i16 r9_ = x_isblank((i8)((i16)(x_g_char))); x_g_count = r9_; });
    if ((i16)(x_g_count == 0)) {
        {
            goto L_operand;
        }
    }
    L_finish:;
    ({ i16 r10_ = x_popop(); x_topop = r10_; });
    ({ i16 r11_ = x_popop(); x_topprec = r11_; });
    if ((i16)(x_topop != 255)) {
        {
            ({ i16 r12_ = x_applyop(x_topop); l_ret = r12_; });
            if ((i16)(l_ret == 1)) {
                {
                    goto L_out;
                }
            }
            goto L_finish;
        }
    }
    if ((i16)(x_valsp != NEAR(AD(x_valstk), 10))) {
        {
            x_errsyn();
            goto L_out;
        }
    }
    if ((i16)(x_parens != 0)) {
        {
            x_errsyn();
            goto L_out;
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valstk), x_g_count))));
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 9)))) & 128)) {
        {
            (x_signchk = 1);
        }
    }
    else {
        {
            (x_signchk = 0);
        }
    }
    goto L_out;
    L_operand:;
    (x_tokstart = x_lineptr);
    (x_tokp = AD(x_tokbuf));
    if ((i16)((i16)(x_g_char) == 39)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ((*(i8 *)A(({ ptr *v_ = &x_tokp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
            (x_opstart = 0);
            L_str1:;
            ({ i8 r13_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r13_; });
            while ((i16)((i16)((i16)(x_g_char) != 39) && (i16)((i16)(x_g_char) != 10))) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_tokp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                    ({ i8 r14_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r14_; });
                }
            }
            if ((i16)((i16)((i16)(x_g_char) == 10) && (i16)((i16)(x_flag1604) == 0))) {
                {
                    ((*(i8 *)A(NEAR(AD(x_strbuf), 0))) = (-1));
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                    x_errsyn();
                    goto L_out;
                }
            }
            if ((i16)((i16)((i16)(x_g_char) == 10) && (i16)((i16)(x_flag1604) != 0))) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 39)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_tokp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                    goto L_str1;
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_tokp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 39);
            ((*(i8 *)A(({ ptr *v_ = &x_tokp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            goto L_gottok;
        }
    }
    if ((i16)((i16)(x_g_char) == 34)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ((*(i8 *)A(({ ptr *v_ = &x_tokp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
            (x_opstart = 0);
            L_str2:;
            ({ i8 r15_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r15_; });
            while ((i16)((i16)((i16)(x_g_char) != 34) && (i16)((i16)(x_g_char) != 10))) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_tokp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                    ({ i8 r16_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r16_; });
                }
            }
            if ((i16)((i16)(x_g_char) == 10)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                    x_errsyn();
                    goto L_out;
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 34)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_tokp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                    goto L_str2;
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_tokp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 34);
            ((*(i8 *)A(({ ptr *v_ = &x_tokp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            goto L_gottok;
        }
    }
    goto L_addchar;
    L_nextchar:;
    (x_g_char = (*(i8 *)A(x_lineptr)));
    if ((i16)((i16)((i16)((i16)((i16)(x_g_char) >= 48) && (i16)((i16)(x_g_char) <= 57)) || (i16)((i16)((i16)(x_g_char) >= 65) && (i16)((i16)(x_g_char) <= 90))) || (i16)((i16)((i16)(x_g_char) >= 97) && (i16)((i16)(x_g_char) <= 122)))) {
        {
            goto L_addchar;
        }
    }
    if ((i16)((i16)((i16)(x_g_char) == 95) || (i16)((i16)(x_g_char) == 36))) {
        {
            goto L_addchar;
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char) == 10) || (i16)((i16)(x_g_char) == 44)) || (i16)((i16)(x_g_char) == 32)) || (i16)((i16)(x_g_char) == 9)) || (i16)((i16)(x_g_char) == 59))) {
        {
            goto L_gottok;
        }
    }
    if ((i16)((i16)((i16)(x_flag1607) != 0) && (i16)((i16)(x_g_char) == 46))) {
        {
            goto L_gottok;
        }
    }
    (x_savepos = x_lineptr);
    ({ i16 r17_ = x_iswordop(); x_g_count = r17_; });
    (x_lineptr = x_savepos);
    if ((i16)(x_g_count != 0)) {
        {
            goto L_gottok;
        }
    }
    ({ i16 r18_ = x_isoper(); x_g_count = r18_; });
    if ((i16)(x_g_count != 0)) {
        {
            goto L_gottok;
        }
    }
    ({ i16 r19_ = x_iscomma((i8)((i16)(x_g_char))); x_g_count = r19_; });
    if ((i16)(x_g_count != 0)) {
        {
            goto L_gottok;
        }
    }
    if ((i16)((i16)(x_opt15d3) != 0)) {
        {
            ({ i16 r20_ = x_isgt((i8)((i16)(x_g_char))); x_g_count = r20_; });
            if ((i16)(x_g_count != 0)) {
                {
                    goto L_gottok;
                }
            }
        }
    }
    if ((i16)((i16)((i16)((i16)(x_opt15d0) | (i16)(x_opt15de)) | (i16)(x_opt15df)) | (i16)(x_opt15e5))) {
        {
            ({ i16 r21_ = x_isrbrack((i8)((i16)(x_g_char))); x_g_count = r21_; });
            if ((i16)(x_g_count != 0)) {
                {
                    goto L_gottok;
                }
            }
        }
    }
    if ((i16)((i16)(x_opt15d0) != 0)) {
        {
            ({ i16 r22_ = x_iscolon((i8)((i16)(x_g_char))); x_g_count = r22_; });
            if ((i16)(x_g_count != 0)) {
                {
                    goto L_gottok;
                }
            }
            ({ i16 r23_ = x_isrbrace((i8)((i16)(x_g_char))); x_g_count = r23_; });
            if ((i16)(x_g_count != 0)) {
                {
                    goto L_gottok;
                }
            }
        }
    }
    if ((i16)((i16)((i16)((i16)(x_opt15d5) | (i16)(x_opt15d6)) | (i16)(x_opt15d7)) | (i16)(x_opt15d8))) {
        {
            ({ i16 r24_ = x_islbrack((i8)((i16)(x_g_char))); x_g_count = r24_; });
            if ((i16)(x_g_count != 0)) {
                {
                    goto L_gottok;
                }
            }
            ({ i16 r25_ = x_isrbrack((i8)((i16)(x_g_char))); x_g_count = r25_; });
            if ((i16)(x_g_count != 0)) {
                {
                    goto L_gottok;
                }
            }
        }
    }
    if ((i16)((i16)(x_opt15df) != 0)) {
        {
            ({ i16 r26_ = x_islbrack((i8)((i16)(x_g_char))); x_g_count = r26_; });
            if ((i16)(x_g_count != 0)) {
                {
                    goto L_gottok;
                }
            }
            ({ i16 r27_ = x_isrbrack((i8)((i16)(x_g_char))); x_g_count = r27_; });
            if ((i16)(x_g_count != 0)) {
                {
                    goto L_gottok;
                }
            }
        }
    }
    ({ i16 r28_ = x_isblank((i8)((i16)(x_g_char))); x_g_count = r28_; });
    if ((i16)(x_g_count != 0)) {
        {
            goto L_gottok;
        }
    }
    L_addchar:;
    ((*(i8 *)A(({ ptr *v_ = &x_tokp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    (x_opstart = 0);
    goto L_nextchar;
    L_gottok:;
    (x_tokend = x_lineptr);
    ((*(i8 *)A(x_tokp)) = 32);
    ((*(i8 *)A(NEAR(x_tokp, 1))) = 10);
    (x_lineptr = AD(x_tokbuf));
    ({ i16 r29_ = x_parenreg(); x_g_count = r29_; });
    (x_lineptr = x_tokend);
    if ((i16)(x_g_count == 1)) {
        {
            (x_lineptr = x_tokstart);
            goto L_gotreg;
        }
    }
    if ((i16)((i16)(x_opt15d1) != 0)) {
        {
            if ((i16)((i16)(x_flag32a9) == 1)) {
                {
                    (x_g_char = (*(i8 *)A(x_lineptr)));
                    ({ i16 r30_ = x_isclose((i8)((i16)(x_g_char))); x_g_count = r30_; });
                    if ((i16)(x_g_count == 1)) {
                        {
                            goto L_chkparen;
                        }
                    }
                }
            }
            (x_g_char = (*(i8 *)A(x_lineptr)));
            ({ i16 r31_ = x_isopen((i8)((i16)(x_g_char))); x_g_count = r31_; });
            if ((i16)(x_g_count != 0)) {
                {
                    L_chkparen:;
                    if ((i16)(x_parens == 0)) {
                        {
                            goto L_lastterm;
                        }
                    }
                }
            }
        }
    }
    ({ i16 r32_ = x_getterm(); x_g_count = r32_; });
    if ((i16)(x_g_count != 0)) {
        {
            goto L_out;
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
        }
    }
    (x_needval = 0);
    goto L_next;
    L_gotreg:;
    ({ i16 r33_ = x_popop(); x_topop = r33_; });
    if ((i16)(x_topop == 255)) {
        {
            x_pushop(x_topop);
            goto L_finish;
        }
    }
    ({ i16 r34_ = x_popop(); x_topprec = r34_; });
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
    if ((i16)((i16)((i16)(x_opt15f9) == 1) && (i16)((i16)((i16)((i16)(x_opt15d2) == 1) || (i16)((i16)(x_opt15d3) == 1)) || (i16)((i16)(x_opt15e1) == 1)))) {
        {
            (x_g_char = (*(i8 *)A(x_lineptr)));
            ({ i16 r35_ = x_isplus((i8)((i16)(x_g_char))); x_g_count = r35_; });
            if ((i16)(x_g_count == 0)) {
                {
                    x_errres();
                    goto L_out;
                }
            }
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)((i16)(x_flag15cf) == 1) || (i16)((i16)(x_opt15d0) == 1)) || (i16)((i16)(x_opt15d1) == 1)) || (i16)((i16)(x_opt15ec) == 1)) || (i16)((i16)((i16)(x_opt15f9) == 2) && (i16)((i16)((i16)((i16)(x_opt15d2) | (i16)(x_opt15d3)) | (i16)(x_opt15e2)) | (i16)(x_opt15e3))))) {
        {
            (x_g_char = (*(i8 *)A(x_lineptr)));
            ({ i16 r36_ = x_isopen((i8)((i16)(x_g_char))); x_g_count = r36_; });
            if ((i16)(x_g_count == 0)) {
                {
                    x_errres();
                    goto L_out;
                }
            }
            ({ i16 *v_ = &x_parens; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    goto L_finish;
    L_lastterm:;
    if ((i16)((i16)(x_opt15d1) == 1)) {
        {
            ((*(i8 *)A(x_tokp)) = 32);
            ({ i16 r37_ = x_getterm(); x_g_count = r37_; });
            if ((i16)(x_g_count == 1)) {
                {
                    goto L_out;
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                }
            }
            (x_needval = 0);
            goto L_finish;
        }
    }
    L_symop:;
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    if ((i16)((i16)(x_dblstar) == 1)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            (x_dblstar = 0);
        }
    }
    ({ i16 r38_ = x_isclose((i8)((i16)(x_g_char))); x_g_count = r38_; });
    if ((i16)(x_g_count == 1)) {
        {
            goto L_close;
        }
    }
    ({ i16 r39_ = x_isopen((i8)((i16)(x_g_char))); x_g_count = r39_; });
    if ((i16)(x_g_count != 0)) {
        {
            x_opopen();
        }
    }
    else {
        {
            L_wordop:;
            if ((i16)(x_needval == 1)) {
                {
                    goto L_unary;
                }
            }
        }
    }
    L_reduce:;
    ({ i16 r40_ = x_popop(); x_topop = r40_; });
    ({ i16 r41_ = x_popop(); x_topprec = r41_; });
    x_pushop(x_topprec);
    x_pushop(x_topop);
    if ((i16)(x_topop == 255)) {
        {
            (x_g_count = (*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_stkprec);
            x_pushop(x_g_count);
            x_pushop(x_opidx);
            (x_needval = 1);
            goto L_next;
        }
    }
    if ((i16)((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_prec > x_topprec)) {
        {
            (x_g_count = (*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_stkprec);
            x_pushop(x_g_count);
            x_pushop(x_opidx);
            (x_needval = 1);
            goto L_next;
        }
    }
    ({ i16 r42_ = x_popop(); x_topop = r42_; });
    ({ i16 r43_ = x_popop(); x_topprec = r43_; });
    ({ i16 r44_ = x_applyop(x_topop); l_ret = r44_; });
    if ((i16)(l_ret == 1)) {
        {
            goto L_out;
        }
    }
    else {
        {
            goto L_reduce;
        }
    }
    L_unary:;
    ({ i16 r45_ = x_isplus((i8)((i16)(x_g_char))); x_g_count = r45_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_g_count = (*(struct S_oper *)A(NEAR(AD(x_opertab), 480))).m_stkprec);
            x_pushop(x_g_count);
            (x_g_count = 30);
            x_pushop(x_g_count);
            (x_needval = 1);
            goto L_next;
        }
    }
    ({ i16 r46_ = x_isminus((i8)((i16)(x_g_char))); x_g_count = r46_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_g_count = (*(struct S_oper *)A(NEAR(AD(x_opertab), 496))).m_stkprec);
            x_pushop(x_g_count);
            (x_g_count = 31);
            x_pushop(x_g_count);
            (x_needval = 1);
            goto L_next;
        }
    }
    ({ i16 r47_ = x_iscaret((i8)((i16)(x_g_char))); x_g_count = r47_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_g_count = (*(struct S_oper *)A(NEAR(AD(x_opertab), 512))).m_stkprec);
            x_pushop(x_g_count);
            (x_g_count = 32);
            x_pushop(x_g_count);
            (x_needval = 1);
            goto L_next;
        }
    }
    ({ i16 r48_ = x_isgt((i8)((i16)(x_g_char))); x_g_count = r48_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_g_count = (*(struct S_oper *)A(NEAR(AD(x_opertab), 400))).m_stkprec);
            x_pushop(x_g_count);
            (x_g_count = 25);
            x_pushop(x_g_count);
            (x_needval = 1);
            goto L_next;
        }
    }
    ({ i16 r49_ = x_islt((i8)((i16)(x_g_char))); x_g_count = r49_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_g_count = (*(struct S_oper *)A(NEAR(AD(x_opertab), 432))).m_stkprec);
            x_pushop(x_g_count);
            (x_g_count = 27);
            x_pushop(x_g_count);
            (x_needval = 1);
            goto L_next;
        }
    }
    if ((i16)((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_num == 20)) {
        {
            x_pushop((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_stkprec);
            x_pushop(x_opidx);
            (x_needval = 1);
            goto L_next;
        }
    }
    if ((i16)((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_num == 21)) {
        {
            x_pushop((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_stkprec);
            x_pushop(x_opidx);
            (x_needval = 1);
            goto L_next;
        }
    }
    if ((i16)((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_num == 8)) {
        {
            x_pushop((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_stkprec);
            x_pushop(x_opidx);
            (x_needval = 1);
            goto L_next;
        }
    }
    if ((i16)((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_num == 23)) {
        {
            x_pushop((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_stkprec);
            x_pushop(x_opidx);
            (x_needval = 1);
            goto L_next;
        }
    }
    x_errsyn();
    goto L_out;
    L_close:;
    if ((i16)(x_parens == 0)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
            goto L_finish;
        }
    }
    L_closeop:;
    ({ i16 r50_ = x_popop(); x_topop = r50_; });
    ({ i16 r51_ = x_popop(); x_topprec = r51_; });
    if ((i16)((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_topop) * 16))).m_num == 0)) {
        {
            ({ i16 *v_ = &x_parens; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
            goto L_next;
        }
    }
    ({ i16 r52_ = x_applyop(x_topop); l_ret = r52_; });
    if ((i16)(l_ret == 1)) {
        {
            goto L_out;
        }
    }
    goto L_closeop;
    L_out:;
    return l_ret;
    return 0;
}

i16 x_pushop(i16 l_n)
{
    ((*(i16 *)A(({ ptr *v_ = &x_opsp; (*v_) = NEAR((*v_), -2); }))) = l_n);
    return 0;
}

i16 x_popop(void)
{
    i16 l_n;
    ({ i16 r53_ = (*(i16 *)A(({ ptr *v_ = &x_opsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 2); o_; }))); l_n = r53_; });
    return l_n;
    return 0;
}

i16 x_isrbrace(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 125)) {
        {
            ({ i16 r54_ = x_notquote((i8)((i16)(l_c))); x_isdel = r54_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_iscolon(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 58)) {
        {
            ({ i16 r55_ = x_notquote((i8)((i16)(l_c))); x_isdel = r55_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isbar(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 124)) {
        {
            ({ i16 r56_ = x_notquote((i8)((i16)(l_c))); x_isdel = r56_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_iscomma(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 44)) {
        {
            ({ i16 r57_ = x_notquote((i8)((i16)(l_c))); x_isdel = r57_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isplus(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 43)) {
        {
            ({ i16 r58_ = x_notquote((i8)((i16)(l_c))); x_isdel = r58_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isminus(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 45)) {
        {
            ({ i16 r59_ = x_notquote((i8)((i16)(l_c))); x_isdel = r59_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isclose(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)((i16)(l_c) == 41) || (i16)((i16)(l_c) == 93))) {
        {
            ({ i16 r60_ = x_notquote((i8)((i16)(l_c))); x_isdel = r60_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isopen(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)((i16)(l_c) == 40) || (i16)((i16)(l_c) == 91))) {
        {
            ({ i16 r61_ = x_notquote((i8)((i16)(l_c))); x_isdel = r61_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_islbrack(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 91)) {
        {
            ({ i16 r62_ = x_notquote((i8)((i16)(l_c))); x_isdel = r62_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isrbrack(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 93)) {
        {
            ({ i16 r63_ = x_notquote((i8)((i16)(l_c))); x_isdel = r63_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isperiod(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 46)) {
        {
            ({ i16 r64_ = x_notquote((i8)((i16)(l_c))); x_isdel = r64_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isgt(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 62)) {
        {
            ({ i16 r65_ = x_notquote((i8)((i16)(l_c))); x_isdel = r65_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_islt(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 60)) {
        {
            ({ i16 r66_ = x_notquote((i8)((i16)(l_c))); x_isdel = r66_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_iscaret(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 94)) {
        {
            ({ i16 r67_ = x_notquote((i8)((i16)(l_c))); x_isdel = r67_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isdelim1(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 58)) {
        {
            ({ i16 r68_ = x_notquote((i8)((i16)(l_c))); x_isdel = r68_; });
        }
    }
    if ((i16)((i16)((i16)(l_c) == 41) || (i16)((i16)(l_c) == 93))) {
        {
            ({ i16 r69_ = x_notquote((i8)((i16)(l_c))); x_isdel = r69_; });
        }
    }
    if ((i16)((i16)(l_c) == 124)) {
        {
            ({ i16 r70_ = x_notquote((i8)((i16)(l_c))); x_isdel = r70_; });
        }
    }
    if ((i16)((i16)(l_c) == 43)) {
        {
            ({ i16 r71_ = x_notquote((i8)((i16)(l_c))); x_isdel = r71_; });
        }
    }
    if ((i16)((i16)(l_c) == 45)) {
        {
            ({ i16 r72_ = x_notquote((i8)((i16)(l_c))); x_isdel = r72_; });
        }
    }
    if ((i16)((i16)(l_c) == 44)) {
        {
            ({ i16 r73_ = x_notquote((i8)((i16)(l_c))); x_isdel = r73_; });
        }
    }
    if ((i16)((i16)(l_c) == 32)) {
        {
            ({ i16 r74_ = x_notquote((i8)((i16)(l_c))); x_isdel = r74_; });
        }
    }
    if ((i16)((i16)(l_c) == 9)) {
        {
            ({ i16 r75_ = x_notquote((i8)((i16)(l_c))); x_isdel = r75_; });
        }
    }
    if ((i16)((i16)(l_c) == 59)) {
        {
            ({ i16 r76_ = x_notquote((i8)((i16)(l_c))); x_isdel = r76_; });
        }
    }
    if ((i16)((i16)(l_c) == 10)) {
        {
            ({ i16 r77_ = x_notquote((i8)((i16)(l_c))); x_isdel = r77_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isdelim2(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)((i16)(l_c) == 41) || (i16)((i16)(l_c) == 93))) {
        {
            ({ i16 r78_ = x_notquote((i8)((i16)(l_c))); x_isdel = r78_; });
        }
    }
    if ((i16)((i16)(l_c) == 43)) {
        {
            ({ i16 r79_ = x_notquote((i8)((i16)(l_c))); x_isdel = r79_; });
        }
    }
    if ((i16)((i16)(l_c) == 45)) {
        {
            ({ i16 r80_ = x_notquote((i8)((i16)(l_c))); x_isdel = r80_; });
        }
    }
    if ((i16)((i16)(l_c) == 44)) {
        {
            ({ i16 r81_ = x_notquote((i8)((i16)(l_c))); x_isdel = r81_; });
        }
    }
    if ((i16)((i16)(l_c) == 32)) {
        {
            ({ i16 r82_ = x_notquote((i8)((i16)(l_c))); x_isdel = r82_; });
        }
    }
    if ((i16)((i16)(l_c) == 9)) {
        {
            ({ i16 r83_ = x_notquote((i8)((i16)(l_c))); x_isdel = r83_; });
        }
    }
    if ((i16)((i16)(l_c) == 59)) {
        {
            ({ i16 r84_ = x_notquote((i8)((i16)(l_c))); x_isdel = r84_; });
        }
    }
    if ((i16)((i16)(l_c) == 10)) {
        {
            ({ i16 r85_ = x_notquote((i8)((i16)(l_c))); x_isdel = r85_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isdelim3(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 44)) {
        {
            ({ i16 r86_ = x_notquote((i8)((i16)(l_c))); x_isdel = r86_; });
        }
    }
    if ((i16)((i16)(l_c) == 32)) {
        {
            ({ i16 r87_ = x_notquote((i8)((i16)(l_c))); x_isdel = r87_; });
        }
    }
    if ((i16)((i16)(l_c) == 9)) {
        {
            ({ i16 r88_ = x_notquote((i8)((i16)(l_c))); x_isdel = r88_; });
        }
    }
    if ((i16)((i16)(l_c) == 59)) {
        {
            ({ i16 r89_ = x_notquote((i8)((i16)(l_c))); x_isdel = r89_; });
        }
    }
    if ((i16)((i16)(l_c) == 10)) {
        {
            ({ i16 r90_ = x_notquote((i8)((i16)(l_c))); x_isdel = r90_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_isblank(i8 l_c)
{
    (x_isdel = 0);
    if ((i16)((i16)(l_c) == 32)) {
        {
            ({ i16 r91_ = x_notquote((i8)((i16)(l_c))); x_isdel = r91_; });
        }
    }
    if ((i16)((i16)(l_c) == 9)) {
        {
            ({ i16 r92_ = x_notquote((i8)((i16)(l_c))); x_isdel = r92_; });
        }
    }
    if ((i16)((i16)(l_c) == 59)) {
        {
            ({ i16 r93_ = x_notquote((i8)((i16)(l_c))); x_isdel = r93_; });
        }
    }
    if ((i16)((i16)(l_c) == 10)) {
        {
            ({ i16 r94_ = x_notquote((i8)((i16)(l_c))); x_isdel = r94_; });
        }
    }
    return x_isdel;
    return 0;
}

i16 x_notquote(i8 l_c)
{
    (x_g_ptr = x_lineptr);
    (x_isdel = 1);
    if ((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, -1)))) == (i16)(l_c))) {
        {
            (x_g_ptr = NEAR(x_g_ptr, -1));
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_g_ptr))) == (i16)(l_c))) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) == 34) && (i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, -1)))) == 34))) {
                {
                    goto L_count;
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) == 39) && (i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, -1)))) == 39))) {
                {
                    goto L_count;
                }
            }
            else {
                {
                    goto L_out;
                }
            }
        }
    }
    L_count:;
    (x_nquotes = 0);
    (x_quotes = 0);
    (x_g_ptr2 = x_linepos);
    while ((i16)(x_g_ptr2 != x_g_ptr)) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(x_g_ptr2))) == 34) || (i16)((i16)((*(i8 *)A(x_g_ptr2))) == 39))) {
                {
                    ({ i16 *v_ = &x_nquotes; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &x_quotes; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            else {
                {
                    if ((i16)(x_nquotes == 3)) {
                        {
                            ({ i16 *v_ = &x_quotes; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                        }
                    }
                    (x_nquotes = 0);
                }
            }
            ({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    if ((i16)((i16)(x_quotes & 1) == 1)) {
        {
            (x_isdel = 0);
        }
    }
    L_out:;
    return x_isdel;
    return 0;
}

i16 x_applyop(i16 l_n)
{
    i16 l_ret;
    ({ i16 r95_ = ((i16 (*)(void))A((*(struct S_oper *)A(NEAR(AD(x_opertab), (l_n) * 16))).m_fn))(); l_ret = r95_; });
    (x_flag32b7 = 1);
    return l_ret;
    return 0;
}

i16 x_isoper(void)
{
    (x_opfound = 0);
    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_opname), x_g_count))) = 32);
        }
    }
    (x_g_ptr = AD(x_opname));
    ((*(i8 *)A(x_g_ptr)) = (*(i8 *)A(x_lineptr)));
    if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 42) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) == 42))) {
        {
            ((*(i8 *)A(NEAR(x_g_ptr, 1))) = 42);
            (x_dblstar = 1);
        }
    }
    else {
        if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 60) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) == 60))) {
            {
                return 0;
            }
        }
        else {
            if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 62) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) == 62))) {
                {
                    return 0;
                }
            }
        }
    }
    (x_opend = 0);
    (x_opidx = 0);
    while ((i16)((i16)(x_opfound == 0) && (i16)(x_opend == 0))) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_name), 0)))) == (i16)((*(i8 *)A(NEAR(AD(x_opname), 0))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_name), 1)))) == (i16)((*(i8 *)A(NEAR(AD(x_opname), 1))))))) {
                {
                    (x_opfound = 1);
                }
            }
            if ((i16)(x_opfound == 0)) {
                {
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_name), 0)))) == 0)) {
                        {
                            (x_opend = 1);
                        }
                    }
                    ({ i16 *v_ = &x_opidx; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
        }
    }
    if ((i16)(x_opend == 0)) {
        {
            ({ i16 r96_ = x_notquote((i8)((i16)((*(i8 *)A(x_lineptr))))); x_g_count = r96_; });
            if ((i16)(x_g_count == 0)) {
                {
                    (x_opfound = 0);
                }
            }
            if ((i16)((i16)((i16)((i16)(x_opstart) != 0) && (i16)((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_num == 3)) && (i16)((i16)(x_needval == 1) || (i16)(x_valsp == AD(x_valstk))))) {
                {
                    (x_opfound = 0);
                }
            }
        }
    }
    return x_opfound;
    return 0;
}

i16 x_iswordop(void)
{
    (x_opfound = 0);
    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_opname), x_g_count))) = 32);
        }
    }
    (x_g_ptr = AD(x_opname));
    ((*(i8 *)A(x_g_ptr)) = (*(i8 *)A(x_lineptr)));
    (x_isword = 0);
    if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 46) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 3)))) == 46))) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 46);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ({ i8 r98_ = (i8)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); i8 *l97_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l97_ = r98_; });
            ({ i8 r100_ = (i8)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); i8 *l99_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l99_ = r100_; });
            ((*(i8 *)A(x_g_ptr)) = 46);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            (x_isword = 1);
        }
    }
    else {
        if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 46) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 4)))) == 46))) {
            {
                ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 46);
                ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                ({ i8 r102_ = (i8)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); i8 *l101_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l101_ = r102_; });
                ({ i8 r104_ = (i8)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); i8 *l103_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l103_ = r104_; });
                ({ i8 r106_ = (i8)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); i8 *l105_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l105_ = r106_; });
                ((*(i8 *)A(x_g_ptr)) = 46);
                ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                (x_isword = 1);
            }
        }
        else {
            if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 46) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 5)))) == 46))) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 46);
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ i8 r108_ = (i8)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); i8 *l107_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l107_ = r108_; });
                    ({ i8 r110_ = (i8)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); i8 *l109_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l109_ = r110_; });
                    ({ i8 r112_ = (i8)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); i8 *l111_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l111_ = r112_; });
                    ({ i8 r114_ = (i8)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); i8 *l113_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l113_ = r114_; });
                    ((*(i8 *)A(x_g_ptr)) = 46);
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    (x_isword = 1);
                }
            }
            else {
                if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 60) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) == 60))) {
                    {
                        ((*(i8 *)A(x_g_ptr)) = (*(i8 *)A(x_lineptr)));
                        ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        ((*(i8 *)A(x_g_ptr)) = (*(i8 *)A(x_lineptr)));
                        ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        (x_isword = 1);
                    }
                }
                else {
                    if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 62) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) == 62))) {
                        {
                            ((*(i8 *)A(x_g_ptr)) = (*(i8 *)A(x_lineptr)));
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ((*(i8 *)A(x_g_ptr)) = (*(i8 *)A(x_lineptr)));
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            (x_isword = 1);
                        }
                    }
                }
            }
        }
    }
    if ((i16)(x_isword == 1)) {
        {
            (x_opend = 0);
            (x_opidx = 0);
            while ((i16)((i16)(x_opfound == 0) && (i16)(x_opend == 0))) {
                {
                    if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_name), 0)))) == (i16)((*(i8 *)A(NEAR(AD(x_opname), 0))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_name), 1)))) == (i16)((*(i8 *)A(NEAR(AD(x_opname), 1)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_name), 2)))) == (i16)((*(i8 *)A(NEAR(AD(x_opname), 2)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_name), 3)))) == (i16)((*(i8 *)A(NEAR(AD(x_opname), 3)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_name), 4)))) == (i16)((*(i8 *)A(NEAR(AD(x_opname), 4)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_name), 5)))) == (i16)((*(i8 *)A(NEAR(AD(x_opname), 5))))))) {
                        {
                            (x_opfound = 1);
                        }
                    }
                    if ((i16)(x_opfound == 0)) {
                        {
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_oper *)A(NEAR(AD(x_opertab), (x_opidx) * 16))).m_name), 0)))) == 0)) {
                                {
                                    (x_opend = 1);
                                }
                            }
                            ({ i16 *v_ = &x_opidx; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                }
            }
        }
    }
    return x_opfound;
    return 0;
}

i16 x_opopen(void)
{
    ({ i16 *v_ = &x_parens; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    return 0;
    return 0;
}

i16 x_opadd(void)
{
    i16 l_ret;
    ({ i16 r115_ = x_popval(); l_ret = r115_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_g_ptr = x_valsp);
            ({ i16 r116_ = x_popval(); l_ret = r116_; });
            if ((i16)(l_ret != 1)) {
                {
                    (x_fcarry = 0);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((i16)((i16)((*(i8 *)A(x_valsp))) & 255)));
                            (x_itemp2 = (u16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 255)));
                            (x_fbyte = (u16)((u16)(x_itemp + x_itemp2) + x_fcarry));
                            ((*(i8 *)A(x_valsp)) = (i8)((u16)(x_fbyte & 255)));
                            if ((i16)(x_fbyte > 255)) {
                                {
                                    (x_fcarry = 1);
                                }
                            }
                            else {
                                {
                                    (x_fcarry = 0);
                                }
                            }
                            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opsub(void)
{
    i16 l_ret;
    ({ i16 r117_ = x_popval(); l_ret = r117_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_g_ptr = x_valsp);
            ({ i16 r118_ = x_popval(); l_ret = r118_; });
            if ((i16)(l_ret != 1)) {
                {
                    (x_borrow = 0);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((i16)((i16)((*(i8 *)A(x_valsp))) & 255)));
                            (x_itemp2 = (u16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 255)));
                            (x_fbyte = (u16)((u16)(x_itemp - x_itemp2) - x_borrow));
                            ((*(i8 *)A(x_valsp)) = (i8)((u16)(x_fbyte & 255)));
                            if ((i16)(x_fbyte > 255)) {
                                {
                                    (x_borrow = 1);
                                }
                            }
                            else {
                                {
                                    (x_borrow = 0);
                                }
                            }
                            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opmul(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    x_clrval();
    (x_g_ptr = x_valsp);
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    ({ i16 r119_ = x_popval(); l_ret = r119_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_multcand = x_valsp);
            (x_product = AD(x_value));
            ({ i16 r120_ = x_popval(); l_ret = r120_; });
            if ((i16)(l_ret != 1)) {
                {
                    (x_multplr = x_valsp);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_work1 = (u16)((*(i8 *)A(x_multplr))));
                            for ((x_g_index = 0); (i16)(x_g_index != 8); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    if ((i16)((u16)(x_work1 & 1) == 1)) {
                                        {
                                            (x_fcarry = 0);
                                            (x_g_ptr2 = x_multcand);
                                            (x_symp = x_product);
                                            for ((x_g_index2 = 0); (i16)(x_g_index2 != 20); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    (x_itemp = (u16)((i16)((i16)((*(i8 *)A(x_g_ptr2))) & 255)));
                                                    (x_itemp2 = (u16)((i16)((i16)((*(i8 *)A(x_symp))) & 255)));
                                                    (x_work2 = (u16)((u16)(x_itemp + x_itemp2) + x_fcarry));
                                                    ((*(i8 *)A(x_symp)) = (i8)((u16)(x_work2 & 255)));
                                                    if ((i16)(x_work2 > 255)) {
                                                        {
                                                            (x_fcarry = 1);
                                                        }
                                                    }
                                                    else {
                                                        {
                                                            (x_fcarry = 0);
                                                        }
                                                    }
                                                    ({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                    ({ ptr *v_ = &x_symp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                }
                                            }
                                        }
                                    }
                                    (x_g_ptr2 = x_multcand);
                                    (x_fcarry = 0);
                                    for ((x_g_index2 = 0); (i16)(x_g_index2 != 20); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_work2 = (u16)((i16)((i16)((*(i8 *)A(x_g_ptr2))) & 255)));
                                            (x_work2 = (u16)(SHL_u16(x_work2, (u16)(1)) | x_fcarry));
                                            ((*(i8 *)A(x_g_ptr2)) = (i8)((u16)(x_work2 & 255)));
                                            if ((i16)((u16)(x_work2 & 256) == 256)) {
                                                {
                                                    (x_fcarry = 1);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_fcarry = 0);
                                                }
                                            }
                                            ({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        }
                                    }
                                    (x_work1 = (u16)(SHR_u16(x_work1, (u16)(1)) & 127));
                                }
                            }
                            ({ ptr *v_ = &x_multplr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(x_valsp)) = (*(i8 *)A(x_product)));
                            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_product; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opdiv(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    x_clrval();
    ({ i16 r121_ = x_popval(); l_ret = r121_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_divisor = x_valsp);
            ({ i16 r122_ = x_popval(); l_ret = r122_; });
            if ((i16)(l_ret != 1)) {
                {
                    (x_dividend = x_valsp);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (*(i8 *)A(x_dividend)));
                            ({ ptr *v_ = &x_dividend; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    (x_dividend = AD(x_value));
                    (x_work2 = 0);
                    (x_g_ptr = x_divisor);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((*(i8 *)A(x_g_ptr))));
                            ({ i16 r124_ = 255; u16 *l123_ = &x_itemp; *l123_ = (u16)(*l123_ & 255); });
                            ({ u16 r126_ = x_itemp; u16 *l125_ = &x_work2; *l125_ = (u16)(*l125_ | r126_); });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    if ((i16)((i16)(x_work2 == 0) && (i16)((i16)(x_pass) == 2))) {
                        {
                            x_errdiv();
                            (l_ret = 1);
                        }
                    }
                    else {
                        {
                            (x_g_ptr = x_dividend);
                            (x_fcarry = 0);
                            for ((x_g_count = 0); (i16)(x_g_count != 11); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_work2 = (u16)((*(i8 *)A(x_g_ptr))));
                                    ({ i16 r128_ = 255; u16 *l127_ = &x_work2; *l127_ = (u16)(*l127_ & 255); });
                                    (x_work2 = (u16)(SHL_u16(x_work2, (u16)(1)) | x_fcarry));
                                    ((*(i8 *)A(x_g_ptr)) = (i8)(x_work2));
                                    if ((i16)((u16)(x_work2 & 256) == 256)) {
                                        {
                                            (x_fcarry = 1);
                                        }
                                    }
                                    else {
                                        {
                                            (x_fcarry = 0);
                                        }
                                    }
                                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                }
                            }
                            (x_quotient = NEAR(AD(x_value), 20));
                            (x_divbytes = 10);
                            (x_divbits = 8);
                            do {
                                {
                                    (x_g_ptr = x_divisor);
                                    (x_g_ptr2 = x_dividend);
                                    (x_borrow = 0);
                                    for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(x_g_ptr2, 10)))));
                                            ({ i16 r130_ = 255; u16 *l129_ = &x_itemp; *l129_ = (u16)(*l129_ & 255); });
                                            (x_itemp2 = (u16)((*(i8 *)A(x_g_ptr))));
                                            ({ i16 r132_ = 255; u16 *l131_ = &x_itemp2; *l131_ = (u16)(*l131_ & 255); });
                                            (x_work2 = (u16)((u16)(x_itemp - x_itemp2) - x_borrow));
                                            if ((i16)(x_work2 > 255)) {
                                                {
                                                    (x_borrow = 1);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_borrow = 0);
                                                }
                                            }
                                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                            ({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        }
                                    }
                                    if ((i16)(x_work2 <= 255)) {
                                        {
                                            (x_g_ptr = x_divisor);
                                            (x_g_ptr2 = x_dividend);
                                            (x_borrow = 0);
                                            for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_g_ptr2, 10)))));
                                                    ({ i16 r134_ = 255; u16 *l133_ = &x_itemp; *l133_ = (u16)(*l133_ & 255); });
                                                    (x_itemp2 = (u16)((*(i8 *)A(x_g_ptr))));
                                                    ({ i16 r136_ = 255; u16 *l135_ = &x_itemp2; *l135_ = (u16)(*l135_ & 255); });
                                                    (x_work2 = (u16)((u16)(x_itemp - x_itemp2) - x_borrow));
                                                    ((*(i8 *)A(NEAR(x_g_ptr2, 10))) = (i8)(x_work2));
                                                    if ((i16)(x_work2 > 255)) {
                                                        {
                                                            (x_borrow = 1);
                                                        }
                                                    }
                                                    else {
                                                        {
                                                            (x_borrow = 0);
                                                        }
                                                    }
                                                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                    ({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                }
                                            }
                                            ({ i16 r138_ = 1; i8 *l137_ = &(*(i8 *)A(x_quotient)); *l137_ = (i8)((i16)((i16)(*l137_) | r138_)); });
                                        }
                                    }
                                    if ((i16)(({ i16 r140_ = 1; i16 *l139_ = &x_divbits; *l139_ = (i16)(*l139_ - r140_); }) == 0)) {
                                        {
                                            (x_divbits = 8);
                                            ({ i16 *v_ = &x_divbytes; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                        }
                                    }
                                    if ((i16)(x_divbytes == 0)) {
                                        {
                                            break;
                                        }
                                    }
                                    else {
                                        {
                                            (x_g_ptr2 = x_dividend);
                                            (x_fcarry = 0);
                                            for ((x_g_index2 = 0); (i16)(x_g_index2 != 20); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    (x_work2 = (u16)((*(i8 *)A(x_g_ptr2))));
                                                    ({ i16 r142_ = 255; u16 *l141_ = &x_work2; *l141_ = (u16)(*l141_ & 255); });
                                                    (x_work2 = (u16)(SHL_u16(x_work2, (u16)(1)) | x_fcarry));
                                                    ((*(i8 *)A(x_g_ptr2)) = (i8)(x_work2));
                                                    if ((i16)((u16)(x_work2 & 256) == 256)) {
                                                        {
                                                            (x_fcarry = 1);
                                                        }
                                                    }
                                                    else {
                                                        {
                                                            (x_fcarry = 0);
                                                        }
                                                    }
                                                    ({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                }
                                            }
                                            (x_symp = x_quotient);
                                            (x_fcarry = 0);
                                            for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    (x_work2 = (u16)((*(i8 *)A(x_symp))));
                                                    ({ i16 r144_ = 255; u16 *l143_ = &x_work2; *l143_ = (u16)(*l143_ & 255); });
                                                    (x_work2 = (u16)(SHL_u16(x_work2, (u16)(1)) | x_fcarry));
                                                    ((*(i8 *)A(x_symp)) = (i8)(x_work2));
                                                    if ((i16)((u16)(x_work2 & 256) == 256)) {
                                                        {
                                                            (x_fcarry = 1);
                                                        }
                                                    }
                                                    else {
                                                        {
                                                            (x_fcarry = 0);
                                                        }
                                                    }
                                                    ({ ptr *v_ = &x_symp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                }
                                            }
                                        }
                                    }
                                }
                            } while ((i16)(x_divbytes != 0));
                            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(x_valsp)) = (*(i8 *)A(x_quotient)));
                                    ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ ptr *v_ = &x_quotient; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_oppow(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    (x_powsp = x_valsp);
    ({ i16 r145_ = x_popval(); l_ret = r145_; });
    if ((i16)(l_ret == 1)) {
        {
            goto L_out;
        }
    }
    (x_powexp = x_valsp);
    ({ i16 r146_ = x_popval(); l_ret = r146_; });
    if ((i16)(l_ret == 1)) {
        {
            goto L_out;
        }
    }
    (x_powbase = x_valsp);
    (x_g_char = (i8)((i16)((i16)((*(i8 *)A(x_powexp))) & 255)));
    if ((i16)((i16)(x_g_char) == 0)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 1);
            for ((x_g_count = 0); (i16)(x_g_count != 9); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                }
            }
        }
    }
    if ((i16)((i16)(x_g_char) == 1)) {
        {
            (x_valsp = x_powexp);
        }
    }
    if ((i16)((i16)((i16)(x_g_char) != 0) && (i16)((i16)(x_g_char) != 1))) {
        {
            (x_g_ptr = x_powbase);
            (x_g_ptr2 = x_powexp);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(x_g_ptr2)) = (*(i8 *)A(x_g_ptr)));
                    ({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            (x_valsp = x_powsp);
            ({ i16 r148_ = 1; i8 *l147_ = &x_g_char; *l147_ = (i8)((i16)((i16)(*l147_) - r148_)); });
            while ((i16)((i16)(x_g_char) != 0)) {
                {
                    (x_g_ptr = x_powbase);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(x_valsp)) = (*(i8 *)A(x_g_ptr)));
                            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    x_opmul();
                    ({ i16 r150_ = 1; i8 *l149_ = &x_g_char; *l149_ = (i8)((i16)((i16)(*l149_) - r150_)); });
                }
            }
            (x_valsp = x_powbase);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(x_valsp)) = (*(i8 *)A(x_powexp)));
                    ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ ptr *v_ = &x_powexp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
        }
    }
    L_out:;
    return l_ret;
    return 0;
}

i16 x_opplus(void)
{
    return 0;
    return 0;
}

i16 x_opneg(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r151_ = x_popval(); l_ret = r151_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_g_ptr = x_valsp);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(x_g_ptr)) = (i8)((i16)~((*(i8 *)A(x_g_ptr)))));
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            (x_borrow = 256);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_fbyte = (u16)((i16)((i16)((*(i8 *)A(x_valsp))) & 255)));
                    if ((i16)(x_borrow > 255)) {
                        {
                            ({ u16 *v_ = &x_fbyte; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
                        }
                    }
                    ((*(i8 *)A(x_valsp)) = (i8)((u16)(x_fbyte & 255)));
                    if ((i16)(x_fbyte > 255)) {
                        {
                            (x_borrow = 256);
                        }
                    }
                    else {
                        {
                            (x_borrow = 0);
                        }
                    }
                    ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opnot(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r152_ = x_popval(); l_ret = r152_; });
    if ((i16)(l_ret != 1)) {
        {
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(x_valsp)) = (i8)((i16)~((*(i8 *)A(x_valsp)))));
                    ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            (x_flag328f = 1);
        }
    }
    return l_ret;
    return 0;
}

i16 x_opand(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r153_ = x_popval(); l_ret = r153_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_g_ptr = x_valsp);
            ({ i16 r154_ = x_popval(); l_ret = r154_; });
            if ((i16)(l_ret != 1)) {
                {
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(x_valsp)) = (i8)((i16)((i16)((i16)((*(i8 *)A(x_valsp))) & (i16)((*(i8 *)A(x_g_ptr)))) & 255)));
                            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opor(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r155_ = x_popval(); l_ret = r155_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_g_ptr = x_valsp);
            ({ i16 r156_ = x_popval(); l_ret = r156_; });
            if ((i16)(l_ret != 1)) {
                {
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(x_valsp)) = (i8)((i16)((i16)((i16)((*(i8 *)A(x_valsp))) | (i16)((*(i8 *)A(x_g_ptr)))) & 255)));
                            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opxor(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r157_ = x_popval(); l_ret = r157_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_g_ptr = x_valsp);
            ({ i16 r158_ = x_popval(); l_ret = r158_; });
            if ((i16)(l_ret != 1)) {
                {
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(x_valsp)) = (i8)((i16)((i16)((i16)((*(i8 *)A(x_valsp))) ^ (i16)((*(i8 *)A(x_g_ptr)))) & 255)));
                            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opeq(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r159_ = x_opsub(); l_ret = r159_; });
    if ((i16)(l_ret != 1)) {
        {
            ({ i16 r160_ = x_iszero(); x_g_count = r160_; });
            if ((i16)(x_g_count == 1)) {
                {
                    x_pushtrue();
                }
            }
            else {
                {
                    x_pushfals();
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opgt(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r161_ = x_opsub(); l_ret = r161_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_g_ptr = NEAR(x_valsp, -10));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_g_ptr, 9)))));
            if ((u16)(x_itemp & 128)) {
                {
                    x_pushfals();
                }
            }
            else {
                {
                    ({ i16 r162_ = x_iszero(); x_g_count = r162_; });
                    if ((i16)(x_g_count == 1)) {
                        {
                            x_pushfals();
                        }
                    }
                    else {
                        {
                            x_pushtrue();
                        }
                    }
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_oplt(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r163_ = x_opsub(); l_ret = r163_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_g_ptr = NEAR(x_valsp, -10));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_g_ptr, 9)))));
            if ((i16)!((u16)(x_itemp & 128))) {
                {
                    x_pushfals();
                }
            }
            else {
                {
                    x_pushtrue();
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opugt(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r164_ = x_popval(); l_ret = r164_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_g_ptr = x_valsp);
            ({ i16 r165_ = x_popval(); l_ret = r165_; });
            if ((i16)(l_ret != 1)) {
                {
                    (x_borrow = 0);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((i16)((i16)((*(i8 *)A(x_valsp))) & 255)));
                            (x_itemp2 = (u16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 255)));
                            (x_fbyte = (u16)((u16)(x_itemp - x_itemp2) - x_borrow));
                            ((*(i8 *)A(x_valsp)) = (i8)((u16)(x_fbyte & 255)));
                            if ((i16)(x_fbyte > 255)) {
                                {
                                    (x_borrow = 1);
                                }
                            }
                            else {
                                {
                                    (x_borrow = 0);
                                }
                            }
                            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    if ((i16)(x_borrow == 1)) {
                        {
                            x_pushfals();
                        }
                    }
                    else {
                        {
                            ({ i16 r166_ = x_iszero(); x_g_count = r166_; });
                            if ((i16)(x_g_count == 1)) {
                                {
                                    x_pushfals();
                                }
                            }
                            else {
                                {
                                    x_pushtrue();
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opult(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r167_ = x_popval(); l_ret = r167_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_g_ptr = x_valsp);
            ({ i16 r168_ = x_popval(); l_ret = r168_; });
            if ((i16)(l_ret != 1)) {
                {
                    (x_borrow = 0);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((i16)((i16)((*(i8 *)A(x_valsp))) & 255)));
                            (x_itemp2 = (u16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 255)));
                            (x_fbyte = (u16)((u16)(x_itemp - x_itemp2) - x_borrow));
                            ((*(i8 *)A(x_valsp)) = (i8)((u16)(x_fbyte & 255)));
                            if ((i16)(x_fbyte > 255)) {
                                {
                                    (x_borrow = 1);
                                }
                            }
                            else {
                                {
                                    (x_borrow = 0);
                                }
                            }
                            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    if ((i16)(x_borrow == 0)) {
                        {
                            x_pushfals();
                        }
                    }
                    else {
                        {
                            ({ i16 r169_ = x_iszero(); x_g_count = r169_; });
                            if ((i16)(x_g_count == 1)) {
                                {
                                    x_pushfals();
                                }
                            }
                            else {
                                {
                                    x_pushtrue();
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opshr(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r170_ = x_popval(); l_ret = r170_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_shiftp = x_valsp);
            (x_shifts = (i16)((*(i8 *)A(x_valsp))));
            ({ i16 r171_ = x_popval(); l_ret = r171_; });
            if ((i16)(l_ret != 1)) {
                {
                    while ((i16)(x_shifts != 0)) {
                        {
                            (x_g_ptr = x_valsp);
                            (x_g_ptr = NEAR(NEAR(x_g_ptr, 10), -1));
                            (x_fcarry = 0);
                            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(x_g_ptr))));
                                    ({ i16 r173_ = 255; u16 *l172_ = &x_itemp; *l172_ = (u16)(*l172_ & 255); });
                                    (x_work2 = (u16)(SHR_u16(x_itemp, (u16)(1)) | x_fcarry));
                                    ((*(i8 *)A(x_g_ptr)) = (i8)(x_work2));
                                    if ((i16)((u16)(x_itemp & 1) == 1)) {
                                        {
                                            (x_fcarry = 128);
                                        }
                                    }
                                    else {
                                        {
                                            (x_fcarry = 0);
                                        }
                                    }
                                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                }
                            }
                            ({ i16 *v_ = &x_shifts; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                        }
                    }
                    (x_valsp = x_shiftp);
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opshl(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r174_ = x_popval(); l_ret = r174_; });
    if ((i16)(l_ret != 1)) {
        {
            (x_shiftp = x_valsp);
            (x_shifts = (i16)((*(i8 *)A(x_valsp))));
            ({ i16 r175_ = x_popval(); l_ret = r175_; });
            if ((i16)(l_ret != 1)) {
                {
                    while ((i16)(x_shifts != 0)) {
                        {
                            (x_fcarry = 0);
                            (x_g_ptr = x_valsp);
                            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(x_g_ptr))));
                                    ({ i16 r177_ = 255; u16 *l176_ = &x_itemp; *l176_ = (u16)(*l176_ & 255); });
                                    (x_work2 = (u16)(SHL_u16(x_itemp, (u16)(1)) | x_fcarry));
                                    ((*(i8 *)A(x_g_ptr)) = (i8)(x_work2));
                                    if ((i16)((u16)(x_work2 & 256) == 256)) {
                                        {
                                            (x_fcarry = 1);
                                        }
                                    }
                                    else {
                                        {
                                            (x_fcarry = 0);
                                        }
                                    }
                                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                }
                            }
                            ({ i16 *v_ = &x_shifts; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                        }
                    }
                    (x_valsp = x_shiftp);
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_opmod(void)
{
    i16 l_ret;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0)) {
        {
            x_erradd();
        }
    }
    ({ i16 r178_ = x_opdiv(); l_ret = r178_; });
    if ((i16)(l_ret != 1)) {
        {
            ({ i16 r179_ = x_popval(); l_ret = r179_; });
            if ((i16)(l_ret != 1)) {
                {
                    (x_g_ptr = NEAR(AD(x_value), 10));
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(x_valsp)) = (i8)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 255)));
                            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_ophibyte(void)
{
    i16 l_ret;
    ({ i16 r180_ = x_popval(); l_ret = r180_; });
    if ((i16)(l_ret != 1)) {
        {
            ((*(i8 *)A(NEAR(AD(x_oplost1), x_opnum))) = (i8)((i16)((i16)((*(i8 *)A(x_valsp))) & 255)));
            ((*(i8 *)A(x_valsp)) = (*(i8 *)A(NEAR(x_valsp, 1))));
            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            if ((i16)((i16)((i16)(x_opt15e5) == 1) && (i16)((i16)(x_flag160d) == 1))) {
                {
                    ((*(i8 *)A(x_valsp)) = (*(i8 *)A(NEAR(x_valsp, 1))));
                    ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_count = 0); (i16)(x_g_count != 9); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                        }
                    }
                }
            }
            ((*(i8 *)A(NEAR(AD(x_ophigh), x_opnum))) = 1);
        }
    }
    return l_ret;
    return 0;
}

i16 x_oplobyte(void)
{
    i16 l_ret;
    ({ i16 r181_ = x_popval(); l_ret = r181_; });
    if ((i16)(l_ret != 1)) {
        {
            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            if ((i16)((i16)((i16)(x_opt15e5) == 1) && (i16)((i16)(x_flag160d) == 1))) {
                {
                    ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_count = 0); (i16)(x_g_count != 9); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                        }
                    }
                }
            }
            ((*(i8 *)A(NEAR(AD(x_oplow), x_opnum))) = 1);
        }
    }
    return l_ret;
    return 0;
}

i16 x_opupbyte(void)
{
    i16 l_ret;
    ({ i16 r182_ = x_popval(); l_ret = r182_; });
    if ((i16)(l_ret != 1)) {
        {
            ((*(i8 *)A(NEAR(AD(x_oplost1), x_opnum))) = (i8)((i16)((i16)((*(i8 *)A(x_valsp))) & 255)));
            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ((*(i8 *)A(NEAR(AD(x_oplost2), x_opnum))) = (i8)((i16)((i16)((*(i8 *)A(x_valsp))) & 255)));
            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
            ((*(i8 *)A(x_valsp)) = (*(i8 *)A(NEAR(x_valsp, 2))));
            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            if ((i16)((i16)((i16)(x_opt15e5) == 1) && (i16)((i16)(x_flag160d) == 1))) {
                {
                    ((*(i8 *)A(x_valsp)) = (*(i8 *)A(NEAR(x_valsp, 3))));
                    ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_count = 0); (i16)(x_g_count != 9); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                        }
                    }
                }
            }
            ((*(i8 *)A(NEAR(AD(x_opupper), x_opnum))) = 1);
        }
    }
    return l_ret;
    return 0;
}

i16 x_opclose(void)
{
    return 1;
    return 0;
}

i16 x_popval(void)
{
    i16 l_ret;
    (l_ret = 0);
    if ((i16)(x_valsp != AD(x_tokbuf))) {
        {
            ({ i16 r184_ = 10; ptr *l183_ = &x_valsp; *l183_ = NEAR(*l183_, -(r184_)); });
        }
    }
    else {
        {
            (l_ret = 1);
        }
    }
    return l_ret;
    return 0;
}

i16 x_iszero(void)
{
    x_popval();
    (x_work2 = 0);
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i16 r186_ = (i16)((i16)((*(i8 *)A(x_valsp))) & 255); u16 *l185_ = &x_work2; *l185_ = (u16)(*l185_ | (u16)(r186_)); });
            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    if ((i16)(x_work2 == 0)) {
        {
            (x_work2 = 1);
        }
    }
    else {
        {
            (x_work2 = 0);
        }
    }
    return (i16)(x_work2);
    return 0;
}

i16 x_pushtrue(void)
{
    x_popval();
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(x_valsp)) = (-1));
            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    return 0;
}

i16 x_pushfals(void)
{
    x_popval();
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(x_valsp)) = 0);
            ({ ptr *v_ = &x_valsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    return 0;
}

i16 x_getterm(void)
{
    i16 l_ret;
    (l_ret = 0);
    (x_tryhex = 0);
    (x_g_ptr = AD(x_tokbuf));
    (x_g_char = (*(i8 *)A(x_g_ptr)));
    if ((i16)((i16)((i16)((i16)(x_opt15ec) != 0) && (i16)((i16)(x_g_char) == 46)) && (i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) == 32))) {
        {
            (x_g_char = 36);
            ((*(i8 *)A(x_g_ptr)) = 36);
        }
    }
    if ((i16)((i16)(x_g_char) == 42)) {
        {
            ({ i8 r187_ = (x_g_char = 36); (*(i8 *)A(x_g_ptr)) = r187_; });
        }
    }
    if ((i16)((i16)((i16)(x_g_char) == 39) || (i16)((i16)(x_g_char) == 34))) {
        {
            goto L_number;
        }
    }
    if ((i16)((i16)((i16)((i16)(x_flag329f) == 1) && (i16)((i16)((i16)((i16)(x_g_char) == 37) || (i16)((i16)(x_g_char) == 64)) || (i16)((i16)(x_g_char) == 36))) && (i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) != 32))) {
        {
            goto L_number;
        }
    }
    if ((i16)((i16)((i16)((i16)(x_opt15f9) == 2) && (i16)((i16)(x_g_char) == 37)) && (i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) != 32))) {
        {
            goto L_number;
        }
    }
    if ((i16)((i16)((i16)(x_opt15d1) == 1) && (i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 1)))) == 39))) {
        {
            goto L_number;
        }
    }
    (x_g_count = 0);
    L_copy:;
    ({ i8 r188_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r188_; });
    if ((i16)((i16)(x_g_char) != 32)) {
        {
            ((*(i8 *)A(NEAR(AD(x_symbuf), x_g_count))) = x_g_char);
            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            goto L_copy;
        }
    }
    while ((i16)(x_g_count <= 33)) {
        {
            ((*(i8 *)A(NEAR(AD(x_symbuf), ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 0);
        }
    }
    ((*(i8 *)A(NEAR(AD(x_symbuf), ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 0);
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_symbuf), 0)))) == (i16)(x_locchar)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_symbuf), 1)))) != 0)) || (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, -2)))) == (i16)(x_locchar)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_symbuf), 1)))) != 0)))) {
        {
            goto L_symbol;
        }
    }
    (x_g_char = (*(i8 *)A(NEAR(AD(x_tokbuf), 0))));
    if ((i16)((i16)((i16)(x_g_char) >= 48) && (i16)((i16)(x_g_char) <= 57))) {
        {
            goto L_number;
        }
    }
    L_symbol:;
    if ((i16)((i16)((i16)((i16)((i16)(x_flag1603) == 0) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, -2)))) & 223) == 72)) && (i16)(NEAR(x_g_ptr, -2) != AD(x_tokbuf))) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_tokbuf), 0)))) != (i16)(x_locchar)))) {
        {
            (x_tryhex = 1);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                }
            }
            ({ i16 r189_ = x_getnum(); l_ret = r189_; });
            if ((i16)(l_ret == 1)) {
                {
                    goto L_out;
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_numptr))) != 32)) {
                {
                    (x_tryhex = 1);
                }
            }
            if ((i16)((i16)((i16)(x_tryhex) == 0) && (i16)((i16)(x_pass) == 1))) {
                {
                    goto L_count;
                }
            }
            if ((i16)((i16)((i16)(x_tryhex) == 0) && (i16)((i16)(x_pass) == 2))) {
                {
                    ({ i16 r190_ = x_lookup(AD(x_symbuf)); x_symfound = r190_; });
                    if ((i16)(x_symfound == 1)) {
                        {
                            x_errhex();
                            (l_ret = 1);
                            goto L_out;
                        }
                    }
                    (x_symfound = 1);
                    ((*(i8 *)A(NEAR(AD(x_undefd), x_opnum))) = 0);
                    goto L_count;
                }
            }
            (x_tryhex = 0);
        }
    }
    ({ i16 r191_ = x_lookup(AD(x_symbuf)); x_symfound = r191_; });
    if ((i16)(x_symfound != 0)) {
        {
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symb2d), x_opnum)))) != 0)) {
                {
                    x_clrval();
                    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_seg), x_g_count))));
                        }
                    }
                }
            }
            else {
                if ((i16)!((i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f2d) & 2))) {
                    {
                        for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_val), x_g_count))));
                            }
                        }
                    }
                }
                else {
                    {
                        for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                            }
                        }
                    }
                }
            }
            if ((i16)((i16)(x_firstseg) == 1)) {
                {
                    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_valseg), x_g_count))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_seg), x_g_count))));
                        }
                    }
                    ({ i16 r193_ = 1; i8 *l192_ = &x_firstseg; *l192_ = (i8)((i16)((i16)(*l192_) + r193_)); });
                }
            }
            else {
                {
                    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_valseg), x_g_count)))) != (i16)((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_seg), x_g_count)))))) {
                                {
                                    x_errseg();
                                    (l_ret = 1);
                                    goto L_out;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    else {
        {
            if ((i16)((i16)((i16)(x_pass) == 2) || (i16)((i16)(x_flag32b5) != 0))) {
                {
                    goto L_number;
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_valseg), x_g_count))) = (*(i8 *)A(NEAR(AD(x_locseg), x_g_count))));
                }
            }
            ({ i16 r195_ = 1; i8 *l194_ = &x_firstseg; *l194_ = (i8)((i16)((i16)(*l194_) + r195_)); });
        }
    }
    ({ i16 r196_ = ({ i16 *v_ = &x_nterms; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; }); x_g_count = r196_; });
    if ((i16)(x_symfound != 0)) {
        {
            if ((i16)(x_g_count == 1)) {
                {
                    if ((i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f2d) & 1)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_symflag), x_opnum))) = 1);
                        }
                    }
                }
            }
            else {
                {
                    if ((i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f2d) & 1)) {
                        {
                            ({ i16 r198_ = 1; i8 *l197_ = &(*(i8 *)A(NEAR(AD(x_symflag), x_opnum))); *l197_ = (i8)((i16)((i16)(*l197_) ^ r198_)); });
                        }
                    }
                }
            }
        }
    }
    goto L_out;
    L_number:;
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
        }
    }
    if ((i16)((i16)((i16)(x_flag32b6) != 0) && (i16)((i16)(x_flag32cd) != 0))) {
        {
            (x_flag32b6 = 0);
            ({ i16 r199_ = x_getnum(); l_ret = r199_; });
            (x_flag32b6 = 1);
        }
    }
    else {
        {
            ({ i16 r200_ = x_getnum(); l_ret = r200_; });
        }
    }
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_numptr))) != 32) && (i16)((i16)((*(i8 *)A(x_numptr))) != 0)) && (i16)((i16)(x_flag32b6) == 0))) {
        {
            x_errundef();
        }
    }
    if ((i16)(l_ret != 1)) {
        {
            L_count:;
            ({ i16 r201_ = ({ i16 *v_ = &x_nterms; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; }); x_g_count = r201_; });
        }
    }
    L_out:;
    return l_ret;
    return 0;
}

i16 x_getnum(void)
{
    i16 l_ret;
    (x_numptr = AD(x_tokbuf));
    if ((i16)((i16)(x_flag32cd) != 0)) {
        {
            (x_symfound = 0);
        }
    }
    (x_g_char = (*(i8 *)A(x_numptr)));
    if ((i16)((i16)((i16)(x_g_char) == 39) || (i16)((i16)(x_g_char) == 34))) {
        {
            ({ i16 r202_ = x_getstr(); l_ret = r202_; });
            goto L_out;
        }
    }
    if ((i16)((i16)((i16)(x_opt15f9) == 2) && (i16)((i16)(x_g_char) == 37))) {
        {
            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ({ i16 r203_ = x_gethex(); l_ret = r203_; });
            goto L_out;
        }
    }
    if ((i16)((i16)(x_flag329f) == 1)) {
        {
            if ((i16)((i16)(x_g_char) == 37)) {
                {
                    ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ i16 r204_ = x_getbin(); l_ret = r204_; });
                    goto L_out;
                }
            }
            if ((i16)((i16)(x_g_char) == 64)) {
                {
                    ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ i16 r205_ = x_getoct(); l_ret = r205_; });
                    goto L_out;
                }
            }
            if ((i16)((i16)(x_g_char) == 36)) {
                {
                    ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ i16 r206_ = x_gethex(); l_ret = r206_; });
                    goto L_out;
                }
            }
        }
    }
    if ((i16)((i16)((i16)(x_opt15d1) == 1) && (i16)((i16)((*(i8 *)A(NEAR(x_numptr, 1)))) == 39))) {
        {
            (x_g_char = (i8)((i16)((i16)((*(i8 *)A(x_numptr))) & 223)));
            ({ i16 r208_ = 2; ptr *l207_ = &x_numptr; *l207_ = NEAR(*l207_, r208_); });
            if ((i16)((i16)(x_g_char) == 66)) {
                {
                    ({ i16 r209_ = x_getbin(); l_ret = r209_; });
                    goto L_out;
                }
            }
            if ((i16)((i16)((i16)(x_g_char) == 79) || (i16)((i16)(x_g_char) == 81))) {
                {
                    ({ i16 r210_ = x_getoct(); l_ret = r210_; });
                    goto L_out;
                }
            }
            if ((i16)((i16)(x_g_char) == 68)) {
                {
                    ({ i16 r211_ = x_getdec(); l_ret = r211_; });
                    goto L_out;
                }
            }
            if ((i16)((i16)(x_g_char) == 72)) {
                {
                    ({ i16 r212_ = x_gethex(); l_ret = r212_; });
                    goto L_out;
                }
            }
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)(x_opt15d0) == 1) || (i16)((i16)(x_opt15d5) == 1)) || (i16)((i16)(x_opt15d6) == 1)) || (i16)((i16)(x_opt15d7) == 1)) || (i16)((i16)(x_opt15d8) == 1)) || (i16)((i16)(x_opt15d2) == 1)) || (i16)((i16)(x_opt15d3) == 1)) || (i16)((i16)(x_opt15e5) == 1)) || (i16)((i16)(x_opt15e6) == 1)) || (i16)((i16)(x_opt15e9) == 1))) {
        {
            while ((i16)((i16)((i16)(x_g_char) != 32) && (i16)((i16)(x_g_char) != 58))) {
                {
                    ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    (x_g_char = (*(i8 *)A(x_numptr)));
                }
            }
            if ((i16)((i16)(x_g_char) == 58)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_symb32), x_opnum))) = 1);
                    if ((i16)((i16)(x_radix == 0) && (i16)(x_defradix == 0))) {
                        {
                            while ((i16)((i16)(x_g_char) != 32)) {
                                {
                                    ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    (x_g_char = (*(i8 *)A(x_numptr)));
                                }
                            }
                            (x_g_char = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_numptr, -1)))) & 223)));
                            (x_numptr = AD(x_tokbuf));
                            if ((i16)((i16)(x_g_char) == 72)) {
                                {
                                    ({ i16 r213_ = x_gethex(); l_ret = r213_; });
                                }
                            }
                            else {
                                if ((i16)((i16)(x_g_char) == 66)) {
                                    {
                                        ({ i16 r214_ = x_getbin(); l_ret = r214_; });
                                    }
                                }
                                else {
                                    if ((i16)((i16)((i16)(x_g_char) == 79) || (i16)((i16)(x_g_char) == 81))) {
                                        {
                                            ({ i16 r215_ = x_getoct(); l_ret = r215_; });
                                        }
                                    }
                                    else {
                                        {
                                            ({ i16 r216_ = x_getdec(); l_ret = r216_; });
                                        }
                                    }
                                }
                            }
                        }
                    }
                    else {
                        {
                            (x_numptr = AD(x_tokbuf));
                            while ((i16)((i16)(x_g_char) != 32)) {
                                {
                                    ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    (x_g_char = (*(i8 *)A(x_numptr)));
                                }
                            }
                            (x_g_char = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_numptr, -1)))) & 223)));
                            (x_numptr = AD(x_tokbuf));
                            switch ((i16)(x_g_char)) {
                                {
                                    case 66:;
                                    ({ i16 r217_ = x_getbin(); l_ret = r217_; });
                                    break;
                                    case 79:;
                                    case 81:;
                                    ({ i16 r218_ = x_getoct(); l_ret = r218_; });
                                    break;
                                    case 68:;
                                    ({ i16 r219_ = x_getdec(); l_ret = r219_; });
                                    break;
                                    case 72:;
                                    ({ i16 r220_ = x_gethex(); l_ret = r220_; });
                                    break;
                                    default:;
                                    if ((i16)(x_radix == 16)) {
                                        {
                                            ({ i16 r221_ = x_gethex(); l_ret = r221_; });
                                        }
                                    }
                                    else {
                                        if ((i16)(x_radix == 10)) {
                                            {
                                                ({ i16 r222_ = x_getdec(); l_ret = r222_; });
                                            }
                                        }
                                        else {
                                            if ((i16)(x_radix == 2)) {
                                                {
                                                    ({ i16 r223_ = x_getbin(); l_ret = r223_; });
                                                }
                                            }
                                            else {
                                                if ((i16)(x_radix == 8)) {
                                                    {
                                                        ({ i16 r224_ = x_getoct(); l_ret = r224_; });
                                                    }
                                                }
                                                else {
                                                    {
                                                        x_errbase();
                                                        (l_ret = 1);
                                                        goto L_out;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if ((i16)((i16)((i16)((i16)((i16)(x_opt15d2) == 1) || (i16)((i16)(x_opt15e5) == 1)) || (i16)((i16)(x_opt15e6) == 1)) || (i16)((i16)(x_opt15e9) == 1))) {
                        {
                            (x_g_char = 0);
                            for ((x_g_count = 1); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ({ i8 r226_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); i8 *l225_ = &x_g_char; *l225_ = (i8)((i16)((i16)(*l225_) | (i16)(r226_))); });
                                }
                            }
                            if ((i16)((i16)(x_g_char) != 0)) {
                                {
                                    x_errbig();
                                }
                            }
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_flag38a2), x_opnum))) = 1);
                    if ((i16)((i16)(x_firstseg) == 1)) {
                        {
                            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_valseg), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                                }
                            }
                        }
                    }
                    ({ i16 r228_ = 1; i8 *l227_ = &x_firstseg; *l227_ = (i8)((i16)((i16)(*l227_) + r228_)); });
                    x_clrval();
                }
            }
            else {
                {
                    (x_numptr = AD(x_tokbuf));
                }
            }
        }
    }
    if ((i16)(x_defradix == 0)) {
        {
            (x_g_ptr = x_numptr);
            while ((i16)((i16)((*(i8 *)A(x_numptr))) != 32)) {
                {
                    ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            (x_g_char = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_numptr, -1)))) & 223)));
            (x_numptr = x_g_ptr);
            if ((i16)((i16)(x_g_char) == 72)) {
                {
                    ({ i16 r229_ = x_gethex(); l_ret = r229_; });
                    goto L_out;
                }
            }
            else {
                if ((i16)((i16)(x_g_char) == 66)) {
                    {
                        ({ i16 r230_ = x_getbin(); l_ret = r230_; });
                        goto L_out;
                    }
                }
                else {
                    if ((i16)((i16)((i16)(x_g_char) == 79) || (i16)((i16)(x_g_char) == 81))) {
                        {
                            ({ i16 r231_ = x_getoct(); l_ret = r231_; });
                            goto L_out;
                        }
                    }
                    else {
                        {
                            ({ i16 r232_ = x_getdec(); l_ret = r232_; });
                            goto L_out;
                        }
                    }
                }
            }
        }
    }
    (x_g_ptr = x_numptr);
    while ((i16)((i16)((*(i8 *)A(x_numptr))) != 32)) {
        {
            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    (x_g_char = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_numptr, -1)))) & 223)));
    (x_numptr = x_g_ptr);
    switch (x_defradix) {
        {
            case 0:;
            ({ i16 r233_ = x_getdec(); l_ret = r233_; });
            goto L_out;
            case 16:;
            ({ i16 r234_ = x_gethex(); l_ret = r234_; });
            goto L_out;
            case 2:;
            ({ i16 r235_ = x_getbin(); l_ret = r235_; });
            goto L_out;
            case 8:;
            ({ i16 r236_ = x_getoct(); l_ret = r236_; });
            goto L_out;
        }
    }
    switch ((i16)(x_g_char)) {
        {
            case 66:;
            ({ i16 r237_ = x_getbin(); l_ret = r237_; });
            goto L_out;
            case 79:;
            case 81:;
            ({ i16 r238_ = x_getoct(); l_ret = r238_; });
            goto L_out;
            case 68:;
            ({ i16 r239_ = x_getdec(); l_ret = r239_; });
            goto L_out;
            case 72:;
            ({ i16 r240_ = x_gethex(); l_ret = r240_; });
            goto L_out;
        }
    }
    x_errbase();
    (l_ret = 1);
    L_out:;
    return l_ret;
    return 0;
}

i16 x_getbin(void)
{
    i16 l_ret;
    i16 l_ndigits;
    (l_ndigits = 0);
    (l_ret = 0);
    (x_g_char = (*(i8 *)A(x_numptr)));
    while ((i16)((i16)((i16)((i16)((i16)(x_g_char) != 66) && (i16)((i16)(x_g_char) != 98)) && (i16)((i16)(x_g_char) != 32)) && (i16)((i16)(x_g_char) != 58))) {
        {
            ({ i16 *v_ = &l_ndigits; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_fcarry = 0);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))));
                    (x_itemp = (u16)(SHL_u16(x_itemp, (u16)(1)) | x_fcarry));
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (i8)((u16)(x_itemp & 255)));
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
            if ((i16)((i16)((i16)(x_g_char) == 48) || (i16)((i16)(x_g_char) == 49))) {
                {
                    ({ i16 r242_ = (i16)((i16)(x_g_char) - 48); i8 *l241_ = &(*(i8 *)A(NEAR(AD(x_value), 0))); *l241_ = (i8)((i16)((i16)(*l241_) | r242_)); });
                }
            }
            else {
                {
                    if ((i16)((i16)((i16)(x_flag32b6) == 0) && (i16)((i16)(x_flag32cd) == 0))) {
                        {
                            x_errundef();
                            (l_ret = 1);
                        }
                    }
                    goto L_done;
                }
            }
            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            (x_g_char = (*(i8 *)A(x_numptr)));
        }
    }
    if ((i16)((i16)(x_g_char) != 32)) {
        {
            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    L_done:;
    if ((i16)((i16)((i16)(x_flag32b6) == 0) && (i16)(l_ndigits == 0))) {
        {
            x_errundef();
            (l_ret = 1);
        }
    }
    return l_ret;
    return 0;
}

i16 x_getoct(void)
{
    i16 l_ret;
    i16 l_ndigits;
    (l_ndigits = 0);
    (l_ret = 0);
    (x_g_char = (*(i8 *)A(x_numptr)));
    while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char) != 81) && (i16)((i16)(x_g_char) != 113)) && (i16)((i16)(x_g_char) != 79)) && (i16)((i16)(x_g_char) != 111)) && (i16)((i16)(x_g_char) != 32)) && (i16)((i16)(x_g_char) != 58))) {
        {
            ({ i16 *v_ = &l_ndigits; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_fcarry = 0);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((u16)(SHL_i16((*(i8 *)A(NEAR(AD(x_value), x_g_count))), (u16)(3))) | x_fcarry));
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (i8)(x_itemp));
                    (x_fcarry = (u16)(SHR_u16(x_itemp, (u16)(8)) & 7));
                }
            }
            if ((i16)((i16)((i16)(x_g_char) >= 48) && (i16)((i16)(x_g_char) <= 55))) {
                {
                    ({ i16 r244_ = (i16)((i16)(x_g_char) - 48); i8 *l243_ = &(*(i8 *)A(NEAR(AD(x_value), 0))); *l243_ = (i8)((i16)((i16)(*l243_) | r244_)); });
                }
            }
            else {
                {
                    if ((i16)((i16)((i16)(x_flag32b6) == 0) && (i16)((i16)(x_flag32cd) == 0))) {
                        {
                            x_errundef();
                            (l_ret = 1);
                        }
                    }
                    goto L_done;
                }
            }
            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            (x_g_char = (*(i8 *)A(x_numptr)));
        }
    }
    if ((i16)((i16)(x_g_char) != 32)) {
        {
            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    L_done:;
    if ((i16)((i16)((i16)(x_flag32b6) == 0) && (i16)(l_ndigits == 0))) {
        {
            x_errundef();
            (l_ret = 1);
        }
    }
    return l_ret;
    return 0;
}

i16 x_gethex(void)
{
    i16 l_ret;
    i16 l_ndigits;
    (l_ndigits = 0);
    (l_ret = 0);
    ({ i8 r245_ = x_letter((i8)((i16)((*(i8 *)A(x_numptr))))); x_g_char = r245_; });
    if ((i16)((i16)((i16)(x_g_char) == 72) && (i16)!((i16)((i16)((i16)((*(i8 *)A(NEAR(x_numptr, 1)))) == 32) || (i16)((i16)((*(i8 *)A(NEAR(x_numptr, 1)))) == 58))))) {
        {
            goto L_digit;
        }
    }
    while ((i16)((i16)((i16)((i16)((i16)(x_g_char) != 72) && (i16)((i16)(x_g_char) != 32)) && (i16)((i16)(x_g_char) != 58)) && (i16)((i16)(x_g_char) != 10))) {
        {
            L_digit:;
            ({ i16 *v_ = &l_ndigits; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_fcarry = 0);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((u16)(SHL_i16((*(i8 *)A(NEAR(AD(x_value), x_g_count))), (u16)(4))) | x_fcarry));
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (i8)(x_itemp));
                    (x_fcarry = (u16)(SHR_u16(x_itemp, (u16)(8)) & 15));
                }
            }
            if ((i16)((i16)(x_g_char) < 48)) {
                {
                    if ((i16)((i16)(x_tryhex) == 1)) {
                        {
                            goto L_done;
                        }
                    }
                    else {
                        {
                            if ((i16)((i16)((i16)(x_flag32b6) == 0) && (i16)((i16)(x_flag32cd) == 0))) {
                                {
                                    x_errundef();
                                    (l_ret = 1);
                                }
                            }
                            goto L_done;
                        }
                    }
                }
            }
            ({ i16 r247_ = 48; i8 *l246_ = &x_g_char; *l246_ = (i8)((i16)((i16)(*l246_) - r247_)); });
            if ((i16)((i16)(x_g_char) > 9)) {
                {
                    ({ i16 r249_ = 7; i8 *l248_ = &x_g_char; *l248_ = (i8)((i16)((i16)(*l248_) - r249_)); });
                    if ((i16)((i16)(x_g_char) < 10)) {
                        {
                            if ((i16)((i16)(x_tryhex) == 1)) {
                                {
                                    goto L_done;
                                }
                            }
                            else {
                                {
                                    if ((i16)((i16)((i16)(x_flag32b6) == 0) && (i16)((i16)(x_flag32cd) == 0))) {
                                        {
                                            x_errundef();
                                            (l_ret = 1);
                                        }
                                    }
                                    goto L_done;
                                }
                            }
                        }
                    }
                }
            }
            if ((i16)((i16)(x_g_char) > 15)) {
                {
                    if ((i16)((i16)(x_tryhex) == 1)) {
                        {
                            goto L_done;
                        }
                    }
                    else {
                        {
                            if ((i16)((i16)((i16)(x_flag32b6) == 0) && (i16)((i16)(x_flag32cd) == 0))) {
                                {
                                    x_errundef();
                                    (l_ret = 1);
                                }
                            }
                            goto L_done;
                        }
                    }
                }
            }
            ((*(i8 *)A(NEAR(AD(x_value), 0))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) | (i16)(x_g_char))));
            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ({ i8 r250_ = x_letter((i8)((i16)((*(i8 *)A(x_numptr))))); x_g_char = r250_; });
        }
    }
    if ((i16)((i16)(x_g_char) != 32)) {
        {
            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    (x_tryhex = 0);
    L_done:;
    if ((i16)((i16)((i16)((i16)((i16)(x_tryhex) == 0) && (i16)((i16)(x_flag32b6) == 0)) && (i16)(l_ndigits == 0)) && (i16)((i16)(x_flag32cd) == 0))) {
        {
            x_errundef();
            (l_ret = 1);
        }
    }
    return l_ret;
    return 0;
}

i16 x_getstr(void)
{
    i8 l_c1;
    i8 l_c2;
    i16 l_i;
    i16 l_ret;
    (l_ret = 0);
    if ((i16)((i16)(x_flag3290) == 1)) {
        {
            if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_numptr))) == 39) && (i16)((i16)((*(i8 *)A(NEAR(x_numptr, 3)))) == 39)) || (i16)((i16)((i16)((*(i8 *)A(x_numptr))) == 34) && (i16)((i16)((*(i8 *)A(NEAR(x_numptr, 3)))) == 34)))) {
                {
                    ({ i8 r251_ = x_letter((i8)((i16)((*(i8 *)A(NEAR(x_numptr, 1)))))); l_c1 = r251_; });
                    ({ i8 r252_ = x_letter((i8)((i16)((*(i8 *)A(NEAR(x_numptr, 2)))))); l_c2 = r252_; });
                    if ((i16)((i16)((i16)(l_c1) == 83) && (i16)((i16)(l_c2) == 80))) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_strbuf), 0))) = 32);
                            ((*(i8 *)A(NEAR(AD(x_strbuf), 1))) = (-1));
                            ({ i16 r254_ = 4; ptr *l253_ = &x_numptr; *l253_ = NEAR(*l253_, r254_); });
                            goto L_done;
                        }
                    }
                    if ((i16)((i16)((i16)(l_c1) == 72) && (i16)((i16)(l_c2) == 84))) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_strbuf), 0))) = 9);
                            ((*(i8 *)A(NEAR(AD(x_strbuf), 1))) = (-1));
                            ({ i16 r256_ = 4; ptr *l255_ = &x_numptr; *l255_ = NEAR(*l255_, r256_); });
                            goto L_done;
                        }
                    }
                    if ((i16)((i16)((i16)(l_c1) == 76) && (i16)((i16)(l_c2) == 70))) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_strbuf), 0))) = 10);
                            ((*(i8 *)A(NEAR(AD(x_strbuf), 1))) = (-1));
                            ({ i16 r258_ = 4; ptr *l257_ = &x_numptr; *l257_ = NEAR(*l257_, r258_); });
                            goto L_done;
                        }
                    }
                    if ((i16)((i16)((i16)(l_c1) == 67) && (i16)((i16)(l_c2) == 82))) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_strbuf), 0))) = 13);
                            ((*(i8 *)A(NEAR(AD(x_strbuf), 1))) = (-1));
                            ({ i16 r260_ = 4; ptr *l259_ = &x_numptr; *l259_ = NEAR(*l259_, r260_); });
                            goto L_done;
                        }
                    }
                    if ((i16)((i16)((i16)(l_c1) == 78) && (i16)((i16)(l_c2) == 76))) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_strbuf), 0))) = 0);
                            ((*(i8 *)A(NEAR(AD(x_strbuf), 1))) = (-1));
                            ({ i16 r262_ = 4; ptr *l261_ = &x_numptr; *l261_ = NEAR(*l261_, r262_); });
                            goto L_done;
                        }
                    }
                }
            }
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_numptr))) == 39)) {
        {
            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            (l_i = 0);
            if ((i16)((i16)(x_flag1604) != 0)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_strbuf), l_i))) = (*(i8 *)A(x_numptr)));
                    ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    switch ((i16)((*(i8 *)A(x_numptr)))) {
                        {
                            case 32:;
                            if ((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(x_numptr, 1)))) == 10) || (i16)((i16)((*(i8 *)A(NEAR(x_numptr, 1)))) == 9)) || (i16)((i16)((*(i8 *)A(NEAR(x_numptr, 1)))) == 32)) || (i16)((i16)((*(i8 *)A(NEAR(x_numptr, 1)))) == 42)) || (i16)((i16)((*(i8 *)A(NEAR(x_numptr, 1)))) == 59))) {
                                {
                                    while ((i16)((i16)((*(i8 *)A(x_numptr))) != 0)) {
                                        {
                                            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        }
                                    }
                                    goto L_strend;
                                }
                            }
                            break;
                            case 10:;
                            case 9:;
                            case 42:;
                            case 59:;
                            while ((i16)((i16)((*(i8 *)A(x_numptr))) != 0)) {
                                {
                                    ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                }
                            }
                            goto L_strend;
                        }
                    }
                    L_more:;
                    while ((i16)((i16)((i16)((*(i8 *)A(x_numptr))) != 0) && (i16)((i16)((*(i8 *)A(x_numptr))) != 39))) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_strbuf), l_i))) = (*(i8 *)A(x_numptr)));
                            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    if ((i16)((i16)((*(i8 *)A(x_numptr))) == 39)) {
                        {
                            if ((i16)((i16)((*(i8 *)A(NEAR(x_numptr, 1)))) == 39)) {
                                {
                                    ({ i8 r263_ = (*(i8 *)A(({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (*(i8 *)A(NEAR(AD(x_strbuf), l_i))) = r263_; });
                                    ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    goto L_more;
                                }
                            }
                            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    L_strend:;
                    ((*(i8 *)A(NEAR(AD(x_strbuf), l_i))) = (-1));
                }
            }
            else {
                {
                    while ((i16)((i16)((*(i8 *)A(x_numptr))) != 0)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_strbuf), l_i))) = (*(i8 *)A(x_numptr)));
                            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_strbuf), (i16)(l_i - 1))))) != 39)) {
                        {
                            x_errascd();
                            (l_ret = 1);
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_strbuf), (i16)(l_i - 1)))) = (-1));
                }
            }
        }
    }
    else {
        if ((i16)((i16)((*(i8 *)A(x_numptr))) == 34)) {
            {
                ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                (l_i = 0);
                while ((i16)((i16)((*(i8 *)A(x_numptr))) != 0)) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_strbuf), l_i))) = (*(i8 *)A(x_numptr)));
                        ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    }
                }
                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_strbuf), (i16)(l_i - 1))))) != 34)) {
                    {
                        x_errascd();
                        (l_ret = 1);
                    }
                }
                ((*(i8 *)A(NEAR(AD(x_strbuf), (i16)(l_i - 1)))) = (-1));
            }
        }
    }
    L_done:;
    if ((i16)((i16)(x_highbit) != 0)) {
        {
            for ((x_g_index = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_strbuf), x_g_index)))) & 255) != 255); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i16 r265_ = 128; i8 *l264_ = &(*(i8 *)A(NEAR(AD(x_strbuf), x_g_index))); *l264_ = (i8)((i16)((i16)(*l264_) | r265_)); });
                }
            }
        }
    }
    for ((x_g_index = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_strbuf), x_g_index)))) & 255) != 255); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_strbuf), x_g_index))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_strbuf), x_g_index)))) & (i16)(x_andmask)) | (i16)(x_ormask))));
        }
    }
    if ((i16)((i16)(x_flag3282) == 1)) {
        {
            ((*(i8 *)A(NEAR(AD(x_value), 0))) = (*(i8 *)A(NEAR(AD(x_strbuf), 0))));
        }
    }
    else {
        {
            for ((x_g_index = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_strbuf), x_g_index)))) & 255) != 255); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ;
                }
            }
            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
            (l_i = 0);
            while ((i16)(x_g_index != (-1))) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), l_i))) = (*(i8 *)A(NEAR(AD(x_strbuf), x_g_index))));
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                }
            }
            while ((i16)(l_i < 10)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 0);
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_getdec(void)
{
    return x_getdec2();
    return 0;
}

i16 x_getdec2(void)
{
    i16 l_ret;
    i16 l_ndigits;
    (l_ndigits = 0);
    (l_ret = 0);
    (x_g_char = (*(i8 *)A(x_numptr)));
    while ((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char) != 32) && (i16)((i16)(x_g_char) != 68)) && (i16)((i16)(x_g_char) != 100)) && (i16)((i16)(x_g_char) != 58)) && (i16)((i16)(x_g_char) != 46))) {
        {
            ({ i16 *v_ = &l_ndigits; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_carryx2 = 0);
            (x_carryx8 = 0);
            (x_carrysum = 0);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))));
                    ({ i16 r267_ = 255; u16 *l266_ = &x_itemp; *l266_ = (u16)(*l266_ & 255); });
                    (x_itemp = (u16)(SHL_u16(x_itemp, (u16)(1)) | x_carryx2));
                    if ((i16)((u16)(x_itemp & 256) == 256)) {
                        {
                            (x_carryx2 = 1);
                        }
                    }
                    else {
                        {
                            (x_carryx2 = 0);
                        }
                    }
                    ({ i16 r269_ = 255; u16 *l268_ = &x_itemp; *l268_ = (u16)(*l268_ & 255); });
                    (x_itemp2 = (u16)(SHL_u16(x_itemp, (u16)(2)) | x_carryx8));
                    (x_carryx8 = SHR_u16(x_itemp2, (u16)(8)));
                    ({ i16 r271_ = 255; u16 *l270_ = &x_itemp2; *l270_ = (u16)(*l270_ & 255); });
                    (x_fbyte = (u16)((u16)(x_itemp + x_itemp2) + x_carrysum));
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (i8)(x_fbyte));
                    (x_carrysum = SHR_u16(x_fbyte, (u16)(8)));
                }
            }
            if ((i16)((i16)((i16)(x_g_char) < 48) || (i16)((i16)(x_g_char) > 57))) {
                {
                    if ((i16)((i16)((i16)(x_flag32b6) == 0) && (i16)((i16)(x_flag32cd) == 0))) {
                        {
                            x_errundef();
                            (l_ret = 1);
                        }
                    }
                    break;
                }
            }
            (x_fcarry = (u16)((i16)((i16)(x_g_char) - 48)));
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))));
                    (x_itemp = (u16)((u16)(x_itemp & 255) + x_fcarry));
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (i8)(x_itemp));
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
            ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            (x_g_char = (*(i8 *)A(x_numptr)));
        }
    }
    if ((i16)((i16)(x_g_char) == 46)) {
        {
            while ((i16)((i16)((i16)((*(i8 *)A(x_numptr))) != 32) && (i16)((i16)((*(i8 *)A(x_numptr))) != 58))) {
                {
                    ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
        }
    }
    else {
        if ((i16)((i16)(x_g_char) != 32)) {
            {
                ({ ptr *v_ = &x_numptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            }
        }
    }
    L_done:;
    if ((i16)((i16)((i16)((i16)(x_flag32b6) == 0) && (i16)(l_ndigits == 0)) && (i16)((i16)(x_flag32cd) == 0))) {
        {
            x_errundef();
            (l_ret = 1);
        }
    }
    return l_ret;
    return 0;
}

i16 x_erradd(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_expr_1));
        }
    }
    return 0;
}

void setup_expr(void)
{
}
