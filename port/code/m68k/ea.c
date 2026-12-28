// Made by port/translate.py from src/m68k/ea.c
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

i16 x_getea(void)
{
    ({ i16 r7_ = ({ i16 r6_ = ({ i16 r5_ = ({ i16 r4_ = ({ i16 r3_ = ({ i16 r2_ = ({ i16 r1_ = (x_ixmode = 0); x_pcrel = r1_; }); x_eaflag = r2_; }); x_ixkind = r3_; }); x_ixreg = r4_; }); x_ixsize = r5_; }); x_basekind = r6_; }); x_basereg = r7_; });
    (x_eafield = 0);
    (x_eastart = x_lineptr);
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 35)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            switch (x_opsize) {
                {
                    case 1:;
                    x_immbyte();
                    break;
                    case 2:;
                    x_immword();
                    break;
                    case 3:;
                    x_immlong();
                    break;
                    default:;
                    x_errbig();
                    x_skipop();
                }
            }
            if ((i16)(x_opnum == 1)) {
                {
                    x_valcopy(AD(x_value), AD(x_val1));
                }
            }
            (x_eafield = 60);
            (x_g_count = 19);
            goto L_done;
        }
    }
    if ((i16)(({ i16 r8_ = x_getreg(); x_g_count = r8_; }) == 1)) {
        {
            switch (x_regkind) {
                {
                    case 1:;
                    (x_g_count = 1);
                    (x_eafield = (i8)(x_regnum));
                    goto L_done;
                    case 2:;
                    (x_g_count = 2);
                    (x_eafield = (i8)((i16)(x_regnum | 8)));
                    goto L_done;
                    case 3:;
                    case 4:;
                    (x_g_count = 18);
                    (x_eafield = 0);
                    goto L_done;
                    case 6:;
                    (x_g_count = 20);
                    (x_eafield = 0);
                    goto L_done;
                    case 5:;
                    (x_g_count = 21);
                    (x_eafield = 0);
                    goto L_done;
                    case 7:;
                    (x_g_count = 22);
                    (x_eafield = 0);
                    goto L_done;
                    default:;
                    x_errreg();
                    (x_g_count = 1);
                    (x_eafield = (i8)(x_regnum));
                    goto L_done;
                }
            }
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 45)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 40)) {
                {
                    (x_lineptr = x_eastart);
                    goto L_expr;
                }
            }
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            if ((i16)(({ i16 r9_ = x_chkdisp(); x_g_count = r9_; }) != 1)) {
                {
                    goto L_expr;
                }
            }
            if ((i16)(({ i16 r10_ = x_getreg(); x_g_count = r10_; }) != 1)) {
                {
                    x_errmode();
                    x_skipop();
                }
            }
            if ((i16)(x_regkind != 2)) {
                {
                    x_errreg();
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 41)) {
                {
                    x_errsyn();
                }
            }
            else {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            (x_g_count = 5);
            (x_eafield = (i8)((i16)(x_regnum | 32)));
            goto L_done;
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 40)) {
        {
            goto L_expr;
        }
    }
    if ((i16)(({ i16 r11_ = x_chkdisp(); x_g_count = r11_; }) != 1)) {
        {
            goto L_expr;
        }
    }
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    if ((i16)(({ i16 r12_ = x_getreg(); x_g_count = r12_; }) != 1)) {
        {
            if ((i16)(x_pcrel == 1)) {
                {
                    x_pcdisp();
                    (x_eafield = 59);
                }
            }
            else {
                if ((i16)(x_ixmode != 0)) {
                    {
                        x_exprbyte();
                    }
                }
                else {
                    {
                        x_immlong();
                    }
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 44)) {
                {
                    x_errsyn();
                    goto L_index;
                }
            }
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            goto L_index;
        }
    }
    if ((i16)(x_regkind != 2)) {
        {
            x_errreg();
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 41)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    else {
        if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 44)) {
            {
                x_errsyn();
            }
        }
        else {
            {
                for ((x_g_count = 0); (i16)(x_g_count <= 69); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                    }
                }
                goto L_indexed;
            }
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 43)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            (x_g_count = 4);
            (x_eafield = (i8)((i16)(x_regnum | 24)));
            goto L_done;
        }
    }
    (x_basereg = x_regnum);
    (x_basekind = x_regkind);
    (x_g_count = 3);
    (x_eafield = (i8)((i16)(x_regnum | 16)));
    goto L_done;
    L_expr:;
    if ((i16)(({ i16 r13_ = x_chkdisp(); x_g_count = r13_; }) != 1)) {
        {
            goto L_absolute;
        }
    }
    if ((i16)(x_pcrel == 1)) {
        {
            x_pcdisp();
            (x_eafield = 59);
        }
    }
    else {
        if ((i16)(x_ixmode != 0)) {
            {
                x_exprbyte();
            }
        }
        else {
            {
                x_immlong();
                goto L_paren;
                ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            }
        }
    }
    L_paren:;
    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    L_index:;
    if ((i16)(({ i16 r14_ = x_getreg(); x_g_count = r14_; }) != 1)) {
        {
            x_errmode();
            x_skipop();
        }
    }
    else {
        if ((i16)((i16)(x_regkind != 2) && (i16)(x_regkind != 8))) {
            {
                x_errreg();
            }
        }
        else {
            if ((i16)(x_regsized == 1)) {
                {
                    x_errsize();
                }
            }
        }
    }
    switch ((i16)((*(i8 *)A(x_lineptr)))) {
        {
            case 41:;
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            if ((i16)(x_opnum == 1)) {
                {
                    if ((i16)(({ i16 r15_ = x_valsize(); x_size1 = r15_; }) == 3)) {
                        {
                            x_errbig();
                        }
                    }
                    x_valcopy(AD(x_value), AD(x_val1));
                }
            }
            else {
                {
                    if ((i16)(({ i16 r16_ = x_valsize(); x_size2 = r16_; }) == 3)) {
                        {
                            x_errbig();
                        }
                    }
                }
            }
            if ((i16)(x_regkind == 8)) {
                {
                    (x_g_count = 13);
                    (x_eafield = 58);
                    goto L_done;
                }
            }
            if ((i16)(x_regkind != 2)) {
                {
                    x_errreg();
                }
            }
            L_based:;
            (x_basereg = x_regnum);
            (x_basekind = x_regkind);
            (x_g_count = 6);
            (x_eafield = (i8)((i16)(x_regnum | 40)));
            goto L_done;
            case 44:;
            goto L_indexed;
            default:;
            x_errsyn();
            x_skipop();
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 41)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            goto L_based;
        }
    }
    L_indexed:;
    switch (x_regkind) {
        {
            case 2:;
            (x_basereg = x_regnum);
            (x_basekind = x_regkind);
            if ((i16)(x_regsized == 1)) {
                {
                    x_errrsize();
                }
            }
            break;
            case 8:;
            (x_eafield = 59);
            break;
            default:;
            x_errreg();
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
    if ((i16)(({ i16 r17_ = x_getreg(); x_g_count = r17_; }) != 1)) {
        {
            x_errmode();
            x_skipop();
        }
    }
    else {
        if ((i16)((i16)(x_regkind != 2) && (i16)(x_regkind != 1))) {
            {
                x_errreg();
            }
        }
        else {
            {
                (x_ixreg = x_regnum);
                (x_ixkind = x_regkind);
            }
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 41)) {
        {
            x_errsyn();
        }
    }
    else {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    if ((i16)(x_opnum == 1)) {
        {
            if ((i16)(x_pcrel != 0)) {
                {
                    if ((i16)((i16)(({ i16 r18_ = x_valsize(); x_size1 = r18_; }) == 3) || (i16)((i16)(x_size1 == 2) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), 1)))) != 1)))) {
                        {
                            x_errbig();
                        }
                    }
                }
            }
            x_valcopy(AD(x_value), AD(x_val1));
        }
    }
    else {
        if ((i16)(x_pcrel != 0)) {
            {
                if ((i16)((i16)(({ i16 r19_ = x_valsize(); x_size2 = r19_; }) == 3) || (i16)((i16)(x_size2 == 2) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), 2)))) != 1)))) {
                    {
                        x_errbig();
                    }
                }
            }
        }
    }
    if ((i16)((i16)(x_eafield) != 59)) {
        {
            (x_g_count = 7);
            (x_eafield = (i8)((i16)(x_basereg | 48)));
            goto L_done;
        }
    }
    (x_g_count = 14);
    (x_eafield = 59);
    goto L_done;
    L_absolute:;
    x_immlong();
    if ((i16)(x_opnum == 1)) {
        {
            ({ i16 r20_ = x_valsize(); x_size1 = r20_; });
            if ((i16)((i16)((i16)(x_relflag != 0) && (i16)(x_hassize != 0)) && (i16)(x_size1 != 2))) {
                {
                    x_chkext(1);
                    x_errrel();
                    (x_size1 = 2);
                }
            }
            if ((i16)((i16)((i16)(x_size1 != 3) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_undef1), 1)))) != 1)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_undef2), 1)))) != 1))) {
                {
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128)) {
                        {
                            if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & (i16)((*(i8 *)A(NEAR(AD(x_value), 2))))) & 255) != 255)) {
                                {
                                    (x_size1 = 3);
                                }
                            }
                        }
                    }
                    else {
                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) | (i16)((*(i8 *)A(NEAR(AD(x_value), 2)))))) {
                            {
                                (x_size1 = 3);
                            }
                        }
                    }
                }
            }
            x_valcopy(AD(x_value), AD(x_val1));
        }
    }
    else {
        {
            if ((i16)((i16)((i16)(({ i16 r21_ = x_valsize(); x_size2 = r21_; }) != 3) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_undef1), 2)))) != 1)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_undef2), 2)))) != 1))) {
                {
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128)) {
                        {
                            if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & (i16)((*(i8 *)A(NEAR(AD(x_value), 2))))) & 255) != 255)) {
                                {
                                    (x_size2 = 3);
                                }
                            }
                        }
                    }
                    else {
                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) | (i16)((*(i8 *)A(NEAR(AD(x_value), 2)))))) {
                            {
                                (x_size2 = 3);
                            }
                        }
                    }
                }
            }
        }
    }
    if ((i16)((i16)(x_size1 != 3) && (i16)(x_opnum == 1))) {
        {
            (x_g_count = 11);
            (x_eafield = 56);
            goto L_done;
        }
    }
    if ((i16)((i16)(x_size2 != 3) && (i16)(x_opnum == 2))) {
        {
            (x_g_count = 11);
            (x_eafield = 56);
            goto L_done;
        }
    }
    (x_g_count = 12);
    (x_eafield = 57);
    L_done:;
    if ((i16)((i16)(x_g_count == 14) || (i16)(x_g_count == 7))) {
        {
            if ((i16)(x_opnum == 1)) {
                {
                    if ((i16)(x_ixkind == 2)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_ext1), 0))) = (i8)((i16)(SHL_i16(x_ixreg, (u16)(4)) | 128)));
                        }
                    }
                    else {
                        {
                            ((*(i8 *)A(NEAR(AD(x_ext1), 0))) = (i8)(SHL_i16(x_ixreg, (u16)(4))));
                        }
                    }
                    if ((i16)(x_ixsize == 3)) {
                        {
                            ({ i16 r23_ = 8; i8 *l22_ = &(*(i8 *)A(NEAR(AD(x_ext1), 0))); *l22_ = (i8)((i16)((i16)(*l22_) | r23_)); });
                        }
                    }
                }
            }
            else {
                {
                    if ((i16)(x_ixkind == 2)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_ext2), 0))) = (i8)((i16)(SHL_i16(x_ixreg, (u16)(4)) | 128)));
                        }
                    }
                    else {
                        {
                            ((*(i8 *)A(NEAR(AD(x_ext2), 0))) = (i8)(SHL_i16(x_ixreg, (u16)(4))));
                        }
                    }
                    if ((i16)(x_ixsize == 3)) {
                        {
                            ({ i16 r25_ = 8; i8 *l24_ = &(*(i8 *)A(NEAR(AD(x_ext2), 0))); *l24_ = (i8)((i16)((i16)(*l24_) | r25_)); });
                        }
                    }
                    goto L_out;
                    ((*(i8 *)A(NEAR(AD(x_ext2), 0))) = 0);
                }
            }
        }
    }
    L_out:;
    return x_g_count;
    return 0;
}

void setup_ea(void)
{
}
