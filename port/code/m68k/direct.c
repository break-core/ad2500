// Made by port/translate.py from src/m68k/direct.c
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
extern ptr x_cursym;
extern ptr x_cursym2;
extern i8 x_equseg[];
extern i8 x_symb32[];
extern i8 x_symbit1[];
extern i8 x_symbit8[];
extern i8 x_symb10[];
extern i8 x_symb20[];
extern i8 x_symkind[];
extern i16 x_nexts;
extern i8 x_absmode;
extern i8 x_signok;
extern i8 x_chk32;
extern i8 x_strbuf[];
extern u16 x_borrow;
extern i16 x_radix;
extern i16 x_defradix;
extern i8 x_opt15d0;
extern i8 x_opt15d2;
extern i8 x_opt15d5;
extern i8 x_opt15d6;
extern i8 x_opt15d7;
extern i8 x_opt15d8;
extern i8 x_opt15de;
extern i8 x_opt15fe;
extern i8 x_g_char4;
extern u16 x_blkcount;
extern i8 x_modopen;
extern i8 x_modmore;
extern i8 x_ismodule;
extern i8 x_modname[];
extern i32 x_modbeg;
extern i32 x_modnext;
extern i8 x_symsout;
extern i8 x_linkopts[];
extern i8 x_hasentry;
extern i8 x_enttype;
extern i8 x_entsect;
extern i8 x_entseg[];
extern i8 x_entval[];
extern i8 x_fillchar;
extern i8 x_recsize;
extern i8 x_lstmode2;
extern i8 x_lstmac;
extern i8 x_condlst;
extern i8 x_asclst;
extern i8 x_xrefcols;
extern i8 x_flag3268;
extern i8 x_macfirst;
extern ptr x_macframe;
extern ptr x_macargp;
extern i8 x_fewparms;
extern i8 x_delimset;
extern i8 x_delim1;
extern i8 x_delim2;
extern i8 x_commch;
extern i8 x_incomm;
extern ptr x_argp;
extern i8 x_highbit;
extern i8 x_flag1602;
extern i8 x_flag15f6;
extern i8 x_flag1603;
extern i8 x_flag1606;
extern i8 x_flag1611;
extern i8 x_flag1616;
extern i8 x_flag327a;
extern i8 x_flag3282;
extern i8 x_flag32b5;
extern i8 x_flag32b6;
extern i8 x_flag32b7;
extern i8 x_flag32c8;
extern i8 x_flag32cd;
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
DATA i8 t_direct_1[] = {73, 110, 116, 101, 114, 110, 97, 108, 32, 78, 101, 115, 116, 101, 100, 32, 83, 101, 99, 116, 105, 111, 110, 115, 32, 69, 114, 114, 111, 114, 10, 0};
DATA i8 t_direct_2[] = {73, 76, 76, 69, 71, 65, 76, 32, 68, 73, 82, 69, 67, 84, 73, 86, 69, 32, 73, 78, 32, 77, 73, 67, 82, 79, 83, 79, 70, 84, 32, 82, 69, 76, 32, 70, 79, 82, 77, 65, 84, 0};
DATA i8 t_direct_3[] = {79, 82, 71, 39, 83, 32, 67, 65, 78, 78, 79, 84, 32, 66, 69, 32, 85, 83, 69, 68, 32, 65, 76, 79, 78, 71, 32, 87, 73, 84, 72, 32, 83, 69, 67, 84, 73, 79, 78, 32, 79, 70, 70, 83, 69, 84, 32, 77, 79, 68, 73, 70, 73, 69, 82, 83, 0};
DATA i8 t_direct_4[] = {79, 82, 71, 39, 83, 32, 67, 65, 78, 78, 79, 84, 32, 66, 69, 32, 85, 83, 69, 68, 32, 65, 76, 79, 78, 71, 32, 87, 73, 84, 72, 32, 83, 69, 67, 84, 73, 79, 78, 32, 73, 78, 68, 73, 82, 69, 67, 84, 32, 77, 79, 68, 73, 70, 73, 69, 82, 83, 0};
extern i8 x_exitmsg[80];
extern struct S_direct x_eqdir;
static const struct S_direct first_eqdir = {{61, 0}, 0, 1, 0};

i16 x_finddir(void)
{
    ptr l_p;
    ptr l_dir;
    i16 l_i;
    i16 l_letter;
    i16 l_found;
    ptr l_word;
    (l_found = 0);
    (l_word = AD(x_value));
    if ((i16)((i16)((*(i8 *)A(l_word))) == 46)) {
        {
            ({ ptr *v_ = &l_word; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    (x_g_char = (*(i8 *)A(l_word)));
    if ((i16)((i16)((i16)(x_g_char) == 61) && (i16)((i16)((*(i8 *)A(NEAR(l_word, 1)))) == 0))) {
        {
            (l_found = 1);
            (l_dir = AD(x_eqdir));
        }
    }
    else {
        {
            if ((i16)((i16)((i16)(x_g_char) < 65) || (i16)((i16)(x_g_char) > 90))) {
                {
                    goto L_done;
                }
            }
            (l_letter = (i16)((i16)(x_g_char) - 65));
            (l_dir = (*(ptr *)A(NEAR(AD(x_dirtab), (l_letter) * 4))));
            while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_direct *)A(l_dir)).m_name), 0)))) != 0) && (i16)(l_found != 1))) {
                {
                    (l_p = l_word);
                    (l_i = 0);
                    while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_direct *)A(l_dir)).m_name), l_i)))) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_direct *)A(l_dir)).m_name), l_i)))) == (i16)((*(i8 *)A(l_p)))))) {
                        {
                            ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            ({ ptr *v_ = &l_p; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_direct *)A(l_dir)).m_name), l_i)))) == 0) && (i16)((i16)((*(i8 *)A(l_p))) == 0))) {
                        {
                            (l_found = 1);
                        }
                    }
                    else {
                        {
                            ({ ptr *v_ = &l_dir; ptr o_ = (*v_); (*v_) = NEAR((*v_), 14); o_; });
                        }
                    }
                }
            }
        }
    }
    if ((i16)(l_found == 1)) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1) && (i16)((i16)((*(struct S_direct *)A(l_dir)).m_skip) != 0))) {
                {
                    (x_noopnd = 1);
                }
            }
            else {
                {
                    ((i16 (*)(void))A((*(struct S_direct *)A(l_dir)).m_fn))();
                    (x_noopnd = 1);
                }
            }
        }
    }
    L_done:;
    return l_found;
    return 0;
}

i16 x_dirincl(void)
{
    if ((i16)((i16)(x_incflag) == 1)) {
        {
            x_errincl();
        }
    }
    else {
        {
            (x_g_count = 0);
            (x_g_index = 0);
            while ((i16)(x_g_count != 1)) {
                {
                    ({ i16 r1_ = x_endword((i8)((i16)((*(i8 *)A(x_lineptr))))); x_g_count = r1_; });
                    if ((i16)(x_g_count == 0)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_index))) = (*(i8 *)A(x_lineptr)));
                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                }
            }
            ((*(i8 *)A(NEAR(AD(x_value), x_g_index))) = 0);
            if ((i16)((i16)(x_hostvms) == 0)) {
                {
                    ({ i16 r2_ = x_openraw(AD(x_value), 0); x_incfd = r2_; });
                }
            }
            else {
                {
                    ({ i16 r3_ = ({ x_nullfn3(); (i16)0; }); x_incfd = r3_; });
                }
            }
            if ((i16)(x_incfd == (-1))) {
                {
                    x_errnoinc();
                }
            }
            else {
                {
                    (x_incflag = 1);
                    ((*(i8 *)A(x_incbuf)) = 26);
                    (x_incptr = x_incbuf);
                }
            }
        }
    }
    return 0;
}

i16 x_dirlsthi(void)
{
    (x_lasthigh = 1);
    (x_flag32c8 = 1);
    x_dirbyte();
    return 0;
}

i16 x_dirbyte(void)
{
    i16 l_more;
    (l_more = 0);
    (x_flag3282 = 1);
    (x_bytefmt = 1);
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 1)));
        }
    }
    L_next:;
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 35)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 39) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 34))) {
        {
            x_immbyte();
            if ((i16)((i16)(x_flag32b7) == 0)) {
                {
                    (x_g_count = 0);
                    while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_strbuf), x_g_count)))) & 255) != 255)) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_strbuf), x_g_count))));
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    if ((i16)((i16)(x_lasthigh) != 0)) {
                        {
                            ((*(i8 *)A(NEAR(x_codeptr, -1))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_codeptr, -1)))) | 128)));
                        }
                    }
                }
            }
            else {
                {
                    x_ximmb(1);
                    x_rimmb(1);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                    (x_signok = 0);
                    ((*(i8 *)A(NEAR(AD(x_isext), 1))) = 0);
                    ((*(i8 *)A(NEAR(AD(x_symflag), 1))) = 0);
                    ((*(i8 *)A(NEAR(AD(x_oplow), 1))) = 0);
                    ((*(i8 *)A(NEAR(AD(x_ophigh), 1))) = 0);
                }
            }
        }
    }
    else {
        if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 10) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 59))) {
            {
                if ((i16)(l_more != 0)) {
                    {
                        x_errsyn();
                        return 0;
                    }
                }
                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            }
        }
        else {
            {
                x_immbyte();
                x_ximmb(1);
                x_rimmb(1);
                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                (x_signok = 0);
                ((*(i8 *)A(NEAR(AD(x_isext), 1))) = 0);
                ((*(i8 *)A(NEAR(AD(x_symflag), 1))) = 0);
                ((*(i8 *)A(NEAR(AD(x_oplow), 1))) = 0);
                ((*(i8 *)A(NEAR(AD(x_ophigh), 1))) = 0);
            }
        }
    }
    if ((i16)((i16)(x_wsflag) != 0)) {
        {
            x_skipws();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            (l_more = 1);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            goto L_next;
        }
    }
    return 0;
}

i16 x_dirword(void)
{
    i16 l_more;
    (l_more = 0);
    (x_wordfmt = 1);
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 2)));
        }
    }
    if ((i16)((i16)(x_autoeven) != 0)) {
        {
            x_alignpc(1);
        }
    }
    L_next:;
    if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 10) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 59))) {
        {
            if ((i16)(l_more != 0)) {
                {
                    x_errsyn();
                    return 0;
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    else {
        {
            x_immword();
            if ((i16)((i16)(x_lowfirst) != 0)) {
                {
                    x_xdataw(1);
                    x_rdataw(1);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                }
            }
            else {
                {
                    x_rimmw(1);
                    x_ximmw(1);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                }
            }
            (x_signok = 0);
            ((*(i8 *)A(NEAR(AD(x_isext), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symflag), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_oplow), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_ophigh), 1))) = 0);
        }
    }
    if ((i16)((i16)(x_wsflag) != 0)) {
        {
            x_skipws();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            (l_more = 1);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            goto L_next;
        }
    }
    return 0;
}

i16 x_dirwswap(void)
{
    i16 l_more;
    (l_more = 0);
    (x_wordfmt = 1);
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 2)));
        }
    }
    if ((i16)((i16)(x_autoeven) != 0)) {
        {
            x_alignpc(1);
        }
    }
    L_next:;
    if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 10) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 59))) {
        {
            if ((i16)(l_more != 0)) {
                {
                    x_errsyn();
                    return 0;
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    else {
        {
            x_immword();
            if ((i16)((i16)(x_lowfirst) == 0)) {
                {
                    x_xdataw(1);
                    x_rdataw(1);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                }
            }
            else {
                {
                    x_rimmw(1);
                    x_ximmw(1);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                }
            }
            (x_signok = 0);
            ((*(i8 *)A(NEAR(AD(x_isext), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symflag), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_oplow), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_ophigh), 1))) = 0);
        }
    }
    if ((i16)((i16)(x_wsflag) != 0)) {
        {
            x_skipws();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            (l_more = 1);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            goto L_next;
        }
    }
    return 0;
}

i16 x_dirhibit(void)
{
    (x_noaddr = 1);
    ({ i16 r4_ = x_getonoff(); x_g_count = r4_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_highbit = 1);
        }
    }
    else {
        {
            (x_highbit = 0);
        }
    }
    return 0;
}

i16 x_dirlong(void)
{
    i16 l_more;
    (l_more = 0);
    (x_wordfmt = 1);
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 4)));
        }
    }
    if ((i16)((i16)(x_autoeven) != 0)) {
        {
            if ((i16)((i16)(x_opt15d0) != 0)) {
                {
                    x_alignpc(3);
                }
            }
            else {
                {
                    x_alignpc(1);
                }
            }
        }
    }
    L_next:;
    if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 10) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 59))) {
        {
            if ((i16)(l_more != 0)) {
                {
                    x_errsyn();
                    return 0;
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    else {
        {
            x_immlong();
            if ((i16)((i16)(x_lowfirst) != 0)) {
                {
                    if ((i16)((i16)((i16)((i16)(x_opt15d5) | (i16)(x_opt15d6)) | (i16)(x_opt15d7)) | (i16)(x_opt15d8))) {
                        {
                            x_rel07(1);
                            x_ext06(1);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_valseg), 0))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_valseg), 1))));
                        }
                    }
                    else {
                        if ((i16)((i16)(x_objfmt) == 2)) {
                            {
                                x_objdat2();
                            }
                        }
                        else {
                            {
                                x_ext08(1);
                                x_rel09(1);
                                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                            }
                        }
                    }
                }
            }
            else {
                {
                    if ((i16)((i16)((i16)(x_opt15d2) != 0) && (i16)((i16)(x_opt15fe) != 0))) {
                        {
                            if ((i16)(x_isrel(1) != 0)) {
                                {
                                    x_rel16(1);
                                    x_ext14(1);
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_valseg), 0))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                                }
                            }
                            else {
                                {
                                    x_rlong(1);
                                    x_xlong(1);
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                                }
                            }
                        }
                    }
                    else {
                        {
                            x_rlong(1);
                            x_xlong(1);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                        }
                    }
                }
            }
            (x_signok = 0);
            ((*(i8 *)A(NEAR(AD(x_isext), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symflag), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_oplow), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_ophigh), 1))) = 0);
        }
    }
    if ((i16)((i16)(x_wsflag) != 0)) {
        {
            x_skipws();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            (l_more = 1);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            goto L_next;
        }
    }
    return 0;
}

i16 x_dirsix(void)
{
    i16 l_more;
    (l_more = 0);
    (x_wordfmt = 1);
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 32)));
        }
    }
    if ((i16)((i16)(x_autoeven) != 0)) {
        {
            if ((i16)((i16)(x_opt15d0) != 0)) {
                {
                    x_alignpc(3);
                }
            }
            else {
                {
                    x_alignpc(1);
                }
            }
        }
    }
    L_next:;
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 10) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 59)) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 42))) {
        {
            if ((i16)(l_more != 0)) {
                {
                    x_errsyn();
                    return 0;
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    else {
        {
            x_exprval2();
            if ((i16)((i16)(x_lowfirst) != 0)) {
                {
                    if ((i16)((i16)((i16)((i16)(x_opt15d5) | (i16)(x_opt15d6)) | (i16)(x_opt15d7)) | (i16)(x_opt15d8))) {
                        {
                            x_rel23(1);
                            x_ext26(1);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_valseg), 0))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_valseg), 1))));
                        }
                    }
                    else {
                        if ((i16)((i16)(x_objfmt) == 2)) {
                            {
                                x_objdat2();
                            }
                        }
                        else {
                            {
                                x_ext08(1);
                                x_rel09(1);
                                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                            }
                        }
                    }
                }
            }
            else {
                {
                    if ((i16)((i16)((i16)(x_opt15d2) != 0) && (i16)((i16)(x_opt15fe) != 0))) {
                        {
                            if ((i16)(x_isrel(1) != 0)) {
                                {
                                    x_rel16(1);
                                    x_ext14(1);
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_valseg), 0))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                                }
                            }
                            else {
                                {
                                    x_rlong(1);
                                    x_xlong(1);
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                                }
                            }
                        }
                    }
                    else {
                        {
                            x_rlong(1);
                            x_xlong(1);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                        }
                    }
                }
            }
            (x_signok = 0);
            ((*(i8 *)A(NEAR(AD(x_isext), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symflag), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_oplow), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_ophigh), 1))) = 0);
        }
    }
    if ((i16)((i16)(x_wsflag) != 0)) {
        {
            x_skipws();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            (l_more = 1);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            goto L_next;
        }
    }
    return 0;
}

i16 x_dirlong2(void)
{
    i16 l_more;
    (l_more = 0);
    (x_wordfmt = 1);
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 4)));
        }
    }
    if ((i16)((i16)(x_autoeven) != 0)) {
        {
            x_alignpc(1);
        }
    }
    L_next:;
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 10) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 59)) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 42))) {
        {
            if ((i16)(l_more != 0)) {
                {
                    x_errsyn();
                    return 0;
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    else {
        {
            x_immlong();
            if ((i16)((i16)(x_lowfirst) != 0)) {
                {
                    if ((i16)((i16)((i16)(x_objfmt) == 2) && (i16)(x_isrel(1) != 0))) {
                        {
                            x_objdat2();
                        }
                    }
                    else {
                        {
                            x_ext22(1);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                        }
                    }
                }
            }
            else {
                {
                    x_ext0d(1);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                }
            }
            (x_signok = 0);
            ((*(i8 *)A(NEAR(AD(x_isext), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symflag), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_oplow), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_ophigh), 1))) = 0);
        }
    }
    if ((i16)((i16)(x_wsflag) != 0)) {
        {
            x_skipws();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            (l_more = 1);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            goto L_next;
        }
    }
    return 0;
}

i16 x_dirquad(void)
{
    i16 l_more;
    (l_more = 0);
    (x_wordfmt = 1);
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 49))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 49)))) | 32)));
        }
    }
    if ((i16)((i16)(x_autoeven) != 0)) {
        {
            x_alignpc(1);
        }
    }
    L_next:;
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 10) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 59)) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 42))) {
        {
            if ((i16)(l_more != 0)) {
                {
                    x_errsyn();
                    return 0;
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    else {
        {
            x_exprval2();
            if ((i16)(x_isrel(1) != 0)) {
                {
                    x_objdat2();
                }
            }
            if ((i16)((i16)(x_lowfirst) != 0)) {
                {
                    if ((i16)((i16)((i16)(x_objfmt) == 2) && (i16)(x_isrel(1) != 0))) {
                        {
                            x_objdat2();
                        }
                    }
                    else {
                        {
                            x_ext21(1);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 4))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 5))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 6))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 7))));
                        }
                    }
                }
            }
            else {
                {
                    x_ext20(1);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 7))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 6))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 5))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 4))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                }
            }
            (x_signok = 0);
            ((*(i8 *)A(NEAR(AD(x_isext), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symflag), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_oplow), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_ophigh), 1))) = 0);
        }
    }
    if ((i16)((i16)(x_wsflag) != 0)) {
        {
            x_skipws();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            (l_more = 1);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            goto L_next;
        }
    }
    return 0;
}

i16 x_dirfloat(void)
{
    i16 l_more;
    (l_more = 0);
    (x_wordfmt = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) != 0)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 49))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 49)))) | 2)));
        }
    }
    if ((i16)((i16)(x_autoeven) != 0)) {
        {
            if ((i16)((i16)(x_opt15d0) != 0)) {
                {
                    x_alignpc(3);
                }
            }
            else {
                {
                    x_alignpc(1);
                }
            }
        }
    }
    L_next:;
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 10) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 59)) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 42))) {
        {
            if ((i16)(l_more != 0)) {
                {
                    x_errsyn();
                    return 0;
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count <= 3); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                }
            }
        }
    }
    else {
        {
            (x_fpkind = 7);
            x_getfloat();
            if ((i16)((i16)(x_lowfirst) == 0)) {
                {
                    for ((x_g_count = 3); (i16)(x_g_count >= 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_count = 0); (i16)(x_g_count <= 3); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                        }
                    }
                }
            }
            (x_signok = 0);
            ((*(i8 *)A(NEAR(AD(x_isext), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symflag), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_oplow), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_ophigh), 1))) = 0);
        }
    }
    if ((i16)((i16)(x_wsflag) != 0)) {
        {
            x_skipws();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            (l_more = 1);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            goto L_next;
        }
    }
    return 0;
}

i16 x_dirdoubl(void)
{
    i16 l_more;
    (l_more = 0);
    (x_wordfmt = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) != 0)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 49))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 49)))) | 4)));
        }
    }
    if ((i16)((i16)(x_autoeven) != 0)) {
        {
            if ((i16)((i16)(x_opt15d0) != 0)) {
                {
                    x_alignpc(3);
                }
            }
            else {
                {
                    x_alignpc(1);
                }
            }
        }
    }
    L_next:;
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 10) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 59)) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 42))) {
        {
            if ((i16)(l_more != 0)) {
                {
                    x_errsyn();
                    return 0;
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count <= 7); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                }
            }
        }
    }
    else {
        {
            (x_fpkind = 4);
            x_getfloat();
            if ((i16)((i16)(x_lowfirst) == 0)) {
                {
                    for ((x_g_count = 7); (i16)(x_g_count >= 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_count = 0); (i16)(x_g_count <= 7); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                        }
                    }
                }
            }
            (x_signok = 0);
            ((*(i8 *)A(NEAR(AD(x_isext), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_symflag), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_oplow), 1))) = 0);
            ((*(i8 *)A(NEAR(AD(x_ophigh), 1))) = 0);
        }
    }
    if ((i16)((i16)(x_wsflag) != 0)) {
        {
            x_skipws();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            (l_more = 1);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            goto L_next;
        }
    }
    return 0;
}

i16 x_dirascii(void)
{
    (x_bytefmt = 1);
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 1)));
        }
    }
    while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 124) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 10))) {
        {
            (x_g_char = (*(i8 *)A(x_lineptr)));
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            if ((i16)((i16)(x_highbit) != 0)) {
                {
                    (x_g_char = (i8)((i16)((i16)(x_g_char) | 128)));
                }
            }
            (x_g_char = (i8)((i16)((i16)((i16)(x_g_char) & (i16)(x_andmask)) | (i16)(x_ormask))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 124)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    return 0;
}

i16 x_dirfcc(void)
{
    (x_bytefmt = 1);
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 1)));
        }
    }
    (x_g_char = (*(i8 *)A(x_lineptr)));
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 10) && (i16)((i16)((*(i8 *)A(x_lineptr))) != (i16)(x_g_char)))) {
        {
            ({ i8 r6_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l5_ = &(*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l5_ = r6_; });
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == (i16)(x_g_char))) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    return 0;
}

i16 x_dirdate(void)
{
    (x_flag3282 = 1);
    (x_bytefmt = 1);
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 1)));
        }
    }
    (x_g_count = 0);
    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_datestr), x_g_count)))) != 0)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_datestr), x_g_count))));
            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    return 0;
}

i16 x_dirblkb(void)
{
    (x_macline = 1);
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 1)));
        }
    }
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    (x_symok = 1);
    x_uword();
    x_chkext(1);
    (x_itemp = (u16)(SHL_i16((*(i8 *)A(NEAR(AD(x_value), 1))), (u16)(8))));
    ({ i16 r8_ = (-256); u16 *l7_ = &x_itemp; *l7_ = (u16)(*l7_ & 65280); });
    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_value), 0)))));
    ({ i16 r10_ = 255; u16 *l9_ = &x_itemp2; *l9_ = (u16)(*l9_ & 255); });
    (x_blkcount = (u16)(x_itemp | x_itemp2));
    (x_fcarry = 0);
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))));
            ({ i16 r12_ = 255; u16 *l11_ = &x_itemp; *l11_ = (u16)(*l11_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count)))));
            ({ i16 r14_ = 255; u16 *l13_ = &x_itemp2; *l13_ = (u16)(*l13_ & 255); });
            (x_itemp = (u16)((u16)(x_itemp + x_itemp2) + x_fcarry));
            ((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count))) = (i8)(x_itemp));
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
    (x_flag32ab = 1);
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_altaddr), x_g_count))) = (*(i8 *)A(NEAR(AD(x_locctr), x_g_count))));
        }
    }
    if ((i16)((i16)(x_pass) == 1)) {
        {
            (x_g_long = (i32)(x_blkcount));
            x_addval(AD(x_locctr), x_g_long, 10);
        }
    }
    x_skipws();
    ((*(i8 *)A(NEAR(AD(x_value), 0))) = 0);
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            x_immbyte();
        }
    }
    if ((i16)(x_blkcount != 0)) {
        {
            (x_flag3294 = 1);
        }
    }
    if ((i16)((i16)(x_pass) == 2)) {
        {
            while ((i16)(x_blkcount != 0)) {
                {
                    (x_g_count = 240);
                    (x_g_char = (*(i8 *)A(NEAR(AD(x_value), 0))));
                    while ((i16)((i16)(x_blkcount != 0) && (i16)(x_g_count != 0))) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                            ({ u16 *v_ = &x_blkcount; u16 o_ = (*v_); (*v_) = (u16)((*v_) - 1); o_; });
                        }
                    }
                    (x_g_long = (i32)((i16)(((i32)LOW(x_codeptr) - (i32)LOW(x_codebuf)) / 1)));
                    x_addval(AD(x_locctr), x_g_long, 10);
                    ({ x_objrec(); (i16)0; });
                    if ((i16)(x_objerror == 1)) {
                        {
                            goto L_done;
                        }
                    }
                    (x_codeptr = x_codebuf);
                }
            }
            if ((i16)(x_codeptr != x_codebuf)) {
                {
                    (x_g_long = (i32)((i16)(((i32)LOW(x_codeptr) - (i32)LOW(x_codebuf)) / 1)));
                    x_addval(AD(x_locctr), x_g_long, 10);
                    ({ x_objrec(); (i16)0; });
                    if ((i16)(x_objerror == 1)) {
                        {
                            goto L_done;
                        }
                    }
                    (x_codeptr = x_codebuf);
                }
            }
        }
    }
    L_done:;
    ;
    return 0;
}

i16 x_dirblkw(void)
{
    (x_macline = 1);
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 2)));
        }
    }
    if ((i16)((i16)(x_autoeven) != 0)) {
        {
            x_alignpc(1);
        }
    }
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    (x_symok = 1);
    x_uword();
    x_chkext(1);
    (x_itemp = (u16)(SHL_i16((*(i8 *)A(NEAR(AD(x_value), 1))), (u16)(8))));
    ({ i16 r16_ = (-256); u16 *l15_ = &x_itemp; *l15_ = (u16)(*l15_ & 65280); });
    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_value), 0)))));
    ({ i16 r18_ = 255; u16 *l17_ = &x_itemp2; *l17_ = (u16)(*l17_ & 255); });
    (x_blkcount = (u16)(x_itemp | x_itemp2));
    ({ i16 r20_ = 1; u16 *l19_ = &x_blkcount; *l19_ = SHL_u16(*l19_, (u16)(r20_)); });
    (x_fcarry = 0);
    for ((x_g_index = 0); (i16)(x_g_index != 2); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))));
                    ({ i16 r22_ = 255; u16 *l21_ = &x_itemp; *l21_ = (u16)(*l21_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count)))));
                    ({ i16 r24_ = 255; u16 *l23_ = &x_itemp2; *l23_ = (u16)(*l23_ & 255); });
                    (x_itemp = (u16)((u16)(x_itemp + x_itemp2) + x_fcarry));
                    ((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count))) = (i8)(x_itemp));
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
    (x_flag32ab = 1);
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_altaddr), x_g_count))) = (*(i8 *)A(NEAR(AD(x_locctr), x_g_count))));
        }
    }
    if ((i16)((i16)(x_pass) == 1)) {
        {
            (x_g_long = (i32)(x_blkcount));
            x_addval(AD(x_locctr), x_g_long, 10);
        }
    }
    x_skipws();
    ((*(i8 *)A(NEAR(AD(x_value), 0))) = 0);
    ((*(i8 *)A(NEAR(AD(x_value), 1))) = 0);
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            x_immword();
            x_chkext(2);
        }
    }
    if ((i16)(x_blkcount != 0)) {
        {
            (x_flag3294 = 1);
        }
    }
    if ((i16)((i16)(x_pass) == 2)) {
        {
            while ((i16)(x_blkcount != 0)) {
                {
                    (x_g_count = 240);
                    if ((i16)((i16)(x_lowfirst) != 0)) {
                        {
                            (x_g_char = (*(i8 *)A(NEAR(AD(x_value), 0))));
                            (x_g_char2 = (*(i8 *)A(NEAR(AD(x_value), 1))));
                        }
                    }
                    else {
                        {
                            (x_g_char = (*(i8 *)A(NEAR(AD(x_value), 1))));
                            (x_g_char2 = (*(i8 *)A(NEAR(AD(x_value), 0))));
                        }
                    }
                    while ((i16)((i16)(x_blkcount != 0) && (i16)(x_g_count != 0))) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                            ({ i16 r26_ = 2; i16 *l25_ = &x_g_count; *l25_ = (i16)(*l25_ - r26_); });
                            ({ i16 r28_ = 2; u16 *l27_ = &x_blkcount; *l27_ = (u16)(*l27_ - 2); });
                        }
                    }
                    (x_g_long = (i32)((i16)(((i32)LOW(x_codeptr) - (i32)LOW(x_codebuf)) / 1)));
                    x_addval(AD(x_locctr), x_g_long, 10);
                    ({ x_objrec(); (i16)0; });
                    if ((i16)(x_objerror == 1)) {
                        {
                            goto L_done;
                        }
                    }
                    (x_codeptr = x_codebuf);
                }
            }
            if ((i16)(x_codeptr != x_codebuf)) {
                {
                    (x_g_long = (i32)((i16)(((i32)LOW(x_codeptr) - (i32)LOW(x_codebuf)) / 1)));
                    x_addval(AD(x_locctr), x_g_long, 10);
                    ({ x_objrec(); (i16)0; });
                    if ((i16)(x_objerror == 1)) {
                        {
                            goto L_done;
                        }
                    }
                    (x_codeptr = x_codebuf);
                }
            }
        }
    }
    L_done:;
    ;
    return 0;
}

i16 x_dirblkl(void)
{
    (x_macline = 1);
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 4)));
        }
    }
    if ((i16)((i16)(x_autoeven) != 0)) {
        {
            if ((i16)((i16)(x_opt15d0) != 0)) {
                {
                    x_alignpc(3);
                }
            }
            else {
                {
                    x_alignpc(1);
                }
            }
        }
    }
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    (x_symok = 1);
    x_uword();
    x_chkext(1);
    (x_itemp = (u16)(SHL_i16((*(i8 *)A(NEAR(AD(x_value), 1))), (u16)(8))));
    ({ i16 r30_ = (-256); u16 *l29_ = &x_itemp; *l29_ = (u16)(*l29_ & 65280); });
    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_value), 0)))));
    ({ i16 r32_ = 255; u16 *l31_ = &x_itemp2; *l31_ = (u16)(*l31_ & 255); });
    (x_blkcount = (u16)(x_itemp | x_itemp2));
    ({ i16 r34_ = 2; u16 *l33_ = &x_blkcount; *l33_ = SHL_u16(*l33_, (u16)(r34_)); });
    (x_fcarry = 0);
    for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))));
                    ({ i16 r36_ = 255; u16 *l35_ = &x_itemp; *l35_ = (u16)(*l35_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count)))));
                    ({ i16 r38_ = 255; u16 *l37_ = &x_itemp2; *l37_ = (u16)(*l37_ & 255); });
                    (x_itemp = (u16)((u16)(x_itemp + x_itemp2) + x_fcarry));
                    ((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count))) = (i8)(x_itemp));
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
    (x_flag32ab = 1);
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_altaddr), x_g_count))) = (*(i8 *)A(NEAR(AD(x_locctr), x_g_count))));
        }
    }
    if ((i16)((i16)(x_pass) == 1)) {
        {
            (x_g_long = (i32)(x_blkcount));
            x_addval(AD(x_locctr), x_g_long, 10);
        }
    }
    x_skipws();
    ((*(i8 *)A(NEAR(AD(x_value), 0))) = 0);
    ((*(i8 *)A(NEAR(AD(x_value), 1))) = 0);
    ((*(i8 *)A(NEAR(AD(x_value), 2))) = 0);
    ((*(i8 *)A(NEAR(AD(x_value), 3))) = 0);
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            x_skipws();
            x_immlong();
            x_chkext(2);
        }
    }
    if ((i16)(x_blkcount != 0)) {
        {
            (x_flag3294 = 1);
        }
    }
    if ((i16)((i16)(x_pass) == 2)) {
        {
            while ((i16)(x_blkcount != 0)) {
                {
                    (x_g_count = 240);
                    if ((i16)((i16)(x_lowfirst) != 0)) {
                        {
                            (x_g_char = (*(i8 *)A(NEAR(AD(x_value), 0))));
                            (x_g_char2 = (*(i8 *)A(NEAR(AD(x_value), 1))));
                            (x_g_char3 = (*(i8 *)A(NEAR(AD(x_value), 2))));
                            (x_g_char4 = (*(i8 *)A(NEAR(AD(x_value), 3))));
                        }
                    }
                    else {
                        {
                            (x_g_char = (*(i8 *)A(NEAR(AD(x_value), 3))));
                            (x_g_char2 = (*(i8 *)A(NEAR(AD(x_value), 2))));
                            (x_g_char3 = (*(i8 *)A(NEAR(AD(x_value), 1))));
                            (x_g_char4 = (*(i8 *)A(NEAR(AD(x_value), 0))));
                        }
                    }
                    while ((i16)((i16)(x_blkcount != 0) && (i16)(x_g_count != 0))) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char3);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char4);
                            ({ i16 r40_ = 4; i16 *l39_ = &x_g_count; *l39_ = (i16)(*l39_ - r40_); });
                            ({ i16 r42_ = 4; u16 *l41_ = &x_blkcount; *l41_ = (u16)(*l41_ - 4); });
                        }
                    }
                    (x_g_long = (i32)((i16)(((i32)LOW(x_codeptr) - (i32)LOW(x_codebuf)) / 1)));
                    x_addval(AD(x_locctr), x_g_long, 10);
                    ({ x_objrec(); (i16)0; });
                    if ((i16)(x_objerror == 1)) {
                        {
                            goto L_done;
                        }
                    }
                    (x_codeptr = x_codebuf);
                }
            }
            if ((i16)(x_codeptr != x_codebuf)) {
                {
                    (x_g_long = (i32)((i16)(((i32)LOW(x_codeptr) - (i32)LOW(x_codebuf)) / 1)));
                    x_addval(AD(x_locctr), x_g_long, 10);
                    ({ x_objrec(); (i16)0; });
                    if ((i16)(x_objerror == 1)) {
                        {
                            goto L_done;
                        }
                    }
                    (x_codeptr = x_codebuf);
                }
            }
        }
    }
    L_done:;
    ;
    return 0;
}

i16 x_dirds(void)
{
    i32 l_part;
    (x_flag32c8 = 1);
    if ((i16)((i16)(x_haslabel) == 1)) {
        {
            ((*(i8 *)A(NEAR(x_cursym2, 46))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 46)))) | 64)));
        }
    }
    (x_symok = 1);
    x_exprval();
    x_chkext(1);
    (x_flag3294 = 1);
    (x_macline = 1);
    (x_p2end = x_p2beg);
    ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 5);
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locseg), x_g_count))));
        }
    }
    (x_fcarry = 0);
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))));
            ({ i16 r44_ = 255; u16 *l43_ = &x_itemp; *l43_ = (u16)(*l43_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count)))));
            ({ i16 r46_ = 255; u16 *l45_ = &x_itemp2; *l45_ = (u16)(*l45_ & 255); });
            ({ u16 r48_ = (u16)(x_itemp2 + x_fcarry); u16 *l47_ = &x_itemp; *l47_ = (u16)(*l47_ + r48_); });
            ((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count))) = (i8)(x_itemp));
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
    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), 0)))));
    ({ i16 r50_ = 255; u16 *l49_ = &x_itemp; *l49_ = (u16)(*l49_ & 255); });
    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_value), 1)))));
    ({ i16 r52_ = 255; u16 *l51_ = &x_itemp2; *l51_ = (u16)(*l51_ & 255); });
    (x_fbyte = (u16)((*(i8 *)A(NEAR(AD(x_value), 2)))));
    ({ i16 r54_ = 255; u16 *l53_ = &x_fbyte; *l53_ = (u16)(*l53_ & 255); });
    (x_fshift = (u16)((*(i8 *)A(NEAR(AD(x_value), 3)))));
    ({ i16 r56_ = 255; u16 *l55_ = &x_fshift; *l55_ = (u16)(*l55_ & 255); });
    (x_g_long = (i32)(x_fshift));
    ({ i16 r58_ = 24; i32 *l57_ = &x_g_long; *l57_ = SHL_i32(*l57_, (u16)(r58_)); });
    (l_part = x_g_long);
    (x_g_long2 = l_part);
    (x_g_long = (i32)(x_fbyte));
    ({ i16 r60_ = 16; i32 *l59_ = &x_g_long; *l59_ = SHL_i32(*l59_, (u16)(r60_)); });
    (l_part = x_g_long);
    ({ i32 r62_ = l_part; i32 *l61_ = &x_g_long2; *l61_ = (i32)(*l61_ | r62_); });
    (x_g_long = (i32)(x_itemp2));
    ({ i16 r64_ = 8; i32 *l63_ = &x_g_long; *l63_ = SHL_i32(*l63_, (u16)(r64_)); });
    (l_part = x_g_long);
    ({ i32 r66_ = (i32)(l_part | (i32)(x_itemp)); i32 *l65_ = &x_g_long2; *l65_ = (i32)(*l65_ | r66_); });
    (x_flag32ab = 1);
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_altaddr), x_g_count))) = (*(i8 *)A(NEAR(AD(x_locctr), x_g_count))));
        }
    }
    x_addval(AD(x_locctr), x_g_long2, 10);
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locctr), x_g_count))));
        }
    }
    return 0;
}

i16 x_dirorg(void)
{
    (x_macline = 1);
    if ((i16)((i16)(x_sectflag) & 4)) {
        {
            x_errorgof();
        }
    }
    if ((i16)((i16)(x_sectflag) & 16)) {
        {
            x_errorgin();
        }
    }
    if ((i16)((i16)(x_haslabel) != 0)) {
        {
            x_errlabel();
        }
    }
    (x_symok = 1);
    x_exprval();
    x_chkext(1);
    (x_p2end = x_p2beg);
    ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 5);
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_locseg), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
            ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
            if ((i16)((i16)(x_flag3294) == 0)) {
                {
                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_seg), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
                }
            }
        }
    }
    if ((i16)((i16)(x_flag3294) == 1)) {
        {
            (x_fcarry = 0);
            (x_borrow = 0);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))));
                    ({ i16 r68_ = 255; u16 *l67_ = &x_itemp; *l67_ = (u16)(*l67_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_locctr), x_g_count)))));
                    ({ i16 r70_ = 255; u16 *l69_ = &x_itemp2; *l69_ = (u16)(*l69_ & 255); });
                    (x_fbyte = (u16)((u16)(x_itemp - x_itemp2) - x_borrow));
                    if ((i16)((u16)(x_fbyte & 256) == 256)) {
                        {
                            (x_borrow = 1);
                        }
                    }
                    else {
                        {
                            (x_borrow = 0);
                        }
                    }
                    (x_fshift = (u16)((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count)))));
                    ({ i16 r72_ = 255; u16 *l71_ = &x_fshift; *l71_ = (u16)(*l71_ & 255); });
                    ({ u16 r74_ = (u16)((u16)(x_fbyte & 255) + x_fcarry); u16 *l73_ = &x_fshift; *l73_ = (u16)(*l73_ + r74_); });
                    ((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count))) = (i8)(x_fshift));
                    if ((i16)((u16)(x_fshift & 256) == 256)) {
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
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_locctr), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
            ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
            if ((i16)((i16)(x_flag3294) == 0)) {
                {
                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_val), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                }
            }
        }
    }
    x_clrval();
    for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_name), x_g_count))));
        }
    }
    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
    ({ i16 r75_ = x_lookup(AD(x_value)); x_g_count = r75_; });
    if ((i16)(x_g_count != 0)) {
        {
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_seg), x_g_count))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_seg), x_g_count))));
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_val), x_g_count))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_val), x_g_count))));
                }
            }
        }
    }
    return 0;
}

i16 x_dirend(void)
{
    if ((i16)((i16)(x_lstreloc) != 0)) {
        {
            (x_noaddr = 1);
        }
    }
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 10) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 59)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 42))) {
        {
            (x_symok = 1);
            x_exprval();
            (x_hasentry = 1);
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_entseg), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_entval), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                }
            }
            x_chkext(1);
            ({ i16 r76_ = x_isrel(1); x_g_count = r76_; });
            if ((i16)(x_g_count == 1)) {
                {
                    (x_enttype = 2);
                    (x_entsect = (i8)((*(i16 *)A(NEAR(AD(x_opsect), 2)))));
                }
            }
        }
    }
    (x_eofflag = 1);
    return 0;
}

i16 x_direxit(void)
{
    x_skipws();
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 34)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    else {
        {
            x_errsyn();
        }
    }
    (x_g_count = 0);
    while ((i16)((i16)(x_g_count != 79) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 34))) {
        {
            ({ i8 r77_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (*(i8 *)A(NEAR(AD(x_exitmsg), x_g_count))) = r77_; });
            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    ((*(i8 *)A(NEAR(AD(x_exitmsg), x_g_count))) = 0);
    x_errexit();
    (x_flag15f6 = 1);
    return 0;
}

i16 x_direqu(void)
{
    (x_noaddr = 1);
    (x_showequ = 1);
    (x_symok = 1);
    (x_flag32c8 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
    if ((i16)((i16)(x_haslabel) == 0)) {
        {
            x_errnolbl();
        }
    }
    else {
        {
            if ((i16)((i16)(x_secttype) & 1)) {
                {
                    if ((i16)((i16)(x_opt15de) == 0)) {
                        {
                            x_immbyte();
                        }
                    }
                    else {
                        {
                            x_immword();
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_symflag), 1)))) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) != (i16)(x_optbyte)))) {
                                {
                                    x_errpage();
                                }
                            }
                        }
                    }
                }
            }
            else {
                if ((i16)((i16)((i16)(x_secttype) & 2) || (i16)((i16)(x_secttype) & 4))) {
                    {
                        if ((i16)((i16)(x_secttype) & 4)) {
                            {
                                x_exprval3();
                                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symflag), 1)))) != 0)) {
                                    {
                                        if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & (i16)((*(i8 *)A(NEAR(AD(x_value), 2))))) & 255) == 255)) {
                                            {
                                                if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128) == 0)) {
                                                    {
                                                        x_errbig();
                                                    }
                                                }
                                            }
                                        }
                                        else {
                                            {
                                                x_errbig();
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        else {
                            {
                                x_exprword();
                            }
                        }
                    }
                }
                else {
                    {
                        x_exprval2();
                    }
                }
            }
            x_chkext(1);
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_equseg), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
                    if ((i16)((i16)(x_pass) == 1)) {
                        {
                            ((*(i8 *)A(NEAR(NEAR(x_cursym2, 42), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
                        }
                    }
                    else {
                        {
                            if ((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym2, 42), x_g_count)))) != (i16)((*(i8 *)A(NEAR(AD(x_valseg), x_g_count)))))) {
                                {
                                    x_errphase();
                                }
                            }
                        }
                    }
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_equval), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                    if ((i16)((i16)(x_pass) == 1)) {
                        {
                            ((*(i8 *)A(NEAR(NEAR(x_cursym2, 32), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                        }
                    }
                    else {
                        {
                            if ((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym2, 32), x_g_count)))) != (i16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))))) {
                                {
                                    x_errphase();
                                }
                            }
                        }
                    }
                }
            }
            ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) | 4)));
            ((*(i8 *)A(NEAR(x_cursym2, 44))) = (i8)((*(i16 *)A(NEAR(AD(x_opsect), 2)))));
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symflag), 1)))) != 0)) {
                {
                    ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) | 1)));
                }
            }
            else {
                {
                    ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) & 254)));
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), 1)))) != 0)) {
                {
                    ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) | 3)));
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symb32), 1)))) == 0)) {
                {
                    ((*(i8 *)A(NEAR(x_cursym2, 50))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 50)))) & 251)));
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symbit1), 1)))) != 0)) {
                {
                    ((*(i8 *)A(NEAR(x_cursym2, 46))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 46)))) | 1)));
                }
            }
            else {
                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symbit8), 1)))) != 0)) {
                    {
                        ((*(i8 *)A(NEAR(x_cursym2, 46))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 46)))) | 8)));
                    }
                }
                else {
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_undef1), 1)))) != 0)) {
                        {
                            ((*(i8 *)A(NEAR(x_cursym2, 46))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 46)))) | 2)));
                        }
                    }
                    else {
                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_undef2), 1)))) != 0)) {
                            {
                                ((*(i8 *)A(NEAR(x_cursym2, 46))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 46)))) | 4)));
                            }
                        }
                        else {
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symb10), 1)))) != 0)) {
                                {
                                    ((*(i8 *)A(NEAR(x_cursym2, 46))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 46)))) | 16)));
                                }
                            }
                            else {
                                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symb20), 1)))) != 0)) {
                                    {
                                        ((*(i8 *)A(NEAR(x_cursym2, 46))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 46)))) | 32)));
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)(x_opt15d5) == 1) || (i16)((i16)(x_opt15d6) == 1)) || (i16)((i16)(x_opt15d7) == 1)) || (i16)((i16)(x_opt15d8) == 1))) {
                {
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symkind), 1)))) == 1)) {
                        {
                            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 1)));
                        }
                    }
                    else {
                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symkind), 1)))) == 2)) {
                            {
                                ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 2)));
                            }
                        }
                        else {
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symkind), 1)))) == 3)) {
                                {
                                    ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 4)));
                                }
                            }
                            else {
                                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symkind), 1)))) == 9)) {
                                    {
                                        ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 32)));
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

i16 x_dirset(void)
{
    (x_noaddr = 1);
    (x_showequ = 1);
    (x_flag32c8 = 1);
    (x_symok = 1);
    if ((i16)((i16)(x_haslabel) == 0)) {
        {
            x_errnolbl();
        }
    }
    else {
        {
            ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = 1);
            ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags = (i8)((i16)((i16)((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags) | 1)));
            if ((i16)((i16)(x_secttype) & 1)) {
                {
                    if ((i16)((i16)(x_opt15de) == 0)) {
                        {
                            x_immbyte();
                        }
                    }
                    else {
                        {
                            x_immword();
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_symflag), 1)))) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) != (i16)(x_optbyte)))) {
                                {
                                    x_errpage();
                                }
                            }
                        }
                    }
                }
            }
            else {
                if ((i16)((i16)((i16)(x_secttype) & 2) || (i16)((i16)(x_secttype) & 4))) {
                    {
                        if ((i16)((i16)(x_secttype) & 4)) {
                            {
                                x_exprval3();
                                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symflag), 1)))) == 0)) {
                                    {
                                        if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & (i16)((*(i8 *)A(NEAR(AD(x_value), 2))))) & 255) == 255)) {
                                            {
                                                if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128) == 0)) {
                                                    {
                                                        x_errbig();
                                                    }
                                                }
                                            }
                                        }
                                        else {
                                            {
                                                x_errbig();
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        else {
                            {
                                x_exprword();
                            }
                        }
                    }
                }
                else {
                    {
                        x_exprval2();
                    }
                }
            }
            x_chkext(1);
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symb32), 1)))) == 0)) {
                {
                    ((*(i8 *)A(NEAR(x_cursym2, 50))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 50)))) & 251)));
                }
            }
            else {
                {
                    ((*(i8 *)A(NEAR(x_cursym2, 50))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 50)))) | 4)));
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_equseg), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
                    ((*(i8 *)A(NEAR(NEAR(x_cursym2, 42), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_equval), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                    ((*(i8 *)A(NEAR(NEAR(x_cursym2, 32), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                }
            }
            ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) | 8)));
            ((*(i8 *)A(NEAR(x_cursym2, 44))) = (i8)((*(i16 *)A(NEAR(AD(x_opsect), 2)))));
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symflag), 1)))) == 1)) {
                {
                    ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) | 1)));
                }
            }
            else {
                {
                    ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) & 254)));
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), 1)))) == 1)) {
                {
                    ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) | 2)));
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)(x_opt15d5) == 1) || (i16)((i16)(x_opt15d6) == 1)) || (i16)((i16)(x_opt15d7) == 1)) || (i16)((i16)(x_opt15d8) == 1))) {
                {
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symkind), 1)))) == 1)) {
                        {
                            ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 1)));
                        }
                    }
                    else {
                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symkind), 1)))) == 2)) {
                            {
                                ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 2)));
                            }
                        }
                        else {
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_symkind), 1)))) == 3)) {
                                {
                                    ((*(i8 *)A(NEAR(x_cursym2, 47))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 47)))) | 4)));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

i16 x_dirglobs(void)
{
    (x_noaddr = 1);
    ({ i16 r78_ = x_getonoff(); x_g_count = r78_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_flag1606 = 1);
        }
    }
    else {
        {
            (x_flag1606 = 0);
        }
    }
    return 0;
}

i16 x_dirspace(void)
{
    (x_noaddr = 1);
    ({ i16 r79_ = x_getonoff(); x_g_count = r79_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_wsflag = 1);
        }
    }
    else {
        {
            (x_wsflag = 0);
        }
    }
    return 0;
}

i16 x_dirmcfst(void)
{
    (x_noaddr = 1);
    ({ i16 r80_ = x_getonoff(); x_g_count = r80_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_macfirst = 1);
        }
    }
    else {
        {
            (x_macfirst = 0);
        }
    }
    return 0;
}

i16 x_direven(void)
{
    (x_noaddr = 1);
    ({ i16 r81_ = x_getonoff(); x_g_count = r81_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_autoeven = 1);
        }
    }
    else {
        {
            (x_autoeven = 0);
        }
    }
    return 0;
}

i16 x_dirabs(void)
{
    (x_absmode = 1);
    (x_g_ptr = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))));
    ((*(i8 *)A(NEAR(x_g_ptr, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 45)))) & 254)));
    return 0;
}

i16 x_dirrel(void)
{
    (x_absmode = 0);
    (x_g_ptr = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))));
    ((*(i8 *)A(NEAR(x_g_ptr, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 45)))) | 1)));
    return 0;
}

i16 x_dirlead0(void)
{
    (x_noaddr = 1);
    ({ i16 r82_ = x_getonoff(); x_g_count = r82_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_flag1603 = 1);
        }
    }
    else {
        {
            (x_flag1603 = 0);
        }
    }
    return 0;
}

i16 x_dir2char(void)
{
    (x_noaddr = 1);
    ({ i16 r83_ = x_getonoff(); x_g_count = r83_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_flag3290 = 1);
        }
    }
    else {
        {
            (x_flag3290 = 0);
        }
    }
    return 0;
}

i16 x_dirllchr(void)
{
    (x_noaddr = 1);
    (x_locchar = (*(i8 *)A(x_lineptr)));
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    else {
        {
            x_erridch();
        }
    }
    return 0;
}

i16 x_dirlist(void)
{
    i16 l_on;
    (l_on = 1);
    (x_noaddr = 1);
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) & 223) == 79) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) & 223) == 78))) {
        {
            (x_g_char = (*(i8 *)A(NEAR(x_lineptr, 2))));
            ({ i16 r84_ = x_endword((i8)((i16)(x_g_char))); x_g_count = r84_; });
            if ((i16)(x_g_count != 0)) {
                {
                    ({ i16 r86_ = 2; ptr *l85_ = &x_lineptr; *l85_ = NEAR(*l85_, r86_); });
                }
            }
        }
    }
    else {
        if ((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) & 223) == 79) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) & 223) == 70)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 2)))) & 223) == 70))) {
            {
                if ((i16)((i16)(x_lstmode) == 4)) {
                    {
                        ({ u16 *v_ = &x_lstlines; u16 o_ = (*v_); (*v_) = (u16)((*v_) - 1); o_; });
                    }
                }
                (x_g_char = (*(i8 *)A(NEAR(x_lineptr, 3))));
                ({ i16 r87_ = x_endword((i8)((i16)(x_g_char))); x_g_count = r87_; });
                if ((i16)(x_g_count != 0)) {
                    {
                        (l_on = 0);
                        ({ i16 r89_ = 3; ptr *l88_ = &x_lineptr; *l88_ = NEAR(*l88_, r89_); });
                    }
                }
            }
        }
        else {
            {
                (l_on = 1);
            }
        }
    }
    if ((i16)((i16)((i16)((i16)(x_lstmode) == 4) && (i16)((i16)(x_pass) == 2)) || (i16)((i16)((i16)(x_pass) == 1) && (i16)((i16)(x_lsterror) == 1)))) {
        {
            if ((i16)(l_on == 1)) {
                {
                    (x_lstflags = x_lstfcond);
                }
            }
            else {
                {
                    (x_lstflags = 0);
                    (x_flag327a = 1);
                }
            }
        }
    }
    return 0;
}

i16 x_dircdlst(void)
{
    (x_noaddr = 1);
    ({ i16 r90_ = x_getonoff(); x_g_count = r90_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_condlst = 1);
        }
    }
    else {
        {
            (x_condlst = 0);
        }
    }
    return 0;
}

i16 x_dirmclst(void)
{
    (x_noaddr = 1);
    ({ i16 r91_ = x_getonoff(); x_g_count = r91_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_lstmac = 1);
        }
    }
    else {
        {
            (x_lstmac = 0);
        }
    }
    return 0;
}

i16 x_dirascls(void)
{
    (x_noaddr = 1);
    ({ i16 r92_ = x_getonoff(); x_g_count = r92_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_asclst = 1);
        }
    }
    else {
        {
            (x_asclst = 0);
        }
    }
    return 0;
}

i16 x_dirpass1(void)
{
    (x_noaddr = 1);
    ({ i16 r93_ = x_getonoff(); x_g_count = r93_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_lsterror = 1);
            (x_lstflags = x_lstfcond);
        }
    }
    else {
        {
            (x_lsterror = 0);
            (x_lstflags = 0);
        }
    }
    (x_flag327a = 1);
    return 0;
}

i16 x_dirsyms(void)
{
    (x_noaddr = 1);
    (x_symsout = 1);
    return 0;
}

i16 x_dirfill(void)
{
    (x_noaddr = 1);
    x_immbyte();
    (x_fillchar = (*(i8 *)A(NEAR(AD(x_value), 0))));
    return 0;
}

i16 x_dirrecsz(void)
{
    (x_noaddr = 1);
    x_ubyte();
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == 0)) {
        {
            x_errarg();
        }
    }
    (x_recsize = (*(i8 *)A(NEAR(AD(x_value), 0))));
    return 0;
}

i16 x_dircomrc(void)
{
    (x_noaddr = 1);
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 34)) {
        {
            x_errsyn();
        }
    }
    else {
        {
            (x_namflag = 1);
            (x_g_count = 0);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            while ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 34) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) && (i16)(x_g_count != 80))) {
                {
                    ({ i8 r94_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (*(i8 *)A(NEAR(AD(x_recname), x_g_count))) = r94_; });
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 34)) {
                {
                    x_errsyn();
                }
            }
            ((*(i8 *)A(NEAR(AD(x_recname), x_g_count))) = 0);
            while ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 32) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 9)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 10))) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
        }
    }
    return 0;
}

i16 x_diropt(void)
{
    (x_noaddr = 1);
    (x_g_count = 0);
    while ((i16)((i16)(x_g_count != 40) && (i16)(x_endword((i8)((i16)((*(i8 *)A(x_lineptr))))) == 0))) {
        {
            (x_g_char2 = (*(i8 *)A(x_lineptr)));
            ({ i8 r95_ = x_letter((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))))); x_g_char = r95_; });
            switch ((i16)(x_g_char)) {
                {
                    case 77:;
                    case 78:;
                    case 90:;
                    (x_symsout = 1);
                    case 68:;
                    case 80:;
                    case 83:;
                    case 65:;
                    case 88:;
                    case 72:;
                    case 69:;
                    case 84:;
                    case 49:;
                    case 50:;
                    case 51:;
                    ((*(i8 *)A(NEAR(AD(x_linkopts), x_g_count))) = x_g_char2);
                    break;
                    default:;
                    x_errarg();
                    goto L_next;
                    break;
                }
            }
            L_next:;
            x_skipws();
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    x_skipws();
                }
            }
            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

i16 x_dirlnkls(void)
{
    (x_noaddr = 1);
    if ((i16)((i16)(x_flag1602) != 0)) {
        {
            x_errmsrel();
        }
    }
    else {
        if ((i16)((i16)(x_objfmt) == 1)) {
            {
                if ((i16)((i16)((i16)((i16)(x_pass) == 1) && (i16)((i16)(x_lstfcond) & 4)) && (i16)((i16)(x_lstmode2) & 6))) {
                    {
                        (x_lstreloc = 1);
                    }
                }
            }
        }
        else {
            {
                x_errmsrel();
                (x_flag1602 = 1);
            }
        }
    }
    return 0;
}

i16 x_getonoff(void)
{
    i16 l_on;
    (l_on = 0);
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) & 223) == 79) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) & 223) == 78))) {
        {
            (x_g_char = (*(i8 *)A(NEAR(x_lineptr, 2))));
            ({ i16 r96_ = x_endword((i8)((i16)(x_g_char))); x_g_count = r96_; });
            if ((i16)(x_g_count != 1)) {
                {
                    x_errarg();
                }
            }
            else {
                {
                    (l_on = 1);
                    ({ i16 r98_ = 2; ptr *l97_ = &x_lineptr; *l97_ = NEAR(*l97_, r98_); });
                }
            }
        }
    }
    else {
        if ((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) & 223) == 79) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) & 223) == 70)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 2)))) & 223) == 70))) {
            {
                (x_g_char = (*(i8 *)A(NEAR(x_lineptr, 3))));
                ({ i16 r99_ = x_endword((i8)((i16)(x_g_char))); x_g_count = r99_; });
                if ((i16)(x_g_count != 1)) {
                    {
                        x_errarg();
                    }
                }
                ({ i16 r101_ = 3; ptr *l100_ = &x_lineptr; *l100_ = NEAR(*l100_, r101_); });
            }
        }
        else {
            {
                x_errarg();
            }
        }
    }
    return l_on;
    return 0;
}

i16 x_dirradix(void)
{
    (x_noaddr = 1);
    ({ i16 r102_ = x_getradix(); x_defradix = r102_; });
    return 0;
}

i16 x_dirradx2(void)
{
    (x_noaddr = 1);
    ({ i16 r103_ = x_getradix(); x_radix = r103_; });
    return 0;
}

i16 x_getradix(void)
{
    if ((i16)(x_endword((i8)((i16)((*(i8 *)A(x_lineptr))))) == 1)) {
        {
            return 0;
        }
    }
    ({ i8 r104_ = x_letter((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))))); x_g_char = r104_; });
    switch ((i16)(x_g_char)) {
        {
            case 66:;
            case 50:;
            return 2;
            case 81:;
            case 79:;
            case 56:;
            return 8;
            case 68:;
            return 0;
            case 72:;
            return 16;
        }
    }
    if ((i16)((i16)((i16)(x_g_char) == 49) && (i16)((i16)((*(i8 *)A(x_lineptr))) == 48))) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            return 0;
        }
    }
    if ((i16)((i16)((i16)(x_g_char) == 49) && (i16)((i16)((*(i8 *)A(x_lineptr))) == 54))) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            return 16;
        }
    }
    x_errarg();
    return 0;
    return 0;
}

i16 x_dirglob(void)
{
    i8 l_c;
    i16 l_found;
    i16 l_done;
    (x_noaddr = 1);
    (l_done = 0);
    if ((i16)((i16)(x_pass) == 1)) {
        {
            (x_noopnd = 1);
        }
    }
    else {
        {
            while ((i16)(l_done == 0)) {
                {
                    x_clrval();
                    x_skipws();
                    (x_g_ptr = AD(x_value));
                    (l_c = (*(i8 *)A(x_lineptr)));
                    while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(l_c) != 32) && (i16)((i16)(l_c) != 9)) && (i16)((i16)(l_c) != 10)) && (i16)((i16)(l_c) != 44)) && (i16)((i16)(l_c) != 59)) && (i16)((i16)(l_c) != 42))) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = l_c);
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            (l_c = (*(i8 *)A(x_lineptr)));
                        }
                    }
                    ({ i16 r105_ = x_lookup(AD(x_value)); l_found = r105_; });
                    if ((i16)(l_found != 1)) {
                        {
                            x_errundef();
                        }
                    }
                    else {
                        {
                            (x_g_ptr = AD((*(struct S_sym *)A(x_cursym)).m_f2d));
                            if ((i16)((i16)((*(i8 *)A(x_g_ptr))) & 2)) {
                                {
                                    x_errilext();
                                }
                            }
                            if ((i16)((i16)((i16)((*(i8 *)A(x_g_ptr))) & 16) == 0)) {
                                {
                                    ({ i16 *v_ = &x_nexts; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    ((*(i8 *)A(x_g_ptr)) = (i8)((i16)((i16)((*(i8 *)A(x_g_ptr))) | 16)));
                                }
                            }
                        }
                    }
                    x_skipws();
                    if ((i16)((i16)(l_c) == 44)) {
                        {
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    else {
                        {
                            (l_done = 1);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

i16 x_dirif(void)
{
    x_condnew();
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            (x_symfound = 1);
            x_exprval2();
            if ((i16)(x_symfound == 0)) {
                {
                    x_errundef();
                }
            }
            else {
                {
                    x_chkext(1);
                    (x_g_char = 0);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_g_char = (i8)((i16)((i16)(x_g_char) | (i16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))))));
                        }
                    }
                    if ((i16)((i16)(x_g_char) == 0)) {
                        {
                            x_condpush();
                        }
                    }
                }
            }
        }
    }
    return 0;
}

i16 x_dirifz(void)
{
    x_condnew();
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            (x_symfound = 1);
            x_exprval2();
            if ((i16)(x_symfound == 0)) {
                {
                    x_errundef();
                }
            }
            else {
                {
                    x_chkext(1);
                    (x_g_char = 0);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_g_char = (i8)((i16)((i16)(x_g_char) | (i16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))))));
                        }
                    }
                    if ((i16)((i16)(x_g_char) != 0)) {
                        {
                            x_condpush();
                        }
                    }
                }
            }
        }
    }
    return 0;
}

i16 x_dirifdef(void)
{
    x_condnew();
    (x_flag32b5 = 0);
    (x_flag32b6 = 1);
    (x_flag32cd = 1);
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            ((*(i8 *)A(NEAR(AD(x_undefd), x_opnum))) = 0);
            (x_symfound = 1);
            x_exprval2();
            if ((i16)((i16)(x_symfound == 0) || (i16)((i16)((*(i8 *)A(NEAR(AD(x_undefd), x_opnum)))) == 1))) {
                {
                    x_condpush();
                }
            }
        }
    }
    return 0;
}

i16 x_dirifnd(void)
{
    x_condnew();
    (x_flag32b5 = 0);
    (x_flag32b6 = 1);
    (x_flag32cd = 1);
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            ((*(i8 *)A(NEAR(AD(x_undefd), x_opnum))) = 0);
            (x_symfound = 1);
            x_exprval2();
            if ((i16)((i16)(x_symfound == 1) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_undefd), x_opnum)))) == 0))) {
                {
                    x_condpush();
                }
            }
        }
    }
    return 0;
}

i16 x_dirifext(void)
{
    x_condnew();
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            (x_symfound = 0);
            x_exprval2();
            if ((i16)((i16)(x_symfound == 0) || (i16)((i16)(x_symfound == 1) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), 1)))) == 0)))) {
                {
                    x_condpush();
                }
            }
        }
    }
    return 0;
}

i16 x_dirifnex(void)
{
    x_condnew();
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            (x_symfound = 0);
            x_exprval2();
            if ((i16)((i16)(x_symfound == 1) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), 1)))) != 0))) {
                {
                    x_condpush();
                }
            }
        }
    }
    return 0;
}

i16 x_dirifrel(void)
{
    x_condnew();
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            (x_symfound = 0);
            x_exprval2();
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), 1)))) != 0)) {
                {
                    x_errilext();
                }
            }
            if ((i16)(x_isrel(1) == 0)) {
                {
                    x_condpush();
                }
            }
        }
    }
    return 0;
}

i16 x_dirifabs(void)
{
    x_condnew();
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            (x_symfound = 0);
            x_exprval2();
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), 1)))) != 0)) {
                {
                    x_errilext();
                }
            }
            if ((i16)(x_isrel(1) != 0)) {
                {
                    x_condpush();
                }
            }
        }
    }
    return 0;
}

i16 x_dirifsam(void)
{
    x_condnew();
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            ({ i16 r106_ = x_samestr(); x_g_count = r106_; });
            if ((i16)(x_g_count == 0)) {
                {
                    x_condpush();
                }
            }
        }
    }
    return 0;
}

i16 x_dirifdif(void)
{
    x_condnew();
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            ({ i16 r107_ = x_samestr(); x_g_count = r107_; });
            if ((i16)(x_g_count != 0)) {
                {
                    x_condpush();
                }
            }
        }
    }
    return 0;
}

i16 x_dirifma(void)
{
    x_condnew();
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            ({ i16 r108_ = x_hasarg(); x_g_count = r108_; });
            if ((i16)(x_g_count == 0)) {
                {
                    x_condpush();
                }
            }
        }
    }
    return 0;
}

i16 x_dirifnma(void)
{
    x_condnew();
    if ((i16)((i16)(x_condflag) == 0)) {
        {
            ({ i16 r109_ = x_hasarg(); x_g_count = r109_; });
            if ((i16)(x_g_count != 0)) {
                {
                    x_condpush();
                }
            }
        }
    }
    return 0;
}

i16 x_direlse(void)
{
    (x_noaddr = 1);
    (x_condline = 1);
    if ((i16)((i16)(x_condlst) == 0)) {
        {
            (x_nolist = 1);
        }
    }
    if ((i16)(x_elslevel == x_iflevel)) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1) == 1)) {
                {
                    x_condpop();
                }
            }
            else {
                {
                    x_condpush();
                    (x_elslevel = x_iflevel);
                }
            }
        }
    }
    return 0;
}

i16 x_direndc(void)
{
    (x_noaddr = 1);
    (x_condline = 1);
    if ((i16)((i16)(x_condlst) == 0)) {
        {
            (x_nolist = 1);
        }
    }
    if ((i16)(x_elslevel == x_iflevel)) {
        {
            x_condpop();
            ({ u16 *v_ = &x_elslevel; u16 o_ = (*v_); (*v_) = (u16)((*v_) - 1); o_; });
        }
    }
    ({ u16 *v_ = &x_iflevel; u16 o_ = (*v_); (*v_) = (u16)((*v_) - 1); o_; });
    if ((u16)(x_iflevel & 128)) {
        {
            x_errcond();
        }
    }
    return 0;
}

i16 x_condnew(void)
{
    (x_condflag = 0);
    (x_noaddr = 1);
    (x_symok = 1);
    (x_condline = 1);
    (x_flag32b5 = 1);
    ({ u16 *v_ = &x_iflevel; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1) != 0)) {
        {
            (x_condflag = 1);
            (x_noopnd = 1);
        }
    }
    else {
        {
            ({ u16 *v_ = &x_elslevel; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

i16 x_samestr(void)
{
    i16 l_same;
    i16 l_differ;
    (l_same = 0);
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 39)) {
        {
            (x_g_ptr = x_lineptr);
            while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 44) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 10))) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 44)) {
                {
                    x_errsyn();
                    goto L_done;
                }
            }
            while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 39) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 10))) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 39)) {
                {
                    x_errsyn();
                    goto L_done;
                }
            }
            (l_differ = 0);
            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            while ((i16)((i16)((i16)((i16)(l_differ == 0) && (i16)((i16)((*(i8 *)A(x_g_ptr))) != 39)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 39)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 10))) {
                {
                    if ((i16)((i16)((*(i8 *)A(x_g_ptr))) != (i16)((*(i8 *)A(x_lineptr))))) {
                        {
                            (l_differ = 1);
                        }
                    }
                    else {
                        {
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_g_ptr))) == 39) && (i16)((i16)((*(i8 *)A(x_lineptr))) == 39)) && (i16)(l_differ == 0))) {
                {
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    (l_same = 1);
                }
            }
        }
    }
    else {
        {
            (x_g_ptr = x_lineptr);
            while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 44) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 10))) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 44)) {
                {
                    x_errsyn();
                    goto L_done;
                }
            }
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 32) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 9))) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            (l_differ = 0);
            while ((i16)((i16)((i16)(l_differ == 0) && (i16)(x_olddlm3((i8)((i16)((*(i8 *)A(x_g_ptr))))) == 0)) && (i16)(x_olddlm3((i8)((i16)((*(i8 *)A(x_lineptr))))) == 0))) {
                {
                    if ((i16)((i16)((*(i8 *)A(x_g_ptr))) != (i16)((*(i8 *)A(x_lineptr))))) {
                        {
                            (l_differ = 1);
                        }
                    }
                    else {
                        {
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)(l_differ == 0) && (i16)(x_olddlm3((i8)((i16)((*(i8 *)A(x_g_ptr))))) != 0)) && (i16)(x_olddlm3((i8)((i16)((*(i8 *)A(x_lineptr))))) != 0))) {
                {
                    (l_same = 1);
                }
            }
        }
    }
    if ((i16)(l_same == 0)) {
        {
            while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
        }
    }
    L_done:;
    return l_same;
    return 0;
}

i16 x_hasarg(void)
{
    i16 l_done;
    i16 l_result;
    i16 l_filled;
    x_ubyte();
    (x_macargp = NEAR(x_macframe, 47));
    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), 0)))));
    ({ i16 r111_ = 255; u16 *l110_ = &x_itemp; *l110_ = (u16)(*l110_ & 255); });
    (x_itemp2 = 0);
    (l_done = 0);
    while ((i16)(l_done == 0)) {
        {
            (l_filled = 0);
            while ((i16)((i16)((i16)((*(i8 *)A(x_macargp))) == 32) || (i16)((i16)((*(i8 *)A(x_macargp))) == 9))) {
                {
                    ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_macargp))) == 59) || (i16)((i16)((*(i8 *)A(x_macargp))) == 42)) || (i16)((i16)((*(i8 *)A(x_macargp))) == 10))) {
                {
                    (l_done = 1);
                }
            }
            else {
                {
                    ({ u16 *v_ = &x_itemp2; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
                    if ((i16)((i16)((*(i8 *)A(x_macargp))) != 44)) {
                        {
                            (l_filled = 1);
                        }
                    }
                }
            }
            if ((i16)(x_itemp2 == x_itemp)) {
                {
                    (l_done = 1);
                }
            }
            if ((i16)(l_done == 0)) {
                {
                    while ((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_macargp))) != 44) && (i16)((i16)((*(i8 *)A(x_macargp))) != 10)) && (i16)((i16)((*(i8 *)A(x_macargp))) != 59)) && (i16)((i16)((*(i8 *)A(x_macargp))) != 42))) {
                        {
                            if ((i16)((i16)((*(i8 *)A(x_macargp))) == 39)) {
                                {
                                    ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    while ((i16)((i16)((*(i8 *)A(x_macargp))) != 39)) {
                                        {
                                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        }
                                    }
                                }
                            }
                            else {
                                if ((i16)((i16)((*(i8 *)A(x_macargp))) == 34)) {
                                    {
                                        ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        while ((i16)((i16)((*(i8 *)A(x_macargp))) != 34)) {
                                            {
                                                ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                            }
                                        }
                                    }
                                }
                                else {
                                    if ((i16)((i16)((*(i8 *)A(x_macargp))) == (i16)(x_delim1))) {
                                        {
                                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                            while ((i16)((i16)((i16)((*(i8 *)A(x_macargp))) != (i16)(x_delim2)) && (i16)((i16)((*(i8 *)A(x_macargp))) != 10))) {
                                                {
                                                    ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                }
                                            }
                                            if ((i16)((i16)((*(i8 *)A(x_macargp))) == 10)) {
                                                {
                                                    ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    if ((i16)((i16)((*(i8 *)A(x_macargp))) == 44)) {
                        {
                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    else {
                        {
                            (l_done = 1);
                            (l_filled = 0);
                        }
                    }
                }
            }
        }
    }
    if ((i16)((i16)(x_itemp2 == 0) && (i16)(x_itemp == 0))) {
        {
            (l_result = 1);
        }
    }
    else {
        if ((i16)((i16)(x_itemp == 0) && (i16)(x_itemp2 != 0))) {
            {
                (l_result = 0);
            }
        }
        else {
            if ((i16)(l_filled != 0)) {
                {
                    (l_result = 1);
                }
            }
            else {
                {
                    (l_result = 0);
                }
            }
        }
    }
    return l_result;
    return 0;
}

i16 x_condpush(void)
{
    (x_fcarry = 1);
    for ((x_g_count = 0); (i16)(x_g_count != 31); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_condstk), x_g_count)))));
            ({ i16 r113_ = 255; u16 *l112_ = &x_itemp; *l112_ = (u16)(*l112_ & 255); });
            (x_itemp = (u16)(SHL_u16(x_itemp, (u16)(1)) | x_fcarry));
            ((*(i8 *)A(NEAR(AD(x_condstk), x_g_count))) = (i8)(x_itemp));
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
    return 0;
}

i16 x_condpop(void)
{
    (x_fcarry = 0);
    for ((x_g_count = 30); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_condstk), x_g_count)))));
            ({ i16 r115_ = 255; u16 *l114_ = &x_itemp; *l114_ = (u16)(*l114_ & 255); });
            ((*(i8 *)A(NEAR(AD(x_condstk), x_g_count))) = (i8)((u16)(SHR_u16(x_itemp, (u16)(1)) | x_fcarry)));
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
        }
    }
    return 0;
}

i16 x_dirpage(void)
{
    (x_noaddr = 1);
    (x_formfeed = 1);
    if ((i16)((i16)(x_lstflags) & 6)) {
        {
            (x_lstlines = x_pagelen);
        }
    }
    return 0;
}

i16 x_dirpl(void)
{
    (x_noaddr = 1);
    x_uword();
    (x_pagelen = (u16)((*(i8 *)A(NEAR(AD(x_value), 0)))));
    ({ i16 r117_ = 255; u16 *l116_ = &x_pagelen; *l116_ = (u16)(*l116_ & 255); });
    return 0;
}

i16 x_dirpw(void)
{
    (x_noaddr = 1);
    x_ubyte();
    (x_lstwidth = (u16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) - 1)));
    ({ i16 r119_ = 255; u16 *l118_ = &x_lstwidth; *l118_ = (u16)(*l118_ & 255); });
    (x_xrefcols = (i8)((u16)((u16)(x_lstwidth - (u16)((i16)((i16)((i16)((i16)(x_flag3268) + 32) + (i16)(x_flag326a)) + 15))) / 7)));
    ({ i16 r121_ = 1; i8 *l120_ = &x_xrefcols; *l120_ = (i8)((i16)((i16)(*l120_) - r121_)); });
    return 0;
}

i16 x_dirtop(void)
{
    (x_noaddr = 1);
    x_ubyte();
    (x_topmarg = (*(i8 *)A(NEAR(AD(x_value), 0))));
    return 0;
}

i16 x_dirtitle(void)
{
    (x_noaddr = 1);
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 10)) {
        {
            ((*(i8 *)A(NEAR(AD(x_title), x_g_count))) = 10);
        }
    }
    else {
        {
            for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_title), x_g_count))) = 32);
                }
            }
            while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 10) && (i16)(x_g_count != 87))) {
                {
                    ({ i8 r122_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (*(i8 *)A(NEAR(AD(x_title), x_g_count))) = r122_; });
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
        }
    }
    ((*(i8 *)A(NEAR(AD(x_title), x_g_count))) = 10);
    ((*(i8 *)A(NEAR(AD(x_title), (i16)(x_g_count + 1)))) = 0);
    return 0;
}

i16 x_dirsttl(void)
{
    (x_noaddr = 1);
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 10)) {
        {
            ((*(i8 *)A(NEAR(AD(x_subttl), x_g_count))) = 10);
        }
    }
    else {
        {
            for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_subttl), x_g_count))) = 32);
                }
            }
            while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 10) && (i16)(x_g_count != 87))) {
                {
                    ({ i8 r123_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (*(i8 *)A(NEAR(AD(x_subttl), x_g_count))) = r123_; });
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
        }
    }
    ((*(i8 *)A(NEAR(AD(x_subttl), x_g_count))) = 10);
    ((*(i8 *)A(NEAR(AD(x_subttl), (i16)(x_g_count + 1)))) = 0);
    return 0;
}

i16 x_dirask(void)
{
    (x_noaddr = 1);
    (x_showequ = 1);
    if ((i16)((i16)(x_haslabel) == 0)) {
        {
            x_errnolbl();
        }
    }
    else {
        if ((i16)((i16)(x_pass) == 1)) {
            {
                while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                    {
                        ({ i16 c124_ = (i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))); ptr c125_ = AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))); x_fputc(c124_, c125_); });
                    }
                }
                x_fputc(32, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                if ((i16)(x_argp != 0)) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_value), 0))) = (*(i8 *)A(x_argp)));
                        ({ ptr r126_ = (*(ptr *)A(({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; }))); x_argp = r126_; });
                        x_fputc((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))), AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                        x_fputc(10, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                    }
                }
                else {
                    {
                        ({ x_readline(AD(x_value)); (i16)0; });
                    }
                }
                (x_g_char = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) - 48)));
                for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equseg), x_g_count))) = 0);
                        ((*(i8 *)A(NEAR(NEAR(x_cursym2, 42), x_g_count))) = 0);
                    }
                }
                for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equval), x_g_count))) = 0);
                        ((*(i8 *)A(NEAR(NEAR(x_cursym2, 32), x_g_count))) = 0);
                    }
                }
                ((*(i8 *)A(NEAR(AD(x_equval), 0))) = x_g_char);
                ((*(i8 *)A(NEAR(x_cursym2, 32))) = x_g_char);
                ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) | 4)));
                ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) & 254)));
            }
        }
        else {
            {
                for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equseg), x_g_count))) = 0);
                    }
                }
                for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equval), x_g_count))) = 0);
                    }
                }
                ((*(i8 *)A(NEAR(AD(x_equval), 0))) = (*(i8 *)A(NEAR(x_cursym2, 32))));
                (x_noopnd = 1);
            }
        }
    }
    return 0;
}

i16 x_askchar(void)
{
    (x_noaddr = 1);
    (x_showequ = 1);
    if ((i16)((i16)(x_haslabel) == 0)) {
        {
            x_errnolbl();
        }
    }
    else {
        if ((i16)((i16)(x_pass) == 1)) {
            {
                while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                    {
                        ({ i16 c127_ = (i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))); ptr c128_ = AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))); x_fputc(c127_, c128_); });
                    }
                }
                x_fputc(32, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                if ((i16)(x_argp != 0)) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_value), 0))) = (*(i8 *)A(x_argp)));
                        ({ ptr r129_ = (*(ptr *)A(({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; }))); x_argp = r129_; });
                        x_fputc((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))), AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                        x_fputc(10, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                    }
                }
                else {
                    {
                        ({ x_readline(AD(x_value)); (i16)0; });
                    }
                }
                ({ i8 r130_ = x_letter((i8)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))))); x_g_char = r130_; });
                for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equseg), x_g_count))) = 0);
                        ((*(i8 *)A(NEAR(NEAR(x_cursym2, 42), x_g_count))) = 0);
                    }
                }
                for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equval), x_g_count))) = 0);
                        ((*(i8 *)A(NEAR(NEAR(x_cursym2, 32), x_g_count))) = 0);
                    }
                }
                ((*(i8 *)A(NEAR(AD(x_equval), 0))) = x_g_char);
                ((*(i8 *)A(NEAR(x_cursym2, 32))) = x_g_char);
                ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) | 4)));
                ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) & 254)));
            }
        }
        else {
            {
                for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equseg), x_g_count))) = 0);
                    }
                }
                for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equval), x_g_count))) = 0);
                    }
                }
                ((*(i8 *)A(NEAR(AD(x_equval), 0))) = (*(i8 *)A(NEAR(x_cursym2, 32))));
                (x_noopnd = 1);
            }
        }
    }
    return 0;
}

i16 x_askval(void)
{
    ptr l_save;
    i8 l_text[100];
    (x_noaddr = 1);
    (x_showequ = 1);
    if ((i16)((i16)(x_haslabel) == 0)) {
        {
            x_errnolbl();
        }
    }
    else {
        if ((i16)((i16)(x_pass) == 1)) {
            {
                while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                    {
                        ({ i16 c131_ = (i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))); ptr c132_ = AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))); x_fputc(c131_, c132_); });
                    }
                }
                x_fputc(32, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                if ((i16)(x_argp != 0)) {
                    {
                        for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(x_argp, x_g_count)))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(NEAR(AD(l_text), x_g_count))) = (*(i8 *)A(NEAR(x_argp, x_g_count))));
                                x_fputc((i16)((*(i8 *)A(NEAR(x_argp, x_g_count)))), AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                            }
                        }
                        ((*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 10);
                        x_fputc(10, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                        ((*(i8 *)A(NEAR(AD(l_text), x_g_count))) = 0);
                        ({ ptr r133_ = (*(ptr *)A(({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; }))); x_argp = r133_; });
                    }
                }
                else {
                    {
                        ({ x_readline(AD(l_text)); (i16)0; });
                    }
                }
                (l_save = x_lineptr);
                (x_lineptr = AD(l_text));
                x_exprval2();
                (x_lineptr = l_save);
                for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equseg), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
                        ((*(i8 *)A(NEAR(NEAR(x_cursym2, 42), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
                    }
                }
                for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equval), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                        ((*(i8 *)A(NEAR(NEAR(x_cursym2, 32), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                    }
                }
                ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) | 4)));
                ((*(i8 *)A(NEAR(x_cursym2, 45))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym2, 45)))) & 254)));
            }
        }
        else {
            {
                for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equseg), x_g_count))) = (*(i8 *)A(NEAR(NEAR(x_cursym2, 42), x_g_count))));
                    }
                }
                for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_equval), x_g_count))) = (*(i8 *)A(NEAR(NEAR(x_cursym2, 32), x_g_count))));
                    }
                }
                (x_noopnd = 1);
            }
        }
    }
    return 0;
}

i16 x_prtpass1(void)
{
    (x_noaddr = 1);
    if ((i16)((i16)(x_pass) == 1)) {
        {
            (x_g_char = (*(i8 *)A(x_lineptr)));
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != (i16)(x_g_char)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 10))) {
                {
                    ({ i16 c134_ = (i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))); ptr c135_ = AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))); x_fputc(c134_, c135_); });
                }
            }
            x_fputc(10, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
        }
    }
    while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    (x_noopnd = 1);
    return 0;
}

i16 x_prtstop(void)
{
    (x_noaddr = 1);
    (x_g_char = (*(i8 *)A(x_lineptr)));
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != (i16)(x_g_char)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 10))) {
        {
            ({ i16 c136_ = (i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))); ptr c137_ = AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))); x_fputc(c136_, c137_); });
        }
    }
    x_fputc(10, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
    while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    (x_noopnd = 1);
    (x_flag1616 = 1);
    return 0;
}

i16 x_dirends(void)
{
    (x_noaddr = 1);
    x_clrval();
    if ((i16)(x_sectsp == x_secttop)) {
        {
            x_errnest();
        }
    }
    else {
        {
            ({ ptr *v_ = &x_sectsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 2); o_; });
            (x_g_count = (i16)((*(u16 *)A(x_sectsp))));
            for ((x_g_index = 0); (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_name), x_g_index)))) != 0); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_index))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_name), x_g_index))));
                }
            }
            (x_symok = 1);
            ({ i16 r138_ = x_lookup(AD(x_value)); x_g_count = r138_; });
            if ((i16)(x_g_count == 0)) {
                {
                    x_printf(AD(t_direct_1), (const u16[]){0, 0});
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            else {
                {
                    (x_cursym2 = x_cursym);
                    (x_flag32a7 = 1);
                    x_setsect();
                }
            }
        }
    }
    return 0;
}

i16 x_dircomm(void)
{
    (x_noaddr = 1);
    ({ i8 r139_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_commch = r139_; });
    (x_incomm = 1);
    return 0;
}

i16 x_dirmcdel(void)
{
    (x_noaddr = 1);
    (x_delimset = 1);
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 123) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 91)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 40))) {
        {
            x_errarg();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 123)) {
        {
            (x_delim1 = 123);
            (x_delim2 = 125);
        }
    }
    else {
        if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 91)) {
            {
                (x_delim1 = 91);
                (x_delim2 = 93);
            }
        }
        else {
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 40)) {
                {
                    (x_delim1 = 40);
                    (x_delim2 = 41);
                }
            }
        }
    }
    return 0;
}

i16 x_dirmod(void)
{
    i16 l_i;
    if ((i16)((i16)(x_objfmt) != 1)) {
        {
            x_errmsrel();
            while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
        }
    }
    else {
        {
            if ((i16)((i16)(x_haslabel) != 0)) {
                {
                    x_errlabel();
                }
            }
            if ((i16)((i16)(x_incflag) != 0)) {
                {
                    x_errmodin();
                    (x_flag1611 = 1);
                }
            }
            if ((i16)((i16)(x_modopen) != 0)) {
                {
                    x_errnoend();
                    (x_flag1611 = 1);
                }
            }
            (x_lineno = 1);
            (x_modopen = 1);
            (x_ismodule = 1);
            (x_eofflag = 0);
            (x_modmore = 0);
            (l_i = 0);
            while ((i16)((i16)(x_endword((i8)((i16)((*(i8 *)A(x_lineptr))))) == 0) && (i16)(l_i != 32))) {
                {
                    ((*(i8 *)A(NEAR(AD(x_modname), l_i))) = (*(i8 *)A(x_lineptr)));
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            ((*(i8 *)A(NEAR(AD(x_modname), l_i))) = 0);
            while ((i16)(x_endword((i8)((i16)((*(i8 *)A(x_lineptr))))) == 0)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            (x_modbeg = (i32)((i32)((i32)(x_srcpos - (i32)(x_srcread)) + (i32)((i16)(((i32)LOW(x_srcptr) - (i32)LOW(x_srcbuf)) / 1))) - 2));
        }
    }
    return 0;
}

i16 x_direndmd(void)
{
    if ((i16)((i16)(x_objfmt) != 1)) {
        {
            x_errmsrel();
            while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
        }
    }
    else {
        {
            if ((i16)((i16)(x_incflag) != 0)) {
                {
                    x_errendin();
                    (x_flag1611 = 1);
                }
            }
            if ((i16)((i16)(x_modopen) == 0)) {
                {
                    x_errnomod();
                    (x_flag1611 = 1);
                }
            }
            (x_modopen = 0);
            (x_modmore = 1);
            (x_eofflag = 1);
            (x_srceof = 1);
            (x_modnext = (i32)((i32)(x_srcpos - (i32)(x_srcread)) + (i32)((i16)(((i32)LOW(x_srcptr) - (i32)LOW(x_srcbuf)) / 1))));
        }
    }
    return 0;
}

i16 x_dirmessg(void)
{
    if ((i16)((i16)(x_pass) == 2)) {
        {
            while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                {
                    ({ i16 c140_ = (i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))); ptr c141_ = AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))); x_fputc(c140_, c141_); });
                }
            }
            x_fputc(10, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
        }
    }
    return 0;
}

i16 x_dirmlist(void)
{
    (x_noaddr = 1);
    (x_lstmac = 1);
    return 0;
}

i16 x_dirmnlst(void)
{
    (x_noaddr = 1);
    (x_lstmac = 0);
    return 0;
}

i16 x_dirnolst(void)
{
    (x_noaddr = 1);
    if ((i16)((i16)((i16)((i16)(x_lstmode) == 4) && (i16)((i16)(x_pass) == 2)) || (i16)((i16)((i16)(x_pass) == 1) && (i16)((i16)(x_lsterror) == 1)))) {
        {
            (x_lstflags = 0);
            (x_flag327a = 1);
        }
    }
    return 0;
}

i16 x_dirmask(void)
{
    (x_noaddr = 1);
    x_immbyte();
    (x_andmask = (*(i8 *)A(NEAR(AD(x_value), 0))));
    x_skipws();
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    else {
        {
            x_errsyn();
            (x_andmask = (-1));
            (x_ormask = 0);
            goto L_done;
        }
    }
    x_skipws();
    x_immbyte();
    (x_ormask = (*(i8 *)A(NEAR(AD(x_value), 0))));
    L_done:;
    ;
    return 0;
}

i16 x_dirargck(void)
{
    (x_noaddr = 1);
    ({ i16 r142_ = x_getonoff(); x_g_count = r142_; });
    if ((i16)(x_g_count == 0)) {
        {
            (x_fewparms = 1);
        }
    }
    else {
        {
            (x_fewparms = 0);
        }
    }
    return 0;
}

i16 x_dirlngck(void)
{
    (x_noaddr = 1);
    ({ i16 r143_ = x_getonoff(); x_g_count = r143_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_chk32 = 1);
        }
    }
    else {
        {
            (x_chk32 = 0);
        }
    }
    return 0;
}

i16 x_dirsquot(void)
{
    (x_noaddr = 1);
    ({ i16 r144_ = x_getonoff(); x_g_count = r144_; });
    if ((i16)(x_g_count == 1)) {
        {
            (x_flag1604 = 1);
        }
    }
    else {
        {
            (x_flag1604 = 0);
        }
    }
    return 0;
}

i16 x_errmsrel(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_direct_2));
        }
    }
    return 0;
}

i16 x_errexit(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(x_exitmsg));
        }
    }
    return 0;
}

i16 x_errorgof(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_direct_3));
        }
    }
    return 0;
}

i16 x_errorgin(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_direct_4));
        }
    }
    return 0;
}

void setup_direct(void)
{
    memcpy(&x_eqdir, &first_eqdir, sizeof first_eqdir);
    x_eqdir.m_fn = FN(x_direqu);
}
