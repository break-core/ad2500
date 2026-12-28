// Made by port/translate.py from src/m68k/util.c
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
extern i16 x_lstfd;
extern i16 x_objerror;
extern ptr x_codebuf;
extern ptr x_codeptr;
extern u16 x_itemp;
extern ptr x_p2beg;
extern ptr x_p2end;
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
extern i8 x_title[];
extern i8 x_subttl[];
extern i16 x_nerrors;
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
extern i8 x_bytefmt;
extern i8 x_wordfmt;
extern i8 x_showequ;
extern i8 x_equval[];
extern i8 x_altaddr[];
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
extern i8 x_xrefon;
extern i8 x_xrefoff;
extern ptr x_xrefptr;
extern i16 x_xrefleft;
extern ptr x_xreflast;
extern i16 x_exprret;
extern i8 x_signok;
extern i8 x_signchk;
extern i8 x_flag328f;
extern ptr x_symname;
extern ptr x_symp;
extern ptr x_symp2;
extern i8 x_locok;
extern i8 x_lastch;
extern ptr x_locblk;
extern ptr x_locfirst;
extern i16 x_nblk;
extern i16 x_blkidx;
extern i8 x_oplost1[];
extern i8 x_oplost2[];
extern i8 x_opupper[];
extern ptr x_linepos;
extern ptr x_argp;
extern i8 x_hadopt;
extern i8 x_asknames;
extern i8 x_srcname[];
extern i8 x_lstdir[];
extern i16 x_differs;
extern i16 x_opfound;
extern ptr x_cursym;
extern i32 x_sympos;
extern i8 x_xrefcols;
extern i8 x_refcol;
extern i8 x_refid1;
extern i8 x_refid2;
extern i8 x_reffirst;
extern i8 x_refend;
extern i16 x_refline;
extern i8 x_xrefbeg[];
extern i16 x_isabove;
extern i16 x_isbelow;
extern i8 x_flag3268;
extern i8 x_flag3269;
extern i8 x_flag326b;
extern i16 x_olddel;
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
extern ptr x_blocks[];
extern i8 x_lstfile[];
extern i16 x_kbmask;
extern i8 x_lstask[];
extern i8 x_errask[];
extern i8 x_onoffask[];
extern i8 x_dirsep;
extern i16 x_srcfd;
extern i8 x_tmpext[];
extern i8 x_tmpchr[];
extern u16 x_pageno;
extern ptr x_hdrbuf;
extern ptr x_hdrptr;
extern i8 x_cmdline[];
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
DATA i8 t_util_1[] = {85, 110, 107, 110, 111, 119, 110, 32, 67, 111, 109, 109, 97, 110, 100, 32, 76, 105, 110, 101, 32, 79, 112, 116, 105, 111, 110, 32, 58, 32, 0};
DATA i8 t_util_2[] = {73, 108, 108, 101, 103, 97, 108, 32, 67, 111, 109, 109, 97, 110, 100, 32, 76, 105, 110, 101, 32, 79, 112, 116, 105, 111, 110, 32, 58, 32, 0};
DATA i8 t_util_3[] = {73, 108, 108, 101, 103, 97, 108, 32, 76, 105, 115, 116, 105, 110, 103, 32, 68, 101, 115, 116, 105, 110, 97, 116, 105, 111, 110, 10, 0};
DATA i8 t_util_4[] = {78, 111, 32, 73, 110, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 10, 0};
DATA i8 t_util_5[] = {37, 115, 37, 99, 10, 0};
DATA i8 t_util_6[] = {73, 108, 108, 101, 103, 97, 108, 32, 73, 110, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 10, 0};
DATA i8 t_util_7[] = {67, 97, 110, 39, 116, 32, 70, 105, 110, 100, 32, 70, 105, 108, 101, 32, 58, 32, 37, 115, 32, 10, 0};
DATA i8 t_util_8[] = {67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 32, 10, 0};
DATA i8 t_util_9[] = {73, 108, 108, 101, 103, 97, 108, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 10, 0};
DATA i8 t_util_10[] = {73, 110, 112, 117, 116, 32, 97, 110, 100, 32, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 115, 32, 97, 114, 101, 32, 73, 110, 100, 101, 110, 116, 105, 99, 97, 108, 10, 0};
DATA i8 t_util_11[] = {67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 10, 0};
DATA i8 t_util_12[] = {37, 115, 0};
DATA i8 t_util_13[] = {71, 101, 110, 101, 114, 97, 116, 101, 32, 67, 114, 111, 115, 115, 32, 82, 101, 102, 101, 114, 101, 110, 99, 101, 32, 63, 32, 40, 89, 47, 78, 32, 32, 60, 67, 82, 62, 32, 61, 32, 78, 111, 41, 32, 58, 32, 0};
DATA i8 t_util_14[] = {73, 108, 108, 101, 103, 97, 108, 32, 82, 101, 115, 112, 111, 110, 115, 101, 10, 10, 0};
DATA i8 t_util_15[] = {10, 0};
DATA i8 t_util_16[] = {10, 10, 0};
DATA i8 t_util_17[] = {73, 110, 112, 117, 116, 32, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_util_18[] = {79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_util_19[] = {73, 110, 112, 117, 116, 32, 97, 110, 100, 32, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 97, 114, 101, 32, 116, 104, 101, 32, 83, 97, 109, 101, 10, 0};
DATA i8 t_util_20[] = {37, 53, 117, 0};
DATA i8 t_util_21[] = {37, 99, 0};
extern i8 x_opt15cc;
static const i8 first_opt15cc = 0;
extern i8 x_opt15cd;
static const i8 first_opt15cd = 0;
extern i8 x_opt15ce;
static const i8 first_opt15ce = 0;
extern i8 x_flag15cf;
static const i8 first_flag15cf = 0;
extern i8 x_opt15d0;
static const i8 first_opt15d0 = 0;
extern i8 x_opt15d1;
static const i8 first_opt15d1 = 0;
extern i8 x_opt15d2;
static const i8 first_opt15d2 = 0;
extern i8 x_opt15d3;
static const i8 first_opt15d3 = 0;
extern i8 x_opt15d4;
static const i8 first_opt15d4 = 0;
extern i8 x_opt15d5;
static const i8 first_opt15d5 = 0;
extern i8 x_opt15d6;
static const i8 first_opt15d6 = 0;
extern i8 x_opt15d7;
static const i8 first_opt15d7 = 0;
extern i8 x_opt15d8;
static const i8 first_opt15d8 = 0;
extern i8 x_opt15d9;
static const i8 first_opt15d9 = 0;
extern i8 x_opt15da;
static const i8 first_opt15da = 0;
extern i8 x_opt15db;
static const i8 first_opt15db = 0;
extern i8 x_opt15dc;
static const i8 first_opt15dc = 0;
extern i8 x_opt15dd;
static const i8 first_opt15dd = 0;
extern i8 x_opt15de;
static const i8 first_opt15de = 0;
extern i8 x_opt15df;
static const i8 first_opt15df = 0;
extern i8 x_opt15e0;
static const i8 first_opt15e0 = 0;
extern i8 x_opt15e1;
static const i8 first_opt15e1 = 0;
extern i8 x_opt15e2;
static const i8 first_opt15e2 = 0;
extern i8 x_opt15e3;
static const i8 first_opt15e3 = 0;
extern i8 x_opt15e4;
static const i8 first_opt15e4 = 0;
extern i8 x_opt15e5;
static const i8 first_opt15e5 = 0;
extern i8 x_opt15e6;
static const i8 first_opt15e6 = 0;
extern i8 x_opt15e7;
static const i8 first_opt15e7 = 0;
extern i8 x_opt15e8;
static const i8 first_opt15e8 = 0;
extern i8 x_opt15e9;
static const i8 first_opt15e9 = 0;
extern i8 x_opt15ea;
static const i8 first_opt15ea = 0;
extern i8 x_opt15eb;
static const i8 first_opt15eb = 0;
extern i8 x_opt15ec;
static const i8 first_opt15ec = 0;
extern i8 x_hostbig;
static const i8 first_hostbig = 0;
extern i8 x_hostdos;
static const i8 first_hostdos = 0;
extern i8 x_hostvms;
static const i8 first_hostvms = 0;
extern i8 x_hostmbf2;
static const i8 first_hostmbf2 = 0;
extern i8 x_hostle;
static const i8 first_hostle = 0;
extern i8 x_haslsdir;
static const i8 first_haslsdir = 0;
extern i8 x_opt15f3;
static const i8 first_opt15f3 = 0;
extern i8 x_opt15f4;
static const i8 first_opt15f4 = 0;
extern i8 x_quiet;
static const i8 first_quiet = 0;
extern i8 x_flag15f6;
static const i8 first_flag15f6 = 0;
extern i8 x_lstopnd;
static const i8 first_lstopnd = 0;
extern i8 x_topmarg;
static const i8 first_topmarg = 0;
extern i8 x_opt15f9;
static const i8 first_opt15f9 = 0;
extern i8 x_opt15fa;
static const i8 first_opt15fa = 0;
extern i8 x_flag15fb;
static const i8 first_flag15fb = 0;
extern i8 x_flag15fc;
static const i8 first_flag15fc = 0;
extern i8 x_flag15fd;
static const i8 first_flag15fd = 0;
extern i8 x_opt15fe;
static const i8 first_opt15fe = 0;
extern i8 x_formfeed;
static const i8 first_formfeed = 0;
extern i8 x_lstreloc;
static const i8 first_lstreloc = 0;
extern i8 x_macline;
static const i8 first_macline = 0;
extern i8 x_flag1602;
static const i8 first_flag1602 = 0;
extern i8 x_flag1603;
static const i8 first_flag1603 = 0;
extern i8 x_flag1604;
static const i8 first_flag1604 = 0;
extern i8 x_symsout;
static const i8 first_symsout = 0;
extern i8 x_flag1606;
static const i8 first_flag1606 = 0;
extern i8 x_flag1607;
static const i8 first_flag1607 = 0;
extern i8 x_flag1608;
static const i8 first_flag1608 = 0;
extern i8 x_highbit;
static const i8 first_highbit = 0;
extern i8 x_lasthigh;
static const i8 first_lasthigh = 0;
extern i8 x_optbyte;
static const i8 first_optbyte = 0;
extern i8 x_optflag;
static const i8 first_optflag = 0;
extern i8 x_flag160d;
static const i8 first_flag160d = 0;
extern i8 x_ismodule;
static const i8 first_ismodule = 0;
extern i8 x_fromcmd;
static const i8 first_fromcmd = 0;
extern i8 x_nolstopt;
static const i8 first_nolstopt = 0;
extern i8 x_flag1611;
static const i8 first_flag1611 = 0;
extern i8 x_namflag;
static const i8 first_namflag = 0;
extern i8 x_flag1613;
static const i8 first_flag1613 = 0;
extern i8 x_fewparms;
static const i8 first_fewparms = 0;
extern i8 x_keepf30;
static const i8 first_keepf30 = 0;
extern i8 x_flag1616;
static const i8 first_flag1616 = 0;
extern i8 x_flag1617;
static const i8 first_flag1617 = 1;
extern i8 x_chk32;
static const i8 first_chk32 = 1;
extern i8 x_fillchar;
static const i8 first_fillchar = -1;
extern i8 x_recsize;
static const i8 first_recsize = 16;
extern i8 x_objfmt;
static const i8 first_objfmt = 1;
extern i8 x_flag161c;
static const i8 first_flag161c = 0;
extern i16 x_nblocks;
static const i16 first_nblocks = 0;
extern i16 x_modnerr;
static const i16 first_modnerr = 0;
extern i16 x_cnt1622;
static const i16 first_cnt1622 = 0;
extern i32 x_hdrpos;
static const i32 first_hdrpos = 0;
extern i32 x_exitcode;
static const i32 first_exitcode = 0;
extern u16 x_lstwidth;
static const u16 first_lstwidth = 132;
extern u16 x_pagelen;
static const u16 first_pagelen = 62;
extern i8 x_msgunk[31];
static const i8 first_msgunk[31] = {85, 110, 107, 110, 111, 119, 110, 32, 67, 111, 109, 109, 97, 110, 100, 32, 76, 105, 110, 101, 32, 79, 112, 116, 105, 111, 110, 32, 58, 32, 0};
extern i8 x_msgill[31];
static const i8 first_msgill[31] = {73, 108, 108, 101, 103, 97, 108, 32, 67, 111, 109, 109, 97, 110, 100, 32, 76, 105, 110, 101, 32, 79, 112, 116, 105, 111, 110, 32, 58, 32, 0};
extern i8 x_msgdest[29];
static const i8 first_msgdest[29] = {73, 108, 108, 101, 103, 97, 108, 32, 76, 105, 115, 116, 105, 110, 103, 32, 68, 101, 115, 116, 105, 110, 97, 116, 105, 111, 110, 10, 0};
extern i8 x_msgnoin[19];
static const i8 first_msgnoin[19] = {78, 111, 32, 73, 110, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 10, 0};
extern i8 x_fmtopt[6];
static const i8 first_fmtopt[6] = {37, 115, 37, 99, 10, 0};
extern i8 x_msgbadin[24];
static const i8 first_msgbadin[24] = {73, 108, 108, 101, 103, 97, 108, 32, 73, 110, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 10, 0};
extern i8 x_msgnofil[23];
static const i8 first_msgnofil[23] = {67, 97, 110, 39, 116, 32, 70, 105, 110, 100, 32, 70, 105, 108, 101, 32, 58, 32, 37, 115, 32, 10, 0};
extern i8 x_msgnobj1[27];
static const i8 first_msgnobj1[27] = {67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 32, 10, 0};
extern i8 x_msgbadob[25];
static const i8 first_msgbadob[25] = {73, 108, 108, 101, 103, 97, 108, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 10, 0};
extern i8 x_msgsame1[43];
static const i8 first_msgsame1[43] = {73, 110, 112, 117, 116, 32, 97, 110, 100, 32, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 115, 32, 97, 114, 101, 32, 73, 110, 100, 101, 110, 116, 105, 99, 97, 108, 10, 0};
extern i8 x_msgnobj2[26];
static const i8 first_msgnobj2[26] = {67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 10, 0};
extern i8 x_fmtstr[3];
static const i8 first_fmtstr[3] = {37, 115, 0};
extern i8 x_askxref[47];
static const i8 first_askxref[47] = {71, 101, 110, 101, 114, 97, 116, 101, 32, 67, 114, 111, 115, 115, 32, 82, 101, 102, 101, 114, 101, 110, 99, 101, 32, 63, 32, 40, 89, 47, 78, 32, 32, 60, 67, 82, 62, 32, 61, 32, 78, 111, 41, 32, 58, 32, 0};
extern i8 x_msgbadre[19];
static const i8 first_msgbadre[19] = {73, 108, 108, 101, 103, 97, 108, 32, 82, 101, 115, 112, 111, 110, 115, 101, 10, 10, 0};
extern i8 x_newline[2];
static const i8 first_newline[2] = {10, 0};
extern i8 x_newline2[3];
static const i8 first_newline2[3] = {10, 10, 0};
extern i8 x_askin[19];
static const i8 first_askin[19] = {73, 110, 112, 117, 116, 32, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_askout[19];
static const i8 first_askout[19] = {79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_msgsame2[40];
static const i8 first_msgsame2[40] = {73, 110, 112, 117, 116, 32, 97, 110, 100, 32, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 97, 114, 101, 32, 116, 104, 101, 32, 83, 97, 109, 101, 10, 0};
extern i8 x_fmtnum[4];
static const i8 first_fmtnum[4] = {37, 53, 117, 0};
extern i8 x_fmtchar[3];
static const i8 first_fmtchar[3] = {37, 99, 0};

i16 x_getargs(void)
{
    i16 l_result;
    (l_result = 0);
    if ((i16)(x_argcnt != 1)) {
        {
            ({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; });
            (x_argp = (*(ptr *)A(x_argvec)));
            if ((i16)((i16)((i16)((*(i8 *)A(x_argp))) == 45) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_argp, 1)))) & 223) == 81))) {
                {
                    (x_quiet = 1);
                    ({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; });
                }
            }
        }
    }
    if ((i16)((i16)(x_quiet) == 0)) {
        {
            x_printf(AD(x_banner), (const u16[]){0, 0});
        }
    }
    (x_memleft = 0);
    if ((i16)(x_argcnt != 1)) {
        {
            (x_fromcmd = 1);
            (x_hadopt = 0);
            ({ ptr r1_ = (*(ptr *)A(({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; }))); x_argp = r1_; });
            if ((i16)(x_argp == 0)) {
                {
                    x_printf(AD(x_msgnoin), (const u16[]){0, 0});
                    (l_result = 1);
                    goto L_done;
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_argp))) == 45)) {
                {
                    (x_hadopt = 1);
                    ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ u16 r2_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r2_; });
                    switch (x_itemp) {
                        {
                            case 78:;
                            (x_lstmode = 1);
                            (x_lstflags = 0);
                            break;
                            case 84:;
                            (x_lstmode = 2);
                            (x_lstflags = 1);
                            break;
                            case 80:;
                            ({ i16 r3_ = x_always1(); x_g_count = r3_; });
                            if ((i16)(x_g_count == 0)) {
                                {
                                    x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgill))), (u16)((u32)(AD(x_msgill)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                    (x_lstflags = 1);
                                    break;
                                }
                            }
                            ({ i8 r4_ = (x_lstmode = 2); x_lstflags = r4_; });
                            if ((i16)((i16)((*(i8 *)A(x_argp))) != 0)) {
                                {
                                    ({ u16 r5_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r5_; });
                                    if ((i16)(x_itemp == 88)) {
                                        {
                                            (x_xrefon = 1);
                                        }
                                    }
                                    else {
                                        {
                                            x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                        }
                                    }
                                }
                            }
                            break;
                            case 68:;
                            (x_lstmode = 2);
                            (x_lstflags = 4);
                            if ((i16)((i16)((i16)((*(i8 *)A(x_argp))) != 0) && (i16)((i16)((*(i8 *)A(x_argp))) != 44))) {
                                {
                                    ({ u16 r6_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r6_; });
                                    if ((i16)(x_itemp == 88)) {
                                        {
                                            (x_xrefon = 1);
                                        }
                                    }
                                    else {
                                        {
                                            x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                        }
                                    }
                                }
                            }
                            x_argdir();
                            break;
                            case 69:;
                            (x_lstmode = 3);
                            ({ u16 r7_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r7_; });
                            switch (x_itemp) {
                                {
                                    case 84:;
                                    (x_lstflags = 1);
                                    break;
                                    case 80:;
                                    ({ i16 r8_ = x_always1(); x_g_count = r8_; });
                                    if ((i16)(x_g_count == 0)) {
                                        {
                                            x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgill))), (u16)((u32)(AD(x_msgill)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                            (x_lstflags = 1);
                                        }
                                    }
                                    else {
                                        {
                                            (x_lstflags = 2);
                                        }
                                    }
                                    break;
                                    case 68:;
                                    (x_lstflags = 4);
                                    x_argdir();
                                    break;
                                    default:;
                                    x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                    (x_lstflags = 1);
                                    break;
                                }
                            }
                            break;
                            case 76:;
                            (x_lstmode = 4);
                            ({ u16 r9_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r9_; });
                            switch (x_itemp) {
                                {
                                    case 84:;
                                    (x_lstflags = 1);
                                    break;
                                    case 80:;
                                    ({ i16 r10_ = x_always1(); x_g_count = r10_; });
                                    if ((i16)(x_g_count == 0)) {
                                        {
                                            x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgill))), (u16)((u32)(AD(x_msgill)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                            (x_lstflags = 1);
                                        }
                                    }
                                    else {
                                        {
                                            (x_lstflags = 2);
                                        }
                                    }
                                    ({ u16 r11_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r11_; });
                                    if ((i16)(x_itemp == 88)) {
                                        {
                                            (x_xrefon = 1);
                                        }
                                    }
                                    else {
                                        {
                                            if ((i16)(x_itemp != 0)) {
                                                {
                                                    x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                                }
                                            }
                                        }
                                    }
                                    break;
                                    case 68:;
                                    (x_lstflags = 4);
                                    if ((i16)((i16)((i16)((*(i8 *)A(x_argp))) & 223) == 88)) {
                                        {
                                            (x_xrefon = 1);
                                            ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        }
                                    }
                                    else {
                                        {
                                            if ((i16)((i16)((i16)((*(i8 *)A(x_argp))) != 44) && (i16)((i16)((*(i8 *)A(x_argp))) != 0))) {
                                                {
                                                    x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                                }
                                            }
                                            if ((i16)((i16)((*(i8 *)A(x_argp))) != 44)) {
                                                {
                                                    ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                }
                                            }
                                        }
                                    }
                                    x_argdir();
                                    break;
                                    default:;
                                    x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                    (x_lstflags = 1);
                                    break;
                                }
                            }
                            break;
                            default:;
                            x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                            (x_lstflags = 1);
                            break;
                        }
                    }
                    ({ ptr r12_ = (*(ptr *)A(({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; }))); x_argp = r12_; });
                }
            }
            (x_g_ptr = AD(x_srcname));
            while ((i16)((i16)((*(i8 *)A(x_argp))) != 0)) {
                {
                    ({ i8 r14_ = (*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l13_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l13_ = r14_; });
                }
            }
            ((*(i8 *)A(x_g_ptr)) = 10);
            ({ i16 r15_ = x_setext(AD(x_srcname), 97, 115, 109); x_g_count = r15_; });
            if ((i16)(x_g_count != 0)) {
                {
                    x_printf(AD(x_msgbadin), (const u16[]){0, 0});
                    (l_result = 1);
                    goto L_done;
                }
            }
            if ((i16)((i16)(x_hostvms) == 0)) {
                {
                    ({ i16 r16_ = x_openraw(AD(x_srcname), 0); x_srcfd = r16_; });
                }
            }
            else {
                {
                    ({ i16 r17_ = ({ x_nullfn2(); (i16)0; }); x_srcfd = r17_; });
                }
            }
            if ((i16)(x_srcfd == (-1))) {
                {
                    x_printf(AD(x_msgnofil), (const u16[]){(u16)((u32)(AD(x_srcname))), (u16)((u32)(AD(x_srcname)) >> 16), 0, 0});
                    (l_result = 1);
                    goto L_done;
                }
            }
            ({ ptr r18_ = (*(ptr *)A(({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; }))); x_argp = r18_; });
            if ((i16)((i16)(x_argp == 0) || (i16)((i16)((*(i8 *)A(x_argp))) == 45))) {
                {
                    (x_g_count = 0);
                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_srcname), x_g_count)))) != 0)) {
                        {
                            if ((i16)((i16)((i16)(x_hostvms) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_srcname), x_g_count)))) == 91))) {
                                {
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_srcname), x_g_count)))) != 93)) {
                                        {
                                            ((*(i8 *)A(NEAR(AD(x_objfile), x_g_count))) = (*(i8 *)A(NEAR(AD(x_srcname), x_g_count))));
                                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                }
                            }
                            ((*(i8 *)A(NEAR(AD(x_objfile), x_g_count))) = (*(i8 *)A(NEAR(AD(x_srcname), x_g_count))));
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_objfile), x_g_count))) = 10);
                    while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != (i16)(x_dirsep)) && (i16)(x_g_count != 0))) {
                        {
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) == 46)) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_objfile), x_g_count))) = 10);
                                    break;
                                }
                            }
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                        }
                    }
                    ({ i16 r19_ = x_setext(AD(x_objfile), 111, 98, 106); x_g_count = r19_; });
                    ({ i16 r20_ = x_creatraw(AD(x_objfile)); x_objfd = r20_; });
                    if ((i16)((i16)(x_g_count != 0) || (i16)(x_objfd == (-1)))) {
                        {
                            x_printf(AD(x_msgnobj1), (const u16[]){0, 0});
                            (l_result = 2);
                            goto L_done;
                        }
                    }
                    x_close(x_objfd);
                    ({ i16 r21_ = x_openraw(AD(x_objfile), 2); x_objfd = r21_; });
                }
            }
            else {
                if ((i16)((i16)((*(i8 *)A(x_argp))) != 45)) {
                    {
                        (x_g_count = 0);
                        while ((i16)((i16)((*(i8 *)A(x_argp))) != 0)) {
                            {
                                ((*(i8 *)A(NEAR(AD(x_objfile), x_g_count))) = (*(i8 *)A(x_argp)));
                                ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            }
                        }
                        ((*(i8 *)A(NEAR(AD(x_objfile), x_g_count))) = 10);
                        ({ i16 r22_ = x_setext(AD(x_objfile), 111, 98, 106); x_g_count = r22_; });
                        if ((i16)(x_g_count != 0)) {
                            {
                                x_printf(AD(x_msgbadob), (const u16[]){0, 0});
                                (l_result = 1);
                                goto L_done;
                            }
                        }
                        ({ i16 r23_ = (x_differs = 0); x_g_count = r23_; });
                        while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_srcname), x_g_count)))) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != 0))) {
                            {
                                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_srcname), x_g_count)))) != (i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))))) {
                                    {
                                        (x_differs = 1);
                                    }
                                }
                                ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            }
                        }
                        if ((i16)(x_differs == 0)) {
                            {
                                x_printf(AD(x_msgsame1), (const u16[]){0, 0});
                                (l_result = 1);
                                goto L_done;
                            }
                        }
                        ({ i16 r24_ = x_creatraw(AD(x_objfile)); x_objfd = r24_; });
                        if ((i16)(x_objfd == (-1))) {
                            {
                                x_printf(AD(x_msgnobj2), (const u16[]){0, 0});
                                (l_result = 2);
                                goto L_done;
                            }
                        }
                        x_close(x_objfd);
                        ({ i16 r25_ = x_openraw(AD(x_objfile), 2); x_objfd = r25_; });
                        ({ ptr r26_ = (*(ptr *)A(({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; }))); x_argp = r26_; });
                    }
                }
            }
            if ((i16)((i16)(x_argp == 0) || (i16)((i16)((*(i8 *)A(x_argp))) != 45))) {
                {
                    if ((i16)((i16)(x_hadopt) == 0)) {
                        {
                            (x_lstmode = 3);
                            ({ i8 r27_ = (x_lstflags = 1); x_nolstopt = r27_; });
                        }
                    }
                }
            }
            else {
                {
                    ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ u16 r28_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r28_; });
                    switch (x_itemp) {
                        {
                            case 78:;
                            (x_lstmode = 1);
                            (x_lstflags = 0);
                            break;
                            case 84:;
                            (x_lstmode = 2);
                            (x_lstflags = 1);
                            break;
                            case 80:;
                            ({ i16 r29_ = x_always1(); x_g_count = r29_; });
                            if ((i16)(x_g_count == 0)) {
                                {
                                    x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgill))), (u16)((u32)(AD(x_msgill)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                    (x_lstflags = 1);
                                    break;
                                }
                            }
                            ({ i8 r30_ = (x_lstmode = 2); x_lstflags = r30_; });
                            if ((i16)((i16)((*(i8 *)A(x_argp))) != 0)) {
                                {
                                    ({ u16 r31_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r31_; });
                                    if ((i16)(x_itemp == 88)) {
                                        {
                                            (x_xrefon = 1);
                                        }
                                    }
                                    else {
                                        {
                                            x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                        }
                                    }
                                }
                            }
                            break;
                            case 68:;
                            (x_lstmode = 2);
                            (x_lstflags = 4);
                            if ((i16)((i16)((i16)((*(i8 *)A(x_argp))) != 0) && (i16)((i16)((*(i8 *)A(x_argp))) != 44))) {
                                {
                                    ({ u16 r32_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r32_; });
                                    if ((i16)(x_itemp == 88)) {
                                        {
                                            (x_xrefon = 1);
                                        }
                                    }
                                    else {
                                        {
                                            x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                        }
                                    }
                                }
                            }
                            x_argdir();
                            break;
                            case 69:;
                            (x_lstmode = 3);
                            ({ u16 r33_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r33_; });
                            switch (x_itemp) {
                                {
                                    case 84:;
                                    (x_lstflags = 1);
                                    break;
                                    case 80:;
                                    ({ i16 r34_ = x_always1(); x_g_count = r34_; });
                                    if ((i16)(x_g_count == 0)) {
                                        {
                                            x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgill))), (u16)((u32)(AD(x_msgill)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                            (x_lstflags = 1);
                                        }
                                    }
                                    else {
                                        {
                                            (x_lstflags = 2);
                                        }
                                    }
                                    break;
                                    case 68:;
                                    (x_lstflags = 4);
                                    x_argdir();
                                    break;
                                    default:;
                                    x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                    (x_lstflags = 1);
                                    break;
                                }
                            }
                            break;
                            case 76:;
                            (x_lstmode = 4);
                            ({ u16 r35_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r35_; });
                            switch (x_itemp) {
                                {
                                    case 84:;
                                    (x_lstflags = 1);
                                    break;
                                    case 80:;
                                    ({ i16 r36_ = x_always1(); x_g_count = r36_; });
                                    if ((i16)(x_g_count == 0)) {
                                        {
                                            x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgill))), (u16)((u32)(AD(x_msgill)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                            (x_lstflags = 1);
                                        }
                                    }
                                    else {
                                        {
                                            (x_lstflags = 2);
                                        }
                                    }
                                    ({ u16 r37_ = (u16)((i16)((i16)((*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; })))) & 223)); x_itemp = r37_; });
                                    if ((i16)(x_itemp == 88)) {
                                        {
                                            (x_xrefon = 1);
                                        }
                                    }
                                    else {
                                        {
                                            if ((i16)(x_itemp != 0)) {
                                                {
                                                    x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                                }
                                            }
                                        }
                                    }
                                    break;
                                    case 68:;
                                    (x_lstflags = 4);
                                    if ((i16)((i16)((i16)((*(i8 *)A(x_argp))) & 223) == 88)) {
                                        {
                                            (x_xrefon = 1);
                                            ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        }
                                    }
                                    else {
                                        {
                                            if ((i16)((i16)((i16)((*(i8 *)A(x_argp))) != 44) && (i16)((i16)((*(i8 *)A(x_argp))) != 0))) {
                                                {
                                                    x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                                }
                                            }
                                            if ((i16)((i16)((*(i8 *)A(x_argp))) != 44)) {
                                                {
                                                    ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                }
                                            }
                                        }
                                    }
                                    x_argdir();
                                    break;
                                    default:;
                                    x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                                    (x_lstflags = 1);
                                    break;
                                }
                            }
                            break;
                            default:;
                            x_printf(AD(x_fmtopt), (const u16[]){(u16)((u32)(AD(x_msgunk))), (u16)((u32)(AD(x_msgunk)) >> 16), (u16)((u32)(x_itemp)), 0, 0});
                            (x_lstflags = 1);
                            break;
                        }
                    }
                    ({ ptr r38_ = (*(ptr *)A(({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; }))); x_argp = r38_; });
                }
            }
        }
    }
    else {
        {
            (x_g_char2 = 0);
            while ((i16)((i16)(x_g_char2) == 0)) {
                {
                    x_printf(AD(x_fmtstr), (const u16[]){(u16)((u32)(AD(x_lstask))), (u16)((u32)(AD(x_lstask)) >> 16), 0, 0});
                    ({ x_readline(AD(x_cmdline)); (i16)0; });
                    (x_g_char2 = 1);
                    switch ((i16)(x_letter((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0)))))))) {
                        {
                            case 10:;
                            case 78:;
                            (x_lstflags = 0);
                            (x_lstmode = 1);
                            break;
                            case 84:;
                            (x_lstflags = 1);
                            (x_lstmode = 2);
                            break;
                            case 80:;
                            ({ i16 r39_ = x_always1(); x_g_count = r39_; });
                            if ((i16)(x_g_count == 0)) {
                                {
                                    x_printf(AD(x_fmtstr), (const u16[]){(u16)((u32)(AD(x_msgdest))), (u16)((u32)(AD(x_msgdest)) >> 16), 0, 0});
                                    (x_g_char2 = 0);
                                }
                            }
                            else {
                                {
                                    ({ i8 r40_ = (x_lstflags = 2); x_lstmode = r40_; });
                                }
                            }
                            break;
                            case 68:;
                            (x_lstflags = 4);
                            x_askdir();
                            (x_lstmode = 2);
                            break;
                            case 69:;
                            (x_lstmode = 3);
                            (x_g_char = 0);
                            while ((i16)((i16)(x_g_char) == 0)) {
                                {
                                    x_printf(AD(x_fmtstr), (const u16[]){(u16)((u32)(AD(x_errask))), (u16)((u32)(AD(x_errask)) >> 16), 0, 0});
                                    ({ x_readline(AD(x_cmdline)); (i16)0; });
                                    (x_g_char = 1);
                                    switch ((i16)(x_letter((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0)))))))) {
                                        {
                                            case 10:;
                                            case 84:;
                                            (x_lstflags = 1);
                                            break;
                                            case 80:;
                                            ({ i16 r41_ = x_always1(); x_g_count = r41_; });
                                            if ((i16)(x_g_count == 0)) {
                                                {
                                                    x_printf(AD(x_fmtstr), (const u16[]){(u16)((u32)(AD(x_msgdest))), (u16)((u32)(AD(x_msgdest)) >> 16), 0, 0});
                                                    (x_g_char2 = 0);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_lstflags = 2);
                                                }
                                            }
                                            break;
                                            case 68:;
                                            (x_lstflags = 4);
                                            x_askdir();
                                            break;
                                            default:;
                                            x_printf(AD(x_fmtstr), (const u16[]){(u16)((u32)(AD(x_msgdest))), (u16)((u32)(AD(x_msgdest)) >> 16), 0, 0});
                                            (x_g_char = 0);
                                            break;
                                        }
                                    }
                                }
                            }
                            break;
                            case 76:;
                            (x_lstmode = 4);
                            (x_g_char = 0);
                            while ((i16)((i16)(x_g_char) == 0)) {
                                {
                                    x_printf(AD(x_fmtstr), (const u16[]){(u16)((u32)(AD(x_onoffask))), (u16)((u32)(AD(x_onoffask)) >> 16), 0, 0});
                                    ({ x_readline(AD(x_cmdline)); (i16)0; });
                                    (x_g_char = 1);
                                    switch ((i16)(x_letter((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0)))))))) {
                                        {
                                            case 10:;
                                            case 84:;
                                            (x_lstflags = 1);
                                            break;
                                            case 80:;
                                            ({ i16 r42_ = x_always1(); x_g_count = r42_; });
                                            if ((i16)(x_g_count == 0)) {
                                                {
                                                    x_printf(AD(x_fmtstr), (const u16[]){(u16)((u32)(AD(x_msgdest))), (u16)((u32)(AD(x_msgdest)) >> 16), 0, 0});
                                                    (x_g_char2 = 0);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_lstflags = 2);
                                                }
                                            }
                                            break;
                                            case 68:;
                                            (x_lstflags = 4);
                                            x_askdir();
                                            break;
                                            default:;
                                            x_printf(AD(x_fmtstr), (const u16[]){(u16)((u32)(AD(x_msgdest))), (u16)((u32)(AD(x_msgdest)) >> 16), 0, 0});
                                            (x_g_char2 = 0);
                                            break;
                                        }
                                    }
                                }
                            }
                            break;
                            default:;
                            x_printf(AD(x_fmtstr), (const u16[]){(u16)((u32)(AD(x_msgdest))), (u16)((u32)(AD(x_msgdest)) >> 16), 0, 0});
                            (x_g_char2 = 0);
                            break;
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)((i16)(x_lstmode) == 2) || (i16)((i16)(x_lstmode) == 4)) && (i16)((i16)((i16)(x_lstflags) == 4) || (i16)((i16)(x_lstflags) == 2)))) {
                {
                    (x_g_char = 0);
                    while ((i16)((i16)(x_g_char) == 0)) {
                        {
                            x_printf(AD(x_askxref), (const u16[]){0, 0});
                            ({ x_readline(AD(x_cmdline)); (i16)0; });
                            x_upcase(AD(x_cmdline));
                            (x_g_char = (*(i8 *)A(NEAR(AD(x_cmdline), 0))));
                            switch ((i16)((i16)(x_g_char) & 255)) {
                                {
                                    case 89:;
                                    (x_xrefon = 1);
                                    break;
                                    case 78:;
                                    case 10:;
                                    (x_xrefon = 0);
                                    break;
                                    default:;
                                    x_printf(AD(x_msgbadre), (const u16[]){0, 0});
                                    (x_g_char = 0);
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            (x_srcfd = (-1));
            (x_asknames = 1);
            while ((i16)(x_srcfd == (-1))) {
                {
                    if ((i16)((i16)(x_hostvms) == 0)) {
                        {
                            x_printf(AD(x_newline), (const u16[]){0, 0});
                        }
                    }
                    else {
                        {
                            x_printf(AD(x_newline2), (const u16[]){0, 0});
                        }
                    }
                    x_printf(AD(x_askin), (const u16[]){0, 0});
                    if ((i16)((i16)(x_asknames) == 1)) {
                        {
                            ({ ptr r43_ = x_alloc((x_g_long = 10)); x_srcbuf = r43_; });
                            if ((i16)(x_memerr == 1)) {
                                {
                                    (l_result = 3);
                                    goto L_done;
                                }
                            }
                            (x_asknames = 0);
                        }
                    }
                    ({ x_readline(AD(x_srcname)); (i16)0; });
                    ({ i16 r44_ = x_setext(AD(x_srcname), 97, 115, 109); x_g_count = r44_; });
                    if ((i16)(x_g_count != 0)) {
                        {
                            continue;
                        }
                    }
                    x_printf(AD(x_askout), (const u16[]){0, 0});
                    ({ x_readline(AD(x_objfile)); (i16)0; });
                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), 0)))) == 10)) {
                        {
                            (x_g_count = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_srcname), x_g_count)))) != 0)) {
                                {
                                    if ((i16)((i16)((i16)(x_hostvms) != 0) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_srcname), x_g_count)))) == 91))) {
                                        {
                                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_srcname), x_g_count)))) != 93)) {
                                                {
                                                    ((*(i8 *)A(NEAR(AD(x_objfile), x_g_count))) = (*(i8 *)A(NEAR(AD(x_srcname), x_g_count))));
                                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                }
                                            }
                                        }
                                    }
                                    ((*(i8 *)A(NEAR(AD(x_objfile), x_g_count))) = (*(i8 *)A(NEAR(AD(x_srcname), x_g_count))));
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(NEAR(AD(x_objfile), x_g_count))) = 10);
                            while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) != (i16)(x_dirsep)) && (i16)(x_g_count != 0))) {
                                {
                                    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))) == 46)) {
                                        {
                                            ((*(i8 *)A(NEAR(AD(x_objfile), x_g_count))) = 10);
                                            break;
                                        }
                                    }
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                }
                            }
                        }
                    }
                    ({ i16 r45_ = x_setext(AD(x_objfile), 111, 98, 106); x_g_count = r45_; });
                    if ((i16)(x_g_count != 0)) {
                        {
                            continue;
                        }
                    }
                    if ((i16)((i16)(x_hostvms) == 0)) {
                        {
                            ({ i16 r46_ = x_openraw(AD(x_srcname), 0); x_srcfd = r46_; });
                        }
                    }
                    else {
                        {
                            ({ i16 r47_ = ({ x_nullfn2(); (i16)0; }); x_srcfd = r47_; });
                        }
                    }
                    if ((i16)(x_srcfd == (-1))) {
                        {
                            x_printf(AD(x_msgnofil), (const u16[]){(u16)((u32)(AD(x_srcname))), (u16)((u32)(AD(x_srcname)) >> 16), 0, 0});
                            continue;
                        }
                    }
                    (x_opfound = 1);
                    (x_g_count = 0);
                    while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_srcname), x_g_count)))) != 0) && (i16)(AD(x_objfile) != 0))) {
                        {
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_srcname), x_g_count)))) != (i16)((*(i8 *)A(NEAR(AD(x_objfile), x_g_count)))))) {
                                {
                                    (x_opfound = 0);
                                }
                            }
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    if ((i16)(x_opfound == 1)) {
                        {
                            x_printf(AD(x_msgsame2), (const u16[]){0, 0});
                            (x_srcfd = (-1));
                            continue;
                        }
                    }
                    ({ i16 r48_ = x_creatraw(AD(x_objfile)); x_objfd = r48_; });
                    if ((i16)(x_objfd == (-1))) {
                        {
                            x_printf(AD(x_msgnobj2), (const u16[]){0, 0});
                            (l_result = 2);
                            goto L_done;
                        }
                    }
                    x_close(x_objfd);
                    ({ i16 r49_ = x_openraw(AD(x_objfile), 2); x_objfd = r49_; });
                }
            }
        }
    }
    if ((i16)((i16)(x_hostvms) != 0)) {
        {
            x_printf(AD(x_newline), (const u16[]){0, 0});
        }
    }
    L_done:;
    return l_result;
    return 0;
}

i16 x_symlist(void)
{
    if ((i16)((i16)(x_objfmt) != 1)) {
        {
            (x_symsout = 0);
        }
    }
    if ((i16)((i16)((i16)((i16)(x_xrefon) != 0) || (i16)((i16)(x_symsout) != 0)) || (i16)((i16)((i16)(x_xrefon) != 0) && (i16)((i16)(x_lstreloc) != 0)))) {
        {
            if ((i16)((i16)(x_xrefon) == 1)) {
                {
                    (x_lstflags = x_lstfcond);
                    (x_g_count = 0);
                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_xrefhead), x_g_count)))) != 0)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_subttl), x_g_count))) = (*(i8 *)A(NEAR(AD(x_xrefhead), x_g_count))));
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_title), 0))) = 10);
                    (x_lstlines = (u16)(x_pagelen + 1));
                    ((*(i8 *)A(NEAR(x_xrefptr, 3))) = (-1));
                }
            }
            (x_g_ptr = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, 5472))).m_blk), 0))));
            ((*(i8 *)A(NEAR(x_g_ptr, 48))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 48)))) | 64)));
            if ((i16)((i16)((i16)(x_symsout) != 0) || (i16)((i16)(x_lstreloc) != 0))) {
                {
                    ({ i32 r50_ = x_lseek(x_objfd, 0, 1); x_sympos = r50_; });
                }
            }
            else {
                {
                    (x_sympos = 0);
                }
            }
            while ((i16)(x_nextsym() == 1)) {
                {
                    ({ x_lsthead(); (i16)0; });
                    if ((i16)((i16)((i16)(x_kbstop) & 255) == 255)) {
                        {
                            goto L_done;
                        }
                    }
                    if ((i16)((i16)((i16)((i16)(x_symsout) == 1) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 2) == 0)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 32) == 0))) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 7);
                            ({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            (x_g_count = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_count)))) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_count))));
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(NEAR(x_codebuf, 1))) = (i8)(x_g_count));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 45))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 46))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 47))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 49))));
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 44))));
                            switch ((i16)(x_flag3266)) {
                                {
                                    case 7:;
                                    case 8:;
                                    case 9:;
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 42))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 43))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 32))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 33))));
                                    break;
                                    case 33:;
                                    case 24:;
                                    case 27:;
                                    case 2:;
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 42))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 32))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 33))));
                                    break;
                                    case 3:;
                                    case 10:;
                                    case 16:;
                                    case 19:;
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 32))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 33))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 34))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 35))));
                                    break;
                                    case 28:;
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 42))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 43))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 32))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 33))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 34))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 35))));
                                    break;
                                    default:;
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 32))));
                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 33))));
                                    break;
                                }
                            }
                            ({ x_objcode(); (i16)0; });
                            (x_codeptr = x_codebuf);
                        }
                    }
                    if ((i16)((i16)(x_xrefon) == 1)) {
                        {
                            (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 55)))));
                            ({ i16 r52_ = 255; u16 *l51_ = &x_itemp; *l51_ = (u16)(*l51_ & 255); });
                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 54)))));
                            ({ i16 r54_ = 255; u16 *l53_ = &x_itemp2; *l53_ = (u16)(*l53_ & 255); });
                            (x_itemp = (u16)(SHL_u16(x_itemp, (u16)(8)) | x_itemp2));
                            if ((i16)(x_itemp == 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 80);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 114);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 101);
                                }
                            }
                            else {
                                {
                                    x_sprintf(x_hdrptr, AD(x_fmtnum), (const u16[]){(u16)((u32)(x_itemp)), 0, 0});
                                    while ((i16)((i16)((*(i8 *)A(x_hdrptr))) != 0)) {
                                        {
                                            ({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        }
                                    }
                                }
                            }
                            for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            for ((x_g_count = 0); (i16)((i16)(x_g_count != 32) && (i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_count)))) != 0)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_count))));
                                }
                            }
                            while ((i16)(x_g_count != 32)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 4) || (i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 8))) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 61);
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            if ((i16)((i16)(x_lstreloc) != 0)) {
                                {
                                    ((*(i8 *)A(x_hdrptr)) = 0);
                                    ({ x_lstline(x_hdrbuf); (i16)0; });
                                    (x_hdrptr = x_hdrbuf);
                                    ({ x_lstflush(); (i16)0; });
                                    ({ i32 r55_ = x_lseek(x_lstfd, 0, 1); x_lstpos = r55_; });
                                }
                            }
                            if ((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 2)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 1))) {
                                        {
                                            ({ i16 r57_ = 2; i32 *l56_ = &x_lstpos; *l56_ = (i32)(*l56_ + 2); });
                                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 16);
                                            (x_g_long = x_lstpos);
                                            for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                                    ({ i16 r59_ = 8; i32 *l58_ = &x_g_long; *l58_ = SHR_i32(*l58_, (u16)(r59_)); });
                                                }
                                            }
                                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 44))));
                                            for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_count))));
                                                }
                                            }
                                            ({ x_objcode(); (i16)0; });
                                            (x_codeptr = x_codebuf);
                                        }
                                    }
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 69);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 120);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 116);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 101);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 114);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 110);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 97);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 108);
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    if ((i16)((i16)(x_flag3268) == 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                        }
                                    }
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    if ((i16)((i16)((i16)(x_lstreloc) != 0) && (i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 1))) {
                                        {
                                            ({ i16 r61_ = 1; i32 *l60_ = &x_lstpos; *l60_ = (i32)(*l60_ + 1); });
                                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 14);
                                            (x_g_long = x_lstpos);
                                            for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_g_long));
                                                    ({ i16 r63_ = 8; i32 *l62_ = &x_g_long; *l62_ = SHR_i32(*l62_, (u16)(r63_)); });
                                                }
                                            }
                                            ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, 44))));
                                            for ((x_g_count = 0); (i16)((i16)(x_flag3269) != x_g_count); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(NEAR(x_cursym, 42), x_g_count))));
                                                }
                                            }
                                            for ((x_g_count = 0); (i16)((i16)(x_flag326b) != x_g_count); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_codeptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_count))));
                                                }
                                            }
                                            ({ x_objcode(); (i16)0; });
                                            (x_codeptr = x_codebuf);
                                        }
                                    }
                                    for ((x_g_count = 0); (i16)((i16)(x_flag3269) != x_g_count); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), (i16)((i16)((i16)(x_flag3269) - 1) - x_g_count)))))));
                                        }
                                    }
                                    if ((i16)((i16)(x_opt15ec) == 0)) {
                                        {
                                            if ((i16)((i16)(x_flag3268) != 0)) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                                                }
                                            }
                                            else {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                }
                                            }
                                            for ((x_g_count = 0); (i16)((i16)(x_flag326b) != x_g_count); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), (i16)((i16)((i16)(x_flag326b) - 1) - x_g_count)))))));
                                                }
                                            }
                                            for ((x_g_count = 0); (i16)(x_g_count != (i16)(9 - (i16)((i16)(x_flag3268) + (i16)(x_flag326a)))); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                }
                                            }
                                            if ((i16)((i16)(x_flag3268) == 0)) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                }
                                            }
                                        }
                                    }
                                    else {
                                        {
                                            x_putoct16((i8)((i16)((*(i8 *)A(NEAR(x_cursym, 33))))), (i8)((i16)((*(i8 *)A(NEAR(x_cursym, 32))))));
                                            for ((x_g_count = 0); (i16)(x_g_count != (i16)(9 - (i16)((i16)(x_flag3268) + (i16)(x_flag326a)))); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            (x_refid1 = (*(i8 *)A(NEAR(x_cursym, 56))));
                            (x_refid2 = (*(i8 *)A(NEAR(x_cursym, 57))));
                            (x_reffirst = 1);
                            (x_refcol = 0);
                            while ((i16)(x_nextref() == 1)) {
                                {
                                    if ((i16)((i16)(x_refcol) == (i16)(x_xrefcols))) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                            ((*(i8 *)A(x_hdrptr)) = 0);
                                            ({ x_lstline(x_hdrbuf); (i16)0; });
                                            (x_hdrptr = x_hdrbuf);
                                            ({ x_lsthead(); (i16)0; });
                                            if ((i16)((i16)((i16)(x_kbstop) & 255) == 255)) {
                                                {
                                                    goto L_done;
                                                }
                                            }
                                            for ((x_g_count = 0); (i16)(x_g_count != 53); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                }
                                            }
                                            if ((i16)((i16)(x_flag3268) == 0)) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                }
                                            }
                                            (x_refcol = 0);
                                        }
                                    }
                                    ({ i16 r65_ = 1; i8 *l64_ = &x_refcol; *l64_ = (i8)((i16)((i16)(*l64_) + r65_)); });
                                    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                        }
                                    }
                                    x_sprintf(x_hdrptr, AD(x_fmtnum), (const u16[]){(u16)((u32)(x_refline)), 0, 0});
                                    while ((i16)((i16)((*(i8 *)A(x_hdrptr))) != 0)) {
                                        {
                                            ({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        }
                                    }
                                    (x_reffirst = 0);
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(x_hdrptr)) = 0);
                            ({ x_lstline(x_hdrbuf); (i16)0; });
                            (x_hdrptr = x_hdrbuf);
                        }
                    }
                }
            }
            if ((i16)((i16)(x_xrefon) == 1)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(x_hdrptr)) = 0);
                    ({ x_lstline(x_hdrbuf); (i16)0; });
                    (x_hdrptr = x_hdrbuf);
                }
            }
        }
    }
    L_done:;
    ;
    return 0;
}

i16 x_nextref(void)
{
    (x_opfound = 0);
    (x_refend = 0);
    if ((i16)((i16)(x_reffirst) == 1)) {
        {
            ({ ptr r66_ = (x_xreflast = AD(x_xrefbeg)); x_xrefptr = r66_; });
        }
    }
    while ((i16)((i16)(x_opfound == 0) && (i16)((i16)(x_refend) == 0))) {
        {
            if ((i16)((i16)(x_reffirst) == 1)) {
                {
                    (x_g_long2 = (*(i32 *)A(x_xreflast)));
                    ({ ptr r67_ = (x_xrefptr = (ptr)(x_g_long2)); x_xreflast = r67_; });
                    if ((i16)(x_xrefptr == 0)) {
                        {
                            (x_refend = 1);
                        }
                    }
                    ({ i16 r69_ = 8; ptr *l68_ = &x_xrefptr; *l68_ = NEAR(*l68_, r69_); });
                }
            }
            (x_reffirst = 1);
            if ((i16)((i16)(x_refend) == 0)) {
                {
                    while ((i16)((i16)(x_opfound == 0) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_xrefptr, 3)))) & 255) != 255))) {
                        {
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_xrefptr, 0)))) == (i16)(x_refid1)) && (i16)((i16)((*(i8 *)A(NEAR(x_xrefptr, 1)))) == (i16)(x_refid2)))) {
                                {
                                    (x_opfound = 1);
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_xrefptr, 3)))));
                                    ({ i16 r71_ = 255; u16 *l70_ = &x_itemp; *l70_ = (u16)(*l70_ & 255); });
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_xrefptr, 2)))));
                                    ({ i16 r73_ = 255; u16 *l72_ = &x_itemp2; *l72_ = (u16)(*l72_ & 255); });
                                    (x_refline = (i16)((u16)(SHL_u16(x_itemp, (u16)(8)) | x_itemp2)));
                                    ((*(i8 *)A(NEAR(x_xrefptr, 0))) = 0);
                                    ((*(i8 *)A(NEAR(x_xrefptr, 1))) = 0);
                                }
                            }
                            ({ i16 r75_ = 4; ptr *l74_ = &x_xrefptr; *l74_ = NEAR(*l74_, r75_); });
                        }
                    }
                }
            }
        }
    }
    return x_opfound;
    return 0;
}

i16 x_nextsym(void)
{
    i8 l_c;
    ptr l_best;
    ptr l_sp;
    i16 l_left;
    i16 l_bucket;
    i8 l_name[32];
    ptr l_bestsym;
    ({ ptr r76_ = (l_bestsym = 0); l_best = r76_; });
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
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(l_sp, 48)))) & 64) == 0)) {
                                {
                                    (l_best = l_sp);
                                    goto L_compare;
                                }
                            }
                            ({ i16 r78_ = 59; ptr *l77_ = &l_sp; *l77_ = NEAR(*l77_, r78_); });
                        }
                    } while ((i16)(({ i16 r80_ = 1; i16 *l79_ = &l_left; *l79_ = (i16)(*l79_ - r80_); }) != 0));
                }
            }
        }
    }
    goto L_found;
    L_compare:;
    (l_bestsym = l_best);
    for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r81_ = x_letter((i8)((i16)((*(i8 *)A(NEAR(l_best, x_g_count)))))); (*(i8 *)A(NEAR(AD(l_name), x_g_count))) = r81_; });
        }
    }
    (l_best = AD(l_name));
    for (; (i16)(l_bucket != 64); ({ i16 *v_ = &l_bucket; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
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
                            if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(l_sp, 48)))) & 64) == 0) && (i16)(l_bestsym != l_sp))) {
                                {
                                    (x_g_ptr = l_best);
                                    (x_g_ptr2 = l_sp);
                                    ({ i16 r83_ = ({ i16 r82_ = (x_isabove = 0); x_isbelow = r82_; }); x_lstcol = r83_; });
                                    while ((i16)((i16)((i16)(x_isabove == 0) && (i16)(x_isbelow == 0)) && (i16)(x_lstcol != 32))) {
                                        {
                                            ({ i8 r84_ = x_letter((i8)((i16)((*(i8 *)A(l_sp))))); l_c = r84_; });
                                            if ((i16)((i16)((*(i8 *)A(l_best))) < (i16)(l_c))) {
                                                {
                                                    (x_isabove = 1);
                                                }
                                            }
                                            else {
                                                if ((i16)((i16)((*(i8 *)A(l_best))) > (i16)(l_c))) {
                                                    {
                                                        (x_isbelow = 1);
                                                    }
                                                }
                                                else {
                                                    {
                                                        ({ ptr *v_ = &l_best; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                        ({ ptr *v_ = &l_sp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                    }
                                                }
                                            }
                                            ({ i16 *v_ = &x_lstcol; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    (l_best = x_g_ptr);
                                    (l_sp = x_g_ptr2);
                                    if ((i16)(x_isabove == 0)) {
                                        {
                                            ({ ptr r85_ = (l_best = l_sp); l_bestsym = r85_; });
                                            for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ({ i8 r86_ = x_letter((i8)((i16)((*(i8 *)A(NEAR(l_best, x_g_count)))))); (*(i8 *)A(NEAR(AD(l_name), x_g_count))) = r86_; });
                                                }
                                            }
                                            (l_best = AD(l_name));
                                        }
                                    }
                                }
                            }
                            ({ i16 r88_ = 59; ptr *l87_ = &l_sp; *l87_ = NEAR(*l87_, r88_); });
                        }
                    } while ((i16)(({ i16 r90_ = 1; i16 *l89_ = &l_left; *l89_ = (i16)(*l89_ - r90_); }) != 0));
                }
            }
        }
    }
    (l_best = l_bestsym);
    L_found:;
    (x_cursym = l_best);
    if ((i16)(x_cursym == 0)) {
        {
            (x_opfound = 0);
        }
    }
    else {
        {
            (x_opfound = 1);
            ((*(i8 *)A(NEAR(x_cursym, 48))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 48)))) | 64)));
        }
    }
    return x_opfound;
    return 0;
}

i16 x_addval(ptr l_buf, i32 l_n, i16 l_len)
{
    i16 l_i;
    i32 l_rest;
    i16 l_sum;
    i16 l_low;
    (l_rest = l_n);
    for ((l_i = 0); (i16)((i16)(l_i != l_len) && (i16)(l_rest != 0)); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (l_sum = (i16)((i16)((*(i8 *)A(l_buf))) & 255));
            (l_low = (i16)((i16)(l_rest) & 255));
            ({ i16 r92_ = l_low; i16 *l91_ = &l_sum; *l91_ = (i16)(*l91_ + r92_); });
            ((*(i8 *)A(({ ptr *v_ = &l_buf; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(l_sum));
            ({ i16 r94_ = 8; i32 *l93_ = &l_rest; *l93_ = SHR_i32(*l93_, (u16)(r94_)); });
            if ((i16)((i16)(l_sum & 256) == 256)) {
                {
                    ({ i16 r96_ = 1; i32 *l95_ = &l_rest; *l95_ = (i32)(*l95_ + 1); });
                }
            }
        }
    }
    return 0;
}

i16 x_upcase(ptr l_s)
{
    while ((i16)((i16)((i16)((*(i8 *)A(l_s))) != 0) && (i16)((i16)((*(i8 *)A(l_s))) != 10))) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(l_s))) >= 97) && (i16)((i16)((*(i8 *)A(l_s))) <= 122))) {
                {
                    ({ i16 r98_ = 32; i8 *l97_ = &(*(i8 *)A(l_s)); *l97_ = (i8)((i16)((i16)(*l97_) - r98_)); });
                }
            }
            ({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    return 0;
}

i8 x_letter(i8 l_c)
{
    if ((i16)((i16)((i16)(l_c) >= 97) && (i16)((i16)(l_c) <= 122))) {
        {
            ({ i16 r100_ = 32; i8 *l99_ = &l_c; *l99_ = (i8)((i16)((i16)(*l99_) - r100_)); });
        }
    }
    return l_c;
    return 0;
}

i16 x_skipws(void)
{
    while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 32) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 9))) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    return 0;
}

i16 x_clrval(void)
{
    i16 l_i;
    for ((l_i = 0); (i16)(l_i != 69); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_value), l_i))) = 0);
        }
    }
    return 0;
}

i16 x_puthex(i8 l_c)
{
    i16 l_digit;
    i16 l_n;
    (l_n = (i16)(SHR_i16(l_c, (u16)(4)) & 15));
    ({ i16 r101_ = x_hexdig(l_n); l_digit = r101_; });
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(l_digit));
    (l_n = (i16)((i16)(l_c) & 15));
    ({ i16 r102_ = x_hexdig(l_n); l_digit = r102_; });
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(l_digit));
    return 0;
}

i16 x_prthex(i16 l_c)
{
    i16 l_digit;
    i16 l_n;
    (l_n = (i16)(SHR_i16(l_c, (u16)(4)) & 15));
    ({ i16 r103_ = x_hexdig(l_n); l_digit = r103_; });
    x_printf(AD(x_fmtchar), (const u16[]){(u16)((u32)(l_digit)), 0, 0});
    (l_n = (i16)(l_c & 15));
    ({ i16 r104_ = x_hexdig(l_n); l_digit = r104_; });
    x_printf(AD(x_fmtchar), (const u16[]){(u16)((u32)(l_digit)), 0, 0});
    return 0;
}

i16 x_hexdig(i16 l_n)
{
    if ((i16)(l_n <= 9)) {
        {
            ({ i16 r106_ = 48; i16 *l105_ = &l_n; *l105_ = (i16)(*l105_ + r106_); });
        }
    }
    else {
        {
            ({ i16 r108_ = 55; i16 *l107_ = &l_n; *l107_ = (i16)(*l107_ + r108_); });
        }
    }
    return l_n;
    return 0;
}

i16 x_putoct16(i8 l_high, i8 l_low)
{
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(SHR_i16(l_high, (u16)(7)) & 1) + 48)));
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(SHR_i16(l_high, (u16)(4)) & 7) + 48)));
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(SHR_i16(l_high, (u16)(1)) & 7) + 48)));
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)((i16)(SHR_i16(l_low, (u16)(6)) & 3) | SHL_i16(l_high, (u16)(2))) & 7) + 48)));
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(SHR_i16(l_low, (u16)(3)) & 7) + 48)));
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)(l_low) & 7) + 48)));
    return 0;
}

i16 x_putoct8(i8 l_c)
{
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(SHR_i16(l_c, (u16)(6)) & 3) + 48)));
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)(SHR_i16(l_c, (u16)(3)) & 7) + 48)));
    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((i16)((i16)((i16)(l_c) & 7) + 48)));
    return 0;
}

i16 x_oldcomma(i8 l_c)
{
    (x_olddel = 0);
    if ((i16)((i16)(l_c) == 44)) {
        {
            ({ i16 r109_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r109_; });
        }
    }
    return x_olddel;
    return 0;
}

i16 x_oldplus(i8 l_c)
{
    (x_olddel = 0);
    if ((i16)((i16)(l_c) == 43)) {
        {
            ({ i16 r110_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r110_; });
        }
    }
    return x_olddel;
    return 0;
}

i16 x_oldminus(i8 l_c)
{
    (x_olddel = 0);
    if ((i16)((i16)(l_c) == 45)) {
        {
            ({ i16 r111_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r111_; });
        }
    }
    return x_olddel;
    return 0;
}

i16 x_oldclose(i8 l_c)
{
    (x_olddel = 0);
    if ((i16)((i16)(l_c) == 41)) {
        {
            ({ i16 r112_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r112_; });
        }
    }
    return x_olddel;
    return 0;
}

i16 x_oldopen(i8 l_c)
{
    (x_olddel = 0);
    if ((i16)((i16)(l_c) == 40)) {
        {
            ({ i16 r113_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r113_; });
        }
    }
    return x_olddel;
    return 0;
}

i16 x_olddot(i8 l_c)
{
    (x_olddel = 0);
    if ((i16)((i16)(l_c) == 46)) {
        {
            ({ i16 r114_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r114_; });
        }
    }
    return x_olddel;
    return 0;
}

i16 x_olddlm1(i8 l_c)
{
    (x_olddel = 0);
    if ((i16)((i16)(l_c) == 58)) {
        {
            ({ i16 r115_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r115_; });
        }
    }
    if ((i16)((i16)(l_c) == 41)) {
        {
            ({ i16 r116_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r116_; });
        }
    }
    if ((i16)((i16)(l_c) == 43)) {
        {
            ({ i16 r117_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r117_; });
        }
    }
    if ((i16)((i16)(l_c) == 45)) {
        {
            ({ i16 r118_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r118_; });
        }
    }
    if ((i16)((i16)(l_c) == 44)) {
        {
            ({ i16 r119_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r119_; });
        }
    }
    if ((i16)((i16)(l_c) == 32)) {
        {
            ({ i16 r120_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r120_; });
        }
    }
    if ((i16)((i16)(l_c) == 9)) {
        {
            ({ i16 r121_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r121_; });
        }
    }
    if ((i16)((i16)(l_c) == 59)) {
        {
            ({ i16 r122_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r122_; });
        }
    }
    if ((i16)((i16)(l_c) == 10)) {
        {
            ({ i16 r123_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r123_; });
        }
    }
    if ((i16)((i16)(l_c) == 93)) {
        {
            ({ i16 r124_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r124_; });
        }
    }
    return x_olddel;
    return 0;
}

i16 x_olddlm2(i8 l_c)
{
    (x_olddel = 0);
    if ((i16)((i16)(l_c) == 41)) {
        {
            ({ i16 r125_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r125_; });
        }
    }
    if ((i16)((i16)(l_c) == 43)) {
        {
            ({ i16 r126_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r126_; });
        }
    }
    if ((i16)((i16)(l_c) == 45)) {
        {
            ({ i16 r127_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r127_; });
        }
    }
    if ((i16)((i16)(l_c) == 44)) {
        {
            ({ i16 r128_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r128_; });
        }
    }
    if ((i16)((i16)(l_c) == 32)) {
        {
            ({ i16 r129_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r129_; });
        }
    }
    if ((i16)((i16)(l_c) == 9)) {
        {
            ({ i16 r130_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r130_; });
        }
    }
    if ((i16)((i16)(l_c) == 59)) {
        {
            ({ i16 r131_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r131_; });
        }
    }
    if ((i16)((i16)(l_c) == 10)) {
        {
            ({ i16 r132_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r132_; });
        }
    }
    if ((i16)((i16)(l_c) == 93)) {
        {
            ({ i16 r133_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r133_; });
        }
    }
    return x_olddel;
    return 0;
}

i16 x_olddlm3(i8 l_c)
{
    (x_olddel = 0);
    if ((i16)((i16)(l_c) == 44)) {
        {
            ({ i16 r134_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r134_; });
        }
    }
    if ((i16)((i16)(l_c) == 32)) {
        {
            ({ i16 r135_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r135_; });
        }
    }
    if ((i16)((i16)(l_c) == 9)) {
        {
            ({ i16 r136_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r136_; });
        }
    }
    if ((i16)((i16)(l_c) == 59)) {
        {
            ({ i16 r137_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r137_; });
        }
    }
    if ((i16)((i16)(l_c) == 10)) {
        {
            ({ i16 r138_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r138_; });
        }
    }
    return x_olddel;
    return 0;
}

i16 x_endword(i8 l_c)
{
    (x_olddel = 0);
    if ((i16)((i16)(l_c) == 32)) {
        {
            ({ i16 r139_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r139_; });
        }
    }
    if ((i16)((i16)(l_c) == 9)) {
        {
            ({ i16 r140_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r140_; });
        }
    }
    if ((i16)((i16)(l_c) == 59)) {
        {
            ({ i16 r141_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r141_; });
        }
    }
    if ((i16)((i16)(l_c) == 10)) {
        {
            ({ i16 r142_ = x_oldquote((i8)((i16)(l_c))); x_olddel = r142_; });
        }
    }
    return x_olddel;
    return 0;
}

i16 x_oldquote(i8 l_c)
{
    (x_olddel = 1);
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == (i16)(l_c))) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) == 34) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -1)))) == 34))) {
                {
                    (x_olddel = 0);
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) == 39) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -1)))) == 39))) {
                {
                    (x_olddel = 0);
                }
            }
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -1)))) == (i16)(l_c))) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 34) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -2)))) == 34))) {
                {
                    (x_olddel = 0);
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 39) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -2)))) == 39))) {
                {
                    (x_olddel = 0);
                }
            }
        }
    }
    return x_olddel;
    return 0;
}

i16 x_prtlong(i32 l_n)
{
    i8 l_digit;
    i8 l_text[10];
    i32 l_rest;
    (l_rest = l_n);
    (l_digit = (i8)((i32)(SHR_i32(l_rest, (u16)(28)) & 15)));
    ({ i8 r143_ = x_hexchar((i8)((i16)(l_digit))); (*(i8 *)A(NEAR(AD(l_text), 0))) = r143_; });
    (l_digit = (i8)((i32)(SHR_i32(l_rest, (u16)(24)) & 15)));
    ({ i8 r144_ = x_hexchar((i8)((i16)(l_digit))); (*(i8 *)A(NEAR(AD(l_text), 1))) = r144_; });
    (l_digit = (i8)((i32)(SHR_i32(l_rest, (u16)(20)) & 15)));
    ({ i8 r145_ = x_hexchar((i8)((i16)(l_digit))); (*(i8 *)A(NEAR(AD(l_text), 2))) = r145_; });
    (l_digit = (i8)((i32)(SHR_i32(l_rest, (u16)(16)) & 15)));
    ({ i8 r146_ = x_hexchar((i8)((i16)(l_digit))); (*(i8 *)A(NEAR(AD(l_text), 3))) = r146_; });
    (l_digit = (i8)((i32)(SHR_i32(l_rest, (u16)(12)) & 15)));
    ({ i8 r147_ = x_hexchar((i8)((i16)(l_digit))); (*(i8 *)A(NEAR(AD(l_text), 4))) = r147_; });
    (l_digit = (i8)((i32)(SHR_i32(l_rest, (u16)(8)) & 15)));
    ({ i8 r148_ = x_hexchar((i8)((i16)(l_digit))); (*(i8 *)A(NEAR(AD(l_text), 5))) = r148_; });
    (l_digit = (i8)((i32)(SHR_i32(l_rest, (u16)(4)) & 15)));
    ({ i8 r149_ = x_hexchar((i8)((i16)(l_digit))); (*(i8 *)A(NEAR(AD(l_text), 6))) = r149_; });
    (l_digit = (i8)((i32)(l_rest & 15)));
    ({ i8 r150_ = x_hexchar((i8)((i16)(l_digit))); (*(i8 *)A(NEAR(AD(l_text), 7))) = r150_; });
    ((*(i8 *)A(NEAR(AD(l_text), 8))) = 10);
    ((*(i8 *)A(NEAR(AD(l_text), 9))) = 0);
    x_printf(AD(x_fmtstr), (const u16[]){(u16)((u32)(AD(l_text))), (u16)((u32)(AD(l_text)) >> 16), 0, 0});
    return 0;
}

i8 x_hexchar(i8 l_c)
{
    ({ i16 r152_ = 48; i8 *l151_ = &l_c; *l151_ = (i8)((i16)((i16)(*l151_) + r152_)); });
    if ((i16)((i16)(l_c) > 57)) {
        {
            ({ i16 r154_ = 7; i8 *l153_ = &l_c; *l153_ = (i8)((i16)((i16)(*l153_) + r154_)); });
        }
    }
    return l_c;
    return 0;
}

i16 x_askdir(void)
{
    (x_g_count = 0);
    while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count)))) != 10) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count)))) != 44))) {
        {
            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count)))) == 44)) {
        {
            (x_g_index = 0);
            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count)))) != 32) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count)))) != 10))) {
                {
                    ((*(i8 *)A(NEAR(AD(x_lstdir), x_g_index))) = (*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))));
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    (x_haslsdir = 1);
                }
            }
        }
    }
    return 0;
}

i16 x_argdir(void)
{
    while ((i16)((i16)((i16)((i16)((*(i8 *)A(x_argp))) != 10) && (i16)((i16)((*(i8 *)A(x_argp))) != 44)) && (i16)((i16)((*(i8 *)A(x_argp))) != 0))) {
        {
            ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_argp))) == 44)) {
        {
            (x_g_index = 0);
            ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            while ((i16)((i16)((i16)((i16)((*(i8 *)A(x_argp))) != 32) && (i16)((i16)((*(i8 *)A(x_argp))) != 10)) && (i16)((i16)((*(i8 *)A(x_argp))) != 0))) {
                {
                    ((*(i8 *)A(NEAR(AD(x_lstdir), x_g_index))) = (*(i8 *)A(x_argp)));
                    ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    (x_haslsdir = 1);
                }
            }
        }
    }
    return 0;
}

void setup_util(void)
{
    memcpy(&x_opt15cc, &first_opt15cc, sizeof first_opt15cc);
    memcpy(&x_opt15cd, &first_opt15cd, sizeof first_opt15cd);
    memcpy(&x_opt15ce, &first_opt15ce, sizeof first_opt15ce);
    memcpy(&x_flag15cf, &first_flag15cf, sizeof first_flag15cf);
    memcpy(&x_opt15d0, &first_opt15d0, sizeof first_opt15d0);
    memcpy(&x_opt15d1, &first_opt15d1, sizeof first_opt15d1);
    memcpy(&x_opt15d2, &first_opt15d2, sizeof first_opt15d2);
    memcpy(&x_opt15d3, &first_opt15d3, sizeof first_opt15d3);
    memcpy(&x_opt15d4, &first_opt15d4, sizeof first_opt15d4);
    memcpy(&x_opt15d5, &first_opt15d5, sizeof first_opt15d5);
    memcpy(&x_opt15d6, &first_opt15d6, sizeof first_opt15d6);
    memcpy(&x_opt15d7, &first_opt15d7, sizeof first_opt15d7);
    memcpy(&x_opt15d8, &first_opt15d8, sizeof first_opt15d8);
    memcpy(&x_opt15d9, &first_opt15d9, sizeof first_opt15d9);
    memcpy(&x_opt15da, &first_opt15da, sizeof first_opt15da);
    memcpy(&x_opt15db, &first_opt15db, sizeof first_opt15db);
    memcpy(&x_opt15dc, &first_opt15dc, sizeof first_opt15dc);
    memcpy(&x_opt15dd, &first_opt15dd, sizeof first_opt15dd);
    memcpy(&x_opt15de, &first_opt15de, sizeof first_opt15de);
    memcpy(&x_opt15df, &first_opt15df, sizeof first_opt15df);
    memcpy(&x_opt15e0, &first_opt15e0, sizeof first_opt15e0);
    memcpy(&x_opt15e1, &first_opt15e1, sizeof first_opt15e1);
    memcpy(&x_opt15e2, &first_opt15e2, sizeof first_opt15e2);
    memcpy(&x_opt15e3, &first_opt15e3, sizeof first_opt15e3);
    memcpy(&x_opt15e4, &first_opt15e4, sizeof first_opt15e4);
    memcpy(&x_opt15e5, &first_opt15e5, sizeof first_opt15e5);
    memcpy(&x_opt15e6, &first_opt15e6, sizeof first_opt15e6);
    memcpy(&x_opt15e7, &first_opt15e7, sizeof first_opt15e7);
    memcpy(&x_opt15e8, &first_opt15e8, sizeof first_opt15e8);
    memcpy(&x_opt15e9, &first_opt15e9, sizeof first_opt15e9);
    memcpy(&x_opt15ea, &first_opt15ea, sizeof first_opt15ea);
    memcpy(&x_opt15eb, &first_opt15eb, sizeof first_opt15eb);
    memcpy(&x_opt15ec, &first_opt15ec, sizeof first_opt15ec);
    memcpy(&x_hostbig, &first_hostbig, sizeof first_hostbig);
    memcpy(&x_hostdos, &first_hostdos, sizeof first_hostdos);
    memcpy(&x_hostvms, &first_hostvms, sizeof first_hostvms);
    memcpy(&x_hostmbf2, &first_hostmbf2, sizeof first_hostmbf2);
    memcpy(&x_hostle, &first_hostle, sizeof first_hostle);
    memcpy(&x_haslsdir, &first_haslsdir, sizeof first_haslsdir);
    memcpy(&x_opt15f3, &first_opt15f3, sizeof first_opt15f3);
    memcpy(&x_opt15f4, &first_opt15f4, sizeof first_opt15f4);
    memcpy(&x_quiet, &first_quiet, sizeof first_quiet);
    memcpy(&x_flag15f6, &first_flag15f6, sizeof first_flag15f6);
    memcpy(&x_lstopnd, &first_lstopnd, sizeof first_lstopnd);
    memcpy(&x_topmarg, &first_topmarg, sizeof first_topmarg);
    memcpy(&x_opt15f9, &first_opt15f9, sizeof first_opt15f9);
    memcpy(&x_opt15fa, &first_opt15fa, sizeof first_opt15fa);
    memcpy(&x_flag15fb, &first_flag15fb, sizeof first_flag15fb);
    memcpy(&x_flag15fc, &first_flag15fc, sizeof first_flag15fc);
    memcpy(&x_flag15fd, &first_flag15fd, sizeof first_flag15fd);
    memcpy(&x_opt15fe, &first_opt15fe, sizeof first_opt15fe);
    memcpy(&x_formfeed, &first_formfeed, sizeof first_formfeed);
    memcpy(&x_lstreloc, &first_lstreloc, sizeof first_lstreloc);
    memcpy(&x_macline, &first_macline, sizeof first_macline);
    memcpy(&x_flag1602, &first_flag1602, sizeof first_flag1602);
    memcpy(&x_flag1603, &first_flag1603, sizeof first_flag1603);
    memcpy(&x_flag1604, &first_flag1604, sizeof first_flag1604);
    memcpy(&x_symsout, &first_symsout, sizeof first_symsout);
    memcpy(&x_flag1606, &first_flag1606, sizeof first_flag1606);
    memcpy(&x_flag1607, &first_flag1607, sizeof first_flag1607);
    memcpy(&x_flag1608, &first_flag1608, sizeof first_flag1608);
    memcpy(&x_highbit, &first_highbit, sizeof first_highbit);
    memcpy(&x_lasthigh, &first_lasthigh, sizeof first_lasthigh);
    memcpy(&x_optbyte, &first_optbyte, sizeof first_optbyte);
    memcpy(&x_optflag, &first_optflag, sizeof first_optflag);
    memcpy(&x_flag160d, &first_flag160d, sizeof first_flag160d);
    memcpy(&x_ismodule, &first_ismodule, sizeof first_ismodule);
    memcpy(&x_fromcmd, &first_fromcmd, sizeof first_fromcmd);
    memcpy(&x_nolstopt, &first_nolstopt, sizeof first_nolstopt);
    memcpy(&x_flag1611, &first_flag1611, sizeof first_flag1611);
    memcpy(&x_namflag, &first_namflag, sizeof first_namflag);
    memcpy(&x_flag1613, &first_flag1613, sizeof first_flag1613);
    memcpy(&x_fewparms, &first_fewparms, sizeof first_fewparms);
    memcpy(&x_keepf30, &first_keepf30, sizeof first_keepf30);
    memcpy(&x_flag1616, &first_flag1616, sizeof first_flag1616);
    memcpy(&x_flag1617, &first_flag1617, sizeof first_flag1617);
    memcpy(&x_chk32, &first_chk32, sizeof first_chk32);
    memcpy(&x_fillchar, &first_fillchar, sizeof first_fillchar);
    memcpy(&x_recsize, &first_recsize, sizeof first_recsize);
    memcpy(&x_objfmt, &first_objfmt, sizeof first_objfmt);
    memcpy(&x_flag161c, &first_flag161c, sizeof first_flag161c);
    memcpy(&x_nblocks, &first_nblocks, sizeof first_nblocks);
    memcpy(&x_modnerr, &first_modnerr, sizeof first_modnerr);
    memcpy(&x_cnt1622, &first_cnt1622, sizeof first_cnt1622);
    memcpy(&x_hdrpos, &first_hdrpos, sizeof first_hdrpos);
    memcpy(&x_exitcode, &first_exitcode, sizeof first_exitcode);
    memcpy(&x_lstwidth, &first_lstwidth, sizeof first_lstwidth);
    memcpy(&x_pagelen, &first_pagelen, sizeof first_pagelen);
    memcpy(&x_msgunk, &first_msgunk, sizeof first_msgunk);
    memcpy(&x_msgill, &first_msgill, sizeof first_msgill);
    memcpy(&x_msgdest, &first_msgdest, sizeof first_msgdest);
    memcpy(&x_msgnoin, &first_msgnoin, sizeof first_msgnoin);
    memcpy(&x_fmtopt, &first_fmtopt, sizeof first_fmtopt);
    memcpy(&x_msgbadin, &first_msgbadin, sizeof first_msgbadin);
    memcpy(&x_msgnofil, &first_msgnofil, sizeof first_msgnofil);
    memcpy(&x_msgnobj1, &first_msgnobj1, sizeof first_msgnobj1);
    memcpy(&x_msgbadob, &first_msgbadob, sizeof first_msgbadob);
    memcpy(&x_msgsame1, &first_msgsame1, sizeof first_msgsame1);
    memcpy(&x_msgnobj2, &first_msgnobj2, sizeof first_msgnobj2);
    memcpy(&x_fmtstr, &first_fmtstr, sizeof first_fmtstr);
    memcpy(&x_askxref, &first_askxref, sizeof first_askxref);
    memcpy(&x_msgbadre, &first_msgbadre, sizeof first_msgbadre);
    memcpy(&x_newline, &first_newline, sizeof first_newline);
    memcpy(&x_newline2, &first_newline2, sizeof first_newline2);
    memcpy(&x_askin, &first_askin, sizeof first_askin);
    memcpy(&x_askout, &first_askout, sizeof first_askout);
    memcpy(&x_msgsame2, &first_msgsame2, sizeof first_msgsame2);
    memcpy(&x_fmtnum, &first_fmtnum, sizeof first_fmtnum);
    memcpy(&x_fmtchar, &first_fmtchar, sizeof first_fmtchar);
}
