// Made by port/translate.py from src/m68k/main.c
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
extern ptr x_lstbuf;
extern ptr x_lstptr;
extern ptr x_lstend;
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
extern ptr x_lstcode;
extern ptr x_linecode;
extern u16 x_nbytes;
extern i16 x_colsleft;
extern i16 x_bytepos;
extern i8 x_nocode;
extern i8 x_morecode;
extern i8 x_pcadj[];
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
extern i16 x_nsect;
extern ptr x_sectbase;
extern ptr x_sectto;
extern ptr x_sectfrom;
extern i16 x_extnext;
extern ptr x_cursym2;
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
DATA i8 t_main_1[] = {10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 54, 56, 48, 48, 48, 32, 77, 97, 99, 114, 111, 32, 65, 115, 115, 101, 109, 98, 108, 101, 114, 32, 32, 45, 32, 32, 86, 101, 114, 115, 105, 111, 110, 32, 52, 46, 48, 53, 97, 32, 10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 67, 111, 112, 121, 114, 105, 103, 104, 116, 32, 40, 67, 41, 32, 49, 57, 56, 53, 32, 98, 121, 32, 50, 53, 48, 48, 32, 65, 46, 68, 46, 32, 83, 111, 102, 116, 119, 97, 114, 101, 44, 32, 73, 110, 99, 46, 10, 10, 0};
DATA i8 t_main_2[] = {10, 10, 10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 50, 53, 48, 48, 32, 65, 46, 68, 46, 32, 54, 56, 48, 48, 48, 32, 77, 97, 99, 114, 111, 32, 65, 115, 115, 101, 109, 98, 108, 101, 114, 32, 45, 32, 86, 101, 114, 115, 105, 111, 110, 32, 52, 46, 48, 53, 97, 10, 0};
DATA i8 t_main_3[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 10, 10, 0};
DATA i8 t_main_4[] = {68, 101, 102, 105, 110, 101, 100, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 86, 97, 108, 117, 101, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 82, 101, 102, 101, 114, 101, 110, 99, 101, 115, 10, 10, 0};
DATA i8 t_main_5[] = {32, 32, 32, 32, 32, 32, 32, 32, 42, 42, 42, 42, 42, 32, 0};
DATA i8 t_main_6[] = {32, 42, 42, 42, 42, 42, 0};
DATA i8 t_main_7[] = {78, 69, 83, 84, 69, 68, 32, 67, 79, 78, 68, 73, 84, 73, 79, 78, 65, 76, 32, 65, 83, 83, 69, 77, 66, 76, 89, 32, 85, 78, 66, 65, 76, 65, 78, 67, 69, 32, 68, 69, 84, 69, 67, 84, 69, 68, 0};
DATA i8 t_main_8[] = {77, 73, 83, 83, 73, 78, 71, 32, 69, 78, 68, 77, 32, 79, 82, 32, 77, 65, 67, 69, 78, 68, 32, 68, 73, 82, 69, 67, 84, 73, 86, 69, 32, 68, 69, 84, 69, 67, 84, 69, 68, 32, 65, 84, 32, 69, 78, 68, 32, 79, 70, 32, 65, 83, 83, 69, 77, 66, 76, 89, 0};
DATA i8 t_main_9[] = {37, 53, 117, 32, 32, 0};
DATA i8 t_main_10[] = {77, 97, 120, 105, 109, 117, 109, 32, 83, 101, 99, 116, 105, 111, 110, 32, 67, 111, 117, 110, 116, 32, 40, 37, 100, 41, 32, 69, 120, 99, 101, 101, 100, 101, 100, 46, 32, 65, 115, 115, 101, 109, 98, 108, 121, 32, 84, 101, 114, 109, 105, 110, 97, 116, 101, 100, 10, 0};
DATA i8 t_main_11[] = {73, 76, 76, 69, 71, 65, 76, 32, 82, 69, 71, 73, 83, 84, 69, 82, 0};
DATA i8 t_main_12[] = {83, 89, 78, 84, 65, 88, 32, 69, 82, 82, 79, 82, 0};
DATA i8 t_main_13[] = {67, 65, 78, 39, 84, 32, 82, 69, 83, 79, 76, 86, 69, 32, 79, 80, 69, 82, 65, 78, 68, 0};
DATA i8 t_main_14[] = {73, 76, 76, 69, 71, 65, 76, 32, 65, 68, 68, 82, 69, 83, 83, 73, 78, 71, 32, 77, 79, 68, 69, 0};
DATA i8 t_main_15[] = {73, 76, 76, 69, 71, 65, 76, 32, 65, 82, 71, 85, 77, 69, 78, 84, 0};
DATA i8 t_main_16[] = {77, 85, 76, 84, 73, 80, 76, 69, 32, 68, 69, 70, 73, 78, 69, 68, 32, 83, 89, 77, 66, 79, 76, 0};
DATA i8 t_main_17[] = {73, 76, 76, 69, 71, 65, 76, 32, 77, 78, 69, 77, 79, 78, 73, 67, 0};
DATA i8 t_main_18[] = {77, 85, 76, 84, 73, 80, 76, 69, 32, 69, 88, 84, 69, 82, 78, 65, 76, 83, 32, 73, 78, 32, 83, 65, 77, 69, 32, 79, 80, 69, 82, 65, 78, 68, 0};
DATA i8 t_main_19[] = {72, 69, 88, 32, 35, 32, 65, 78, 68, 32, 83, 89, 77, 66, 79, 76, 32, 65, 82, 69, 32, 73, 68, 69, 78, 84, 73, 67, 65, 76, 0};
DATA i8 t_main_20[] = {35, 32, 84, 79, 79, 32, 76, 65, 82, 71, 69, 0};
DATA i8 t_main_21[] = {85, 78, 68, 69, 70, 73, 78, 69, 68, 32, 83, 89, 77, 66, 79, 76, 0};
DATA i8 t_main_22[] = {82, 69, 76, 65, 84, 73, 86, 69, 32, 74, 85, 77, 80, 32, 84, 79, 79, 32, 76, 65, 82, 71, 69, 0};
DATA i8 t_main_23[] = {73, 76, 76, 69, 71, 65, 76, 32, 65, 83, 67, 73, 73, 32, 68, 69, 83, 73, 71, 78, 65, 84, 79, 82, 0};
DATA i8 t_main_24[] = {69, 88, 84, 82, 65, 32, 67, 72, 65, 82, 65, 67, 84, 69, 82, 83, 32, 65, 84, 32, 69, 78, 68, 32, 79, 70, 32, 79, 80, 69, 82, 65, 78, 68, 0};
DATA i8 t_main_25[] = {65, 84, 84, 69, 77, 80, 84, 69, 68, 32, 68, 73, 86, 73, 83, 73, 79, 78, 32, 66, 89, 32, 48, 0};
DATA i8 t_main_26[] = {67, 65, 78, 39, 84, 32, 82, 69, 67, 79, 71, 78, 73, 90, 69, 32, 78, 85, 77, 66, 69, 82, 32, 66, 65, 83, 69, 0};
DATA i8 t_main_27[] = {79, 80, 69, 82, 65, 78, 68, 32, 84, 79, 75, 69, 78, 83, 32, 78, 79, 84, 32, 73, 78, 32, 83, 65, 77, 69, 32, 83, 69, 71, 77, 69, 78, 84, 0};
DATA i8 t_main_28[] = {76, 65, 66, 69, 76, 32, 86, 65, 76, 85, 69, 32, 67, 72, 65, 78, 71, 69, 68, 32, 66, 69, 84, 87, 69, 69, 78, 32, 80, 65, 83, 83, 69, 83, 0};
DATA i8 t_main_29[] = {73, 76, 76, 69, 71, 65, 76, 32, 69, 88, 84, 69, 82, 78, 65, 76, 32, 82, 69, 70, 69, 82, 69, 78, 67, 69, 0};
DATA i8 t_main_30[] = {78, 79, 84, 32, 69, 78, 79, 85, 71, 72, 32, 80, 65, 82, 65, 77, 69, 84, 69, 82, 83, 0};
DATA i8 t_main_31[] = {73, 76, 76, 69, 71, 65, 76, 32, 76, 65, 66, 69, 76, 32, 49, 83, 84, 32, 67, 72, 65, 82, 65, 67, 84, 69, 82, 0};
DATA i8 t_main_32[] = {77, 65, 88, 73, 77, 85, 77, 32, 69, 88, 84, 69, 82, 78, 65, 76, 32, 83, 89, 77, 66, 79, 76, 32, 67, 79, 85, 78, 84, 32, 69, 88, 67, 69, 69, 68, 69, 68, 0};
DATA i8 t_main_33[] = {73, 76, 76, 69, 71, 65, 76, 32, 78, 69, 83, 84, 69, 68, 32, 73, 78, 67, 76, 85, 68, 69, 0};
DATA i8 t_main_34[] = {78, 79, 78, 45, 69, 88, 73, 83, 84, 69, 78, 84, 32, 73, 78, 67, 76, 85, 68, 69, 32, 70, 73, 76, 69, 0};
DATA i8 t_main_35[] = {77, 65, 67, 82, 79, 32, 83, 84, 65, 67, 75, 32, 79, 86, 69, 82, 70, 76, 79, 87, 0};
DATA i8 t_main_36[] = {78, 69, 83, 84, 69, 68, 32, 83, 69, 67, 84, 73, 79, 78, 32, 85, 78, 66, 65, 76, 65, 78, 67, 69, 0};
DATA i8 t_main_37[] = {65, 32, 76, 65, 66, 69, 76, 32, 73, 83, 32, 73, 76, 76, 69, 71, 65, 76, 32, 79, 78, 32, 84, 72, 73, 83, 32, 73, 78, 83, 84, 82, 85, 67, 84, 73, 79, 78, 0};
DATA i8 t_main_38[] = {67, 79, 68, 69, 32, 65, 78, 68, 32, 68, 65, 84, 65, 32, 71, 69, 78, 69, 82, 65, 84, 73, 79, 78, 32, 78, 79, 84, 32, 65, 76, 76, 79, 87, 69, 68, 32, 73, 78, 32, 67, 85, 82, 82, 69, 78, 84, 32, 83, 69, 67, 84, 73, 79, 78, 0};
DATA i8 t_main_39[] = {77, 65, 67, 82, 79, 32, 78, 65, 77, 69, 32, 77, 85, 83, 84, 32, 65, 80, 80, 69, 65, 82, 32, 79, 78, 32, 83, 65, 77, 69, 32, 76, 73, 78, 69, 32, 65, 83, 32, 77, 65, 67, 82, 79, 32, 68, 69, 70, 73, 78, 73, 84, 73, 79, 78, 0};
DATA i8 t_main_40[] = {73, 76, 76, 69, 71, 65, 76, 32, 76, 79, 67, 65, 76, 32, 76, 65, 66, 69, 76, 0};
DATA i8 t_main_41[] = {77, 73, 83, 83, 73, 78, 71, 32, 76, 65, 66, 69, 76, 0};
DATA i8 t_main_42[] = {77, 73, 83, 83, 73, 78, 71, 32, 39, 69, 78, 68, 77, 79, 68, 39, 32, 68, 73, 82, 69, 67, 84, 73, 86, 69, 46, 32, 32, 65, 83, 83, 69, 77, 66, 76, 89, 32, 84, 69, 82, 77, 73, 78, 65, 84, 69, 68, 46, 0};
DATA i8 t_main_43[] = {77, 73, 83, 83, 73, 78, 71, 32, 39, 77, 79, 68, 85, 76, 69, 39, 32, 68, 73, 82, 69, 67, 84, 73, 86, 69, 46, 32, 32, 65, 83, 83, 69, 77, 66, 76, 89, 32, 84, 69, 82, 77, 73, 78, 65, 84, 69, 68, 0};
DATA i8 t_main_44[] = {39, 77, 79, 68, 85, 76, 69, 39, 32, 67, 65, 78, 39, 84, 32, 66, 69, 32, 73, 78, 32, 39, 73, 78, 67, 76, 85, 68, 69, 39, 32, 70, 73, 76, 69, 46, 32, 32, 65, 83, 83, 69, 77, 66, 76, 89, 32, 84, 69, 82, 77, 73, 78, 65, 84, 69, 68, 0};
DATA i8 t_main_45[] = {39, 69, 78, 68, 77, 79, 68, 39, 32, 67, 65, 78, 39, 84, 32, 66, 69, 32, 73, 78, 32, 39, 73, 78, 67, 76, 85, 68, 69, 39, 32, 70, 73, 76, 69, 46, 32, 32, 65, 83, 83, 69, 77, 66, 76, 89, 32, 84, 69, 82, 77, 73, 78, 65, 84, 69, 68, 0};
DATA i8 t_main_46[] = {77, 73, 83, 83, 73, 78, 71, 32, 68, 69, 76, 73, 77, 73, 84, 69, 82, 32, 73, 78, 32, 77, 65, 67, 82, 79, 32, 67, 65, 76, 76, 32, 76, 73, 78, 69, 0};
DATA i8 t_main_47[] = {73, 76, 76, 69, 71, 65, 76, 32, 82, 69, 71, 73, 83, 84, 69, 82, 32, 83, 73, 90, 69, 0};
DATA i8 t_main_48[] = {73, 76, 76, 69, 71, 65, 76, 32, 73, 78, 83, 84, 82, 85, 67, 84, 73, 79, 78, 32, 83, 73, 90, 69, 0};
DATA i8 t_main_49[] = {73, 76, 76, 69, 71, 65, 76, 32, 83, 73, 90, 69, 32, 83, 80, 69, 67, 73, 70, 73, 69, 82, 0};
DATA i8 t_main_50[] = {77, 85, 83, 84, 32, 66, 69, 32, 73, 78, 32, 83, 65, 77, 69, 32, 83, 69, 67, 84, 73, 79, 78, 0};
DATA i8 t_main_51[] = {77, 85, 83, 84, 32, 85, 83, 69, 32, 76, 79, 78, 71, 32, 79, 70, 70, 83, 69, 84, 0};
DATA i8 t_main_52[] = {73, 76, 76, 69, 71, 65, 76, 32, 65, 83, 67, 73, 73, 32, 67, 72, 65, 82, 65, 67, 84, 69, 82, 0};
extern i16 x_codecols;
static const i16 first_codecols = 20;
extern i16 x_lstindnt;
static const i16 first_lstindnt = 40;
extern i8 x_banner[126];
static const i8 first_banner[126] = {10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 54, 56, 48, 48, 48, 32, 77, 97, 99, 114, 111, 32, 65, 115, 115, 101, 109, 98, 108, 101, 114, 32, 32, 45, 32, 32, 86, 101, 114, 115, 105, 111, 110, 32, 52, 46, 48, 53, 97, 32, 10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 67, 111, 112, 121, 114, 105, 103, 104, 116, 32, 40, 67, 41, 32, 49, 57, 56, 53, 32, 98, 121, 32, 50, 53, 48, 48, 32, 65, 46, 68, 46, 32, 83, 111, 102, 116, 119, 97, 114, 101, 44, 32, 73, 110, 99, 46, 10, 10, 0};
extern i8 x_lsttitle[67];
static const i8 first_lsttitle[67] = {10, 10, 10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 50, 53, 48, 48, 32, 65, 46, 68, 46, 32, 54, 56, 48, 48, 48, 32, 77, 97, 99, 114, 111, 32, 65, 115, 115, 101, 109, 98, 108, 101, 114, 32, 45, 32, 86, 101, 114, 115, 105, 111, 110, 32, 52, 46, 48, 53, 97, 10, 0};
extern i8 x_lstrule[65];
static const i8 first_lstrule[65] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 10, 10, 0};
extern i8 x_xrefhead[77];
static const i8 first_xrefhead[77] = {68, 101, 102, 105, 110, 101, 100, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 86, 97, 108, 117, 101, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 82, 101, 102, 101, 114, 101, 110, 99, 101, 115, 10, 10, 0};
extern struct S_oper x_opertab[34];
static const struct S_oper first_opertab[34] = {{{40, 32, 32, 32, 32, 32}, 7, 0, 0, 0}, {{43, 32, 32, 32, 32, 32}, 4, 4, 1, 0}, {{45, 32, 32, 32, 32, 32}, 4, 4, 2, 0}, {{42, 32, 32, 32, 32, 32}, 5, 5, 3, 0}, {{47, 32, 32, 32, 32, 32}, 5, 5, 4, 0}, {{42, 42, 32, 32, 32, 32}, 6, 5, 5, 0}, {{92, 32, 32, 32, 32, 32}, 7, 6, 8, 0}, {{33, 32, 32, 32, 32, 32}, 7, 6, 8, 0}, {{46, 78, 79, 84, 46, 32}, 7, 6, 8, 0}, {{38, 32, 32, 32, 32, 32}, 3, 3, 9, 0}, {{46, 65, 78, 68, 46, 32}, 3, 3, 9, 0}, {{94, 32, 32, 32, 32, 32}, 2, 2, 10, 0}, {{46, 79, 82, 46, 32, 32}, 2, 2, 10, 0}, {{46, 88, 79, 82, 46, 32}, 2, 2, 11, 0}, {{61, 32, 32, 32, 32, 32}, 1, 1, 12, 0}, {{46, 69, 81, 46, 32, 32}, 1, 1, 12, 0}, {{62, 32, 32, 32, 32, 32}, 1, 1, 13, 0}, {{46, 71, 84, 46, 32, 32}, 1, 1, 13, 0}, {{60, 32, 32, 32, 32, 32}, 1, 1, 14, 0}, {{46, 76, 84, 46, 32, 32}, 1, 1, 14, 0}, {{46, 85, 71, 84, 46, 32}, 1, 1, 15, 0}, {{46, 85, 76, 84, 46, 32}, 1, 1, 16, 0}, {{46, 83, 72, 82, 46, 32}, 5, 4, 17, 0}, {{46, 83, 72, 76, 46, 32}, 5, 4, 18, 0}, {{46, 77, 79, 68, 46, 32}, 5, 5, 19, 0}, {{62, 32, 32, 32, 32, 32}, 7, 1, 20, 0}, {{46, 72, 73, 71, 72, 46}, 7, 1, 20, 0}, {{60, 32, 32, 32, 32, 32}, 7, 1, 21, 0}, {{46, 76, 79, 87, 46, 32}, 7, 1, 21, 0}, {{41, 32, 32, 32, 32, 32}, 0, 0, 22, 0}, {{43, 32, 32, 32, 32, 32}, 7, 6, 6, 0}, {{45, 32, 32, 32, 32, 32}, 7, 6, 7, 0}, {{126, 32, 32, 32, 32, 32}, 7, 6, 8, 0}, {{0}, 0, 0, 0, 0}};
extern struct S_direct x_dir_a[6];
static const struct S_direct first_dir_a[6] = {{{65, 83, 67, 73, 73, 0}, 0, 1, 0}, {{65, 83, 75, 0}, 0, 1, 0}, {{65, 82, 71, 67, 72, 75, 0}, 0, 1, 0}, {{65, 83, 67, 76, 73, 83, 84, 0}, 0, 1, 0}, {{65, 66, 83, 79, 76, 85, 84, 69}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_b[5];
static const struct S_direct first_dir_b[5] = {{{66, 89, 84, 69, 0}, 0, 1, 0}, {{66, 76, 75, 66, 0}, 0, 1, 0}, {{66, 76, 75, 87, 0}, 0, 1, 0}, {{66, 76, 75, 76, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_c[5];
static const struct S_direct first_dir_c[5] = {{{67, 79, 77, 77, 69, 78, 84, 0}, 0, 1, 0}, {{67, 79, 78, 68, 0}, 0, 0, 0}, {{67, 79, 77, 82, 69, 67, 0}, 0, 1, 0}, {{67, 79, 78, 68, 76, 73, 83, 84}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_d[21];
static const struct S_direct first_dir_d[21] = {{{68, 67, 46, 66, 0}, 0, 1, 0}, {{68, 67, 46, 87, 0}, 0, 1, 0}, {{68, 67, 46, 76, 0}, 0, 1, 0}, {{68, 76, 0}, 0, 1, 0}, {{68, 66, 0}, 0, 1, 0}, {{68, 69, 70, 66, 0}, 0, 1, 0}, {{68, 87, 0}, 0, 1, 0}, {{68, 69, 70, 87, 0}, 0, 1, 0}, {{68, 83, 0}, 0, 1, 0}, {{68, 69, 70, 83, 0}, 0, 1, 0}, {{68, 69, 70, 76, 0}, 0, 1, 0}, {{68, 79, 85, 66, 76, 69, 0}, 0, 1, 0}, {{68, 95, 65, 76, 73, 71, 78, 0}, 0, 1, 0}, {{68, 65, 84, 69, 0}, 0, 1, 0}, {{68, 83, 46, 66, 0}, 0, 1, 0}, {{68, 83, 46, 87, 0}, 0, 1, 0}, {{68, 83, 46, 76, 0}, 0, 1, 0}, {{68, 67, 66, 46, 66, 0}, 0, 1, 0}, {{68, 67, 66, 46, 87, 0}, 0, 1, 0}, {{68, 67, 66, 46, 76, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_e[15];
static const struct S_direct first_dir_e[15] = {{{69, 81, 85, 0}, 0, 1, 0}, {{69, 81, 85, 65, 76, 0}, 0, 1, 0}, {{69, 78, 68, 67, 0}, 0, 0, 0}, {{69, 78, 68, 73, 70, 0}, 0, 0, 0}, {{69, 76, 83, 69, 0}, 0, 0, 0}, {{69, 78, 68, 77, 0}, 0, 1, 0}, {{69, 88, 84, 69, 82, 78, 0}, 0, 1, 0}, {{69, 88, 84, 69, 82, 78, 65, 76}, 0, 1, 0}, {{69, 74, 69, 67, 84, 0}, 0, 0, 0}, {{69, 78, 68, 0}, 0, 0, 0}, {{69, 86, 69, 78, 0}, 0, 1, 0}, {{69, 78, 68, 83, 0}, 0, 1, 0}, {{69, 78, 68, 77, 79, 68, 0}, 0, 0, 0}, {{69, 88, 73, 84, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_f[7];
static const struct S_direct first_dir_f[7] = {{{70, 67, 66, 0}, 0, 1, 0}, {{70, 68, 66, 0}, 0, 1, 0}, {{70, 67, 67, 0}, 0, 1, 0}, {{70, 76, 79, 65, 84, 0}, 0, 1, 0}, {{70, 73, 76, 76, 67, 72, 65, 82}, 0, 1, 0}, {{70, 95, 65, 76, 73, 71, 78, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_g[3];
static const struct S_direct first_dir_g[3] = {{{71, 76, 79, 66, 65, 76, 0}, 0, 1, 0}, {{71, 76, 79, 66, 65, 76, 83, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_h[2];
static const struct S_direct first_dir_h[2] = {{{72, 69, 65, 68, 73, 78, 71, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_i[27];
static const struct S_direct first_dir_i[27] = {{{73, 70, 78, 90, 0}, 0, 0, 0}, {{73, 70, 90, 0}, 0, 0, 0}, {{73, 70, 0}, 0, 0, 0}, {{73, 70, 69, 0}, 0, 0, 0}, {{73, 70, 78, 0}, 0, 0, 0}, {{73, 78, 67, 76, 85, 68, 69, 0}, 0, 1, 0}, {{73, 70, 77, 65, 0}, 0, 0, 0}, {{73, 70, 78, 77, 65, 0}, 0, 0, 0}, {{73, 70, 67, 76, 69, 65, 82, 0}, 0, 1, 0}, {{73, 70, 84, 82, 85, 69, 0}, 0, 0, 0}, {{73, 70, 78, 84, 82, 85, 69, 0}, 0, 0, 0}, {{73, 70, 70, 65, 76, 83, 69, 0}, 0, 0, 0}, {{73, 70, 78, 70, 65, 76, 83, 69}, 0, 0, 0}, {{73, 70, 78, 68, 69, 70, 0}, 0, 0, 0}, {{73, 70, 68, 69, 70, 0}, 0, 0, 0}, {{73, 70, 83, 65, 77, 69, 0}, 0, 0, 0}, {{73, 70, 78, 83, 65, 77, 69, 0}, 0, 0, 0}, {{73, 70, 68, 73, 70, 70, 0}, 0, 0, 0}, {{73, 70, 78, 68, 73, 70, 70, 0}, 0, 0, 0}, {{73, 70, 69, 88, 84, 0}, 0, 0, 0}, {{73, 70, 78, 69, 88, 84, 0}, 0, 0, 0}, {{73, 70, 82, 69, 76, 0}, 0, 0, 0}, {{73, 70, 78, 82, 69, 76, 0}, 0, 0, 0}, {{73, 70, 65, 66, 83, 0}, 0, 0, 0}, {{73, 70, 78, 65, 66, 83, 0}, 0, 0, 0}, {{73, 95, 65, 76, 73, 71, 78, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_j[1];
static const struct S_direct first_dir_j[1] = {{{0}, 0, 1, 0}};
extern struct S_direct x_dir_k[1];
static const struct S_direct first_dir_k[1] = {{{0}, 0, 1, 0}};
extern struct S_direct x_dir_l[10];
static const struct S_direct first_dir_l[10] = {{{76, 73, 83, 84, 0}, 0, 1, 0}, {{76, 79, 78, 71, 0}, 0, 1, 0}, {{76, 87, 79, 82, 68, 0}, 0, 1, 0}, {{76, 79, 78, 71, 87, 0}, 0, 1, 0}, {{76, 76, 67, 72, 65, 82, 0}, 0, 1, 0}, {{76, 95, 65, 76, 73, 71, 78, 0}, 0, 1, 0}, {{76, 73, 78, 75, 76, 73, 83, 84}, 0, 1, 0}, {{76, 69, 65, 68, 90, 69, 82, 79}, 0, 1, 0}, {{76, 79, 78, 71, 67, 72, 75, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_m[13];
static const struct S_direct first_dir_m[13] = {{{77, 69, 83, 83, 71, 0}, 0, 1, 0}, {{77, 69, 83, 83, 65, 71, 69, 0}, 0, 1, 0}, {{77, 65, 83, 75, 0}, 0, 0, 0}, {{77, 65, 67, 82, 79, 0}, 0, 1, 0}, {{77, 65, 67, 69, 78, 68, 0}, 0, 1, 0}, {{77, 65, 67, 69, 88, 73, 84, 0}, 0, 1, 0}, {{77, 65, 67, 76, 73, 83, 84, 0}, 0, 1, 0}, {{77, 65, 67, 70, 73, 82, 83, 84}, 0, 1, 0}, {{77, 65, 67, 68, 69, 76, 73, 77}, 0, 1, 0}, {{77, 79, 68, 85, 76, 69, 0}, 0, 0, 0}, {{77, 76, 73, 83, 84, 0}, 0, 1, 0}, {{77, 78, 76, 73, 83, 84, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_n[4];
static const struct S_direct first_dir_n[4] = {{{78, 65, 77, 0}, 0, 1, 0}, {{78, 79, 76, 73, 83, 84, 0}, 0, 1, 0}, {{78, 76, 73, 83, 84, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_o[4];
static const struct S_direct first_dir_o[4] = {{{79, 82, 71, 0}, 0, 1, 0}, {{79, 82, 73, 71, 73, 78, 0}, 0, 1, 0}, {{79, 80, 84, 73, 79, 78, 83, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_p[8];
static const struct S_direct first_dir_p[8] = {{{80, 65, 71, 0}, 0, 0, 0}, {{80, 65, 71, 69, 0}, 0, 0, 0}, {{80, 87, 0}, 0, 0, 0}, {{80, 76, 0}, 0, 0, 0}, {{80, 65, 83, 83, 49, 0}, 0, 1, 0}, {{80, 85, 66, 76, 73, 67, 0}, 0, 1, 0}, {{80, 95, 65, 76, 73, 71, 78, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_q[1];
static const struct S_direct first_dir_q[1] = {{{0}, 0, 1, 0}};
extern struct S_direct x_dir_r[5];
static const struct S_direct first_dir_r[5] = {{{82, 77, 66, 0}, 0, 1, 0}, {{82, 69, 67, 83, 73, 90, 69, 0}, 0, 1, 0}, {{82, 65, 68, 73, 88, 0}, 0, 1, 0}, {{82, 69, 76, 65, 84, 73, 86, 69}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_s[10];
static const struct S_direct first_dir_s[10] = {{{83, 69, 84, 0}, 0, 1, 0}, {{83, 84, 84, 76, 0}, 0, 1, 0}, {{83, 85, 66, 84, 84, 76, 0}, 0, 1, 0}, {{83, 85, 66, 84, 73, 84, 76, 69}, 0, 1, 0}, {{83, 69, 67, 84, 73, 79, 78, 0}, 0, 1, 0}, {{83, 80, 65, 67, 69, 83, 0}, 0, 1, 0}, {{83, 84, 82, 73, 78, 71, 0}, 0, 1, 0}, {{83, 89, 77, 66, 79, 76, 83, 0}, 0, 1, 0}, {{83, 81, 85, 79, 84, 69, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_t[5];
static const struct S_direct first_dir_t[5] = {{{84, 84, 76, 0}, 0, 1, 0}, {{84, 73, 84, 76, 69, 0}, 0, 1, 0}, {{84, 87, 79, 67, 72, 65, 82, 0}, 0, 1, 0}, {{84, 79, 80, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_u[1];
static const struct S_direct first_dir_u[1] = {{{0}, 0, 1, 0}};
extern struct S_direct x_dir_v[2];
static const struct S_direct first_dir_v[2] = {{{86, 65, 82, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_w[2];
static const struct S_direct first_dir_w[2] = {{{87, 79, 82, 68, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_x[3];
static const struct S_direct first_dir_x[3] = {{{88, 82, 69, 70, 0}, 0, 1, 0}, {{88, 68, 69, 70, 0}, 0, 1, 0}, {{0}, 0, 1, 0}};
extern struct S_direct x_dir_y[1];
static const struct S_direct first_dir_y[1] = {{{0}, 0, 1, 0}};
extern struct S_direct x_dir_z[1];
static const struct S_direct first_dir_z[1] = {{{0}, 0, 1, 0}};
extern ptr x_dirtab[26];
static const ptr first_dirtab[26] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
extern i8 x_errpre[15];
static const i8 first_errpre[15] = {32, 32, 32, 32, 32, 32, 32, 32, 42, 42, 42, 42, 42, 32, 0};
extern i8 x_errpost[7];
static const i8 first_errpost[7] = {32, 42, 42, 42, 42, 42, 0};
extern i8 x_msgcond[47];
static const i8 first_msgcond[47] = {78, 69, 83, 84, 69, 68, 32, 67, 79, 78, 68, 73, 84, 73, 79, 78, 65, 76, 32, 65, 83, 83, 69, 77, 66, 76, 89, 32, 85, 78, 66, 65, 76, 65, 78, 67, 69, 32, 68, 69, 84, 69, 67, 84, 69, 68, 0};
extern i8 x_msgendm[61];
static const i8 first_msgendm[61] = {77, 73, 83, 83, 73, 78, 71, 32, 69, 78, 68, 77, 32, 79, 82, 32, 77, 65, 67, 69, 78, 68, 32, 68, 73, 82, 69, 67, 84, 73, 86, 69, 32, 68, 69, 84, 69, 67, 84, 69, 68, 32, 65, 84, 32, 69, 78, 68, 32, 79, 70, 32, 65, 83, 83, 69, 77, 66, 76, 89, 0};

i16 x_main(i16 l_argc, ptr l_argv, ptr l_envp)
{
    (x_argcnt = l_argc);
    (x_argvec = l_argv);
    (x_envvec = l_envp);
    (x_flag15cf = 1);
    (x_flag3266 = 3);
    (x_flag326a = 8);
    (x_lowfirst = 0);
    (x_flag329f = 1);
    (x_locchar = 63);
    (x_flag3267 = 5);
    (x_flag32ad = 0);
    (x_flag1604 = 0);
    x_assemble();
    ({ x_exit((i16)(const u16[]){(u16)((u32)(x_exitcode)), (u16)((u32)(x_exitcode) >> 16), 0, 0}[0]); (i16)0; });
    return 0;
}

i16 x_sectinit(void)
{
    (x_andmask = (-1));
    (x_ormask = 0);
    ((*(i8 *)A(x_srcline)) = 10);
    (x_lineptr = x_srcline);
    x_clrval();
    (x_g_ptr = AD(x_value));
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 67);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 79);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 68);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 69);
    x_addsym();
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_seg), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_val), x_g_count))) = 0);
        }
    }
    ({ i16 r2_ = 32; i8 *l1_ = &(*(struct S_sym *)A(x_cursym2)).m_f2d; *l1_ = (i8)((i16)((i16)(*l1_) | r2_)); });
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_name), 0))) = 67);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_name), 1))) = 79);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_name), 2))) = 68);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_name), 3))) = 69);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_name), 4))) = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_flags = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_type = 0);
    x_clrval();
    (x_g_ptr = AD(x_value));
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 68);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 65);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 84);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 65);
    x_addsym();
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_seg), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_val), x_g_count))) = 0);
        }
    }
    ({ i16 r4_ = 32; i8 *l3_ = &(*(struct S_sym *)A(x_cursym2)).m_f2d; *l3_ = (i8)((i16)((i16)(*l3_) | r4_)); });
    ((*(struct S_sym *)A(x_cursym2)).m_sect = 1);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_name), 0))) = 68);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_name), 1))) = 65);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_name), 2))) = 84);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_name), 3))) = 65);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_name), 4))) = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_flags = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_type = 0);
    x_clrval();
    (x_g_ptr = AD(x_value));
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 76);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 79);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 87);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 51);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 50);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 75);
    x_addsym();
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_seg), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_val), x_g_count))) = 0);
        }
    }
    ({ i16 r6_ = 32; i8 *l5_ = &(*(struct S_sym *)A(x_cursym2)).m_f2d; *l5_ = (i8)((i16)((i16)(*l5_) | r6_)); });
    ((*(struct S_sym *)A(x_cursym2)).m_sect = 2);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_name), 0))) = 76);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_name), 1))) = 79);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_name), 2))) = 87);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_name), 3))) = 51);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_name), 4))) = 50);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_name), 5))) = 75);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_name), 6))) = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_flags = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_type = 2);
    x_clrval();
    (x_g_ptr = AD(x_value));
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 72);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 73);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 71);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 72);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 51);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 50);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 75);
    x_addsym();
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_seg), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_val), x_g_count))) = 0);
        }
    }
    ({ i16 r8_ = 32; i8 *l7_ = &(*(struct S_sym *)A(x_cursym2)).m_f2d; *l7_ = (i8)((i16)((i16)(*l7_) | r8_)); });
    ((*(struct S_sym *)A(x_cursym2)).m_sect = 3);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_name), 0))) = 72);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_name), 1))) = 73);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_name), 2))) = 71);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_name), 3))) = 72);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_name), 4))) = 51);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_name), 5))) = 50);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_name), 6))) = 75);
    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_name), 7))) = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_flags = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_type = 4);
    return 0;
}

i16 x_sectrst(void)
{
    (x_wsflag = 0);
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_off), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_val), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_loc), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_off), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_val), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_loc), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_off), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_val), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_loc), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_off), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_val), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_loc), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_seg), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_locseg), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_seg), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_locseg), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_seg), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_locseg), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_seg), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_locseg), x_g_count))) = 0);
        }
    }
    (x_nsect = 4);
    ((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_f43 = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_f43 = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_f43 = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_f43 = 0);
    (x_flag3294 = 0);
    (x_flag3290 = 1);
    (x_flag32c6 = 1);
    (x_autoeven = 1);
    (x_flag1604 = 0);
    return 0;
}

i16 x_sectpas2(void)
{
    (x_andmask = (-1));
    (x_ormask = 0);
    (x_symok = 1);
    x_clrval();
    (x_lineptr = AD(x_value));
    (x_g_ptr = AD(x_value));
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 67);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 79);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 68);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 69);
    x_addsym();
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_seg), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_val), x_g_count))) = 0);
        }
    }
    ((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_flags = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 0))).m_type = 0);
    x_clrval();
    (x_g_ptr = AD(x_value));
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 68);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 65);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 84);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 65);
    x_addsym();
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_seg), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_val), x_g_count))) = 0);
        }
    }
    ((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_flags = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 70))).m_type = 0);
    x_clrval();
    (x_g_ptr = AD(x_value));
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 76);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 79);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 87);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 51);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 50);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 75);
    x_addsym();
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_seg), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_val), x_g_count))) = 0);
        }
    }
    ((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_flags = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 140))).m_type = 2);
    x_clrval();
    (x_g_ptr = AD(x_value));
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 72);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 73);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 71);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 72);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 51);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 50);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 75);
    x_addsym();
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_seg), x_g_count))) = 0);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_val), x_g_count))) = 0);
        }
    }
    ((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_flags = 0);
    ((*(struct S_sect *)A(NEAR(x_secttab, 210))).m_type = 4);
    return 0;
}

i16 x_lineinit(void)
{
    (x_symok = 1);
    for ((x_g_count = 0); (i16)(x_g_count <= 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_undefd), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_undef1), x_g_count))) = 0);
            ((*(i8 *)A(NEAR(AD(x_undef2), x_g_count))) = 0);
        }
    }
    ((*(i8 *)A(NEAR(AD(x_ext1), 1))) = 0);
    ((*(i8 *)A(NEAR(AD(x_ext1), 0))) = 0);
    ((*(i8 *)A(NEAR(AD(x_ext2), 1))) = 0);
    ((*(i8 *)A(NEAR(AD(x_ext2), 0))) = 0);
    (x_size2 = 0);
    (x_size1 = 0);
    (x_relflag = 0);
    (x_extword = 0);
    (x_lasthigh = 0);
    (x_regflg1 = 0);
    (x_regflg2 = 0);
    return 0;
}

i16 x_putaddr(void)
{
    if ((i16)((i16)(x_noaddr) == 1)) {
        {
            for ((x_g_count = 0); (i16)(x_g_count != 11); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                }
            }
        }
    }
    else {
        {
            if ((i16)((i16)(x_lstreloc) != 0)) {
                {
                    ((*(i8 *)A(x_hdrptr)) = 0);
                    ({ x_lstline(x_hdrbuf); (i16)0; });
                    (x_hdrptr = x_hdrbuf);
                    ({ x_lstflush(); (i16)0; });
                    ({ i32 r9_ = x_lseek(x_lstfd, 0, 1); x_lstpos = r9_; });
                }
            }
            if ((i16)((i16)(x_flag32ab) != 0)) {
                {
                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_altaddr), 3))))));
                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_altaddr), 2))))));
                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_altaddr), 1))))));
                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_altaddr), 0))))));
                }
            }
            else {
                {
                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_locctr), 3))))));
                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_locctr), 2))))));
                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_locctr), 1))))));
                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_locctr), 0))))));
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 3); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                }
            }
            if ((i16)((i16)(x_lstreloc) != 0)) {
                {
                    if ((i16)((i16)(x_macline) == 0)) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 12);
                            (x_g_long = x_lstpos);
                            for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                    ({ i16 r11_ = 8; i32 *l10_ = &x_g_long; *l10_ = SHR_i32(*l10_, (u16)(r11_)); });
                                }
                            }
                        }
                    }
                    else {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 17);
                            (x_g_long = x_lstpos);
                            for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                    ({ i16 r13_ = 8; i32 *l12_ = &x_g_long; *l12_ = SHR_i32(*l12_, (u16)(r13_)); });
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_cursect));
                            if ((i16)((i16)(x_flag32ab) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_altaddr), 0))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_altaddr), 1))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_altaddr), 2))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_altaddr), 3))));
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locctr), 0))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locctr), 1))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locctr), 2))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locctr), 3))));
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

i16 x_putcode(void)
{
    (x_nbytes = (u16)((i16)(((i32)LOW(x_codeptr) - (i32)LOW(x_codebuf)) / 1)));
    if ((i16)((i16)(x_nocode) == 0)) {
        {
            if ((i16)((i16)(x_lstreloc) != 0)) {
                {
                    ((*(i8 *)A(x_hdrptr)) = 0);
                    ({ x_lstline(x_hdrbuf); (i16)0; });
                    (x_hdrptr = x_hdrbuf);
                    ({ x_lstflush(); (i16)0; });
                    ({ i32 r14_ = x_lseek(x_lstfd, 0, 1); x_lstpos = r14_; });
                    (x_bytepos = 0);
                }
            }
            if ((i16)((i16)(x_bytefmt) == 1)) {
                {
                    (x_lstcode = x_codebuf);
                    (x_g_count = 0);
                    while ((i16)((i16)(x_nbytes != 0) && (i16)(x_g_count != 6))) {
                        {
                            x_puthex((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lstcode; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                            if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_relmark), x_bytepos)))) != 0))) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 11);
                                    (x_g_long = x_lstpos);
                                    for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                            ({ i16 r16_ = 8; i32 *l15_ = &x_g_long; *l15_ = SHR_i32(*l15_, (u16)(r16_)); });
                                        }
                                    }
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_bytepos));
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                            ({ u16 *v_ = &x_nbytes; u16 o_ = (*v_); (*v_) = (u16)((*v_) - 1); o_; });
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            ({ i16 r18_ = 3; i16 *l17_ = &x_colsleft; *l17_ = (i16)(*l17_ - r18_); });
                            ({ i16 r20_ = 3; i32 *l19_ = &x_lstpos; *l19_ = (i32)(*l19_ + 3); });
                            ({ i16 *v_ = &x_bytepos; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    (x_g_long = (i32)((i16)(((i32)LOW(x_lstcode) - (i32)LOW(x_codebuf)) / 1)));
                    x_addval(AD(x_locctr), x_g_long, 10);
                }
            }
            else {
                if ((i16)((i16)(x_wordfmt) == 1)) {
                    {
                        (x_lstcode = x_codebuf);
                        (x_g_count = 0);
                        while ((i16)((i16)(x_nbytes != 0) && (i16)(x_g_count != 4))) {
                            {
                                x_puthex((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lstcode; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                                if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_relmark), x_bytepos)))) != 0))) {
                                    {
                                        ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 11);
                                        (x_g_long = x_lstpos);
                                        for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                            {
                                                ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                                ({ i16 r22_ = 8; i32 *l21_ = &x_g_long; *l21_ = SHR_i32(*l21_, (u16)(r22_)); });
                                            }
                                        }
                                        ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_bytepos));
                                    }
                                }
                                ({ i16 r24_ = 2; i32 *l23_ = &x_lstpos; *l23_ = (i32)(*l23_ + 2); });
                                ({ i16 *v_ = &x_bytepos; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                x_puthex((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lstcode; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                                if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_relmark), x_bytepos)))) != 0))) {
                                    {
                                        ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 11);
                                        (x_g_long = x_lstpos);
                                        for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                            {
                                                ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                                ({ i16 r26_ = 8; i32 *l25_ = &x_g_long; *l25_ = SHR_i32(*l25_, (u16)(r26_)); });
                                            }
                                        }
                                        ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_bytepos));
                                    }
                                }
                                ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                ({ i16 r28_ = 2; u16 *l27_ = &x_nbytes; *l27_ = (u16)(*l27_ - 2); });
                                ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                ({ i16 r30_ = 5; i16 *l29_ = &x_colsleft; *l29_ = (i16)(*l29_ - r30_); });
                                ({ i16 r32_ = 3; i32 *l31_ = &x_lstpos; *l31_ = (i32)(*l31_ + 3); });
                                ({ i16 *v_ = &x_bytepos; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            }
                        }
                        (x_g_long = (i32)((i16)(((i32)LOW(x_lstcode) - (i32)LOW(x_codebuf)) / 1)));
                        x_addval(AD(x_locctr), x_g_long, 10);
                    }
                }
                else {
                    if ((i16)((i16)(x_showequ) == 1)) {
                        {
                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_equval), 3))))));
                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_equval), 2))))));
                            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_equval), 1))))));
                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_equval), 0))))));
                            if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_symflag), 1)))) != 0))) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 14);
                                    (x_g_long = x_lstpos);
                                    for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                            ({ i16 r34_ = 8; i32 *l33_ = &x_g_long; *l33_ = SHR_i32(*l33_, (u16)(r34_)); });
                                        }
                                    }
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((*(i16 *)A(NEAR(AD(x_opsect), 2)))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_equval), 0))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_equval), 1))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_equval), 2))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_equval), 3))));
                                }
                            }
                            ({ i16 r36_ = 9; i16 *l35_ = &x_colsleft; *l35_ = (i16)(*l35_ - r36_); });
                        }
                    }
                    else {
                        {
                            (x_g_count = 0);
                            (x_lstcode = x_codebuf);
                            while ((i16)((i16)(x_nbytes != 0) && (i16)(x_g_count != 8))) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lstcode; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                                    if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_relmark), x_bytepos)))) != 0))) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 11);
                                            (x_g_long = x_lstpos);
                                            for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                                    ({ i16 r38_ = 8; i32 *l37_ = &x_g_long; *l37_ = SHR_i32(*l37_, (u16)(r38_)); });
                                                }
                                            }
                                            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_bytepos));
                                        }
                                    }
                                    ({ i16 r40_ = 2; i32 *l39_ = &x_lstpos; *l39_ = (i32)(*l39_ + 2); });
                                    ({ i16 *v_ = &x_bytepos; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    x_puthex((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lstcode; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                                    if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_relmark), x_bytepos)))) != 0))) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 11);
                                            (x_g_long = x_lstpos);
                                            for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                                    ({ i16 r42_ = 8; i32 *l41_ = &x_g_long; *l41_ = SHR_i32(*l41_, (u16)(r42_)); });
                                                }
                                            }
                                            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_bytepos));
                                        }
                                    }
                                    ({ i16 r44_ = 2; u16 *l43_ = &x_nbytes; *l43_ = (u16)(*l43_ - 2); });
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ({ i16 r46_ = 2; i16 *l45_ = &x_g_count; *l45_ = (i16)(*l45_ + r46_); });
                                    ({ i16 r48_ = 5; i16 *l47_ = &x_colsleft; *l47_ = (i16)(*l47_ - r48_); });
                                    ({ i16 r50_ = 3; i32 *l49_ = &x_lstpos; *l49_ = (i32)(*l49_ + 3); });
                                    ({ i16 *v_ = &x_bytepos; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            (x_g_long = (i32)((i16)(((i32)LOW(x_lstcode) - (i32)LOW(x_codebuf)) / 1)));
                            x_addval(AD(x_locctr), x_g_long, 10);
                        }
                    }
                }
            }
            if ((i16)(x_nbytes != 0)) {
                {
                    (x_morecode = 1);
                }
            }
        }
    }
    while ((i16)(x_colsleft != 0)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
            ({ i16 *v_ = &x_colsleft; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 9);
    return 0;
}

i16 x_putmore(void)
{
    (x_linecode = x_lstcode);
    (x_hdrptr = x_hdrbuf);
    ({ x_lsthead(); (i16)0; });
    if ((i16)((i16)((i16)(x_kbstop) & 255) != 255)) {
        {
            for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                }
            }
            if ((i16)((i16)(x_lstreloc) != 0)) {
                {
                    (x_noaddr = 1);
                }
            }
            x_putaddr();
            if ((i16)((i16)(x_nocode) == 0)) {
                {
                    if ((i16)((i16)(x_lstreloc) != 0)) {
                        {
                            ((*(i8 *)A(x_hdrptr)) = 0);
                            ({ x_lstline(x_hdrbuf); (i16)0; });
                            (x_hdrptr = x_hdrbuf);
                            ({ x_lstflush(); (i16)0; });
                            ({ i32 r51_ = x_lseek(x_lstfd, 0, 1); x_lstpos = r51_; });
                        }
                    }
                    if ((i16)((i16)(x_bytefmt) == 1)) {
                        {
                            (x_g_count = 0);
                            while ((i16)((i16)(x_nbytes != 0) && (i16)(x_g_count != 6))) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lstcode; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                                    if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_relmark), x_bytepos)))) != 0))) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 11);
                                            (x_g_long = x_lstpos);
                                            for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                                    ({ i16 r53_ = 8; i32 *l52_ = &x_g_long; *l52_ = SHR_i32(*l52_, (u16)(r53_)); });
                                                }
                                            }
                                            ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_bytepos));
                                        }
                                    }
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ({ u16 *v_ = &x_nbytes; u16 o_ = (*v_); (*v_) = (u16)((*v_) - 1); o_; });
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    ({ i16 r55_ = 3; i16 *l54_ = &x_colsleft; *l54_ = (i16)(*l54_ - r55_); });
                                    ({ i16 r57_ = 3; i32 *l56_ = &x_lstpos; *l56_ = (i32)(*l56_ + 3); });
                                    ({ i16 *v_ = &x_bytepos; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            (x_g_long = (i32)((i16)(((i32)LOW(x_lstcode) - (i32)LOW(x_linecode)) / 1)));
                            x_addval(AD(x_locctr), x_g_long, 10);
                        }
                    }
                    else {
                        if ((i16)((i16)(x_wordfmt) == 1)) {
                            {
                                (x_g_count = 0);
                                while ((i16)((i16)(x_nbytes != 0) && (i16)(x_g_count != 4))) {
                                    {
                                        x_puthex((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lstcode; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                                        if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_relmark), x_bytepos)))) != 0))) {
                                            {
                                                ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 11);
                                                (x_g_long = x_lstpos);
                                                for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                    {
                                                        ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                                        ({ i16 r59_ = 8; i32 *l58_ = &x_g_long; *l58_ = SHR_i32(*l58_, (u16)(r59_)); });
                                                    }
                                                }
                                                ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_bytepos));
                                            }
                                        }
                                        ({ i16 r61_ = 2; i32 *l60_ = &x_lstpos; *l60_ = (i32)(*l60_ + 2); });
                                        ({ i16 *v_ = &x_bytepos; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        x_puthex((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lstcode; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                                        if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_relmark), x_bytepos)))) != 0))) {
                                            {
                                                ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 11);
                                                (x_g_long = x_lstpos);
                                                for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                    {
                                                        ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                                        ({ i16 r63_ = 8; i32 *l62_ = &x_g_long; *l62_ = SHR_i32(*l62_, (u16)(r63_)); });
                                                    }
                                                }
                                                ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_bytepos));
                                            }
                                        }
                                        ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                        ({ i16 r65_ = 2; u16 *l64_ = &x_nbytes; *l64_ = (u16)(*l64_ - 2); });
                                        ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        ({ i16 r67_ = 5; i16 *l66_ = &x_colsleft; *l66_ = (i16)(*l66_ - r67_); });
                                        ({ i16 r69_ = 3; i32 *l68_ = &x_lstpos; *l68_ = (i32)(*l68_ + 3); });
                                        ({ i16 *v_ = &x_bytepos; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    }
                                }
                                (x_g_long = (i32)((i16)(((i32)LOW(x_lstcode) - (i32)LOW(x_linecode)) / 1)));
                                x_addval(AD(x_locctr), x_g_long, 10);
                            }
                        }
                        else {
                            {
                                (x_g_count = 0);
                                while ((i16)((i16)(x_nbytes != 0) && (i16)(x_g_count != 8))) {
                                    {
                                        x_puthex((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lstcode; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                                        if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_relmark), x_bytepos)))) != 0))) {
                                            {
                                                ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 11);
                                                (x_g_long = x_lstpos);
                                                for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                    {
                                                        ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                                        ({ i16 r71_ = 8; i32 *l70_ = &x_g_long; *l70_ = SHR_i32(*l70_, (u16)(r71_)); });
                                                    }
                                                }
                                                ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_bytepos));
                                            }
                                        }
                                        ({ i16 r73_ = 2; i32 *l72_ = &x_lstpos; *l72_ = (i32)(*l72_ + 2); });
                                        ({ i16 *v_ = &x_bytepos; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        x_puthex((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lstcode; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                                        if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_relmark), x_bytepos)))) != 0))) {
                                            {
                                                ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 11);
                                                (x_g_long = x_lstpos);
                                                for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                    {
                                                        ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                                        ({ i16 r75_ = 8; i32 *l74_ = &x_g_long; *l74_ = SHR_i32(*l74_, (u16)(r75_)); });
                                                    }
                                                }
                                                ((*(i8 *)A(({ ptr *v_ = &x_p5end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_bytepos));
                                            }
                                        }
                                        ({ i16 r77_ = 2; u16 *l76_ = &x_nbytes; *l76_ = (u16)(*l76_ - 2); });
                                        ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                        ({ i16 r79_ = 2; i16 *l78_ = &x_g_count; *l78_ = (i16)(*l78_ + r79_); });
                                        ({ i16 r81_ = 5; i16 *l80_ = &x_colsleft; *l80_ = (i16)(*l80_ - r81_); });
                                        ({ i16 r83_ = 3; i32 *l82_ = &x_lstpos; *l82_ = (i32)(*l82_ + 3); });
                                        ({ i16 *v_ = &x_bytepos; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    }
                                }
                                (x_g_long = (i32)((i16)(((i32)LOW(x_lstcode) - (i32)LOW(x_linecode)) / 1)));
                                x_addval(AD(x_locctr), x_g_long, 10);
                            }
                        }
                    }
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            ({ x_lstline(x_hdrbuf); (i16)0; });
            if ((i16)(x_nbytes != 0)) {
                {
                    x_putmore();
                }
            }
        }
    }
    return 0;
}

i16 x_putlno(void)
{
    x_sprintf(x_hdrptr, AD(t_main_9), (const u16[]){(u16)((u32)(x_lineno)), 0, 0});
    while ((i16)((i16)((*(i8 *)A(x_hdrptr))) != 0)) {
        {
            ({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    return 0;
}

i16 x_pcdisp(void)
{
    i16 l_ret;
    ({ i16 r84_ = x_expr(); l_ret = r84_; });
    ({ i16 r85_ = x_isrel(x_opnum); x_g_count = r85_; });
    if ((i16)(x_g_count == 1)) {
        {
            if ((i16)(x_extword != 0)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_pcadj), 0))) = (-4));
                }
            }
            else {
                {
                    ((*(i8 *)A(NEAR(AD(x_pcadj), 0))) = (-2));
                }
            }
            for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_pcadj), x_g_count))) = (-1));
                }
            }
            (x_fcarry = 0);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))));
                    ({ i16 r87_ = 255; u16 *l86_ = &x_itemp; *l86_ = (u16)(*l86_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_pcadj), x_g_count)))));
                    ({ i16 r89_ = 255; u16 *l88_ = &x_itemp2; *l88_ = (u16)(*l88_ & 255); });
                    (x_itemp = (u16)((u16)(x_itemp + x_itemp2) + x_fcarry));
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
            (x_fcarry = 0);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))));
                    ({ i16 r91_ = 255; u16 *l90_ = &x_itemp; *l90_ = (u16)(*l90_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_locctr), x_g_count)))));
                    ({ i16 r93_ = 255; u16 *l92_ = &x_itemp2; *l92_ = (u16)(*l92_ & 255); });
                    (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - x_fcarry));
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
        }
    }
    if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128))) {
        {
            (x_itemp = 0);
            for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r95_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l94_ = &x_itemp; *l94_ = (u16)(*l94_ | (u16)(r95_)); });
                }
            }
        }
    }
    else {
        {
            (x_itemp = 255);
            for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r97_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l96_ = &x_itemp; *l96_ = (u16)(*l96_ & (u16)(r97_)); });
                }
            }
        }
    }
    return l_ret;
    return 0;
}

i16 x_dirnone(void)
{
    return 0;
}

i16 x_dirext(void)
{
    i16 l_i;
    i16 l_done;
    i16 l_low;
    i16 l_high;
    (x_noaddr = 1);
    (x_flag3293 = 1);
    (l_done = 0);
    while ((i16)(l_done == 0)) {
        {
            x_clrval();
            x_skipws();
            (l_high = 0);
            (l_low = 0);
            (x_g_ptr = AD(x_value));
            (x_g_char = (*(i8 *)A(x_lineptr)));
            while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char) != 32) && (i16)((i16)(x_g_char) != 9)) && (i16)((i16)(x_g_char) != 10)) && (i16)((i16)(x_g_char) != 44)) && (i16)((i16)(x_g_char) != 59)) && (i16)((i16)(x_g_char) != 42))) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    (x_g_char = (*(i8 *)A(x_lineptr)));
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 223) == 76) && (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 223) == 79)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 2)))) & 223) == 87)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) == 51)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 4)))) == 50)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 5)))) & 223) == 75)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 6)))) == 0))) {
                {
                    (l_low = 1);
                    x_clrval();
                    x_skipws();
                    (x_g_ptr = AD(x_value));
                    (x_g_char = (*(i8 *)A(x_lineptr)));
                    while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char) != 32) && (i16)((i16)(x_g_char) != 9)) && (i16)((i16)(x_g_char) != 10)) && (i16)((i16)(x_g_char) != 44)) && (i16)((i16)(x_g_char) != 59)) && (i16)((i16)(x_g_char) != 42))) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            (x_g_char = (*(i8 *)A(x_lineptr)));
                        }
                    }
                }
            }
            else {
                if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 223) == 72) && (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 223) == 73)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 2)))) & 223) == 71)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & 223) == 72)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 4)))) == 51)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 5)))) == 50)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 6)))) & 223) == 75)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 7)))) == 0))) {
                    {
                        (l_high = 1);
                        x_clrval();
                        x_skipws();
                        (x_g_ptr = AD(x_value));
                        (x_g_char = (*(i8 *)A(x_lineptr)));
                        while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char) != 32) && (i16)((i16)(x_g_char) != 9)) && (i16)((i16)(x_g_char) != 10)) && (i16)((i16)(x_g_char) != 44)) && (i16)((i16)(x_g_char) != 59)) && (i16)((i16)(x_g_char) != 42))) {
                            {
                                ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                                ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                (x_g_char = (*(i8 *)A(x_lineptr)));
                            }
                        }
                    }
                }
            }
            x_addsym();
            if ((i16)((i16)(x_pass) == 1)) {
                {
                    (x_g_ptr = AD((*(struct S_sym *)A(x_cursym2)).m_val));
                    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(x_extnext & 255)));
                    ((*(i8 *)A(x_g_ptr)) = (i8)((i16)(SHR_i16(x_extnext, (u16)(8)) & 255)));
                    ({ i16 *v_ = &x_extnext; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    if ((i16)(x_extnext == (-4))) {
                        {
                            x_errextmx();
                            break;
                        }
                    }
                    ({ i16 r99_ = 2; i8 *l98_ = &(*(struct S_sym *)A(x_cursym2)).m_f2d; *l98_ = (i8)((i16)((i16)(*l98_) | r99_)); });
                    ({ i16 r101_ = 254; i8 *l100_ = &(*(struct S_sym *)A(x_cursym2)).m_f2d; *l100_ = (i8)((i16)((i16)(*l100_) & r101_)); });
                    ({ i16 r103_ = 8; i8 *l102_ = &(*(struct S_sym *)A(x_cursym2)).m_f30; *l102_ = (i8)((i16)((i16)(*l102_) | r103_)); });
                    if ((i16)(l_low != 0)) {
                        {
                            ({ i16 r105_ = 2; i8 *l104_ = &(*(struct S_sym *)A(x_cursym2)).m_f2e; *l104_ = (i8)((i16)((i16)(*l104_) | r105_)); });
                        }
                    }
                    if ((i16)(l_high != 0)) {
                        {
                            ({ i16 r107_ = 4; i8 *l106_ = &(*(struct S_sym *)A(x_cursym2)).m_f2e; *l106_ = (i8)((i16)((i16)(*l106_) | r107_)); });
                        }
                    }
                    for ((l_i = 0); (i16)(l_i != 59); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_name), l_i))));
                        }
                    }
                    ({ x_objcode(); (i16)0; });
                    if ((i16)(x_objerror == 1)) {
                        {
                            break;
                        }
                    }
                    (x_codeptr = x_codebuf);
                }
            }
            x_skipws();
            (x_g_char = (*(i8 *)A(x_lineptr)));
            if ((i16)((i16)(x_g_char) == 44)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ((*(i8 *)A(NEAR(AD(x_isext), 0))) = 0);
                }
            }
            else {
                {
                    (l_done = 1);
                }
            }
        }
    }
    return 0;
}

i16 x_dirsect(void)
{
    i16 l_err;
    (l_err = 0);
    if ((i16)((i16)(x_haslabel) == 0)) {
        {
            x_errnolbl();
        }
    }
    else {
        {
            ({ i16 r108_ = x_setsect(); l_err = r108_; });
            if ((i16)(l_err != 0)) {
                {
                    (x_objerror = 1);
                }
            }
        }
    }
    return 0;
}

i16 x_setsect(void)
{
    i16 l_i;
    if ((i16)((i16)(x_lstreloc) != 0)) {
        {
            (x_noaddr = 1);
        }
    }
    if ((i16)((i16)(x_flag32a7) == 0)) {
        {
            if ((i16)(LOW(x_sectsp) <= LOW(x_sectbase))) {
                {
                    (x_sectto = x_secttop);
                    (x_sectfrom = NEAR(x_sectto, -2));
                    while ((i16)(x_sectbase != x_sectto)) {
                        {
                            ((*(u16 *)A(x_sectto)) = (*(u16 *)A(x_sectfrom)));
                            ({ ptr *v_ = &x_sectfrom; ptr o_ = (*v_); (*v_) = NEAR((*v_), -2); o_; });
                            ({ ptr *v_ = &x_sectto; ptr o_ = (*v_); (*v_) = NEAR((*v_), -2); o_; });
                        }
                    }
                    ({ ptr *v_ = &x_sectsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 2); o_; });
                }
            }
            ((*(u16 *)A(({ ptr *v_ = &x_sectsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -2); o_; }))) = (u16)(x_cursect));
        }
    }
    (x_flag32a7 = 0);
    for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_name), x_g_count))));
        }
    }
    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
    for ((l_i = 0); (i16)(l_i != x_nsect); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_g_ptr = AD((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_name));
            (x_g_ptr2 = AD(x_value));
            while ((i16)((i16)((i16)((i16)((*(i8 *)A(x_g_ptr))) == (i16)((*(i8 *)A(x_g_ptr2)))) && (i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) && (i16)((i16)((*(i8 *)A(x_g_ptr2))) != 0))) {
                {
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_g_ptr))) == (i16)((*(i8 *)A(x_g_ptr2))))) {
                {
                    break;
                }
            }
        }
    }
    if ((i16)(l_i == x_nsect)) {
        {
            if ((i16)(x_nsect == 256)) {
                {
                    x_printf(AD(t_main_10), (const u16[]){(u16)((u32)(256)), 0, 0});
                    return 1;
                }
            }
            for ((x_g_index = 0); (i16)(x_g_index != 32); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_name), x_g_index))) = (*(i8 *)A(NEAR(AD(x_value), x_g_index))));
                }
            }
            for ((x_g_index = 0); (i16)(x_g_index != 10); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_off), x_g_index))) = 0);
                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_val), x_g_index))) = 0);
                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_loc), x_g_index))) = 0);
                }
            }
            for ((x_g_index = 0); (i16)(x_g_index != 2); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_seg), x_g_index))) = 0);
                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_locseg), x_g_index))) = 0);
                }
            }
            ((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_flags = 0);
            ((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_f43 = 0);
            if ((i16)((i16)(x_flag32aa) == 0)) {
                {
                    ((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_type = 0);
                    ((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_flags = 0);
                    for (; ; ) {
                        {
                            x_clrval();
                            x_skipws();
                            (x_g_ptr = AD(x_value));
                            ({ i8 r109_ = x_letter((i8)((i16)((*(i8 *)A(x_lineptr))))); x_g_char = r109_; });
                            while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char) != 32) && (i16)((i16)(x_g_char) != 9)) && (i16)((i16)(x_g_char) != 10)) && (i16)((i16)(x_g_char) != 44)) && (i16)((i16)(x_g_char) != 59)) && (i16)((i16)(x_g_char) != 42))) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ i8 r110_ = x_letter((i8)((i16)((*(i8 *)A(x_lineptr))))); x_g_char = r110_; });
                                }
                            }
                            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == 76) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) == 79)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 2)))) == 87)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) == 51)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 4)))) == 50)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 5)))) == 75)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 6)))) == 0))) {
                                {
                                    ((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_type = 2);
                                }
                            }
                            else {
                                if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == 72) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) == 73)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 2)))) == 71)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) == 72)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 4)))) == 51)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 5)))) == 50)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 6)))) == 75)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 7)))) == 0))) {
                                    {
                                        ((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_type = 4);
                                    }
                                }
                                else {
                                    if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == 83) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) == 84)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 2)))) == 65)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) == 67)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 4)))) == 75)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 5)))) == 69)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 6)))) == 68)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 7)))) == 0))) {
                                        {
                                            ({ i16 r112_ = 2; i8 *l111_ = &(*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_flags; *l111_ = (i8)((i16)((i16)(*l111_) | r112_)); });
                                        }
                                    }
                                    else {
                                        if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == 82) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) == 69)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 2)))) == 70)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) == 95)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 4)))) == 79)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 5)))) == 78)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 6)))) == 76)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 7)))) == 89)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 8)))) == 0))) {
                                            {
                                                ({ i16 r114_ = 10; i8 *l113_ = &(*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_flags; *l113_ = (i8)((i16)((i16)(*l113_) | r114_)); });
                                            }
                                        }
                                        else {
                                            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == 73) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) == 78)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 2)))) == 68)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) == 73)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 4)))) == 82)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 5)))) == 69)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 6)))) == 67)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 7)))) == 84)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 8)))) == 0))) {
                                                {
                                                    x_skipws();
                                                    (x_g_char = (*(i8 *)A(x_lineptr)));
                                                    if ((i16)((i16)((i16)((i16)((i16)(x_g_char) != 44) && (i16)((i16)(x_g_char) != 59)) && (i16)((i16)(x_g_char) != 42)) && (i16)((i16)(x_g_char) != 10))) {
                                                        {
                                                            (x_symok = 1);
                                                            x_exprval();
                                                            x_chkext(1);
                                                            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_seg), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
                                                                }
                                                            }
                                                            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_val), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                                                                }
                                                            }
                                                            ({ i16 r116_ = 4; i8 *l115_ = &(*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_flags; *l115_ = (i8)((i16)((i16)(*l115_) | r116_)); });
                                                        }
                                                    }
                                                    ({ i16 r118_ = 18; i8 *l117_ = &(*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_flags; *l117_ = (i8)((i16)((i16)(*l117_) | r118_)); });
                                                }
                                            }
                                            else {
                                                if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) == 79) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) == 70)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 2)))) == 70)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) == 83)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 4)))) == 69)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 5)))) == 84)) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 6)))) == 0))) {
                                                    {
                                                        x_skipws();
                                                        (x_symok = 1);
                                                        x_exprval();
                                                        x_chkext(1);
                                                        for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                            {
                                                                ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_seg), x_g_count))) = (*(i8 *)A(NEAR(AD(x_valseg), x_g_count))));
                                                            }
                                                        }
                                                        for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                            {
                                                                ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_val), x_g_count))) = (*(i8 *)A(NEAR(AD(x_value), x_g_count))));
                                                            }
                                                        }
                                                        ({ i16 r120_ = 6; i8 *l119_ = &(*(struct S_sect *)A(NEAR(x_secttab, (l_i) * 70))).m_flags; *l119_ = (i8)((i16)((i16)(*l119_) | r120_)); });
                                                    }
                                                }
                                                else {
                                                    {
                                                        (x_g_char = (*(i8 *)A(x_lineptr)));
                                                        if ((i16)((i16)((i16)((i16)(x_g_char) == 59) || (i16)((i16)(x_g_char) == 42)) || (i16)((i16)(x_g_char) == 10))) {
                                                            {
                                                                break;
                                                            }
                                                        }
                                                        else {
                                                            {
                                                                x_errarg();
                                                                break;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            x_skipws();
                            (x_g_char = (*(i8 *)A(x_lineptr)));
                            if ((i16)((i16)(x_g_char) == 44)) {
                                {
                                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    continue;
                                }
                            }
                            if ((i16)((i16)((i16)((i16)(x_g_char) == 59) || (i16)((i16)(x_g_char) == 42)) || (i16)((i16)(x_g_char) == 10))) {
                                {
                                    break;
                                }
                            }
                            else {
                                {
                                    x_errarg();
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            ({ i16 *v_ = &x_nsect; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    for ((x_g_index = 0); (i16)(x_g_index != 10); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_loc), x_g_index))) = (*(i8 *)A(NEAR(AD(x_locctr), x_g_index))));
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_off), x_g_index))) = (*(i8 *)A(NEAR(AD(x_sectoff), x_g_index))));
        }
    }
    for ((x_g_index = 0); (i16)(x_g_index != 2); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_locseg), x_g_index))) = (*(i8 *)A(NEAR(AD(x_locseg), x_g_index))));
        }
    }
    ((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43 = x_flag3294);
    (x_cursect = l_i);
    for ((x_g_index = 0); (i16)(x_g_index != 10); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_locctr), x_g_index))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_loc), x_g_index))));
            ((*(i8 *)A(NEAR(AD(x_sectoff), x_g_index))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_off), x_g_index))));
        }
    }
    for ((x_g_index = 0); (i16)(x_g_index != 2); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_locseg), x_g_index))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_locseg), x_g_index))));
        }
    }
    (x_flag3294 = (*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_f43);
    ((*(i8 *)A(({ ptr *v_ = &x_p1end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 4);
    ((*(i8 *)A(({ ptr *v_ = &x_p1end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)(x_cursect & 255)));
    (x_p2end = x_p2beg);
    ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 5);
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_seg), x_g_count))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_seg), x_g_count))));
            ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locseg), x_g_count))));
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_val), x_g_count))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_val), x_g_count))));
            ((*(i8 *)A(({ ptr *v_ = &x_p2end; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_locctr), x_g_count))));
        }
    }
    ({ i16 r122_ = 32; i8 *l121_ = &(*(struct S_sym *)A(x_cursym2)).m_f2d; *l121_ = (i8)((i16)((i16)(*l121_) | r122_)); });
    (x_secttype = (*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_type);
    (x_sectflag = (*(struct S_sect *)A(NEAR(x_secttab, (x_cursect) * 70))).m_flags);
    if ((i16)((i16)(x_haslabel) != 0)) {
        {
            ((*(struct S_sym *)A(x_labsym)).m_sect = (i8)(x_cursect));
            ({ i16 r124_ = 32; i8 *l123_ = &(*(struct S_sym *)A(x_labsym)).m_f2d; *l123_ = (i8)((i16)((i16)(*l123_) | r124_)); });
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_labsym)).m_seg), x_g_count))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_seg), x_g_count))));
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_labsym)).m_val), x_g_count))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym2)).m_val), x_g_count))));
                }
            }
        }
    }
    return 0;
    return 0;
}

i16 x_aligni(void)
{
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_locctr), 0)))) & 1)) {
        {
            x_skipbyt(1);
        }
    }
    return 0;
}

i16 x_alignl(void)
{
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_locctr), 0)))) & 1)) {
        {
            x_skipbyt(1);
        }
    }
    return 0;
}

i16 x_alignf(void)
{
    x_alignl();
    return 0;
}

i16 x_alignd(void)
{
    x_alignl();
    return 0;
}

i16 x_alignp(void)
{
    x_alignl();
    return 0;
}

i16 x_skipbyt(i16 l_n)
{
    if ((i16)((i16)(x_haslabel) != 0)) {
        {
            x_errlabel();
        }
    }
    (x_g_long = (i32)(l_n));
    x_addval(AD(x_locctr), x_g_long, 10);
    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != l_n); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 94);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    for ((x_g_count = 0); (i16)(x_g_count != l_n); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    (x_fcarry = (u16)(l_n));
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_sectoff), x_g_count)))));
            ({ i16 r126_ = 255; u16 *l125_ = &x_itemp; *l125_ = (u16)(*l125_ & 255); });
            ({ u16 r128_ = x_fcarry; u16 *l127_ = &x_itemp; *l127_ = (u16)(*l127_ + r128_); });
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
    if ((i16)((i16)(x_pass) == 2)) {
        {
            ({ x_objrec(); (i16)0; });
        }
    }
    (x_codeptr = x_codebuf);
    (x_flag3294 = 1);
    (x_g_ptr = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))));
    (x_fcarry = (u16)(l_n));
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr, 32), x_g_count)))));
            ({ i16 r130_ = 255; u16 *l129_ = &x_itemp; *l129_ = (u16)(*l129_ & 255); });
            ({ u16 r132_ = x_fcarry; u16 *l131_ = &x_itemp; *l131_ = (u16)(*l131_ + r132_); });
            ((*(i8 *)A(NEAR(NEAR(x_g_ptr, 32), x_g_count))) = (i8)(x_itemp));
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

i16 x_objsym2(void)
{
    return 0;
}

i16 x_objrec2(void)
{
    return 0;
}

i16 x_objend2(void)
{
    return 0;
}

i16 x_errreg(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_11));
        }
    }
    return 0;
}

i16 x_errsyn(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_12));
        }
    }
    return 0;
}

i16 x_errres(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_13));
        }
    }
    return 0;
}

i16 x_errmode(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_14));
        }
    }
    return 0;
}

i16 x_errarg(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_15));
        }
    }
    return 0;
}

i16 x_errmult(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_16));
        }
    }
    return 0;
}

i16 x_errmnem(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_17));
        }
    }
    return 0;
}

i16 x_errext(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_18));
        }
    }
    return 0;
}

i16 x_errhex(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_19));
        }
    }
    return 0;
}

i16 x_errbig(void)
{
    if ((i16)((i16)(x_pass) == 2)) {
        {
            if ((i16)((i16)(x_lineerr) == 0)) {
                {
                    (x_lineerr = 1);
                    (x_errmsg = AD(t_main_20));
                }
            }
        }
    }
    return 0;
}

i16 x_errundef(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_21));
        }
    }
    return 0;
}

i16 x_errrel(void)
{
    if ((i16)((i16)(x_pass) == 2)) {
        {
            if ((i16)((i16)(x_lineerr) == 0)) {
                {
                    (x_lineerr = 1);
                    (x_errmsg = AD(t_main_22));
                }
            }
        }
    }
    return 0;
}

i16 x_errascd(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_23));
        }
    }
    return 0;
}

i16 x_errextra(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_24));
        }
    }
    return 0;
}

i16 x_errdiv(void)
{
    if ((i16)((i16)(x_pass) == 2)) {
        {
            if ((i16)((i16)(x_lineerr) == 0)) {
                {
                    (x_lineerr = 1);
                    (x_errmsg = AD(t_main_25));
                }
            }
        }
    }
    return 0;
}

i16 x_errbase(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_26));
        }
    }
    return 0;
}

i16 x_errseg(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_27));
        }
    }
    return 0;
}

i16 x_errphase(void)
{
    if ((i16)(x_nerrors == 0)) {
        {
            if ((i16)((i16)(x_lineerr) == 0)) {
                {
                    (x_lineerr = 1);
                    (x_errmsg = AD(t_main_28));
                }
            }
        }
    }
    return 0;
}

i16 x_errcond(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(x_msgcond));
        }
    }
    return 0;
}

i16 x_errilext(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_29));
        }
    }
    return 0;
}

i16 x_errendm2(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(x_msgendm));
        }
    }
    return 0;
}

i16 x_errparm(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_30));
        }
    }
    return 0;
}

i16 x_erridch(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_31));
        }
    }
    return 0;
}

i16 x_errextmx(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_32));
        }
    }
    return 0;
}

i16 x_errincl(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_33));
        }
    }
    return 0;
}

i16 x_errnoinc(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_34));
        }
    }
    return 0;
}

i16 x_errstack(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_35));
        }
    }
    return 0;
}

i16 x_errnest(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_36));
        }
    }
    return 0;
}

i16 x_unused2(void)
{
    return 0;
}

i16 x_errlabel(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_37));
        }
    }
    return 0;
}

i16 x_errnoc(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_38));
        }
    }
    return 0;
}

i16 x_objdat2(void)
{
    return 0;
}

i16 x_errname(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_39));
        }
    }
    return 0;
}

i16 x_errlocal(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_40));
        }
    }
    return 0;
}

i16 x_errnolbl(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_41));
        }
    }
    return 0;
}

i16 x_errnoend(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_42));
        }
    }
    return 0;
}

i16 x_errnomod(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_43));
        }
    }
    return 0;
}

i16 x_errmodin(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_44));
        }
    }
    return 0;
}

i16 x_errendin(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_45));
        }
    }
    return 0;
}

i16 x_errdelim(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_46));
        }
    }
    return 0;
}

i16 x_errrsize(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_47));
        }
    }
    return 0;
}

i16 x_errisize(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_48));
        }
    }
    return 0;
}

i16 x_errsize(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_49));
        }
    }
    return 0;
}

i16 x_errsame(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_50));
        }
    }
    return 0;
}

i16 x_errlong(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_51));
        }
    }
    return 0;
}

i16 x_errascii(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_main_52));
        }
    }
    return 0;
}

i16 x_errpage(void)
{
    return 0;
}

void setup_main(void)
{
    memcpy(&x_codecols, &first_codecols, sizeof first_codecols);
    memcpy(&x_lstindnt, &first_lstindnt, sizeof first_lstindnt);
    memcpy(&x_banner, &first_banner, sizeof first_banner);
    memcpy(&x_lsttitle, &first_lsttitle, sizeof first_lsttitle);
    memcpy(&x_lstrule, &first_lstrule, sizeof first_lstrule);
    memcpy(&x_xrefhead, &first_xrefhead, sizeof first_xrefhead);
    memcpy(&x_opertab, &first_opertab, sizeof first_opertab);
    memcpy(&x_dir_a, &first_dir_a, sizeof first_dir_a);
    memcpy(&x_dir_b, &first_dir_b, sizeof first_dir_b);
    memcpy(&x_dir_c, &first_dir_c, sizeof first_dir_c);
    memcpy(&x_dir_d, &first_dir_d, sizeof first_dir_d);
    memcpy(&x_dir_e, &first_dir_e, sizeof first_dir_e);
    memcpy(&x_dir_f, &first_dir_f, sizeof first_dir_f);
    memcpy(&x_dir_g, &first_dir_g, sizeof first_dir_g);
    memcpy(&x_dir_h, &first_dir_h, sizeof first_dir_h);
    memcpy(&x_dir_i, &first_dir_i, sizeof first_dir_i);
    memcpy(&x_dir_j, &first_dir_j, sizeof first_dir_j);
    memcpy(&x_dir_k, &first_dir_k, sizeof first_dir_k);
    memcpy(&x_dir_l, &first_dir_l, sizeof first_dir_l);
    memcpy(&x_dir_m, &first_dir_m, sizeof first_dir_m);
    memcpy(&x_dir_n, &first_dir_n, sizeof first_dir_n);
    memcpy(&x_dir_o, &first_dir_o, sizeof first_dir_o);
    memcpy(&x_dir_p, &first_dir_p, sizeof first_dir_p);
    memcpy(&x_dir_q, &first_dir_q, sizeof first_dir_q);
    memcpy(&x_dir_r, &first_dir_r, sizeof first_dir_r);
    memcpy(&x_dir_s, &first_dir_s, sizeof first_dir_s);
    memcpy(&x_dir_t, &first_dir_t, sizeof first_dir_t);
    memcpy(&x_dir_u, &first_dir_u, sizeof first_dir_u);
    memcpy(&x_dir_v, &first_dir_v, sizeof first_dir_v);
    memcpy(&x_dir_w, &first_dir_w, sizeof first_dir_w);
    memcpy(&x_dir_x, &first_dir_x, sizeof first_dir_x);
    memcpy(&x_dir_y, &first_dir_y, sizeof first_dir_y);
    memcpy(&x_dir_z, &first_dir_z, sizeof first_dir_z);
    memcpy(&x_dirtab, &first_dirtab, sizeof first_dirtab);
    memcpy(&x_errpre, &first_errpre, sizeof first_errpre);
    memcpy(&x_errpost, &first_errpost, sizeof first_errpost);
    memcpy(&x_msgcond, &first_msgcond, sizeof first_msgcond);
    memcpy(&x_msgendm, &first_msgendm, sizeof first_msgendm);
    x_opertab[0].m_fn = FN(x_opopen);
    x_opertab[1].m_fn = FN(x_opadd);
    x_opertab[2].m_fn = FN(x_opsub);
    x_opertab[3].m_fn = FN(x_opmul);
    x_opertab[4].m_fn = FN(x_opdiv);
    x_opertab[5].m_fn = FN(x_oppow);
    x_opertab[6].m_fn = FN(x_opnot);
    x_opertab[7].m_fn = FN(x_opnot);
    x_opertab[8].m_fn = FN(x_opnot);
    x_opertab[9].m_fn = FN(x_opand);
    x_opertab[10].m_fn = FN(x_opand);
    x_opertab[11].m_fn = FN(x_opor);
    x_opertab[12].m_fn = FN(x_opor);
    x_opertab[13].m_fn = FN(x_opxor);
    x_opertab[14].m_fn = FN(x_opeq);
    x_opertab[15].m_fn = FN(x_opeq);
    x_opertab[16].m_fn = FN(x_opgt);
    x_opertab[17].m_fn = FN(x_opgt);
    x_opertab[18].m_fn = FN(x_oplt);
    x_opertab[19].m_fn = FN(x_oplt);
    x_opertab[20].m_fn = FN(x_opugt);
    x_opertab[21].m_fn = FN(x_opult);
    x_opertab[22].m_fn = FN(x_opshr);
    x_opertab[23].m_fn = FN(x_opshl);
    x_opertab[24].m_fn = FN(x_opmod);
    x_opertab[25].m_fn = FN(x_ophibyte);
    x_opertab[26].m_fn = FN(x_ophibyte);
    x_opertab[27].m_fn = FN(x_oplobyte);
    x_opertab[28].m_fn = FN(x_oplobyte);
    x_opertab[29].m_fn = FN(x_opclose);
    x_opertab[30].m_fn = FN(x_opplus);
    x_opertab[31].m_fn = FN(x_opneg);
    x_opertab[32].m_fn = FN(x_opnot);
    x_opertab[33].m_fn = FN(x_opclose);
    x_dir_a[0].m_fn = FN(x_dirascii);
    x_dir_a[1].m_fn = FN(x_dirask);
    x_dir_a[2].m_fn = FN(x_dirargck);
    x_dir_a[3].m_fn = FN(x_dirascls);
    x_dir_a[4].m_fn = FN(x_dirabs);
    x_dir_a[5].m_fn = FN(x_dirnone);
    x_dir_b[0].m_fn = FN(x_dirbyte);
    x_dir_b[1].m_fn = FN(x_dirblkb);
    x_dir_b[2].m_fn = FN(x_dirblkw);
    x_dir_b[3].m_fn = FN(x_dirblkl);
    x_dir_b[4].m_fn = FN(x_dirnone);
    x_dir_c[0].m_fn = FN(x_dircomm);
    x_dir_c[1].m_fn = FN(x_dirif);
    x_dir_c[2].m_fn = FN(x_dircomrc);
    x_dir_c[3].m_fn = FN(x_dircdlst);
    x_dir_c[4].m_fn = FN(x_dirnone);
    x_dir_d[0].m_fn = FN(x_dirbyte);
    x_dir_d[1].m_fn = FN(x_dirword);
    x_dir_d[2].m_fn = FN(x_dirlong);
    x_dir_d[3].m_fn = FN(x_dirlong);
    x_dir_d[4].m_fn = FN(x_dirbyte);
    x_dir_d[5].m_fn = FN(x_dirbyte);
    x_dir_d[6].m_fn = FN(x_dirword);
    x_dir_d[7].m_fn = FN(x_dirword);
    x_dir_d[8].m_fn = FN(x_dirds);
    x_dir_d[9].m_fn = FN(x_dirds);
    x_dir_d[10].m_fn = FN(x_dirset);
    x_dir_d[11].m_fn = FN(x_dirdoubl);
    x_dir_d[12].m_fn = FN(x_alignd);
    x_dir_d[13].m_fn = FN(x_dirdate);
    x_dir_d[14].m_fn = FN(x_dirblkb);
    x_dir_d[15].m_fn = FN(x_dirblkw);
    x_dir_d[16].m_fn = FN(x_dirblkl);
    x_dir_d[17].m_fn = FN(x_dirblkb);
    x_dir_d[18].m_fn = FN(x_dirblkw);
    x_dir_d[19].m_fn = FN(x_dirblkl);
    x_dir_d[20].m_fn = FN(x_dirnone);
    x_dir_e[0].m_fn = FN(x_direqu);
    x_dir_e[1].m_fn = FN(x_direqu);
    x_dir_e[2].m_fn = FN(x_direndc);
    x_dir_e[3].m_fn = FN(x_direndc);
    x_dir_e[4].m_fn = FN(x_direlse);
    x_dir_e[5].m_fn = FN(x_macend);
    x_dir_e[6].m_fn = FN(x_dirext);
    x_dir_e[7].m_fn = FN(x_dirext);
    x_dir_e[8].m_fn = FN(x_dirpage);
    x_dir_e[9].m_fn = FN(x_dirend);
    x_dir_e[10].m_fn = FN(x_direven);
    x_dir_e[11].m_fn = FN(x_dirends);
    x_dir_e[12].m_fn = FN(x_direndmd);
    x_dir_e[13].m_fn = FN(x_direxit);
    x_dir_e[14].m_fn = FN(x_dirnone);
    x_dir_f[0].m_fn = FN(x_dirbyte);
    x_dir_f[1].m_fn = FN(x_dirword);
    x_dir_f[2].m_fn = FN(x_dirfcc);
    x_dir_f[3].m_fn = FN(x_dirfloat);
    x_dir_f[4].m_fn = FN(x_dirfill);
    x_dir_f[5].m_fn = FN(x_alignf);
    x_dir_f[6].m_fn = FN(x_dirnone);
    x_dir_g[0].m_fn = FN(x_dirglob);
    x_dir_g[1].m_fn = FN(x_dirglobs);
    x_dir_g[2].m_fn = FN(x_dirnone);
    x_dir_h[0].m_fn = FN(x_dirtitle);
    x_dir_h[1].m_fn = FN(x_dirnone);
    x_dir_i[0].m_fn = FN(x_dirif);
    x_dir_i[1].m_fn = FN(x_dirifz);
    x_dir_i[2].m_fn = FN(x_dirif);
    x_dir_i[3].m_fn = FN(x_dirifz);
    x_dir_i[4].m_fn = FN(x_dirif);
    x_dir_i[5].m_fn = FN(x_dirincl);
    x_dir_i[6].m_fn = FN(x_dirifma);
    x_dir_i[7].m_fn = FN(x_dirifnma);
    x_dir_i[8].m_fn = FN(x_direndc);
    x_dir_i[9].m_fn = FN(x_dirif);
    x_dir_i[10].m_fn = FN(x_dirifz);
    x_dir_i[11].m_fn = FN(x_dirifz);
    x_dir_i[12].m_fn = FN(x_dirif);
    x_dir_i[13].m_fn = FN(x_dirifnd);
    x_dir_i[14].m_fn = FN(x_dirifdef);
    x_dir_i[15].m_fn = FN(x_dirifsam);
    x_dir_i[16].m_fn = FN(x_dirifdif);
    x_dir_i[17].m_fn = FN(x_dirifdif);
    x_dir_i[18].m_fn = FN(x_dirifsam);
    x_dir_i[19].m_fn = FN(x_dirifext);
    x_dir_i[20].m_fn = FN(x_dirifnex);
    x_dir_i[21].m_fn = FN(x_dirifrel);
    x_dir_i[22].m_fn = FN(x_dirifabs);
    x_dir_i[23].m_fn = FN(x_dirifabs);
    x_dir_i[24].m_fn = FN(x_dirifrel);
    x_dir_i[25].m_fn = FN(x_aligni);
    x_dir_i[26].m_fn = FN(x_dirnone);
    x_dir_j[0].m_fn = FN(x_dirnone);
    x_dir_k[0].m_fn = FN(x_dirnone);
    x_dir_l[0].m_fn = FN(x_dirlist);
    x_dir_l[1].m_fn = FN(x_dirlong);
    x_dir_l[2].m_fn = FN(x_dirlong);
    x_dir_l[3].m_fn = FN(x_dirlong);
    x_dir_l[4].m_fn = FN(x_dirllchr);
    x_dir_l[5].m_fn = FN(x_alignl);
    x_dir_l[6].m_fn = FN(x_dirlnkls);
    x_dir_l[7].m_fn = FN(x_dirlead0);
    x_dir_l[8].m_fn = FN(x_dirlngck);
    x_dir_l[9].m_fn = FN(x_dirnone);
    x_dir_m[0].m_fn = FN(x_dirmessg);
    x_dir_m[1].m_fn = FN(x_dirmessg);
    x_dir_m[2].m_fn = FN(x_dirmask);
    x_dir_m[3].m_fn = FN(x_macstart);
    x_dir_m[4].m_fn = FN(x_macend);
    x_dir_m[5].m_fn = FN(x_macexit);
    x_dir_m[6].m_fn = FN(x_dirmclst);
    x_dir_m[7].m_fn = FN(x_dirmcfst);
    x_dir_m[8].m_fn = FN(x_dirmcdel);
    x_dir_m[9].m_fn = FN(x_dirmod);
    x_dir_m[10].m_fn = FN(x_dirmlist);
    x_dir_m[11].m_fn = FN(x_dirmnlst);
    x_dir_m[12].m_fn = FN(x_dirnone);
    x_dir_n[0].m_fn = FN(x_dirtitle);
    x_dir_n[1].m_fn = FN(x_dirnolst);
    x_dir_n[2].m_fn = FN(x_dirnolst);
    x_dir_n[3].m_fn = FN(x_dirnone);
    x_dir_o[0].m_fn = FN(x_dirorg);
    x_dir_o[1].m_fn = FN(x_dirorg);
    x_dir_o[2].m_fn = FN(x_diropt);
    x_dir_o[3].m_fn = FN(x_dirnone);
    x_dir_p[0].m_fn = FN(x_dirpage);
    x_dir_p[1].m_fn = FN(x_dirpage);
    x_dir_p[2].m_fn = FN(x_dirpw);
    x_dir_p[3].m_fn = FN(x_dirpl);
    x_dir_p[4].m_fn = FN(x_dirpass1);
    x_dir_p[5].m_fn = FN(x_dirglob);
    x_dir_p[6].m_fn = FN(x_alignp);
    x_dir_p[7].m_fn = FN(x_dirnone);
    x_dir_q[0].m_fn = FN(x_dirnone);
    x_dir_r[0].m_fn = FN(x_dirds);
    x_dir_r[1].m_fn = FN(x_dirrecsz);
    x_dir_r[2].m_fn = FN(x_dirradix);
    x_dir_r[3].m_fn = FN(x_dirrel);
    x_dir_r[4].m_fn = FN(x_dirnone);
    x_dir_s[0].m_fn = FN(x_dirset);
    x_dir_s[1].m_fn = FN(x_dirsttl);
    x_dir_s[2].m_fn = FN(x_dirsttl);
    x_dir_s[3].m_fn = FN(x_dirsttl);
    x_dir_s[4].m_fn = FN(x_dirsect);
    x_dir_s[5].m_fn = FN(x_dirspace);
    x_dir_s[6].m_fn = FN(x_dirbyte);
    x_dir_s[7].m_fn = FN(x_dirsyms);
    x_dir_s[8].m_fn = FN(x_dirsquot);
    x_dir_s[9].m_fn = FN(x_dirnone);
    x_dir_t[0].m_fn = FN(x_dirtitle);
    x_dir_t[1].m_fn = FN(x_dirtitle);
    x_dir_t[2].m_fn = FN(x_dir2char);
    x_dir_t[3].m_fn = FN(x_dirtop);
    x_dir_t[4].m_fn = FN(x_dirnone);
    x_dir_u[0].m_fn = FN(x_dirnone);
    x_dir_v[0].m_fn = FN(x_dirset);
    x_dir_v[1].m_fn = FN(x_dirnone);
    x_dir_w[0].m_fn = FN(x_dirword);
    x_dir_w[1].m_fn = FN(x_dirnone);
    x_dir_x[0].m_fn = FN(x_dirext);
    x_dir_x[1].m_fn = FN(x_dirglob);
    x_dir_x[2].m_fn = FN(x_dirnone);
    x_dir_y[0].m_fn = FN(x_dirnone);
    x_dir_z[0].m_fn = FN(x_dirnone);
    x_dirtab[0] = AD(x_dir_a);
    x_dirtab[1] = AD(x_dir_b);
    x_dirtab[2] = AD(x_dir_c);
    x_dirtab[3] = AD(x_dir_d);
    x_dirtab[4] = AD(x_dir_e);
    x_dirtab[5] = AD(x_dir_f);
    x_dirtab[6] = AD(x_dir_g);
    x_dirtab[7] = AD(x_dir_h);
    x_dirtab[8] = AD(x_dir_i);
    x_dirtab[9] = AD(x_dir_j);
    x_dirtab[10] = AD(x_dir_k);
    x_dirtab[11] = AD(x_dir_l);
    x_dirtab[12] = AD(x_dir_m);
    x_dirtab[13] = AD(x_dir_n);
    x_dirtab[14] = AD(x_dir_o);
    x_dirtab[15] = AD(x_dir_p);
    x_dirtab[16] = AD(x_dir_q);
    x_dirtab[17] = AD(x_dir_r);
    x_dirtab[18] = AD(x_dir_s);
    x_dirtab[19] = AD(x_dir_t);
    x_dirtab[20] = AD(x_dir_u);
    x_dirtab[21] = AD(x_dir_v);
    x_dirtab[22] = AD(x_dir_w);
    x_dirtab[23] = AD(x_dir_x);
    x_dirtab[24] = AD(x_dir_y);
    x_dirtab[25] = AD(x_dir_z);
}
