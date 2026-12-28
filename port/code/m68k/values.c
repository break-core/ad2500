// Made by port/translate.py from src/m68k/values.c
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
extern ptr x_cursym;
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
DATA i8 t_values_1[] = {37, 108, 102, 0};
DATA i8 t_values_2[] = {37, 102, 0};
DATA i8 t_values_3[] = {85, 78, 75, 79, 87, 78, 32, 79, 80, 69, 82, 65, 84, 73, 78, 71, 32, 83, 89, 83, 84, 69, 77, 32, 70, 79, 82, 32, 70, 76, 79, 65, 84, 73, 78, 71, 32, 80, 79, 73, 78, 84, 32, 67, 79, 78, 86, 69, 82, 83, 73, 79, 78, 0};
extern i8 x_lffmt[4];
static const i8 first_lffmt[4] = {37, 108, 102, 0};

i16 x_lookup(ptr l_name)
{
    i8 l_c1;
    i8 l_c2;
    i8 l_nul;
    ptr l_s;
    ptr l_t;
    i16 l_n;
    i16 l_count;
    i16 l_hash;
    ptr l_chain;
    (x_symname = l_name);
    (x_symfound = 0);
    (l_nul = 0);
    if ((i16)((i16)(x_symok) != 0)) {
        {
            for ((l_n = 0); (i16)((i16)((i16)((*(i8 *)A(x_symname))) != 0) && (i16)(l_n != 32)); ({ i16 *v_ = &l_n; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ ptr *v_ = &x_symname; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            if ((i16)(l_n <= 32)) {
                {
                    (x_lastch = (*(i8 *)A(NEAR(x_symname, -1))));
                }
            }
            else {
                {
                    (x_lastch = (i8)((i16)((i16)(x_locchar) - 1)));
                }
            }
            (x_symname = l_name);
            if ((i16)((i16)((i16)((i16)((*(i8 *)A(x_symname))) == (i16)(x_locchar)) && (i16)((i16)((*(i8 *)A(NEAR(x_symname, 1)))) != 0)) || (i16)((i16)((i16)(x_lastch) == (i16)(x_locchar)) && (i16)((i16)((*(i8 *)A(NEAR(x_symname, 1)))) != 0)))) {
                {
                    if ((i16)((i16)(x_locok) == 0)) {
                        {
                            goto L_notfound;
                        }
                    }
                    if ((i16)((i16)((i16)(x_pass) == 1) && (i16)((i16)(x_symok) == 0))) {
                        {
                            goto L_notfound;
                        }
                    }
                    (l_chain = x_locblk);
                    (x_symp = x_locfirst);
                    L_nextloc:;
                    if ((i16)((i16)((*(i8 *)A(x_symp))) == 126)) {
                        {
                            goto L_notfound;
                        }
                    }
                    (l_s = x_symname);
                    (l_t = x_symp);
                    (l_n = 32);
                    L_cmploc:;
                    if (({ i8 a3_ = ({ i8 r1_ = (*(i8 *)A(({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); l_c1 = r1_; }); i8 b4_ = ({ i8 r2_ = (*(i8 *)A(({ ptr *v_ = &l_t; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); l_c2 = r2_; }); (i16)((i16)(a3_) != (i16)(b4_)); })) {
                        {
                            if ((i16)((i16)((*(i8 *)A(x_symp))) == 127)) {
                                {
                                    (x_g_long = (*(i32 *)A(l_chain)));
                                    (x_symp = (ptr)(x_g_long));
                                    (l_chain = x_symp);
                                    ({ i16 r6_ = 8; ptr *l5_ = &x_symp; *l5_ = NEAR(*l5_, r6_); });
                                    goto L_nextloc;
                                }
                            }
                            ({ i16 r8_ = 59; ptr *l7_ = &x_symp; *l7_ = NEAR(*l7_, r8_); });
                            goto L_nextloc;
                        }
                    }
                    if ((i16)((i16)((i16)(l_c1) == (i16)(l_nul)) && (i16)((i16)(l_c2) == (i16)(l_nul)))) {
                        {
                            (x_cursym = x_symp);
                            goto L_found;
                        }
                    }
                    if ((i16)(({ i16 r10_ = 1; i16 *l9_ = &l_n; *l9_ = (i16)(*l9_ - r10_); }) != 0)) {
                        {
                            goto L_cmploc;
                        }
                    }
                    (x_cursym = x_symp);
                    goto L_found;
                }
            }
            (l_hash = (i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(x_symname, 0)))) + (i16)((*(i8 *)A(NEAR(x_symname, 1))))) + (i16)((*(i8 *)A(NEAR(x_symname, 3))))) + (i16)((*(i8 *)A(NEAR(x_symname, 5))))) + (i16)((*(i8 *)A(NEAR(x_symname, 7))))) + (i16)((*(i8 *)A(NEAR(x_symname, 9))))) & 63));
            (x_nblk = (*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_nblk);
            (l_count = 0);
            (x_blkidx = (-1));
            L_nextblk:;
            if ((i16)(l_count == 0)) {
                {
                    if ((i16)(x_blkidx == x_nblk)) {
                        {
                            goto L_notfound;
                        }
                    }
                    ({ i16 *v_ = &x_blkidx; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    (x_symp2 = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_blk), (x_blkidx) * 4))));
                    if ((i16)(x_blkidx == x_nblk)) {
                        {
                            (l_count = (*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_last);
                        }
                    }
                    else {
                        {
                            (l_count = 5);
                        }
                    }
                    goto L_nextsym;
                }
            }
            goto L_notfound;
            L_nextsym:;
            (l_s = x_symname);
            (l_t = AD((*(struct S_sym *)A(x_symp2)).m_name));
            (l_n = 32);
            L_cmpsym:;
            if (({ i8 a13_ = ({ i8 r11_ = (*(i8 *)A(({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); l_c1 = r11_; }); i8 b14_ = ({ i8 r12_ = (*(i8 *)A(({ ptr *v_ = &l_t; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); l_c2 = r12_; }); (i16)((i16)(a13_) != (i16)(b14_)); })) {
                {
                    ({ ptr *v_ = &x_symp2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 59); o_; });
                    if ((i16)(({ i16 r16_ = 1; i16 *l15_ = &l_count; *l15_ = (i16)(*l15_ - r16_); }) == 0)) {
                        {
                            goto L_nextblk;
                        }
                    }
                    goto L_nextsym;
                }
            }
            if ((i16)((i16)((i16)(l_c1) == (i16)(l_nul)) && (i16)((i16)(l_c2) == (i16)(l_nul)))) {
                {
                    goto L_match;
                }
            }
            if ((i16)(({ i16 r18_ = 1; i16 *l17_ = &l_n; *l17_ = (i16)(*l17_ - r18_); }) == 0)) {
                {
                    goto L_match;
                }
            }
            goto L_cmpsym;
            L_match:;
            (x_cursym = x_symp2);
            L_found:;
            (x_symfound = 1);
            if ((i16)((i16)(x_keepf30) == 0)) {
                {
                    ({ i16 r20_ = 247; i8 *l19_ = &(*(struct S_sym *)A(x_cursym)).m_f30; *l19_ = (i8)((i16)((i16)(*l19_) & r20_)); });
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) != 0) && (i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f2d) & 2))) {
                {
                    x_errext();
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 0) && (i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f2d) & 2))) {
                {
                    ((*(i8 *)A(NEAR(AD(x_isext), x_opnum))) = 1);
                    ((*(i8 *)A(NEAR(AD(x_extlo), x_opnum))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_val), 0))));
                    ((*(i8 *)A(NEAR(AD(x_exthi), x_opnum))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_val), 1))));
                }
            }
            if ((i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f32) & 4)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_symb32), x_opnum))) = 1);
                }
            }
            if ((i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f2d) & 3)) {
                {
                    (x_itemp = (u16)((*(struct S_sym *)A(x_cursym)).m_sect));
                    ((*(i16 *)A(NEAR(AD(x_opsect), (x_opnum) * 2))) = (i16)((u16)(x_itemp & 255)));
                }
            }
            (x_itemp = (u16)((i16)(SHL_i16((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_line), 1))), (u16)(8)) | (i16)((i16)((*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_line), 0)))) & 255))));
            if ((i16)(x_itemp > x_lineno)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_undefd), x_opnum))) = 1);
                }
            }
            if ((i16)((i16)((l_c1 = (*(struct S_sym *)A(x_cursym)).m_f2e)) & 1)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_symbit1), x_opnum))) = 1);
                }
            }
            else {
                if ((i16)((i16)(l_c1) & 8)) {
                    {
                        ((*(i8 *)A(NEAR(AD(x_symbit8), x_opnum))) = 1);
                    }
                }
                else {
                    if ((i16)((i16)(l_c1) & 2)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_undef1), x_opnum))) = 1);
                        }
                    }
                    else {
                        if ((i16)((i16)(l_c1) & 4)) {
                            {
                                ((*(i8 *)A(NEAR(AD(x_undef2), x_opnum))) = 1);
                            }
                        }
                        else {
                            if ((i16)((i16)(l_c1) & 16)) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_symb10), x_opnum))) = 1);
                                }
                            }
                            else {
                                if ((i16)((i16)(l_c1) & 32)) {
                                    {
                                        ((*(i8 *)A(NEAR(AD(x_symb20), x_opnum))) = 1);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)((i16)(x_opt15d5) | (i16)(x_opt15d6)) | (i16)(x_opt15d7)) | (i16)(x_opt15e2)) | (i16)(x_opt15e3)) | (i16)(x_opt15d8))) {
                {
                    if ((i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f2d) & 32)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_symb2d), x_opnum))) = 1);
                        }
                    }
                    if ((i16)((i16)((l_c1 = (*(struct S_sym *)A(x_cursym)).m_f2f)) & 128)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_symtype), x_opnum))) = 5);
                        }
                    }
                    else {
                        if ((i16)((i16)(l_c1) & 64)) {
                            {
                                ((*(i8 *)A(NEAR(AD(x_symtype), x_opnum))) = 0);
                            }
                        }
                    }
                    if ((i16)((i16)(l_c1) & 1)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_symkind), x_opnum))) = 1);
                        }
                    }
                    else {
                        if ((i16)((i16)(l_c1) & 2)) {
                            {
                                ((*(i8 *)A(NEAR(AD(x_symkind), x_opnum))) = 2);
                            }
                        }
                        else {
                            if ((i16)((i16)(l_c1) & 4)) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_symkind), x_opnum))) = 3);
                                }
                            }
                            else {
                                if ((i16)((i16)(l_c1) & 32)) {
                                    {
                                        ((*(i8 *)A(NEAR(AD(x_symkind), x_opnum))) = 9);
                                    }
                                }
                                else {
                                    if ((i16)((i16)((l_c1 = (*(struct S_sym *)A(x_cursym)).m_f31)) & 2)) {
                                        {
                                            ((*(i8 *)A(NEAR(AD(x_symkind), x_opnum))) = 4);
                                        }
                                    }
                                    else {
                                        if ((i16)((i16)(l_c1) & 4)) {
                                            {
                                                ((*(i8 *)A(NEAR(AD(x_symkind), x_opnum))) = 5);
                                            }
                                        }
                                        else {
                                            if ((i16)((i16)(l_c1) & 8)) {
                                                {
                                                    ((*(i8 *)A(NEAR(AD(x_symkind), x_opnum))) = 6);
                                                }
                                            }
                                            else {
                                                if ((i16)((i16)(l_c1) & 16)) {
                                                    {
                                                        ((*(i8 *)A(NEAR(AD(x_symkind), x_opnum))) = 7);
                                                    }
                                                }
                                                else {
                                                    if ((i16)((i16)(l_c1) & 32)) {
                                                        {
                                                            ((*(i8 *)A(NEAR(AD(x_symkind), x_opnum))) = 8);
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
            }
            if ((i16)((i16)((i16)(x_opt15e3) != 0) && (i16)((i16)((*(struct S_sym *)A(x_cursym)).m_f31) & 254))) {
                {
                    ((*(i8 *)A(NEAR(AD(x_symb31), x_opnum))) = 1);
                }
            }
            if ((i16)((i16)((i16)((i16)(x_pass) == 2) && (i16)((i16)(x_xrefon) == 1)) && (i16)((i16)(x_xrefoff) == 0))) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_xrefptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_id), 0))));
                    ((*(i8 *)A(({ ptr *v_ = &x_xrefptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sym *)A(x_cursym)).m_id), 1))));
                    ((*(i8 *)A(({ ptr *v_ = &x_xrefptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((u16)(x_lineno & 255)));
                    ((*(i8 *)A(({ ptr *v_ = &x_xrefptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((u16)(SHR_u16(x_lineno, (u16)(8)) & 255)));
                    if ((i16)(({ i16 r22_ = 1; i16 *l21_ = &x_xrefleft; *l21_ = (i16)(*l21_ - r22_); }) == 0)) {
                        {
                            ((*(i8 *)A(NEAR(x_xrefptr, 3))) = (-1));
                            ({ ptr r23_ = x_alloc((x_g_long = 4126)); x_xrefptr = r23_; });
                            if ((i16)(x_memerr == 1)) {
                                {
                                    goto L_out;
                                }
                            }
                            (x_g_long = (i32)(x_xrefptr));
                            ((*(i32 *)A(x_xreflast)) = x_g_long);
                            ((*(ptr *)A(x_xrefptr)) = 0);
                            (x_xreflast = x_xrefptr);
                            ({ i16 r25_ = 8; ptr *l24_ = &x_xrefptr; *l24_ = NEAR(*l24_, r25_); });
                            (x_xrefleft = 1024);
                        }
                    }
                }
            }
            goto L_out;
            L_notfound:;
            ((*(i8 *)A(NEAR(AD(x_undefd), x_opnum))) = 1);
        }
    }
    L_out:;
    return x_symfound;
    return 0;
}

i16 x_unib(void)
{
    ({ i16 r26_ = x_expr(); x_exprret = r26_; });
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            ({ i16 r28_ = 15; i8 *l27_ = &(*(i8 *)A(NEAR(AD(x_value), 0))); *l27_ = (i8)((i16)((i16)(*l27_) & r28_)); });
            for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                }
            }
        }
    }
    else {
        {
            (x_itemp = (u16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 240)));
            for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r30_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l29_ = &x_itemp; *l29_ = (u16)(*l29_ | (u16)(r30_)); });
                }
            }
            if ((u16)(x_itemp & 15)) {
                {
                    x_errbig();
                }
            }
        }
    }
    return x_exprret;
    return 0;
}

i16 x_immnib(void)
{
    (x_signok = 1);
    ({ i16 r31_ = x_exprnib(); x_exprret = r31_; });
    return 0;
}

i16 x_exprnib(void)
{
    ({ i16 r32_ = x_expr(); x_exprret = r32_; });
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 8))) {
                {
                    ({ i16 r34_ = 15; i8 *l33_ = &(*(i8 *)A(NEAR(AD(x_value), 0))); *l33_ = (i8)((i16)((i16)(*l33_) & r34_)); });
                    for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                        }
                    }
                }
            }
            else {
                {
                    ({ i16 r36_ = 240; i8 *l35_ = &(*(i8 *)A(NEAR(AD(x_value), 0))); *l35_ = (i8)((i16)((i16)(*l35_) | r36_)); });
                    for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (-1));
                        }
                    }
                }
            }
        }
    }
    else {
        if ((i16)((i16)(x_signchk) == 1)) {
            {
                (x_itemp = (u16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 240) | 15)));
                for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ({ i8 r38_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l37_ = &x_itemp; *l37_ = (u16)(*l37_ & (u16)(r38_)); });
                    }
                }
                if ((i16)((u16)(x_itemp & 255) != 255)) {
                    {
                        x_errbig();
                    }
                }
                if ((i16)((i16)(x_flag328f) == 1)) {
                    {
                        goto L_done;
                    }
                }
                else {
                    if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 8))) {
                        {
                            x_errbig();
                        }
                    }
                }
            }
        }
        else {
            {
                (x_itemp = (u16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 240)));
                for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ({ i8 r40_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l39_ = &x_itemp; *l39_ = (u16)(*l39_ | (u16)(r40_)); });
                    }
                }
                if ((u16)(x_itemp & 15)) {
                    {
                        x_errbig();
                    }
                }
                if ((i16)((i16)(x_signok) == 0)) {
                    {
                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 8)) {
                            {
                                x_errbig();
                            }
                        }
                    }
                }
                else {
                    {
                        (x_signok = 0);
                    }
                }
            }
        }
    }
    L_done:;
    return x_exprret;
    return 0;
}

i16 x_ubyte(void)
{
    ({ i16 r41_ = x_expr(); x_exprret = r41_; });
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                }
            }
        }
    }
    else {
        {
            (x_itemp = 0);
            for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r43_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l42_ = &x_itemp; *l42_ = (u16)(*l42_ | (u16)(r43_)); });
                }
            }
            if ((u16)(x_itemp & 255)) {
                {
                    x_errbig();
                }
            }
        }
    }
    return x_exprret;
    return 0;
}

i16 x_immbyte(void)
{
    (x_signok = 1);
    ({ i16 r44_ = x_exprbyte(); x_exprret = r44_; });
    return 0;
}

i16 x_exprbyte(void)
{
    ({ i16 r45_ = x_expr(); x_exprret = r45_; });
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128))) {
                {
                    for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (-1));
                        }
                    }
                }
            }
        }
    }
    else {
        if ((i16)((i16)(x_signchk) == 1)) {
            {
                (x_itemp = 255);
                for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ({ i8 r47_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l46_ = &x_itemp; *l46_ = (u16)(*l46_ & (u16)(r47_)); });
                    }
                }
                if ((i16)((u16)(x_itemp & 255) != 255)) {
                    {
                        x_errbig();
                    }
                }
                if ((i16)((i16)(x_flag328f) == 1)) {
                    {
                        goto L_done;
                    }
                }
                else {
                    if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128))) {
                        {
                            x_errbig();
                        }
                    }
                }
            }
        }
        else {
            {
                (x_itemp = 0);
                for ((x_g_count = 1); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ({ i8 r49_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l48_ = &x_itemp; *l48_ = (u16)(*l48_ | (u16)(r49_)); });
                    }
                }
                if ((u16)(x_itemp & 255)) {
                    {
                        x_errbig();
                    }
                }
                if ((i16)((i16)(x_signok) == 0)) {
                    {
                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 0)))) & 128)) {
                            {
                                x_errbig();
                            }
                        }
                    }
                }
                else {
                    {
                        (x_signok = 0);
                    }
                }
            }
        }
    }
    L_done:;
    return x_exprret;
    return 0;
}

i16 x_uword(void)
{
    ({ i16 r50_ = x_expr(); x_exprret = r50_; });
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            for ((x_g_count = 2); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                }
            }
        }
    }
    else {
        {
            (x_itemp = 0);
            for ((x_g_count = 2); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r52_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l51_ = &x_itemp; *l51_ = (u16)(*l51_ | (u16)(r52_)); });
                }
            }
            if ((u16)(x_itemp & 255)) {
                {
                    x_errbig();
                }
            }
        }
    }
    return x_exprret;
    return 0;
}

i16 x_immword(void)
{
    (x_signok = 1);
    ({ i16 r53_ = x_exprword(); x_exprret = r53_; });
    return 0;
}

i16 x_exprword(void)
{
    ({ i16 r54_ = x_expr(); x_exprret = r54_; });
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128))) {
                {
                    for ((x_g_count = 2); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_count = 2); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (-1));
                        }
                    }
                }
            }
        }
    }
    else {
        if ((i16)((i16)(x_signchk) == 1)) {
            {
                (x_itemp = 255);
                for ((x_g_count = 2); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ({ i8 r56_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l55_ = &x_itemp; *l55_ = (u16)(*l55_ & (u16)(r56_)); });
                    }
                }
                if ((i16)((u16)(x_itemp & 255) != 255)) {
                    {
                        x_errbig();
                    }
                }
                if ((i16)((i16)(x_flag328f) == 1)) {
                    {
                        goto L_done;
                    }
                }
                else {
                    if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128))) {
                        {
                            x_errbig();
                        }
                    }
                }
            }
        }
        else {
            {
                (x_itemp = 0);
                for ((x_g_count = 2); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ({ i8 r58_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l57_ = &x_itemp; *l57_ = (u16)(*l57_ | (u16)(r58_)); });
                    }
                }
                if ((u16)(x_itemp & 255)) {
                    {
                        x_errbig();
                    }
                }
                if ((i16)((i16)(x_signok) == 0)) {
                    {
                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 1)))) & 128)) {
                            {
                                x_errbig();
                            }
                        }
                    }
                }
                else {
                    {
                        (x_signok = 0);
                    }
                }
            }
        }
    }
    L_done:;
    return x_exprret;
    return 0;
}

i16 x_uaddr(void)
{
    ({ i16 r59_ = x_expr(); x_exprret = r59_; });
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            for ((x_g_count = 3); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                }
            }
        }
    }
    else {
        {
            (x_itemp = 0);
            for ((x_g_count = 3); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r61_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l60_ = &x_itemp; *l60_ = (u16)(*l60_ | (u16)(r61_)); });
                }
            }
            if ((u16)(x_itemp & 255)) {
                {
                    x_errbig();
                }
            }
        }
    }
    return x_exprret;
    return 0;
}

i16 x_immaddr(void)
{
    (x_signok = 1);
    ({ i16 r62_ = x_expraddr(); x_exprret = r62_; });
    return 0;
}

i16 x_expraddr(void)
{
    ({ i16 r63_ = x_expr(); x_exprret = r63_; });
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 2)))) & 128))) {
                {
                    for ((x_g_count = 3); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_count = 3); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (-1));
                        }
                    }
                }
            }
        }
    }
    else {
        if ((i16)((i16)(x_signchk) == 1)) {
            {
                (x_itemp = 255);
                for ((x_g_count = 3); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ({ i8 r65_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l64_ = &x_itemp; *l64_ = (u16)(*l64_ & (u16)(r65_)); });
                    }
                }
                if ((i16)((u16)(x_itemp & 255) != 255)) {
                    {
                        x_errbig();
                    }
                }
                if ((i16)((i16)(x_flag328f) == 1)) {
                    {
                        goto L_done;
                    }
                }
                else {
                    if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 2)))) & 128))) {
                        {
                            x_errbig();
                        }
                    }
                }
            }
        }
        else {
            {
                (x_itemp = 0);
                for ((x_g_count = 3); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ({ i8 r67_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l66_ = &x_itemp; *l66_ = (u16)(*l66_ | (u16)(r67_)); });
                    }
                }
                if ((u16)(x_itemp & 255)) {
                    {
                        x_errbig();
                    }
                }
                if ((i16)((i16)(x_signok) == 0)) {
                    {
                        if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 2)))) & 128)) {
                            {
                                x_errbig();
                            }
                        }
                    }
                }
                else {
                    {
                        (x_signok = 0);
                    }
                }
            }
        }
    }
    L_done:;
    return x_exprret;
    return 0;
}

i16 x_ulong(void)
{
    ({ i16 r68_ = x_expr(); x_exprret = r68_; });
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            for ((x_g_count = 4); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                }
            }
        }
    }
    else {
        {
            (x_itemp = 0);
            if ((i16)((i16)(x_chk32) != 0)) {
                {
                    for ((x_g_count = 4); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r70_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l69_ = &x_itemp; *l69_ = (u16)(*l69_ | (u16)(r70_)); });
                        }
                    }
                    if ((u16)(x_itemp & 255)) {
                        {
                            x_errbig();
                        }
                    }
                }
            }
        }
    }
    return x_exprret;
    return 0;
}

i16 x_immlong(void)
{
    (x_signok = 1);
    ({ i16 r71_ = x_exprlong(); x_exprret = r71_; });
    return 0;
}

i16 x_exprlong(void)
{
    ({ i16 r72_ = x_expr(); x_exprret = r72_; });
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_isext), x_opnum)))) == 1)) {
        {
            if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & 128))) {
                {
                    for ((x_g_count = 4); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_count = 4); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = (-1));
                        }
                    }
                }
            }
        }
    }
    else {
        if ((i16)((i16)(x_chk32) != 0)) {
            {
                if ((i16)((i16)(x_signchk) == 1)) {
                    {
                        (x_itemp = 255);
                        for ((x_g_count = 4); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ({ i8 r74_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l73_ = &x_itemp; *l73_ = (u16)(*l73_ & (u16)(r74_)); });
                            }
                        }
                        if ((i16)((u16)(x_itemp & 255) != 255)) {
                            {
                                x_errbig();
                            }
                        }
                        if ((i16)((i16)(x_flag328f) == 1)) {
                            {
                                goto L_done;
                            }
                        }
                        else {
                            if ((i16)!((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & 128))) {
                                {
                                    x_errbig();
                                }
                            }
                        }
                    }
                }
                else {
                    {
                        (x_itemp = 0);
                        for ((x_g_count = 4); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ({ i8 r76_ = (*(i8 *)A(NEAR(AD(x_value), x_g_count))); u16 *l75_ = &x_itemp; *l75_ = (u16)(*l75_ | (u16)(r76_)); });
                            }
                        }
                        if ((u16)(x_itemp & 255)) {
                            {
                                x_errbig();
                            }
                        }
                        if ((i16)((i16)(x_signok) == 0)) {
                            {
                                if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_value), 3)))) & 128)) {
                                    {
                                        x_errbig();
                                    }
                                }
                            }
                        }
                        else {
                            {
                                (x_signok = 0);
                            }
                        }
                    }
                }
            }
        }
    }
    L_done:;
    return x_exprret;
    return 0;
}

i16 x_exprval(void)
{
    ({ i16 r77_ = x_expr(); x_exprret = r77_; });
    return 0;
}

i16 x_exprval2(void)
{
    ({ i16 r78_ = x_expr(); x_exprret = r78_; });
    return 0;
}

i16 x_exprval3(void)
{
    ({ i16 r79_ = x_expr(); x_exprret = r79_; });
    return 0;
}

i16 x_getfloat(void)
{
    i8 l_c;
    ptr l_dst;
    ptr l_src;
    ptr l_p;
    ptr l_start;
    f32 l_f;
    ptr l_fp;
    f64 l_d;
    ptr l_dp;
    (l_start = x_lineptr);
    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
        }
    }
    if ((i16)((i16)(x_fpkind) == 7)) {
        {
            if ((i16)((i16)((i16)(x_hostvms) != 0) || (i16)((i16)(x_hostmbf2) != 0))) {
                {
                    x_sscanf(x_lineptr, AD(x_lffmt), (const u16[]){(u16)((u32)(AD(l_d))), (u16)((u32)(AD(l_d)) >> 16), 0, 0});
                    ({ ptr r80_ = (l_fp = AD(l_f)); l_dst = r80_; });
                    ({ ptr r81_ = (l_dp = AD(l_d)); l_src = r81_; });
                    for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r83_ = (*(i8 *)A(({ ptr *v_ = &l_src; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l82_ = &(*(i8 *)A(({ ptr *v_ = &l_dst; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l82_ = r83_; });
                        }
                    }
                    (l_p = l_fp);
                }
            }
            else {
                {
                    x_sscanf(x_lineptr, AD(t_values_2), (const u16[]){(u16)((u32)(AD(l_f))), (u16)((u32)(AD(l_f)) >> 16), 0, 0});
                    ({ ptr r84_ = (l_fp = AD(l_f)); l_p = r84_; });
                }
            }
            if ((i16)((i16)(x_hostbig) != 0)) {
                {
                    for ((x_g_count = 3); (i16)(x_g_count >= 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                        {
                            ({ i8 r85_ = (*(i8 *)A(({ ptr *v_ = &l_p; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (*(i8 *)A(NEAR(AD(x_value), x_g_count))) = r85_; });
                        }
                    }
                }
            }
            else {
                if ((i16)((i16)((i16)(x_hostle) != 0) || (i16)((i16)(x_hostdos) != 0))) {
                    {
                        for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ({ i8 r86_ = (*(i8 *)A(({ ptr *v_ = &l_p; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (*(i8 *)A(NEAR(AD(x_value), x_g_count))) = r86_; });
                            }
                        }
                    }
                }
                else {
                    if ((i16)((i16)((i16)(x_hostvms) != 0) || (i16)((i16)(x_hostmbf2) != 0))) {
                        {
                            (l_c = 0);
                            for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ({ i8 r88_ = (*(i8 *)A(NEAR(l_p, x_g_count))); i8 *l87_ = &l_c; *l87_ = (i8)((i16)((i16)(*l87_) | (i16)(r88_))); });
                                }
                            }
                            if ((i16)!(l_c)) {
                                {
                                    ({ i8 r91_ = ({ i8 r90_ = ({ i8 r89_ = ((*(i8 *)A(NEAR(AD(x_value), 0))) = 0); (*(i8 *)A(NEAR(AD(x_value), 1))) = r89_; }); (*(i8 *)A(NEAR(AD(x_value), 2))) = r90_; }); (*(i8 *)A(NEAR(AD(x_value), 3))) = r91_; });
                                }
                            }
                            else {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(l_p, 1)))));
                                    ({ i16 r93_ = 1; u16 *l92_ = &x_itemp; *l92_ = SHL_u16(*l92_, (u16)(r93_)); });
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(l_p, 0)))));
                                    ({ i16 r95_ = 7; u16 *l94_ = &x_itemp2; *l94_ = SHR_u16(*l94_, (u16)(r95_)); });
                                    ({ i16 r97_ = 1; u16 *l96_ = &x_itemp2; *l96_ = (u16)(*l96_ & 1); });
                                    ({ u16 r99_ = x_itemp2; u16 *l98_ = &x_itemp; *l98_ = (u16)(*l98_ | r99_); });
                                    ({ i16 r101_ = 129; u16 *l100_ = &x_itemp; *l100_ = (u16)(*l100_ - 129); });
                                    ({ i16 r103_ = 127; u16 *l102_ = &x_itemp; *l102_ = (u16)(*l102_ + 127); });
                                    ((*(i8 *)A(NEAR(AD(x_value), 3))) = (i8)((u16)((u16)((i16)((i16)((*(i8 *)A(NEAR(l_p, 1)))) & 128)) | (u16)(SHR_u16(x_itemp, (u16)(1)) & 127))));
                                    ((*(i8 *)A(NEAR(AD(x_value), 2))) = (i8)((u16)((u16)((i16)((i16)((*(i8 *)A(NEAR(l_p, 0)))) & 127)) | (u16)(SHL_u16(x_itemp, (u16)(7)) & 128))));
                                    ((*(i8 *)A(NEAR(AD(x_value), 1))) = (*(i8 *)A(NEAR(l_p, 3))));
                                    ((*(i8 *)A(NEAR(AD(x_value), 0))) = (*(i8 *)A(NEAR(l_p, 2))));
                                }
                            }
                        }
                    }
                    else {
                        {
                            x_unknowno();
                        }
                    }
                }
            }
            goto L_skip;
        }
    }
    x_sscanf(x_lineptr, AD(x_lffmt), (const u16[]){(u16)((u32)(AD(l_d))), (u16)((u32)(AD(l_d)) >> 16), 0, 0});
    x_fpnull(l_d);
    ({ ptr r104_ = (l_dp = AD(l_d)); l_p = r104_; });
    if ((i16)((i16)(x_hostbig) != 0)) {
        {
            for ((x_g_count = 7); (i16)(x_g_count >= 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                {
                    ({ i8 r105_ = (*(i8 *)A(({ ptr *v_ = &l_p; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (*(i8 *)A(NEAR(AD(x_value), x_g_count))) = r105_; });
                }
            }
        }
    }
    else {
        if ((i16)((i16)((i16)(x_hostle) != 0) || (i16)((i16)(x_hostdos) != 0))) {
            {
                for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ({ i8 r106_ = (*(i8 *)A(({ ptr *v_ = &l_p; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (*(i8 *)A(NEAR(AD(x_value), x_g_count))) = r106_; });
                    }
                }
            }
        }
        else {
            if ((i16)((i16)((i16)(x_hostvms) != 0) || (i16)((i16)(x_hostmbf2) != 0))) {
                {
                    (l_c = 0);
                    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r108_ = (*(i8 *)A(NEAR(l_p, x_g_count))); i8 *l107_ = &l_c; *l107_ = (i8)((i16)((i16)(*l107_) | (i16)(r108_))); });
                        }
                    }
                    if ((i16)!(l_c)) {
                        {
                            for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_value), x_g_count))) = 0);
                                }
                            }
                        }
                    }
                    else {
                        {
                            (x_itemp = (u16)((*(i8 *)A(NEAR(l_p, 1)))));
                            ({ i16 r110_ = 1; u16 *l109_ = &x_itemp; *l109_ = SHL_u16(*l109_, (u16)(r110_)); });
                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(l_p, 0)))));
                            ({ i16 r112_ = 7; u16 *l111_ = &x_itemp2; *l111_ = SHR_u16(*l111_, (u16)(r112_)); });
                            ({ i16 r114_ = 1; u16 *l113_ = &x_itemp2; *l113_ = (u16)(*l113_ & 1); });
                            ({ u16 r116_ = x_itemp2; u16 *l115_ = &x_itemp; *l115_ = (u16)(*l115_ | r116_); });
                            ({ i16 r118_ = 129; u16 *l117_ = &x_itemp; *l117_ = (u16)(*l117_ - 129); });
                            ({ i16 r120_ = 1023; u16 *l119_ = &x_itemp; *l119_ = (u16)(*l119_ + 1023); });
                            for ((x_g_count = 0); (i16)(x_g_count != 3); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 0)))));
                                    ({ i16 r122_ = 127; u16 *l121_ = &x_fbyte; *l121_ = (u16)(*l121_ & 127); });
                                    (x_fshift = SHR_u16(x_fbyte, (u16)(1)));
                                    (x_fcarry = (u16)(x_fbyte & 1));
                                    ((*(i8 *)A(NEAR(l_p, 0))) = (i8)(x_fshift));
                                    (x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 3)))));
                                    ({ i16 r124_ = 255; u16 *l123_ = &x_fbyte; *l123_ = (u16)(*l123_ & 255); });
                                    (x_fshift = (u16)(SHR_u16(x_fbyte, (u16)(1)) | SHL_u16(x_fcarry, (u16)(7))));
                                    (x_fcarry = (u16)(x_fbyte & 1));
                                    ((*(i8 *)A(NEAR(l_p, 3))) = (i8)(x_fshift));
                                    (x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 2)))));
                                    ({ i16 r126_ = 255; u16 *l125_ = &x_fbyte; *l125_ = (u16)(*l125_ & 255); });
                                    (x_fshift = (u16)(SHR_u16(x_fbyte, (u16)(1)) | SHL_u16(x_fcarry, (u16)(7))));
                                    (x_fcarry = (u16)(x_fbyte & 1));
                                    ((*(i8 *)A(NEAR(l_p, 2))) = (i8)(x_fshift));
                                    (x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 5)))));
                                    ({ i16 r128_ = 255; u16 *l127_ = &x_fbyte; *l127_ = (u16)(*l127_ & 255); });
                                    (x_fshift = (u16)(SHR_u16(x_fbyte, (u16)(1)) | SHL_u16(x_fcarry, (u16)(7))));
                                    (x_fcarry = (u16)(x_fbyte & 1));
                                    ((*(i8 *)A(NEAR(l_p, 5))) = (i8)(x_fshift));
                                    (x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 4)))));
                                    ({ i16 r130_ = 255; u16 *l129_ = &x_fbyte; *l129_ = (u16)(*l129_ & 255); });
                                    (x_fshift = (u16)(SHR_u16(x_fbyte, (u16)(1)) | SHL_u16(x_fcarry, (u16)(7))));
                                    (x_fcarry = (u16)(x_fbyte & 1));
                                    ((*(i8 *)A(NEAR(l_p, 4))) = (i8)(x_fshift));
                                    (x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 7)))));
                                    ({ i16 r132_ = 255; u16 *l131_ = &x_fbyte; *l131_ = (u16)(*l131_ & 255); });
                                    (x_fshift = (u16)(SHR_u16(x_fbyte, (u16)(1)) | SHL_u16(x_fcarry, (u16)(7))));
                                    (x_fcarry = (u16)(x_fbyte & 1));
                                    ((*(i8 *)A(NEAR(l_p, 7))) = (i8)(x_fshift));
                                    (x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 6)))));
                                    ({ i16 r134_ = 255; u16 *l133_ = &x_fbyte; *l133_ = (u16)(*l133_ & 255); });
                                    (x_fshift = (u16)(SHR_u16(x_fbyte, (u16)(1)) | SHL_u16(x_fcarry, (u16)(7))));
                                    (x_fcarry = (u16)(x_fbyte & 1));
                                    ((*(i8 *)A(NEAR(l_p, 6))) = (i8)(x_fshift));
                                }
                            }
                            ({ i8 r135_ = (i8)((u16)((x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 6))))) | x_fcarry)); (*(i8 *)A(NEAR(AD(x_value), 0))) = r135_; });
                            ({ i8 r136_ = (i8)((x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 7)))))); (*(i8 *)A(NEAR(AD(x_value), 1))) = r136_; });
                            ({ i8 r137_ = (i8)((x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 4)))))); (*(i8 *)A(NEAR(AD(x_value), 2))) = r137_; });
                            ({ i8 r138_ = (i8)((x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 5)))))); (*(i8 *)A(NEAR(AD(x_value), 3))) = r138_; });
                            ({ i8 r139_ = (i8)((x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 2)))))); (*(i8 *)A(NEAR(AD(x_value), 4))) = r139_; });
                            ({ i8 r140_ = (i8)((x_fbyte = (u16)((*(i8 *)A(NEAR(l_p, 3)))))); (*(i8 *)A(NEAR(AD(x_value), 5))) = r140_; });
                            ((*(i8 *)A(NEAR(AD(x_value), 7))) = (i8)((u16)((u16)((i16)((i16)((*(i8 *)A(NEAR(l_p, 1)))) & 128)) | (u16)(SHR_u16(x_itemp, (u16)(4)) & 127))));
                            ((*(i8 *)A(NEAR(AD(x_value), 6))) = (i8)((u16)((u16)((i16)((i16)((*(i8 *)A(NEAR(l_p, 0)))) & 15)) | (u16)(SHL_u16(x_itemp, (u16)(4)) & 240))));
                        }
                    }
                }
            }
            else {
                {
                    x_unknowno();
                }
            }
        }
    }
    L_skip:;
    (l_c = (*(i8 *)A(x_lineptr)));
    while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(l_c) != 32) && (i16)((i16)(l_c) != 9)) && (i16)((i16)(l_c) != 44)) && (i16)((i16)(l_c) != 10)) && (i16)((i16)(l_c) != 42)) && (i16)((i16)(l_c) != 59))) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            (l_c = (*(i8 *)A(x_lineptr)));
        }
    }
    return 0;
}

i16 x_fpnull(f64 l_d)
{
    return 0;
}

i16 x_unknowno(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_values_3));
        }
    }
    return 0;
}

void setup_values(void)
{
    memcpy(&x_lffmt, &first_lffmt, sizeof first_lffmt);
}
