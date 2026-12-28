// Made by port/translate.py from src/m68k/operand.c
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
struct S_op2 {
    i8 m_name[2];
    i8 m_op[2];
    ptr m_fn;
};
_Static_assert(sizeof(struct S_op2) == 8, "layout");
struct S_op3 {
    i8 m_name[3];
    i8 m_op[2];
    u8 pad5[1];
    ptr m_fn;
};
_Static_assert(sizeof(struct S_op3) == 10, "layout");
struct S_op4 {
    i8 m_name[4];
    i8 m_op[2];
    ptr m_fn;
};
_Static_assert(sizeof(struct S_op4) == 10, "layout");
struct S_op5 {
    i8 m_name[5];
    i8 m_op[2];
    u8 pad7[1];
    ptr m_fn;
};
_Static_assert(sizeof(struct S_op5) == 12, "layout");
struct S_op6 {
    i8 m_name[6];
    i8 m_op[2];
    ptr m_fn;
};
_Static_assert(sizeof(struct S_op6) == 12, "layout");
struct S_op7 {
    i8 m_name[7];
    i8 m_op[2];
    u8 pad9[1];
    ptr m_fn;
};
_Static_assert(sizeof(struct S_op7) == 14, "layout");
struct S_op8 {
    i8 m_name[8];
    i8 m_op[2];
    ptr m_fn;
};
_Static_assert(sizeof(struct S_op8) == 14, "layout");
struct S_op9 {
    i8 m_name[9];
    i8 m_op[2];
    u8 pad11[1];
    ptr m_fn;
};
_Static_assert(sizeof(struct S_op9) == 16, "layout");
struct S_reg {
    i8 m_name[6];
    i16 m_val;
    i16 m_num;
    i16 m_kind;
};
_Static_assert(sizeof(struct S_reg) == 12, "layout");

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
extern i16 x_opsize;
extern i16 x_regnum;
extern i16 x_regkind;
extern i16 x_regsized;
extern ptr x_eastart;
extern i8 x_eafield;
extern i16 x_size1;
extern i16 x_size2;
extern i16 x_basereg;
extern i16 x_basekind;
extern i16 x_ixreg;
extern i16 x_ixkind;
extern i16 x_ixsize;
extern i16 x_ixmode;
extern i16 x_pcrel;
extern i16 x_eaflag;
extern i16 x_relflag;
extern i16 x_hassize;
extern i8 x_ext1[];
extern i8 x_ext2[];
extern i8 x_val1[];
extern i16 x_tokidx;
extern i8 x_opword[];
extern i8 x_regname[];
extern ptr x_regstart;
extern i16 x_regsize;
extern i16 x_regval;
extern i8 x_regflg1;
extern i8 x_regflg2;
extern ptr x_stkptr;
extern i16 x_stack[];
extern i16 x_mode1;
extern i16 x_mode2;
extern i8 x_eafld1;
extern i8 x_regmask[];
extern i16 x_extword;
extern i16 x_reg1;
extern i16 x_kind1;
extern i16 x_reg2;
extern ptr x_optab2[];
extern ptr x_optab3[];
extern ptr x_optab4[];
extern ptr x_optab5[];
extern ptr x_optab6[];
extern ptr x_optab7[];
extern ptr x_optab8[];
extern ptr x_optab9[];
extern ptr x_regtab[];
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

i16 x_comma(void)
{
    if (x_wsflag) {
        {
            x_skipws();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 44)) {
        {
            x_errsyn();
        }
    }
    else {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    if (x_wsflag) {
        {
            x_skipws();
        }
    }
    return 0;
}

i16 x_valcopy(ptr l_src, ptr l_dst)
{
    ptr l_p;
    i16 l_i;
    (x_g_count = 0);
    while ((i16)(x_g_count < 69)) {
        {
            ((*(i8 *)A(l_dst)) = (*(i8 *)A(l_src)));
            ({ ptr *v_ = &l_src; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ({ ptr *v_ = &l_dst; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

i16 x_valswap(ptr l_a, ptr l_b)
{
    i16 l_i;
    i8 l_c;
    (x_g_count = 0);
    while ((i16)(x_g_count < 69)) {
        {
            (l_c = (*(i8 *)A(l_a)));
            ((*(i8 *)A(l_a)) = (*(i8 *)A(l_b)));
            ({ ptr *v_ = &l_a; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ((*(i8 *)A(l_b)) = l_c);
            ({ ptr *v_ = &l_b; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

i16 x_skipop(void)
{
    while ((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 44) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 41)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 40)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 59)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 10))) {
        {
            if (x_wsflag) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            else {
                if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 42)) {
                    {
                        if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -1)))) == 32) || (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -1)))) == 9))) {
                            {
                                ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                break;
                            }
                        }
                        ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    }
                }
                else {
                    {
                        ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    }
                }
            }
        }
    }
    return 0;
}

i16 x_chkdisp(void)
{
    ptr l_start;
    ptr l_paren;
    i16 l_n;
    ({ i16 r1_ = (x_eaflag = 0); x_pcrel = r1_; });
    (l_start = x_lineptr);
    while ((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 44) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 32)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 9)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 10))) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
        {
            L_again:;
            (l_paren = x_lineptr);
            (l_n = 0);
            while ((i16)((i16)(l_n != 5) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 40))) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                    ({ i16 *v_ = &l_n; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 40)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            if ((i16)(({ i16 r2_ = x_getreg(); x_g_count = r2_; }) != 1)) {
                {
                    (x_lineptr = l_paren);
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    if ((i16)((i16)(({ i16 r3_ = x_getreg(); x_g_count = r3_; }) != 1) || (i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 41) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 44)))) {
                        {
                            (x_lineptr = l_start);
                            return 0;
                        }
                    }
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
                {
                    (x_ixmode = 1);
                }
            }
            if ((i16)(x_regkind == 8)) {
                {
                    (x_pcrel = 1);
                }
            }
            (x_eaflag = 1);
        }
    }
    else {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 43)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 41)) {
                {
                    goto L_again;
                }
            }
            (x_lineptr = l_start);
            return 0;
        }
    }
    (x_lineptr = l_start);
    return 1;
    return 0;
}

i16 x_valsize(void)
{
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_undefd), x_opnum)))) == 1)) {
        {
            if ((i16)(x_eaflag == 1)) {
                {
                    if ((i16)((i16)(x_pcrel != 0) && (i16)(x_ixmode != 0))) {
                        {
                            if ((i16)((i16)(x_pass) == 1)) {
                                {
                                    return 1;
                                }
                            }
                        }
                    }
                    else {
                        {
                            return 2;
                        }
                    }
                }
            }
            else {
                if ((i16)(x_relflag != 0)) {
                    {
                        if ((i16)(x_hassize == 1)) {
                            {
                                if ((i16)((i16)(x_pass) == 1)) {
                                    {
                                        return 2;
                                    }
                                }
                            }
                        }
                        else {
                            {
                                return 3;
                            }
                        }
                    }
                }
                else {
                    {
                        return 3;
                    }
                }
            }
        }
    }
    if ((i16)(x_eaflag == 0)) {
        {
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_undef1), x_opnum)))) == 1)) {
                {
                    return 2;
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_undef2), x_opnum)))) == 1)) {
                {
                    return 2;
                }
            }
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            if ((i16)(x_eaflag == 1)) {
                {
                    return 2;
                }
            }
            return 3;
        }
    }
    if (x_isrel(x_opnum)) {
        {
            if ((i16)(x_pcrel == 1)) {
                {
                    if ((i16)((*(i16 *)A(NEAR(AD(x_opsect), (x_opnum) * 2))) == x_cursect)) {
                        {
                            goto L_range;
                        }
                    }
                    else {
                        {
                            return 2;
                        }
                    }
                }
            }
            else {
                if ((i16)(x_eaflag == 1)) {
                    {
                        return 2;
                    }
                }
                else {
                    {
                        return 3;
                    }
                }
            }
        }
    }
    L_range:;
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & 128)) {
        {
            if ((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & (i16)((*(i8 *)A(NEAR(AD(x_value), 2))))) & 255) != 255) || (i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128)))) {
                {
                    return 3;
                }
            }
            if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 255) == 255) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128))) {
                {
                    return 1;
                }
            }
            return 2;
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) | (i16)((*(i8 *)A(NEAR(AD(x_value), 2)))))) {
        {
            return 3;
        }
    }
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) == 0) && (i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128)))) {
        {
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == 0)) {
                {
                    return 0;
                }
            }
            return 1;
        }
    }
    return 2;
    return 0;
}

i16 x_datasize(void)
{
    if (x_isrel(x_opnum)) {
        {
            return 3;
        }
    }
    if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & 128))) {
        {
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) | (i16)((*(i8 *)A(NEAR(AD(x_value), 2)))))) {
                {
                    return 3;
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) == 0)) {
                {
                    return 1;
                }
            }
            return 2;
        }
    }
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & (i16)((*(i8 *)A(NEAR(AD(x_value), 2))))) & 255) != 255)) {
        {
            return 3;
        }
    }
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 255) == 255)) {
        {
            return 1;
        }
    }
    return 2;
    return 0;
}

i16 x_brsize(void)
{
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_undefd), x_opnum)))) == 1)) {
        {
            if ((i16)((i16)(x_hassize == 1) || (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) & 240) == 80))) {
                {
                    if ((i16)((i16)(x_pass) == 1)) {
                        {
                            return x_opsize;
                        }
                    }
                }
            }
            else {
                {
                    return 2;
                }
            }
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            if ((i16)(x_opsize == 1)) {
                {
                    x_errlong();
                }
            }
            return 2;
        }
    }
    if (x_isrel(x_opnum)) {
        {
            if ((i16)((*(i16 *)A(NEAR(AD(x_opsect), (x_opnum) * 2))) == x_cursect)) {
                {
                    goto L_range;
                }
            }
            else {
                {
                    return 2;
                }
            }
        }
    }
    L_range:;
    if ((i16)((i16)((i16)(x_pass) == 1) && (i16)(x_hassize == 1))) {
        {
            return x_opsize;
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 9)))) & 128)) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 4)))) & 255) != 255)) {
                {
                    return 3;
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & (i16)((*(i8 *)A(NEAR(AD(x_value), 2))))) & 255) != 255) || (i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128)))) {
                {
                    return 3;
                }
            }
            if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 255) == 255) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128))) {
                {
                    return 1;
                }
            }
            return 2;
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 4)))) != 0)) {
        {
            return 3;
        }
    }
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) | (i16)((*(i8 *)A(NEAR(AD(x_value), 2))))) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128))) {
        {
            return 3;
        }
    }
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) == 0) && (i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128)))) {
        {
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == 0)) {
                {
                    return 2;
                }
            }
            return 1;
        }
    }
    return 2;
    return 0;
}

i16 x_findop(void)
{
    i16 l_letter;
    i16 l_found;
    i16 l_len;
    ptr l_p2;
    ptr l_p3;
    ptr l_p4;
    ptr l_p5;
    ptr l_p6;
    ptr l_p7;
    ptr l_p8;
    ptr l_p9;
    ptr l_fn;
    ({ i16 r5_ = ({ i16 r4_ = (x_hassize = 0); x_opsize = r4_; }); l_found = r5_; });
    (x_stkptr = NEAR(NEAR(AD(x_stack), 100), -2));
    if ((i16)((i16)((l_letter = (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 223)) < 65) || (i16)(l_letter > 90))) {
        {
            goto L_out;
        }
    }
    ({ i16 r7_ = 65; i16 *l6_ = &l_letter; *l6_ = (i16)(*l6_ - r7_); });
    (x_tokidx = 0);
    while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), x_tokidx)))) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), x_tokidx)))) != 46))) {
        {
            ({ i16 *v_ = &x_tokidx; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), x_tokidx)))) == 46)) {
                {
                    (x_hassize = 1);
                    ({ i16 *v_ = &x_tokidx; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    switch ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), x_tokidx)))) & 223)) {
                        {
                            case 66:;
                            (x_opsize = 1);
                            break;
                            case 87:;
                            (x_opsize = 2);
                            break;
                            case 76:;
                            (x_opsize = 3);
                            break;
                            case 83:;
                            (x_opsize = 1);
                            break;
                            default:;
                            goto L_out;
                        }
                    }
                    ({ i16 *v_ = &x_tokidx; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    (l_len = (i16)(x_tokidx - 2));
                    break;
                }
            }
            (x_opsize = 2);
            (l_len = x_tokidx);
        }
    }
    if ((i16)(l_len == 2)) {
        {
            if ((i16)((l_p2 = (*(ptr *)A(NEAR(AD(x_optab2), (l_letter) * 4)))) == 0)) {
                {
                    goto L_out;
                }
            }
            while ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op2 *)A(l_p2)).m_name), 0)))) != 0)) {
                {
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op2 *)A(l_p2)).m_name), 0)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 0))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op2 *)A(l_p2)).m_name), 1)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 1))))))) {
                        {
                            (l_found = 1);
                            break;
                        }
                    }
                    ({ ptr *v_ = &l_p2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 8); o_; });
                }
            }
            if ((i16)(l_found == 1)) {
                {
                    x_alignpc(1);
                    ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (*(i8 *)A(NEAR(AD((*(struct S_op2 *)A(l_p2)).m_op), 0))));
                    ((*(i8 *)A(NEAR(AD(x_opword), 1))) = (*(i8 *)A(NEAR(AD((*(struct S_op2 *)A(l_p2)).m_op), 1))));
                    ((i16 (*)(void))A((*(struct S_op2 *)A(l_p2)).m_fn))();
                }
            }
        }
    }
    else {
        if ((i16)(l_len == 3)) {
            {
                if ((i16)((l_p3 = (*(ptr *)A(NEAR(AD(x_optab3), (l_letter) * 4)))) == 0)) {
                    {
                        goto L_out;
                    }
                }
                while ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op3 *)A(l_p3)).m_name), 0)))) != 0)) {
                    {
                        if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op3 *)A(l_p3)).m_name), 0)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 0))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op3 *)A(l_p3)).m_name), 1)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 1)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op3 *)A(l_p3)).m_name), 2)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 2))))))) {
                            {
                                (l_found = 1);
                                break;
                            }
                        }
                        ({ ptr *v_ = &l_p3; ptr o_ = (*v_); (*v_) = NEAR((*v_), 10); o_; });
                    }
                }
                if ((i16)(l_found == 1)) {
                    {
                        x_alignpc(1);
                        ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (*(i8 *)A(NEAR(AD((*(struct S_op3 *)A(l_p3)).m_op), 0))));
                        ((*(i8 *)A(NEAR(AD(x_opword), 1))) = (*(i8 *)A(NEAR(AD((*(struct S_op3 *)A(l_p3)).m_op), 1))));
                        ((i16 (*)(void))A((*(struct S_op3 *)A(l_p3)).m_fn))();
                    }
                }
            }
        }
        else {
            if ((i16)(l_len == 4)) {
                {
                    if ((i16)((l_p4 = (*(ptr *)A(NEAR(AD(x_optab4), (l_letter) * 4)))) == 0)) {
                        {
                            goto L_out;
                        }
                    }
                    while ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op4 *)A(l_p4)).m_name), 0)))) != 0)) {
                        {
                            if ((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op4 *)A(l_p4)).m_name), 0)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 0))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op4 *)A(l_p4)).m_name), 1)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 1)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op4 *)A(l_p4)).m_name), 2)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 2)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op4 *)A(l_p4)).m_name), 3)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 3))))))) {
                                {
                                    (l_found = 1);
                                    break;
                                }
                            }
                            ({ ptr *v_ = &l_p4; ptr o_ = (*v_); (*v_) = NEAR((*v_), 10); o_; });
                        }
                    }
                    if ((i16)(l_found == 1)) {
                        {
                            x_alignpc(1);
                            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (*(i8 *)A(NEAR(AD((*(struct S_op4 *)A(l_p4)).m_op), 0))));
                            ((*(i8 *)A(NEAR(AD(x_opword), 1))) = (*(i8 *)A(NEAR(AD((*(struct S_op4 *)A(l_p4)).m_op), 1))));
                            ((i16 (*)(void))A((*(struct S_op4 *)A(l_p4)).m_fn))();
                        }
                    }
                }
            }
            else {
                if ((i16)(l_len == 5)) {
                    {
                        if ((i16)((l_p5 = (*(ptr *)A(NEAR(AD(x_optab5), (l_letter) * 4)))) == 0)) {
                            {
                                goto L_out;
                            }
                        }
                        while ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op5 *)A(l_p5)).m_name), 0)))) != 0)) {
                            {
                                if ((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op5 *)A(l_p5)).m_name), 0)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 0))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op5 *)A(l_p5)).m_name), 1)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 1)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op5 *)A(l_p5)).m_name), 2)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 2)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op5 *)A(l_p5)).m_name), 3)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 3)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op5 *)A(l_p5)).m_name), 4)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 4))))))) {
                                    {
                                        (l_found = 1);
                                        break;
                                    }
                                }
                                ({ ptr *v_ = &l_p5; ptr o_ = (*v_); (*v_) = NEAR((*v_), 12); o_; });
                            }
                        }
                        if ((i16)(l_found == 1)) {
                            {
                                x_alignpc(1);
                                ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (*(i8 *)A(NEAR(AD((*(struct S_op5 *)A(l_p5)).m_op), 0))));
                                ((*(i8 *)A(NEAR(AD(x_opword), 1))) = (*(i8 *)A(NEAR(AD((*(struct S_op5 *)A(l_p5)).m_op), 1))));
                                ((i16 (*)(void))A((*(struct S_op5 *)A(l_p5)).m_fn))();
                            }
                        }
                    }
                }
                else {
                    if ((i16)(l_len == 6)) {
                        {
                            if ((i16)((l_p6 = (*(ptr *)A(NEAR(AD(x_optab6), (l_letter) * 4)))) == 0)) {
                                {
                                    goto L_out;
                                }
                            }
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op6 *)A(l_p6)).m_name), 0)))) != 0)) {
                                {
                                    if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op6 *)A(l_p6)).m_name), 0)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 0))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op6 *)A(l_p6)).m_name), 1)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 1)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op6 *)A(l_p6)).m_name), 2)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 2)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op6 *)A(l_p6)).m_name), 3)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 3)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op6 *)A(l_p6)).m_name), 4)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 4)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op6 *)A(l_p6)).m_name), 5)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 5))))))) {
                                        {
                                            (l_found = 1);
                                            break;
                                        }
                                    }
                                    ({ ptr *v_ = &l_p6; ptr o_ = (*v_); (*v_) = NEAR((*v_), 12); o_; });
                                }
                            }
                            if ((i16)(l_found == 1)) {
                                {
                                    x_alignpc(1);
                                    ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (*(i8 *)A(NEAR(AD((*(struct S_op6 *)A(l_p6)).m_op), 0))));
                                    ((*(i8 *)A(NEAR(AD(x_opword), 1))) = (*(i8 *)A(NEAR(AD((*(struct S_op6 *)A(l_p6)).m_op), 1))));
                                    ((i16 (*)(void))A((*(struct S_op6 *)A(l_p6)).m_fn))();
                                }
                            }
                        }
                    }
                    else {
                        if ((i16)(l_len == 7)) {
                            {
                                if ((i16)((l_p7 = (*(ptr *)A(NEAR(AD(x_optab7), (l_letter) * 4)))) == 0)) {
                                    {
                                        goto L_out;
                                    }
                                }
                                while ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op7 *)A(l_p7)).m_name), 0)))) != 0)) {
                                    {
                                        if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op7 *)A(l_p7)).m_name), 0)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 0))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op7 *)A(l_p7)).m_name), 1)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 1)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op7 *)A(l_p7)).m_name), 2)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 2)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op7 *)A(l_p7)).m_name), 3)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 3)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op7 *)A(l_p7)).m_name), 4)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 4)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op7 *)A(l_p7)).m_name), 5)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 5)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op7 *)A(l_p7)).m_name), 6)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 6))))))) {
                                            {
                                                (l_found = 1);
                                                break;
                                            }
                                        }
                                        ({ ptr *v_ = &l_p7; ptr o_ = (*v_); (*v_) = NEAR((*v_), 14); o_; });
                                    }
                                }
                                if ((i16)(l_found == 1)) {
                                    {
                                        x_alignpc(1);
                                        ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (*(i8 *)A(NEAR(AD((*(struct S_op7 *)A(l_p7)).m_op), 0))));
                                        ((*(i8 *)A(NEAR(AD(x_opword), 1))) = (*(i8 *)A(NEAR(AD((*(struct S_op7 *)A(l_p7)).m_op), 1))));
                                        ((i16 (*)(void))A((*(struct S_op7 *)A(l_p7)).m_fn))();
                                    }
                                }
                            }
                        }
                        else {
                            if ((i16)(l_len == 8)) {
                                {
                                    if ((i16)((l_p8 = (*(ptr *)A(NEAR(AD(x_optab8), (l_letter) * 4)))) == 0)) {
                                        {
                                            goto L_out;
                                        }
                                    }
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op8 *)A(l_p8)).m_name), 0)))) != 0)) {
                                        {
                                            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op8 *)A(l_p8)).m_name), 0)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 0))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op8 *)A(l_p8)).m_name), 1)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 1)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op8 *)A(l_p8)).m_name), 2)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 2)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op8 *)A(l_p8)).m_name), 3)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 3)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op8 *)A(l_p8)).m_name), 4)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 4)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op8 *)A(l_p8)).m_name), 5)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 5)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op8 *)A(l_p8)).m_name), 6)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 6)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op8 *)A(l_p8)).m_name), 7)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 7))))))) {
                                                {
                                                    (l_found = 1);
                                                    break;
                                                }
                                            }
                                            ({ ptr *v_ = &l_p8; ptr o_ = (*v_); (*v_) = NEAR((*v_), 14); o_; });
                                        }
                                    }
                                    if ((i16)(l_found == 1)) {
                                        {
                                            x_alignpc(1);
                                            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (*(i8 *)A(NEAR(AD((*(struct S_op8 *)A(l_p8)).m_op), 0))));
                                            ((*(i8 *)A(NEAR(AD(x_opword), 1))) = (*(i8 *)A(NEAR(AD((*(struct S_op8 *)A(l_p8)).m_op), 1))));
                                            ((i16 (*)(void))A((*(struct S_op8 *)A(l_p8)).m_fn))();
                                        }
                                    }
                                }
                            }
                            else {
                                if ((i16)(l_len == 9)) {
                                    {
                                        if ((i16)((l_p9 = (*(ptr *)A(NEAR(AD(x_optab9), (l_letter) * 4)))) == 0)) {
                                            {
                                                goto L_out;
                                            }
                                        }
                                        while ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_name), 0)))) != 0)) {
                                            {
                                                if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_name), 0)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 0))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_name), 1)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 1)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_name), 2)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 2)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_name), 3)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 3)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_name), 4)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 4)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_name), 5)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 5)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_name), 6)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 6)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_name), 7)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 7)))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_name), 8)))) == (i16)((*(i8 *)A(NEAR(AD(x_value), 8))))))) {
                                                    {
                                                        (l_found = 1);
                                                        break;
                                                    }
                                                }
                                                ({ ptr *v_ = &l_p9; ptr o_ = (*v_); (*v_) = NEAR((*v_), 16); o_; });
                                            }
                                        }
                                        if ((i16)(l_found == 1)) {
                                            {
                                                x_alignpc(1);
                                                ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_op), 0))));
                                                ((*(i8 *)A(NEAR(AD(x_opword), 1))) = (*(i8 *)A(NEAR(AD((*(struct S_op9 *)A(l_p9)).m_op), 1))));
                                                ((i16 (*)(void))A((*(struct S_op9 *)A(l_p9)).m_fn))();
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
    L_out:;
    return l_found;
    return 0;
}

i16 x_getreg(void)
{
    i16 l_letter;
    i16 l_found;
    ptr l_p;
    i16 l_i;
    i8 l_c;
    (x_regsize = 2);
    ({ i16 r9_ = ({ i16 r8_ = (x_regsized = 0); l_i = r8_; }); l_found = r9_; });
    if ((i16)((i16)((l_letter = (i16)((i16)((*(i8 *)A(x_lineptr))) & 223)) < 65) || (i16)(l_letter > 90))) {
        {
            goto L_out;
        }
    }
    ({ i16 r11_ = 65; i16 *l10_ = &l_letter; *l10_ = (i16)(*l10_ - r11_); });
    if ((i16)((l_p = (*(ptr *)A(NEAR(AD(x_regtab), (l_letter) * 4)))) == 0)) {
        {
            goto L_out;
        }
    }
    (x_regstart = x_lineptr);
    (l_c = (*(i8 *)A(x_lineptr)));
    while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)(l_c) != 44) && (i16)((i16)(l_c) != 10)) && (i16)((i16)(l_c) != 9)) && (i16)((i16)(l_c) != 59)) && (i16)((i16)(l_c) != 32)) && (i16)((i16)(l_c) != 41)) && (i16)((i16)(l_c) != 93)) && (i16)((i16)(l_c) != 58)) && (i16)((i16)(l_c) != 125)) && (i16)((i16)(l_c) != 42)) && (i16)((i16)(l_c) != 123))) {
        {
            if ((i16)((i16)((i16)(l_c) >= 48) && (i16)((i16)(l_c) <= 57))) {
                {
                    ((*(i8 *)A(NEAR(AD(x_regname), l_i))) = l_c);
                }
            }
            else {
                {
                    ((*(i8 *)A(NEAR(AD(x_regname), l_i))) = (i8)((i16)((i16)(l_c) & 223)));
                }
            }
            ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            if ((i16)(l_i == 6)) {
                {
                    (x_lineptr = x_regstart);
                    goto L_out;
                }
            }
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            if ((i16)((i16)((l_c = (*(i8 *)A(x_lineptr)))) == 46)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    (l_c = (i8)((i16)((i16)((*(i8 *)A(x_lineptr))) & 223)));
                    (x_regsized = 1);
                    if ((i16)((i16)(l_c) == 87)) {
                        {
                            (x_regsize = 2);
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    else {
                        if ((i16)((i16)(l_c) == 76)) {
                            {
                                (x_regsize = 3);
                                ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            }
                        }
                        else {
                            {
                                (x_regsize = 1);
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
    ((*(i8 *)A(NEAR(AD(x_regname), l_i))) = 0);
    while ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_reg *)A(l_p)).m_name), 0)))) != 0)) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_reg *)A(l_p)).m_name), 0)))) == (i16)((*(i8 *)A(NEAR(AD(x_regname), 0))))) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_reg *)A(l_p)).m_name), 1)))) == (i16)((*(i8 *)A(NEAR(AD(x_regname), 1))))))) {
                {
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_regname), 2)))) == 0) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_reg *)A(l_p)).m_name), 2)))) == 0))) {
                        {
                            (l_found = 1);
                            break;
                        }
                    }
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_reg *)A(l_p)).m_name), 2)))) == (i16)((*(i8 *)A(NEAR(AD(x_regname), 2)))))) {
                        {
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_regname), 3)))) == 0) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_reg *)A(l_p)).m_name), 3)))) == 0))) {
                                {
                                    (l_found = 1);
                                    break;
                                }
                            }
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_reg *)A(l_p)).m_name), 3)))) == (i16)((*(i8 *)A(NEAR(AD(x_regname), 3)))))) {
                                {
                                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_regname), 4)))) == 0) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_reg *)A(l_p)).m_name), 4)))) == 0))) {
                                        {
                                            (l_found = 1);
                                            break;
                                        }
                                    }
                                    if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_reg *)A(l_p)).m_name), 4)))) == (i16)((*(i8 *)A(NEAR(AD(x_regname), 4))))) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_regname), 5)))) == 0)) && (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_reg *)A(l_p)).m_name), 5)))) == 0))) {
                                        {
                                            (l_found = 1);
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            ({ ptr *v_ = &l_p; ptr o_ = (*v_); (*v_) = NEAR((*v_), 12); o_; });
        }
    }
    if ((i16)(l_found == 1)) {
        {
            if ((i16)((i16)((*(struct S_reg *)A(l_p)).m_kind == 6) && (i16)((i16)(x_regflg1) == 0))) {
                {
                    if (x_regflg2) {
                        {
                            if ((i16)((i16)((*(struct S_reg *)A(l_p)).m_val == 8) && (i16)((*(struct S_reg *)A(l_p)).m_num == 0))) {
                                {
                                    goto L_accept;
                                }
                            }
                            else {
                                {
                                    (l_found = 0);
                                    (x_lineptr = x_regstart);
                                    goto L_out;
                                }
                            }
                        }
                    }
                    else {
                        {
                            (l_found = 0);
                            (x_lineptr = x_regstart);
                            goto L_out;
                        }
                    }
                }
            }
            L_accept:;
            (x_regval = (*(struct S_reg *)A(l_p)).m_val);
            (x_regnum = (*(struct S_reg *)A(l_p)).m_num);
            (x_regkind = (*(struct S_reg *)A(l_p)).m_kind);
            if ((i16)((i16)(x_regsized == 1) && (i16)(x_regsize == 1))) {
                {
                    x_errrsize();
                }
            }
            (x_ixsize = x_regsize);
        }
    }
    else {
        {
            (x_lineptr = x_regstart);
        }
    }
    L_out:;
    return l_found;
    return 0;
}

i16 x_parenreg(void)
{
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 40)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    ({ i16 r12_ = x_getreg(); x_g_count = r12_; });
    return x_g_count;
}

i16 x_emitea1(void)
{
    switch (x_mode1) {
        {
            case 6:;
            case 13:;
            x_valswap(AD(x_val1), AD(x_value));
            if ((i16)(x_mode1 == 6)) {
                {
                    x_xdisp16(1);
                    x_rdisp16(1);
                }
            }
            else {
                {
                    x_xpcrel(1, 0);
                    x_rpcrel(1, 2);
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
            x_valswap(AD(x_val1), AD(x_value));
            break;
            case 7:;
            case 14:;
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_ext1), 0))));
            x_valswap(AD(x_val1), AD(x_value));
            if ((i16)(x_mode1 == 7)) {
                {
                    x_xdisp8(1);
                }
            }
            else {
                {
                    x_chkext(1);
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
            x_valswap(AD(x_val1), AD(x_value));
            break;
            case 11:;
            case 12:;
            x_valswap(AD(x_val1), AD(x_value));
            if ((i16)(x_size1 == 3)) {
                {
                    goto L_lword;
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_undef1), 1)))) == 1)) {
                {
                    x_rabswu(1);
                    x_xabswu(1);
                }
            }
            else {
                {
                    x_rabsw(1);
                    x_xabsw(1);
                }
            }
            goto L_word;
            case 19:;
            x_valswap(AD(x_val1), AD(x_value));
            switch (x_opsize) {
                {
                    case 1:;
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                    x_ximmb(1);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                    break;
                    case 2:;
                    x_rimmw(1);
                    x_ximmw(1);
                    L_word:;
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                    break;
                    case 3:;
                    L_lword:;
                    x_xlong(1);
                    x_rlong(1);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                    break;
                    default:;
                    goto L_lword;
                }
            }
            x_valswap(AD(x_val1), AD(x_value));
            break;
            default:;
            break;
        }
    }
    return 0;
}

i16 x_emitea2(void)
{
    switch (x_mode2) {
        {
            case 6:;
            case 13:;
            if ((i16)(x_mode2 == 6)) {
                {
                    x_xdisp16(x_opnum);
                    x_rdisp16(x_opnum);
                }
            }
            else {
                {
                    x_xpcrel(x_opnum, 0);
                    x_rpcrel(x_opnum, 2);
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
            break;
            case 7:;
            case 14:;
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_ext2), 0))));
            if ((i16)(x_mode2 == 7)) {
                {
                    x_xdisp8(x_opnum);
                }
            }
            else {
                {
                    x_chkext(x_opnum);
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
            break;
            case 11:;
            case 12:;
            if ((i16)(x_size2 == 3)) {
                {
                    goto L_lword;
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_undef1), x_opnum)))) == 1)) {
                {
                    x_rabswu(x_opnum);
                    x_xabswu(x_opnum);
                }
            }
            else {
                {
                    x_rabsw(x_opnum);
                    x_xabsw(x_opnum);
                }
            }
            goto L_word;
            case 19:;
            switch (x_opsize) {
                {
                    case 1:;
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                    x_ximmb(x_opnum);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                    break;
                    case 2:;
                    x_rimmw(x_opnum);
                    x_ximmw(x_opnum);
                    L_word:;
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                    break;
                    case 3:;
                    L_lword:;
                    x_xlong(x_opnum);
                    x_rlong(x_opnum);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                    break;
                    default:;
                    goto L_lword;
                }
            }
            break;
            default:;
            break;
        }
    }
    return 0;
}

void setup_operand(void)
{
}
