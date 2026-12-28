// Made by port/translate.py from src/m68k/instr.c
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

i16 x_insnone(void)
{
    if ((i16)(x_hassize == 1)) {
        {
            x_errsize();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 1))));
    (x_noopnd = 1);
    return 0;
}

i16 x_insclr(void)
{
    ({ i16 r1_ = x_getea(); x_mode1 = r1_; });
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    switch (x_mode1) {
        {
            case 1:;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            break;
            default:;
            x_errmode();
        }
    }
    if ((i16)((i16)((i16)(x_opsize == 1) || (i16)(x_opsize == 2)) || (i16)(x_opsize == 3))) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafield))));
        }
    }
    else {
        {
            x_errisize();
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize & 3), (u16)(6)) | (i16)(x_eafield))));
        }
    }
    x_emitea1();
    return 0;
}

i16 x_insjmp(void)
{
    if ((i16)(x_opsize != 2)) {
        {
            x_errisize();
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) == 78)) {
        {
            (x_relflag = 1);
        }
    }
    ({ i16 r2_ = x_getea(); x_mode1 = r2_; });
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    switch (x_mode1) {
        {
            case 3:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            case 13:;
            case 14:;
            break;
            default:;
            x_errmode();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | (i16)(x_eafield))));
    x_emitea1();
    return 0;
}

i16 x_insscc(void)
{
    if ((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 1))) {
        {
            x_errisize();
        }
    }
    ({ i16 r3_ = x_getea(); x_mode1 = r3_; });
    switch (x_mode1) {
        {
            case 1:;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            break;
            default:;
            x_errmode();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | (i16)(x_eafield))));
    x_emitea1();
    return 0;
}

i16 x_inslea(void)
{
    if ((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 3))) {
        {
            x_errisize();
        }
    }
    ({ i16 r4_ = x_getea(); x_mode1 = r4_; });
    (x_eafld1 = x_eafield);
    switch (x_mode1) {
        {
            case 3:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            case 13:;
            case 14:;
            break;
            default:;
            x_errmode();
        }
    }
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r5_ = x_getea(); x_mode2 = r5_; });
    if ((i16)(x_mode2 != 2)) {
        {
            x_errmode();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | (i16)(x_eafld1))));
    x_emitea1();
    return 0;
}

i16 x_insadd(void)
{
    ({ i16 r6_ = x_getea(); x_mode1 = r6_; });
    if ((i16)((i16)(x_mode1 == 2) && (i16)(x_opsize == 1))) {
        {
            x_errisize();
        }
    }
    (x_reg1 = x_regnum);
    (x_eafld1 = x_eafield);
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r7_ = x_getea(); x_mode2 = r7_; });
    switch (x_mode2) {
        {
            case 1:;
            case 2:;
            break;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            if ((i16)((i16)(x_mode1 != 1) && (i16)(x_mode1 != 19))) {
                {
                    x_errmode();
                }
            }
            break;
            default:;
            x_errmode();
        }
    }
    if ((i16)((i16)(x_mode2 == 2) && (i16)(x_opsize == 1))) {
        {
            x_errisize();
        }
    }
    else {
        if ((i16)((i16)((i16)(x_opsize != 1) && (i16)(x_opsize != 2)) && (i16)(x_opsize != 3))) {
            {
                x_errisize();
            }
        }
    }
    if ((i16)(x_mode1 == 19)) {
        {
            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 1)))) | (i16)((*(i8 *)A(NEAR(AD(x_val1), 2))))) | (i16)((*(i8 *)A(NEAR(AD(x_val1), 3))))) == 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) > 0)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) <= 8)) && (i16)(x_isrel(1) == 0)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), 1)))) == 0)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_undefd), 1)))) == 0))) {
                {
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) == 8)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_val1), 0))) = 0);
                        }
                    }
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) & 255) == 208)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (i8)((i16)(SHL_i16((*(i8 *)A(NEAR(AD(x_val1), 0))), (u16)(1)) | 80)));
                        }
                    }
                    else {
                        {
                            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (i8)((i16)(SHL_i16((*(i8 *)A(NEAR(AD(x_val1), 0))), (u16)(1)) | 81)));
                        }
                    }
                }
            }
            else {
                if ((i16)(x_mode2 == 2)) {
                    {
                        (x_eafield = x_eafld1);
                        if ((i16)(x_opsize == 3)) {
                            {
                                ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | 1) | SHL_i16(x_regnum, (u16)(1)))));
                            }
                        }
                        else {
                            {
                                ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
                            }
                        }
                        ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
                        ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafield) | 192)));
                        goto L_extend;
                    }
                }
                else {
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) & 255) == 208)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = 6);
                        }
                    }
                    else {
                        {
                            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = 4);
                        }
                    }
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafield))));
        }
    }
    else {
        if ((i16)(x_mode2 == 2)) {
            {
                (x_eafield = x_eafld1);
                if ((i16)(x_opsize == 3)) {
                    {
                        ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | 1) | SHL_i16(x_regnum, (u16)(1)))));
                    }
                }
                else {
                    {
                        ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
                    }
                }
                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafield) | 192)));
            }
        }
        else {
            if ((i16)(x_mode2 == 1)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafld1))));
                }
            }
            else {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_reg1, (u16)(1))) | 1)));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafield))));
                }
            }
        }
    }
    L_extend:;
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) & 240) != 80)) {
        {
            x_emitea1();
        }
    }
    x_emitea2();
    return 0;
}

i16 x_insaddi(void)
{
    ({ i16 r8_ = x_getea(); x_mode1 = r8_; });
    if ((i16)(x_mode1 != 19)) {
        {
            x_errmode();
        }
    }
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r9_ = x_getea(); x_mode2 = r9_; });
    switch (x_mode2) {
        {
            case 1:;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            break;
            default:;
            x_errmode();
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 1)))) | (i16)((*(i8 *)A(NEAR(AD(x_val1), 2))))) | (i16)((*(i8 *)A(NEAR(AD(x_val1), 3))))) == 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) > 0)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) <= 8)) && (i16)(x_isrel(1) == 0)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), 1)))) == 0)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_undefd), 1)))) == 0))) {
        {
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) == 8)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_val1), 0))) = 0);
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) == 6)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (i8)((i16)(SHL_i16((*(i8 *)A(NEAR(AD(x_val1), 0))), (u16)(1)) | 80)));
                }
            }
            else {
                {
                    ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (i8)((i16)(SHL_i16((*(i8 *)A(NEAR(AD(x_val1), 0))), (u16)(1)) | 81)));
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafield))));
        }
    }
    else {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafield))));
            x_emitea1();
        }
    }
    x_emitea2();
    return 0;
}

i16 x_inscmp(void)
{
    if ((i16)((i16)((i16)(x_opsize != 1) && (i16)(x_opsize != 2)) && (i16)(x_opsize != 3))) {
        {
            x_errisize();
        }
    }
    ({ i16 r10_ = x_getea(); x_mode1 = r10_; });
    (x_eafld1 = x_eafield);
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) == 12) && (i16)(x_mode1 != 19))) {
        {
            x_errmode();
            (x_mode1 = 19);
        }
    }
    if ((i16)((i16)(x_mode1 == 2) && (i16)(x_opsize == 1))) {
        {
            x_errisize();
        }
    }
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r11_ = x_getea(); x_mode2 = r11_; });
    switch (x_mode2) {
        {
            case 1:;
            if ((i16)(x_mode1 == 19)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_opword), 0))) = 12);
                }
            }
            else {
                {
                    ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
                }
            }
            break;
            case 2:;
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) == 12)) {
                {
                    if ((i16)((i16)(x_hassize == 1) && (i16)(x_opsize == 1))) {
                        {
                            x_errisize();
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (-80));
                }
            }
            if ((i16)(x_opsize == 3)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | (i16)(SHL_i16(x_regnum, (u16)(1)) | 1))));
                }
            }
            else {
                if ((i16)(x_opsize != 2)) {
                    {
                        x_errisize();
                        ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
                    }
                }
                else {
                    {
                        ((*(i8 *)A(NEAR(AD(x_opword), 0))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
                    }
                }
            }
            break;
            case 4:;
            switch (x_mode1) {
                {
                    case 19:;
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) & 255) != 177)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = 12);
                        }
                    }
                    else {
                        {
                            x_errmode();
                        }
                    }
                    break;
                    case 4:;
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16(x_regnum, (u16)(1)) | 177)));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | 8) | (i16)((i16)(x_eafld1) & 7))));
                    return 0;
                    default:;
                    x_errmode();
                    break;
                }
            }
            break;
            case 3:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            if ((i16)(x_mode1 == 19)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 12);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafield))));
                    x_emitea1();
                    x_emitea2();
                    return 0;
                }
            }
            x_errmode();
            break;
            default:;
            x_errmode();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    if ((i16)((i16)(x_mode1 == 19) && (i16)(x_mode2 != 2))) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafield))));
        }
    }
    else {
        if ((i16)(x_mode2 == 2)) {
            {
                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafld1) | 192)));
            }
        }
        else {
            {
                ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafld1))));
            }
        }
    }
    x_emitea1();
    return 0;
}

i16 x_insdbcc(void)
{
    if ((i16)(x_opsize != 2)) {
        {
            x_errisize();
        }
    }
    ({ i16 r12_ = x_getea(); x_mode1 = r12_; });
    if ((i16)(x_mode1 != 1)) {
        {
            x_errmode();
        }
    }
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    x_pcdisp();
    ({ i16 r13_ = x_brsize(); x_size1 = r13_; });
    if ((i16)((i16)(x_pass) == 1)) {
        {
            goto L_emit;
        }
    }
    if ((i16)(x_size1 == 3)) {
        {
            x_errrel();
        }
    }
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 0) && (i16)(x_size1 == 2))) {
        {
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & 128)) {
                {
                    if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128))) {
                        {
                            x_errrel();
                        }
                    }
                }
            }
            else {
                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128)) {
                    {
                        x_errrel();
                    }
                }
            }
        }
    }
    x_chkext(2);
    L_emit:;
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_regnum)));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
    return 0;
}

i16 x_inschk(void)
{
    ({ i16 r14_ = x_getea(); x_mode1 = r14_; });
    (x_eafld1 = x_eafield);
    switch (x_mode1) {
        {
            case 1:;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            case 13:;
            case 14:;
            case 19:;
            break;
            default:;
            x_errmode();
        }
    }
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r15_ = x_getea(); x_mode2 = r15_; });
    if ((i16)(x_mode2 != 1)) {
        {
            x_errmode();
        }
    }
    if ((i16)(x_opsize != 2)) {
        {
            x_errisize();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1))) | 1)));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafld1) | 128)));
    x_emitea1();
    return 0;
}

i16 x_insrtd(void)
{
    if ((i16)(x_hassize == 1)) {
        {
            x_errsize();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 35)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    x_immword();
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 1))));
    x_ximmw(1);
    x_rimmw(1);
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
    return 0;
}

i16 x_insexg(void)
{
    if ((i16)(x_hassize == 1)) {
        {
            x_errsize();
        }
    }
    ({ i16 r16_ = x_getea(); x_mode1 = r16_; });
    if ((i16)((i16)(x_mode1 != 1) && (i16)(x_mode1 != 2))) {
        {
            x_errmode();
        }
    }
    (x_reg1 = x_regnum);
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r17_ = x_getea(); x_mode2 = r17_; });
    if ((i16)((i16)(x_mode1 == 2) && (i16)(x_mode2 != 2))) {
        {
            if ((i16)(x_mode2 != 1)) {
                {
                    x_errmode();
                }
            }
            else {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(x_reg1 | 136)));
                    return 0;
                }
            }
        }
    }
    if ((i16)((i16)((i16)(x_mode1 == 1) && (i16)(x_mode2 != 1)) && (i16)(x_mode2 != 2))) {
        {
            x_errmode();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_reg1, (u16)(1)))));
    if ((i16)(x_mode1 == 2)) {
        {
            ((*(i8 *)A(NEAR(AD(x_opword), 1))) = 72);
        }
    }
    else {
        if ((i16)(x_mode2 == 2)) {
            {
                ((*(i8 *)A(NEAR(AD(x_opword), 1))) = (-120));
            }
        }
        else {
            {
                ((*(i8 *)A(NEAR(AD(x_opword), 1))) = 64);
            }
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_regnum)));
    return 0;
}

i16 x_instas(void)
{
    if ((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 1))) {
        {
            x_errisize();
        }
    }
    ({ i16 r18_ = x_getea(); x_mode1 = r18_; });
    switch (x_mode1) {
        {
            case 1:;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            break;
            default:;
            x_errmode();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | (i16)(x_eafield))));
    x_emitea1();
    return 0;
}

i16 x_insbcc(void)
{
    x_pcdisp();
    ({ i16 r19_ = x_brsize(); x_size1 = r19_; });
    if ((i16)((i16)(x_pass) != 1)) {
        {
            switch (x_opsize) {
                {
                    case 1:;
                    if ((i16)(x_size1 != 1)) {
                        {
                            x_errrel();
                            (x_size1 = 1);
                        }
                    }
                    break;
                    case 2:;
                    if ((i16)((i16)(x_size1 == 3) && (i16)(x_hassize == 1))) {
                        {
                            x_errrel();
                        }
                    }
                    if ((i16)((i16)(x_hassize == 1) && (i16)(x_size1 != 3))) {
                        {
                            (x_size1 = x_opsize);
                        }
                    }
                    break;
                    default:;
                    x_errisize();
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 0)) {
                {
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & 128)) {
                        {
                            if ((i16)(x_size1 == 1)) {
                                {
                                    if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128))) {
                                        {
                                            x_errrel();
                                        }
                                    }
                                }
                            }
                            else {
                                if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128))) {
                                    {
                                        x_errrel();
                                    }
                                }
                            }
                        }
                    }
                    else {
                        {
                            if ((i16)(x_size1 == 1)) {
                                {
                                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128)) {
                                        {
                                            x_errrel();
                                        }
                                    }
                                }
                            }
                            else {
                                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128)) {
                                    {
                                        x_errrel();
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    if ((i16)(x_size1 == 1)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
            return 0;
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    x_xpcrel(1, 0);
    x_rpcrel(1, 0);
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
    return 0;
}

i16 x_insext(void)
{
    ({ i16 r20_ = x_getea(); x_mode1 = r20_; });
    if ((i16)(x_mode1 != 1)) {
        {
            x_errmode();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    if ((i16)((i16)(x_opsize != 2) && (i16)(x_opsize != 3))) {
        {
            x_errisize();
            ({ i16 r22_ = 3; i16 *l21_ = &x_opsize; *l21_ = (i16)(*l21_ & r22_); });
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | SHL_i16(x_opsize, (u16)(6))) | x_regnum)));
    return 0;
}

i16 x_insabcd(void)
{
    if ((i16)(x_hassize == 1)) {
        {
            x_errsize();
        }
    }
    ({ i16 r23_ = x_getea(); x_mode1 = r23_; });
    switch (x_mode1) {
        {
            case 1:;
            case 5:;
            break;
            case 3:;
            (x_mode1 = 5);
            break;
            default:;
            x_errmode();
        }
    }
    (x_reg1 = x_regnum);
    (x_kind1 = x_regkind);
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r24_ = x_getea(); x_mode2 = r24_; });
    if ((i16)(x_mode1 == 5)) {
        {
            if ((i16)((i16)(x_mode2 != 5) && (i16)(x_mode2 != 3))) {
                {
                    x_errmode();
                }
            }
            else {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_reg1) | 8)));
                    return 0;
                }
            }
        }
    }
    else {
        if ((i16)((i16)(x_mode1 == 1) && (i16)(x_mode2 != 1))) {
            {
                x_errmode();
            }
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_reg1)));
    return 0;
}

i16 x_insaddx(void)
{
    ({ i16 r25_ = x_getea(); x_mode1 = r25_; });
    if ((i16)((i16)(x_mode1 != 1) && (i16)(x_mode1 != 5))) {
        {
            x_errmode();
        }
    }
    (x_reg1 = x_regnum);
    (x_kind1 = x_regkind);
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r26_ = x_getea(); x_mode2 = r26_; });
    if ((i16)(x_mode1 == 5)) {
        {
            if ((i16)(x_mode2 != 5)) {
                {
                    x_errmode();
                }
            }
            else {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
                    goto L_size;
                }
            }
        }
    }
    if ((i16)((i16)(x_mode1 == 1) && (i16)(x_mode2 != 1))) {
        {
            x_errmode();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
    L_size:;
    if ((i16)((i16)((i16)(x_opsize == 1) || (i16)(x_opsize == 2)) || (i16)(x_opsize == 3))) {
        {
            ((*(i8 *)A(NEAR(AD(x_opword), 1))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | SHL_i16((i16)(x_opsize - 1), (u16)(6)))));
        }
    }
    else {
        {
            x_errisize();
        }
    }
    if ((i16)((i16)(x_mode1 == 5) && (i16)(x_mode2 == 5))) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_reg1) | 8)));
        }
    }
    else {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_reg1)));
        }
    }
    return 0;
}

i16 x_insadda(void)
{
    ({ i16 r27_ = x_getea(); x_mode1 = r27_; });
    (x_eafld1 = x_eafield);
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r28_ = x_getea(); x_mode2 = r28_; });
    if ((i16)(x_mode2 != 2)) {
        {
            x_errmode();
        }
    }
    if ((i16)(x_opsize == 1)) {
        {
            x_errisize();
        }
    }
    if ((i16)(x_opsize == 3)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1))) | 1)));
        }
    }
    else {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafld1) | 192)));
    x_emitea1();
    return 0;
}

i16 x_insaddq(void)
{
    ({ i16 r29_ = x_getea(); x_mode1 = r29_; });
    if ((i16)(x_mode1 != 19)) {
        {
            x_errmode();
        }
    }
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r30_ = x_getea(); x_mode2 = r30_; });
    switch (x_mode2) {
        {
            case 1:;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            break;
            case 2:;
            if ((i16)(x_opsize == 1)) {
                {
                    x_errisize();
                }
            }
            break;
            default:;
            x_errmode();
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 3)))) | (i16)((*(i8 *)A(NEAR(AD(x_val1), 2))))) | (i16)((*(i8 *)A(NEAR(AD(x_val1), 1))))) != 0) || (i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) < 1)) || (i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) > 8))) {
        {
            x_errbig();
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) == 8)) {
        {
            ((*(i8 *)A(NEAR(AD(x_val1), 0))) = 0);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16((i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) & 7), (u16)(1)))));
    switch (x_opsize) {
        {
            case 1:;
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_eafield);
            break;
            case 2:;
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafield) | 64)));
            break;
            case 3:;
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafield) | 128)));
            break;
            default:;
            x_errisize();
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafield) | 128)));
        }
    }
    x_emitea2();
    return 0;
}

i16 x_insbit(void)
{
    ({ i16 r31_ = x_getea(); x_mode1 = r31_; });
    if ((i16)(x_mode1 == 1)) {
        {
            (x_reg1 = x_regnum);
        }
    }
    if ((i16)((i16)(x_mode1 != 19) && (i16)(x_mode1 != 1))) {
        {
            x_errmode();
        }
    }
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) == 8)) {
        {
            (x_extword = 1);
        }
    }
    ({ i16 r32_ = x_getea(); x_mode2 = r32_; });
    switch (x_mode2) {
        {
            case 1:;
            if ((i16)((i16)(x_mode1 == 19) && (i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 3)))) | (i16)((*(i8 *)A(NEAR(AD(x_val1), 2))))) | (i16)((*(i8 *)A(NEAR(AD(x_val1), 1))))) != 0) || (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) & 255) > 31)))) {
                {
                    x_errbig();
                }
            }
            if ((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 3))) {
                {
                    x_errisize();
                }
            }
            break;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            if ((i16)((i16)(x_mode1 == 19) && (i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 3)))) | (i16)((*(i8 *)A(NEAR(AD(x_val1), 2))))) | (i16)((*(i8 *)A(NEAR(AD(x_val1), 1))))) != 0) || (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_val1), 0)))) & 255) > 7)))) {
                {
                    x_errbig();
                }
            }
            if ((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 1))) {
                {
                    x_errisize();
                }
            }
            break;
            case 13:;
            case 14:;
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) != 8)) {
                {
                    x_errmode();
                }
            }
            if ((i16)((i16)(x_hassize != 0) && (i16)(x_opsize != 1))) {
                {
                    x_errisize();
                }
            }
            break;
            default:;
            x_errmode();
        }
    }
    if ((i16)((i16)(x_mode1 == 1) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) == 8))) {
        {
            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = 1);
        }
    }
    if ((i16)(x_mode1 == 1)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_reg1, (u16)(1)))));
        }
    }
    else {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 8);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | (i16)(x_eafield))));
    if ((i16)(x_mode1 == 19)) {
        {
            x_ximmw(1);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_val1), 0))));
        }
    }
    x_emitea2();
    return 0;
}

i16 x_inslink(void)
{
    ({ i16 r33_ = x_getea(); x_mode1 = r33_; });
    if ((i16)(x_mode1 != 2)) {
        {
            x_errmode();
        }
    }
    (x_reg1 = x_regnum);
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r34_ = x_getea(); x_mode2 = r34_; });
    if ((i16)(x_mode2 != 19)) {
        {
            x_errmode();
        }
    }
    if ((i16)(x_opsize == 2)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_reg1)));
            x_ximmw(2);
            x_rimmw(2);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
            return 0;
        }
    }
    if ((i16)(x_opsize != 3)) {
        {
            x_errisize();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 72);
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_reg1) & 15) | 8)));
    x_xlong(2);
    x_rlong(2);
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 3))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 2))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
    return 0;
}

i16 x_insstop(void)
{
    if ((i16)(x_hassize == 1)) {
        {
            x_errsize();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 35)) {
        {
            x_errmode();
        }
    }
    else {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    x_uword();
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 1))));
    x_ximmw(1);
    x_rimmw(1);
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
    return 0;
}

i16 x_instrap(void)
{
    if ((i16)(x_hassize == 1)) {
        {
            x_errsize();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 35)) {
        {
            x_errmode();
        }
    }
    else {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    x_unib();
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) > 15)) {
        {
            x_errbig();
        }
    }
    x_chkext(1);
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 15))));
    return 0;
}

i16 x_insswap(void)
{
    if ((i16)(x_hassize == 1)) {
        {
            x_errsize();
        }
    }
    ({ i16 r35_ = x_getea(); x_mode1 = r35_; });
    if ((i16)(x_mode1 != 1)) {
        {
            x_errmode();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_regnum)));
    return 0;
}

i16 x_insunlk(void)
{
    if ((i16)(x_hassize == 1)) {
        {
            x_errsize();
        }
    }
    ({ i16 r36_ = x_getea(); x_mode1 = r36_; });
    if ((i16)(x_mode1 != 2)) {
        {
            x_errmode();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_regnum)));
    return 0;
}

i16 x_insmovep(void)
{
    if ((i16)((i16)(x_opsize != 2) && (i16)(x_opsize != 3))) {
        {
            x_errisize();
        }
    }
    ({ i16 r37_ = x_getea(); x_mode1 = r37_; });
    (x_eafld1 = x_eafield);
    if ((i16)((i16)(x_mode1 != 1) && (i16)(x_mode1 != 6))) {
        {
            if ((i16)(x_mode1 == 3)) {
                {
                    (x_mode1 = 6);
                    for ((x_g_count = 0); (i16)(x_g_count <= 3); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_val1), x_g_count))) = 0);
                        }
                    }
                }
            }
            else {
                {
                    x_errmode();
                }
            }
        }
    }
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    (x_reg1 = x_regnum);
    ({ i16 r38_ = x_getea(); x_mode2 = r38_; });
    if ((i16)(x_mode1 == 1)) {
        {
            if ((i16)(x_mode2 != 6)) {
                {
                    if ((i16)(x_mode2 == 3)) {
                        {
                            (x_mode2 = 6);
                            for ((x_g_count = 0); (i16)(x_g_count <= 3); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                                }
                            }
                        }
                    }
                    else {
                        {
                            x_errmode();
                        }
                    }
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_reg1, (u16)(1))) | 1)));
            if ((i16)(x_opsize == 2)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_basereg) | 128)));
                }
            }
            else {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_basereg) | 192)));
                }
            }
        }
    }
    else {
        {
            if ((i16)(x_mode2 != 1)) {
                {
                    x_errmode();
                }
            }
            (x_basereg = (i16)((i16)(x_eafld1) & 7));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1))) | 1)));
            if ((i16)(x_opsize == 2)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_basereg)));
                }
            }
            else {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | x_basereg) | 64)));
                }
            }
        }
    }
    if ((i16)(x_mode1 != 1)) {
        {
            x_emitea1();
        }
    }
    else {
        {
            x_emitea2();
        }
    }
    return 0;
}

i16 x_insmovec(void)
{
    (x_regflg1 = 1);
    if ((i16)(x_hassize == 1)) {
        {
            x_errsize();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ({ i16 r39_ = x_getea(); x_mode1 = r39_; });
    if ((i16)(x_mode1 != 20)) {
        {
            if ((i16)((i16)(x_mode1 != 1) && (i16)(x_mode1 != 2))) {
                {
                    x_errmode();
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | 1)));
            (x_reg1 = x_regnum);
            (x_kind1 = x_regkind);
        }
    }
    else {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 1))));
            (x_reg1 = x_regval);
            (x_kind1 = x_regnum);
        }
    }
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r40_ = x_getea(); x_mode2 = r40_; });
    if ((i16)(x_mode1 == 20)) {
        {
            if ((i16)(x_mode2 == 2)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(SHL_i16(x_regnum, (u16)(4)) | 128) | x_reg1)));
                }
            }
            else {
                if ((i16)(x_mode2 != 1)) {
                    {
                        x_errreg();
                        ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16(x_regnum, (u16)(4)) | x_reg1)));
                    }
                }
                else {
                    {
                        ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16(x_regnum, (u16)(4)) | x_reg1)));
                    }
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_kind1));
            return 0;
        }
    }
    if ((i16)(x_mode2 != 20)) {
        {
            x_errmode();
        }
    }
    if ((i16)(x_kind1 == 2)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(SHL_i16(x_reg1, (u16)(4)) | 128) | x_regval)));
        }
    }
    else {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16(x_reg1, (u16)(4)) | x_regval)));
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_regnum));
    return 0;
}

i16 x_insand(void)
{
    ({ i16 r41_ = x_getea(); x_mode1 = r41_; });
    (x_eafld1 = x_eafield);
    if ((i16)(x_mode1 == 2)) {
        {
            x_errmode();
        }
    }
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) == 2) || (i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) == 0)) && (i16)(x_mode1 != 19))) {
        {
            x_errmode();
        }
    }
    if ((i16)(x_mode1 == 1)) {
        {
            (x_reg1 = x_regnum);
        }
    }
    if ((i16)(x_mode1 == 19)) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) & 255) == 192)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_opword), 0))) = 2);
                }
            }
            else {
                if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) & 255) == 128)) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_opword), 0))) = 0);
                    }
                }
            }
        }
    }
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r42_ = x_getea(); x_mode2 = r42_; });
    switch (x_mode2) {
        {
            case 1:;
            break;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            if ((i16)((i16)((i16)(x_mode1 != 1) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) != 0)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) != 2))) {
                {
                    x_errmode();
                }
            }
            break;
            case 18:;
            ({ i16 r43_ = x_datasize(); x_size1 = r43_; });
            if ((i16)(x_mode1 != 19)) {
                {
                    x_errmode();
                }
            }
            if ((i16)(x_regkind == 3)) {
                {
                    if ((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 1))) {
                        {
                            x_errisize();
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 60);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                    x_chkext(1);
                    if ((i16)(x_size1 != 1)) {
                        {
                            x_errbig();
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                }
            }
            else {
                {
                    if ((i16)(x_opsize != 2)) {
                        {
                            x_errisize();
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 124);
                    x_ximmw(1);
                    if ((i16)(x_size1 == 3)) {
                        {
                            x_errbig();
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                }
            }
            goto L_done;
            default:;
            x_errmode();
        }
    }
    if ((i16)((i16)((i16)(x_opsize != 1) && (i16)(x_opsize != 2)) && (i16)(x_opsize != 3))) {
        {
            x_errisize();
        }
    }
    if ((i16)(x_mode1 == 19)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafield))));
            x_emitea1();
        }
    }
    else {
        {
            if ((i16)(x_mode2 == 1)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | SHL_i16((i16)(x_opsize - 1), (u16)(6))) | (i16)(x_eafld1))));
                }
            }
            else {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_reg1, (u16)(1))) | 1)));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | SHL_i16((i16)(x_opsize - 1), (u16)(6))) | (i16)(x_eafield))));
                }
            }
            x_emitea1();
        }
    }
    x_emitea2();
    L_done:;
    ;
    return 0;
}

i16 x_inseor(void)
{
    ({ i16 r44_ = x_getea(); x_mode1 = r44_; });
    switch (x_mode1) {
        {
            case 19:;
            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = 10);
            break;
            default:;
            x_errmode();
            (x_reg1 = x_regnum);
            break;
            case 1:;
            (x_reg1 = x_regnum);
            break;
        }
    }
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r45_ = x_getea(); x_mode2 = r45_; });
    switch (x_mode2) {
        {
            case 1:;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            break;
            case 18:;
            if ((i16)(x_mode1 != 19)) {
                {
                    x_errmode();
                    break;
                }
            }
            ({ i16 r46_ = x_datasize(); x_g_count = r46_; });
            if ((i16)(x_regkind == 3)) {
                {
                    if ((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 1))) {
                        {
                            x_errisize();
                        }
                    }
                    x_chkext(x_opnum);
                    if ((i16)(x_g_count != 1)) {
                        {
                            x_errbig();
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 60);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
                    return 0;
                }
            }
            if ((i16)(x_g_count == 3)) {
                {
                    x_errbig();
                }
            }
            if ((i16)(x_opsize != 2)) {
                {
                    x_errisize();
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 124);
            x_ximmw(x_opnum);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 1))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
            return 0;
            default:;
            x_errmode();
        }
    }
    if ((i16)((i16)((i16)(x_opsize != 1) && (i16)(x_opsize != 2)) && (i16)(x_opsize != 3))) {
        {
            x_errisize();
        }
    }
    if ((i16)(x_mode1 == 19)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafield))));
            x_emitea1();
        }
    }
    else {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_reg1, (u16)(1))) | 1)));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafield))));
        }
    }
    x_emitea2();
    return 0;
}

i16 x_insshift(void)
{
    ptr l_start;
    ({ i16 r47_ = x_getea(); x_mode1 = r47_; });
    switch (x_mode1) {
        {
            case 1:;
            case 19:;
            if ((i16)(x_mode1 == 1)) {
                {
                    (x_reg1 = x_regnum);
                    (l_start = x_lineptr);
                    if (x_wsflag) {
                        {
                            x_skipws();
                        }
                    }
                    if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 44)) {
                        {
                            if ((i16)((i16)(x_wsflag) == 0)) {
                                {
                                    x_skipws();
                                    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 44)) {
                                        {
                                            x_errsyn();
                                        }
                                    }
                                    else {
                                        {
                                            (x_lineptr = l_start);
                                            (x_mode2 = 1);
                                            (x_mode1 = 19);
                                            for ((x_g_count = 0); (i16)(x_g_count <= 3); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                                                }
                                            }
                                            ((*(i8 *)A(NEAR(AD(x_value), 0))) = 1);
                                            break;
                                        }
                                    }
                                }
                            }
                            else {
                                {
                                    (x_lineptr = l_start);
                                    (x_mode2 = 1);
                                    (x_mode1 = 19);
                                    for ((x_g_count = 0); (i16)(x_g_count <= 3); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                                        }
                                    }
                                    ((*(i8 *)A(NEAR(AD(x_value), 0))) = 1);
                                    break;
                                }
                            }
                        }
                    }
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    if (x_wsflag) {
                        {
                            x_skipws();
                        }
                    }
                    ({ i16 r48_ = x_getea(); x_mode2 = r48_; });
                    if ((i16)(x_mode2 != 1)) {
                        {
                            x_errmode();
                        }
                    }
                }
            }
            else {
                {
                    x_valcopy(AD(x_value), AD(x_val1));
                    x_comma();
                    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 r49_ = x_getea(); x_mode2 = r49_; });
                    if ((i16)(x_mode2 != 1)) {
                        {
                            x_errmode();
                        }
                    }
                    x_valswap(AD(x_val1), AD(x_value));
                }
            }
            break;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            break;
            default:;
            x_errmode();
        }
    }
    if ((i16)((i16)((i16)(x_opsize != 1) && (i16)(x_opsize != 2)) && (i16)(x_opsize != 3))) {
        {
            x_errisize();
        }
    }
    switch (x_mode1) {
        {
            case 1:;
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) & 241) | SHL_i16(x_reg1, (u16)(1)))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | SHL_i16((i16)(x_opsize - 1), (u16)(6))) | x_regnum) | 32)));
            return 0;
            case 19:;
            if ((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) | (i16)((*(i8 *)A(NEAR(AD(x_value), 2))))) | (i16)((*(i8 *)A(NEAR(AD(x_value), 1))))) != 0) || (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) < 1)) || (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) > 8))) {
                {
                    x_errbig();
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == 8)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), 0))) = 0);
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) & 241) | SHL_i16((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 7), (u16)(1)))));
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | SHL_i16((i16)(x_opsize - 1), (u16)(6))) | x_regnum)));
            return 0;
        }
    }
    if ((i16)(x_opsize != 2)) {
        {
            x_errisize();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafield) | 192)));
    x_emitea1();
    return 0;
}

i16 x_insmoves(void)
{
    i16 l_store;
    ({ i16 r50_ = x_getea(); x_mode1 = r50_; });
    if ((i16)((i16)(x_mode1 == 1) || (i16)(x_mode1 == 2))) {
        {
            (l_store = 1);
            (x_reg1 = x_regnum);
            (x_kind1 = x_regkind);
        }
    }
    else {
        {
            (l_store = 0);
        }
    }
    x_comma();
    if ((i16)(l_store == 0)) {
        {
            ({ i16 r51_ = x_getreg(); x_g_count = r51_; });
            if ((i16)((i16)((i16)(x_g_count != 1) && (i16)(x_regkind != 1)) && (i16)(x_regkind != 2))) {
                {
                    x_errmode();
                    (x_reg1 = 0);
                    (x_kind1 = 1);
                }
            }
            else {
                {
                    (x_reg1 = x_regnum);
                    (x_kind1 = x_regkind);
                }
            }
        }
    }
    else {
        {
            ({ i16 r52_ = x_getea(); x_mode1 = r52_; });
        }
    }
    switch (x_mode1) {
        {
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            break;
            default:;
            x_errmode();
        }
    }
    if ((i16)((i16)((i16)(x_opsize != 1) && (i16)(x_opsize != 2)) && (i16)(x_opsize != 3))) {
        {
            x_errisize();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_opword), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)(x_opsize - 1), (u16)(6)) | (i16)(x_eafield))));
    if ((i16)(x_kind1 == 2)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(SHL_i16(x_reg1, (u16)(4)) | 128) | SHL_i16(l_store, (u16)(3)))));
        }
    }
    else {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16(x_reg1, (u16)(4)) | SHL_i16(l_store, (u16)(3)))));
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    x_emitea1();
    return 0;
}

i16 x_insfbcc(void)
{
    return 0;
}

i16 x_insfpu(void)
{
    return 0;
}

i16 x_insfscc(void)
{
    return 0;
}

i16 x_insmovem(void)
{
    i16 l_load;
    ptr l_start;
    (x_extword = 1);
    (l_start = x_lineptr);
    ({ i16 r54_ = 2; ptr *l53_ = &x_lineptr; *l53_ = NEAR(*l53_, r54_); });
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 44) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 45)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 47))) {
        {
            (l_load = 1);
            (x_lineptr = l_start);
            ({ i16 r55_ = x_getea(); x_mode1 = r55_; });
            x_comma();
        }
    }
    else {
        {
            (x_lineptr = l_start);
            for ((x_g_count = 0); (i16)(x_g_count <= 1); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (*(i8 *)A(x_lineptr)));
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            ((*(i8 *)A(NEAR(AD(x_value), 2))) = 32);
            (x_lineptr = AD(x_value));
            ({ i16 r56_ = x_getreg(); x_g_count = r56_; });
            if ((i16)(x_g_count != 1)) {
                {
                    (l_load = 1);
                    (x_lineptr = l_start);
                    ({ i16 r57_ = x_getea(); x_mode1 = r57_; });
                    x_comma();
                }
            }
            else {
                {
                    (l_load = 0);
                    (x_lineptr = l_start);
                }
            }
        }
    }
    x_reglist(l_load);
    if ((i16)(l_load == 0)) {
        {
            x_comma();
            ({ i16 r58_ = x_getea(); x_mode1 = r58_; });
        }
    }
    switch (x_mode1) {
        {
            case 3:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            break;
            case 4:;
            if ((i16)(l_load != 1)) {
                {
                    x_errmode();
                }
            }
            break;
            case 5:;
            if ((i16)(l_load != 0)) {
                {
                    x_errmode();
                }
            }
            else {
                {
                    x_revmask();
                }
            }
            break;
            case 13:;
            case 14:;
            if ((i16)(l_load != 1)) {
                {
                    x_errmode();
                }
            }
            break;
            default:;
            x_errmode();
        }
    }
    if ((i16)((i16)(x_opsize != 2) && (i16)(x_opsize != 3))) {
        {
            x_errisize();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(l_load, (u16)(2)))));
    if ((i16)(x_opsize == 2)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | (i16)(x_eafield))));
        }
    }
    else {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | 64) | (i16)(x_eafield))));
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_regmask), 0))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_regmask), 1))));
    x_emitea1();
    return 0;
}

i16 x_reglist(i16 l_load)
{
    ptr l_save;
    ptr l_p;
    i8 l_c;
    ({ i8 r59_ = ((*(i8 *)A(NEAR(AD(x_regmask), 1))) = 0); (*(i8 *)A(NEAR(AD(x_regmask), 0))) = r59_; });
    (l_p = AD(x_value));
    L_again:;
    switch ((i16)((*(i8 *)A(x_lineptr)))) {
        {
            case 44:;
            ((*(i8 *)A(({ ptr *v_ = &l_p; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
            (l_save = x_lineptr);
            (x_lineptr = AD(x_value));
            x_listreg();
            goto L_restore;
            case 45:;
            ((*(i8 *)A(({ ptr *v_ = &l_p; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
            (l_save = x_lineptr);
            (x_lineptr = AD(x_value));
            x_regrange(l_save);
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 47)) {
                {
                    break;
                }
            }
            else {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    (l_p = AD(x_value));
                    goto L_again;
                }
            }
            case 47:;
            ((*(i8 *)A(l_p)) = 32);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            (l_save = x_lineptr);
            (x_lineptr = AD(x_value));
            x_listreg();
            (x_lineptr = l_save);
            (l_p = AD(x_value));
            goto L_again;
            default:;
            break;
        }
    }
    (l_c = (*(i8 *)A(x_lineptr)));
    if ((i16)((i16)((i16)((i16)((i16)((i16)(l_c) == 32) || (i16)((i16)(l_c) == 9)) || (i16)((i16)(l_c) == 44)) || (i16)((i16)(l_c) == 59)) || (i16)((i16)(l_c) == 10))) {
        {
            if ((i16)(l_load == 1)) {
                {
                    ((*(i8 *)A(l_p)) = 32);
                    (x_lineptr = AD(x_value));
                    x_listreg();
                }
            }
            goto L_done;
        }
    }
    else {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            ((*(i8 *)A(({ ptr *v_ = &l_p; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = l_c);
            goto L_again;
        }
    }
    L_restore:;
    (x_lineptr = l_save);
    L_done:;
    ;
    return 0;
}

i16 x_listreg(void)
{
    ({ i16 r60_ = x_getreg(); x_g_index = r60_; });
    if ((i16)(x_g_index != 1)) {
        {
            x_errreg();
        }
    }
    (x_reg1 = x_regnum);
    if ((i16)((i16)(x_regkind != 1) && (i16)(x_regkind != 2))) {
        {
            x_errreg();
        }
    }
    if ((i16)(x_regsized == 1)) {
        {
            x_errsize();
        }
    }
    if ((i16)(x_regkind == 2)) {
        {
            ({ i16 r62_ = 8; i16 *l61_ = &x_reg1; *l61_ = (i16)(*l61_ | r62_); });
        }
    }
    x_maskreg();
    return 0;
}

i16 x_regrange(ptr l_s)
{
    i8 l_c;
    ptr l_p;
    ({ i16 r63_ = x_getreg(); x_g_index = r63_; });
    if ((i16)(x_g_index != 1)) {
        {
            x_errreg();
        }
    }
    if ((i16)((i16)(x_regkind != 2) && (i16)(x_regkind != 1))) {
        {
            x_errreg();
        }
    }
    if ((i16)(x_regsized == 1)) {
        {
            x_errsize();
        }
    }
    (x_reg1 = x_regnum);
    if ((i16)(x_regkind == 2)) {
        {
            ({ i16 r65_ = 8; i16 *l64_ = &x_reg1; *l64_ = (i16)(*l64_ | r65_); });
        }
    }
    if ((i16)((i16)((*(i8 *)A(l_s))) == 45)) {
        {
            ({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    else {
        {
            x_errsyn();
        }
    }
    ({ i8 r66_ = (*(i8 *)A(({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); l_c = r66_; });
    (l_p = AD(x_value));
    while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(l_c) != 44) && (i16)((i16)(l_c) != 32)) && (i16)((i16)(l_c) != 9)) && (i16)((i16)(l_c) != 10)) && (i16)((i16)(l_c) != 59)) && (i16)((i16)(l_c) != 47))) {
        {
            ((*(i8 *)A(({ ptr *v_ = &l_p; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = l_c);
            ({ i8 r67_ = (*(i8 *)A(({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); l_c = r67_; });
            if ((i16)((i16)(l_c) == 45)) {
                {
                    x_errsyn();
                }
            }
        }
    }
    ((*(i8 *)A(l_p)) = 32);
    (x_lineptr = AD(x_value));
    ({ i16 r68_ = x_getreg(); x_g_index = r68_; });
    if ((i16)(x_g_index != 1)) {
        {
            x_errreg();
        }
    }
    if ((i16)((i16)(x_regkind != 2) && (i16)(x_regkind != 1))) {
        {
            x_errreg();
        }
    }
    if ((i16)(x_regsized == 1)) {
        {
            x_errsize();
        }
    }
    (x_reg2 = x_regnum);
    if ((i16)(x_regkind == 2)) {
        {
            ({ i16 r70_ = 8; i16 *l69_ = &x_reg2; *l69_ = (i16)(*l69_ | r70_); });
        }
    }
    if ((i16)(x_reg1 > x_reg2)) {
        {
            (x_regnum = x_reg2);
            (x_reg2 = x_reg1);
            (x_reg1 = x_regnum);
        }
    }
    while ((i16)(x_reg1 <= x_reg2)) {
        {
            x_maskreg();
            ({ i16 *v_ = &x_reg1; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    ({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
    (x_lineptr = l_s);
    return 0;
}

i16 x_maskreg(void)
{
    i16 l_mask;
    switch ((i16)(x_reg1 & 7)) {
        {
            case 0:;
            (l_mask = 1);
            break;
            case 1:;
            (l_mask = 2);
            break;
            case 2:;
            (l_mask = 4);
            break;
            case 3:;
            (l_mask = 8);
            break;
            case 4:;
            (l_mask = 16);
            break;
            case 5:;
            (l_mask = 32);
            break;
            case 6:;
            (l_mask = 64);
            break;
            default:;
            (l_mask = 128);
        }
    }
    if ((i16)!((i16)(x_reg1 & 8))) {
        {
            ({ i16 r72_ = l_mask; i8 *l71_ = &(*(i8 *)A(NEAR(AD(x_regmask), 1))); *l71_ = (i8)((i16)((i16)(*l71_) | r72_)); });
        }
    }
    else {
        {
            ({ i16 r74_ = l_mask; i8 *l73_ = &(*(i8 *)A(NEAR(AD(x_regmask), 0))); *l73_ = (i8)((i16)((i16)(*l73_) | r74_)); });
        }
    }
    return 0;
}

i16 x_revmask(void)
{
    i8 l_rev;
    i8 l_bit;
    (l_bit = 1);
    (l_rev = 0);
    for ((x_g_count = 0); (i16)(x_g_count <= 7); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_regmask), 0)))) & (i16)(l_bit)) & 255)) {
                {
                    ({ i16 r76_ = 1; i8 *l75_ = &l_rev; *l75_ = (i8)((i16)((i16)(*l75_) | r76_)); });
                    if ((i16)(x_g_count != 7)) {
                        {
                            ({ i16 r78_ = 1; i8 *l77_ = &l_rev; *l77_ = (i8)(SHL_i16(*l77_, (u16)(r78_))); });
                        }
                    }
                }
            }
            else {
                if ((i16)(x_g_count != 7)) {
                    {
                        ({ i16 r80_ = 1; i8 *l79_ = &l_rev; *l79_ = (i8)(SHL_i16(*l79_, (u16)(r80_))); });
                    }
                }
            }
            ({ i16 r82_ = 1; i8 *l81_ = &l_bit; *l81_ = (i8)(SHL_i16(*l81_, (u16)(r82_))); });
        }
    }
    (l_bit = 1);
    ((*(i8 *)A(NEAR(AD(x_regmask), 0))) = l_rev);
    (l_rev = 0);
    for ((x_g_count = 0); (i16)(x_g_count <= 7); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_regmask), 1)))) & (i16)(l_bit)) & 255)) {
                {
                    ({ i16 r84_ = 1; i8 *l83_ = &l_rev; *l83_ = (i8)((i16)((i16)(*l83_) | r84_)); });
                    if ((i16)(x_g_count != 7)) {
                        {
                            ({ i16 r86_ = 1; i8 *l85_ = &l_rev; *l85_ = (i8)(SHL_i16(*l85_, (u16)(r86_))); });
                        }
                    }
                }
            }
            else {
                if ((i16)(x_g_count != 7)) {
                    {
                        ({ i16 r88_ = 1; i8 *l87_ = &l_rev; *l87_ = (i8)(SHL_i16(*l87_, (u16)(r88_))); });
                    }
                }
            }
            ({ i16 r90_ = 1; i8 *l89_ = &l_bit; *l89_ = (i8)(SHL_i16(*l89_, (u16)(r90_))); });
        }
    }
    ((*(i8 *)A(NEAR(AD(x_regmask), 1))) = (*(i8 *)A(NEAR(AD(x_regmask), 0))));
    ((*(i8 *)A(NEAR(AD(x_regmask), 0))) = l_rev);
    return 0;
}

i16 x_insfdbcc(void)
{
    return 0;
}

i16 x_insftrap(void)
{
    return 0;
}

i16 x_insfrest(void)
{
    return 0;
}

i16 x_insfnop(void)
{
    return 0;
}

i16 x_insfsave(void)
{
    return 0;
}

i16 x_insmoveq(void)
{
    if ((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 3))) {
        {
            x_errisize();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 35)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    x_exprbyte();
    x_valcopy(AD(x_value), AD(x_val1));
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r91_ = x_getea(); x_mode2 = r91_; });
    if ((i16)(x_mode2 != 1)) {
        {
            x_errmode();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_regnum, (u16)(1)))));
    x_valcopy(AD(x_val1), AD(x_value));
    x_xdisp8(1);
    x_rdisp8(1);
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_value), 0))));
    return 0;
}

i16 x_insfmovr(void)
{
    return 0;
}

i16 x_insmove(void)
{
    i16 l_quick;
    (x_regflg2 = 1);
    if ((i16)((i16)((i16)(x_opsize != 1) && (i16)(x_opsize != 2)) && (i16)(x_opsize != 3))) {
        {
            x_errisize();
        }
    }
    ({ i16 r92_ = x_getea(); x_mode1 = r92_; });
    (x_eafld1 = x_eafield);
    switch (x_mode1) {
        {
            case 1:;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            case 13:;
            case 14:;
            break;
            case 2:;
            if ((i16)(x_opsize == 1)) {
                {
                    x_errisize();
                }
            }
            break;
            case 19:;
            (x_eaflag = 1);
            ({ i16 r93_ = x_valsize(); x_g_count = r93_; });
            (x_eaflag = 0);
            if ((i16)((i16)(x_g_count > 1) || (i16)(x_opsize != 3))) {
                {
                    (l_quick = 0);
                }
            }
            else {
                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & 128)) {
                    {
                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128)) {
                            {
                                (l_quick = 1);
                            }
                        }
                        else {
                            {
                                (l_quick = 0);
                            }
                        }
                    }
                }
                else {
                    if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128))) {
                        {
                            (l_quick = 1);
                        }
                    }
                    else {
                        {
                            (l_quick = 0);
                        }
                    }
                }
            }
            break;
            case 18:;
            (x_kind1 = x_regkind);
            (x_reg1 = x_regnum);
            break;
            case 20:;
            if ((i16)((i16)(x_regval != 8) && (i16)(x_regnum != 0))) {
                {
                    x_errmode();
                }
            }
            if ((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 3))) {
                {
                    x_errisize();
                }
            }
            break;
            default:;
            x_errmode();
        }
    }
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    x_comma();
    ({ i16 r94_ = x_getea(); x_mode2 = r94_; });
    switch (x_mode2) {
        {
            case 1:;
            if ((i16)((i16)((i16)(x_mode1 == 19) && (i16)((i16)(x_hassize != 1) || (i16)(x_opsize == 3))) && (i16)(l_quick == 1))) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16(x_regnum, (u16)(1)) | 112)));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_val1), 0))));
                    return 0;
                }
            }
            if ((i16)(x_mode1 == 20)) {
                {
                    x_errmode();
                }
            }
            if ((i16)(x_mode1 == 18)) {
                {
                    goto L_fromsr;
                }
            }
            break;
            case 2:;
            if ((i16)(x_mode1 == 18)) {
                {
                    x_errmode();
                }
            }
            if ((i16)(x_mode1 == 20)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 78);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(x_regnum | 104)));
                    return 0;
                }
            }
            switch (x_opsize) {
                {
                    case 1:;
                    x_errisize();
                    goto L_extend;
                    case 2:;
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16(x_regnum, (u16)(1)) | 48)));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafld1) | 64)));
                    goto L_extend;
                    default:;
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16(x_regnum, (u16)(1)) | 32)));
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafld1) | 64)));
                    goto L_extend;
                }
            }
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            if ((i16)(x_mode1 == 20)) {
                {
                    x_errmode();
                }
            }
            if ((i16)(x_mode1 == 18)) {
                {
                    L_fromsr:;
                    if ((i16)(x_kind1 == 3)) {
                        {
                            if ((i16)((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 2)) && (i16)(x_opsize != 1))) {
                                {
                                    x_errisize();
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 66);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafield) | 192)));
                        }
                    }
                    else {
                        {
                            if ((i16)(x_opsize != 2)) {
                                {
                                    x_errisize();
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 64);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafield) | 192)));
                        }
                    }
                    x_emitea2();
                    return 0;
                }
            }
            break;
            case 18:;
            if ((i16)((i16)((i16)(x_mode1 == 2) || (i16)(x_mode1 == 20)) || (i16)(x_mode1 == 18))) {
                {
                    x_errmode();
                }
            }
            if ((i16)(x_regkind == 3)) {
                {
                    if ((i16)((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 2)) && (i16)(x_opsize != 1))) {
                        {
                            x_errisize();
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 68);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafld1) | 192)));
                }
            }
            else {
                {
                    if ((i16)(x_opsize != 2)) {
                        {
                            x_errisize();
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 70);
                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(x_eafld1) | 192)));
                }
            }
            x_emitea1();
            return 0;
            case 20:;
            if ((i16)((i16)(x_regval != 8) && (i16)(x_regnum != 0))) {
                {
                    x_errmode();
                }
            }
            if ((i16)((i16)(x_hassize == 1) && (i16)(x_opsize != 3))) {
                {
                    x_errisize();
                }
            }
            if ((i16)(x_mode1 != 2)) {
                {
                    x_errmode();
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 78);
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)(x_eafld1) & 7) | 96)));
            return 0;
            default:;
            x_errmode();
        }
    }
    switch (x_opsize) {
        {
            case 1:;
            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = 16);
            break;
            case 2:;
            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = 48);
            break;
            default:;
            ((*(i8 *)A(NEAR(AD(x_opword), 0))) = 32);
        }
    }
    (x_eafield = (i8)((i16)(SHL_i16((i16)((i16)(x_eafield) & 7), (u16)(3)) | SHR_i16((i16)((i16)(x_eafield) & 56), (u16)(3)))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHR_i16((i16)((i16)(x_eafield) & 60), (u16)(2)))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(SHL_i16((i16)((i16)(x_eafield) & 3), (u16)(6)) | (i16)(x_eafld1))));
    L_extend:;
    x_emitea1();
    x_emitea2();
    return 0;
}

i16 x_insmul(void)
{
    ({ i16 r95_ = x_getea(); x_mode1 = r95_; });
    switch (x_mode1) {
        {
            case 1:;
            case 3:;
            case 4:;
            case 5:;
            case 6:;
            case 7:;
            case 11:;
            case 12:;
            case 13:;
            case 14:;
            case 19:;
            break;
            default:;
            x_errmode();
        }
    }
    (x_eafld1 = x_eafield);
    x_comma();
    ({ i16 *v_ = &x_opnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    ({ i16 r96_ = x_getea(); x_mode2 = r96_; });
    if ((i16)(x_mode2 != 1)) {
        {
            x_errmode();
        }
    }
    (x_reg2 = x_regnum);
    if ((i16)(x_opsize != 2)) {
        {
            x_errisize();
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 0)))) | SHL_i16(x_reg2, (u16)(1)))));
    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(AD(x_opword), 1)))) | (i16)(x_eafld1))));
    x_emitea1();
    return 0;
}

void setup_instr(void)
{
}
