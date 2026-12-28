// Made by port/translate.py from src/m68k/macro.c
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
extern i8 x_macdef;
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
extern i8 x_macexp;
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
DATA i8 t_macro_1[] = {37, 108, 100, 0};
DATA i8 t_macro_2[] = {37, 48, 52, 100, 0};
DATA i8 t_macro_3[] = {32, 32, 32, 32, 32, 32, 32, 32, 42, 42, 42, 42, 42, 32, 85, 78, 69, 88, 80, 69, 67, 84, 69, 68, 32, 69, 78, 68, 32, 79, 70, 32, 77, 65, 67, 82, 79, 32, 68, 69, 84, 69, 67, 84, 69, 68, 32, 42, 42, 42, 42, 42, 10, 0};
DATA i8 t_macro_4[] = {77, 73, 83, 83, 73, 78, 71, 32, 82, 73, 71, 72, 84, 32, 65, 78, 71, 76, 69, 32, 66, 82, 65, 67, 75, 69, 84, 0};
DATA i8 t_macro_5[] = {39, 69, 78, 68, 77, 39, 32, 79, 82, 32, 39, 77, 65, 67, 69, 78, 68, 39, 32, 79, 85, 84, 83, 73, 68, 69, 32, 79, 70, 32, 65, 32, 77, 65, 67, 82, 79, 0};
extern i8 x_hashsep;

i16 x_macstart(void)
{
    (x_macdef = 1);
    if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_label), 0)))) == 0)) {
        {
            x_errname();
        }
    }
    if ((i16)((i16)(x_pass) == 2)) {
        {
            while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            goto L_done;
        }
    }
    ({ i16 r1_ = (i16)(x_letter((i8)((i16)((*(i8 *)A(NEAR(AD(x_label), 0))))))); x_g_count = r1_; });
    if ((i16)((i16)(x_g_count >= 65) && (i16)(x_g_count <= 90))) {
        {
            ({ i16 r3_ = 65; i16 *l2_ = &x_g_count; *l2_ = (i16)(*l2_ - r3_); });
        }
    }
    else {
        {
            (x_g_count = 26);
        }
    }
    (x_g_ptr2 = (*(ptr *)A(NEAR(AD(x_mactab), (x_g_count) * 4))));
    if ((i16)(x_g_ptr2 == 0)) {
        {
            ({ ptr r4_ = x_alloc((x_g_long = 625)); x_g_ptr2 = r4_; });
            if ((i16)(x_memerr == 1)) {
                {
                    (x_objerror = 1);
                    goto L_done;
                }
            }
            ((*(ptr *)A(NEAR(AD(x_mactab), (x_g_count) * 4))) = x_g_ptr2);
            ((*(i32 *)A(x_g_ptr2)) = 0);
            ({ i16 r6_ = 8; ptr *l5_ = &x_g_ptr2; *l5_ = NEAR(*l5_, r6_); });
        }
    }
    else {
        {
            while ((i16)(x_g_ptr2 != 0)) {
                {
                    (x_g_ptr = x_g_ptr2);
                    (x_g_long2 = (*(i32 *)A(x_g_ptr)));
                    (x_g_ptr2 = (ptr)(x_g_long2));
                }
            }
            (x_g_ptr2 = x_g_ptr);
            (x_g_index3 = 10);
            (x_symp = x_g_ptr2);
            ({ i16 r8_ = 8; ptr *l7_ = &x_g_ptr2; *l7_ = NEAR(*l7_, r8_); });
            while ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr2, 16)))) & 254) != 254) && (i16)(x_g_index3 != 0))) {
                {
                    ({ i16 r10_ = 56; ptr *l9_ = &x_g_ptr2; *l9_ = NEAR(*l9_, r10_); });
                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                }
            }
            if ((i16)(x_g_index3 == 0)) {
                {
                    ({ ptr r11_ = x_alloc((x_g_long = 625)); x_g_ptr2 = r11_; });
                    if ((i16)(x_memerr == 1)) {
                        {
                            (x_objerror = 1);
                            goto L_done;
                        }
                    }
                    (x_g_long2 = (i32)(x_g_ptr2));
                    ((*(i32 *)A(x_symp)) = x_g_long2);
                    ((*(i32 *)A(x_g_ptr2)) = 0);
                    ({ i16 r13_ = 8; ptr *l12_ = &x_g_ptr2; *l12_ = NEAR(*l12_, r13_); });
                }
            }
        }
    }
    (x_g_ptr3 = x_g_ptr2);
    (x_g_long2 = (i32)(x_textptr));
    ((*(i32 *)A(x_g_ptr2)) = x_g_long2);
    ({ i16 r15_ = 8; ptr *l14_ = &x_g_ptr2; *l14_ = NEAR(*l14_, r15_); });
    (x_g_long2 = (i32)(x_textblk));
    ((*(i32 *)A(x_g_ptr2)) = x_g_long2);
    ({ i16 r17_ = 8; ptr *l16_ = &x_g_ptr2; *l16_ = NEAR(*l16_, r17_); });
    for ((x_g_index = 0); (i16)(x_g_index != 32); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_label), x_g_index))));
        }
    }
    ({ i16 r19_ = 56; ptr *l18_ = &x_g_ptr3; *l18_ = NEAR(*l18_, r19_); });
    ((*(i8 *)A(NEAR(x_g_ptr3, 16))) = (-2));
    (x_parmptr = x_parmlist);
    (x_g_char = (*(i8 *)A(x_lineptr)));
    if ((i16)((i16)(x_g_char) == 10)) {
        {
            ((*(i8 *)A(x_parmptr)) = x_g_char);
            goto L_done;
        }
    }
    while ((i16)((i16)((i16)(x_g_char) != 10) && (i16)((i16)(x_g_char) != 59))) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_parmptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            (x_g_char = (*(i8 *)A(x_lineptr)));
        }
    }
    if ((i16)((i16)((i16)(x_g_char) == 59) && (i16)((i16)((*(i8 *)A(x_lineptr))) == 59))) {
        {
            while ((i16)((i16)(x_g_char) != 10)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_parmptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    (x_g_char = (*(i8 *)A(x_lineptr)));
                }
            }
        }
    }
    ((*(i8 *)A(x_parmptr)) = 10);
    L_done:;
    (x_noaddr = 1);
    return 0;
}

i16 x_macstore(void)
{
    (x_hashsep = 1);
    (x_g_ptr = x_lineptr);
    x_skipws();
    if ((i16)((i16)(x_g_ptr == x_lineptr) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 46))) {
        {
            while ((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 10) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 32)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 9)) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 58))) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 58)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    x_skipws();
                }
            }
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 46)) {
        {
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    if ((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 0)))) & 223) == 69) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) & 223) == 78)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 2)))) & 223) == 68)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 3)))) & 223) == 77))) {
        {
            (x_g_char = (*(i8 *)A(NEAR(x_lineptr, 4))));
            if ((i16)((i16)((i16)((i16)((i16)(x_g_char) == 32) || (i16)((i16)(x_g_char) == 9)) || (i16)((i16)(x_g_char) == 59)) || (i16)((i16)(x_g_char) == 10))) {
                {
                    (x_macdef = 0);
                }
            }
        }
    }
    else {
        if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 0)))) & 223) == 77) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) & 223) == 65)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 2)))) & 223) == 67)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 3)))) & 223) == 69)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 4)))) & 223) == 78)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 5)))) & 223) == 68))) {
            {
                (x_g_char = (*(i8 *)A(NEAR(x_lineptr, 6))));
                if ((i16)((i16)((i16)((i16)((i16)(x_g_char) == 32) || (i16)((i16)(x_g_char) == 9)) || (i16)((i16)(x_g_char) == 59)) || (i16)((i16)(x_g_char) == 10))) {
                    {
                        (x_macdef = 0);
                    }
                }
            }
        }
    }
    (x_lineptr = x_g_ptr);
    if ((i16)((i16)(x_pass) == 2)) {
        {
            while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            goto L_done;
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_parmlist))) == 10)) {
        {
            while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                {
                    x_macputc((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                    if ((i16)(x_macfull == 1)) {
                        {
                            (x_objerror = 1);
                            goto L_endline;
                        }
                    }
                }
            }
        }
    }
    else {
        {
            L_nextword:;
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) == 10)) {
                {
                    goto L_endline;
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 0)))) == 59) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) == 59))) {
                {
                    while ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                        {
                            x_macputc((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                            if ((i16)(x_macfull == 1)) {
                                {
                                    (x_objerror = 1);
                                    goto L_endline;
                                }
                            }
                        }
                    }
                    goto L_endline;
                }
            }
            (x_wordptr = x_wordbuf);
            while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) == 32) || (i16)((i16)((*(i8 *)A(x_lineptr))) == 9))) {
                {
                    x_macputc((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                    if ((i16)(x_macfull == 1)) {
                        {
                            (x_objerror = 1);
                            goto L_done;
                        }
                    }
                }
            }
            (x_wordbeg = x_lineptr);
            x_macword();
            while ((i16)(x_lineptr != x_wordbeg)) {
                {
                    ({ i8 r21_ = (*(i8 *)A(({ ptr *v_ = &x_wordbeg; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l20_ = &(*(i8 *)A(({ ptr *v_ = &x_wordptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l20_ = r21_; });
                }
            }
            ((*(i8 *)A(x_wordptr)) = 0);
            if ((i16)((i16)((*(i8 *)A(x_wordbuf))) != 0)) {
                {
                    (x_differs = 0);
                    (x_wordptr = x_wordbuf);
                    (x_parmptr = x_parmlist);
                    (x_parmnum = 0);
                    while ((i16)((i16)((*(i8 *)A(x_parmptr))) != 10)) {
                        {
                            if ((i16)((i16)((i16)((*(i8 *)A(x_wordptr))) != 0) && (i16)((i16)((*(i8 *)A(x_wordptr))) != (i16)((*(i8 *)A(x_parmptr)))))) {
                                {
                                    (x_differs = 1);
                                }
                            }
                            if ((i16)((i16)((i16)(x_differs == 0) && (i16)((i16)((*(i8 *)A(x_wordptr))) == 0)) && (i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(x_parmptr))) == 44) || (i16)((i16)((*(i8 *)A(x_parmptr))) == 10)) || (i16)((i16)((*(i8 *)A(x_parmptr))) == 59)) || (i16)((i16)((*(i8 *)A(x_parmptr))) == 32)) || (i16)((i16)((*(i8 *)A(x_parmptr))) == 9)))) {
                                {
                                    goto L_found;
                                }
                            }
                            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(x_differs == 0) && (i16)((i16)((*(i8 *)A(x_wordptr))) == 0)) && (i16)((i16)((*(i8 *)A(x_parmptr))) != 44)) && (i16)((i16)((*(i8 *)A(x_parmptr))) != 10)) && (i16)((i16)((*(i8 *)A(x_parmptr))) != 59)) && (i16)((i16)((*(i8 *)A(x_parmptr))) != 32)) && (i16)((i16)((*(i8 *)A(x_parmptr))) != 9))) {
                                {
                                    (x_differs = 1);
                                }
                            }
                            if ((i16)(x_differs == 0)) {
                                {
                                    ({ ptr *v_ = &x_wordptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ ptr *v_ = &x_parmptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                }
                            }
                            else {
                                {
                                    while ((i16)((i16)((i16)((i16)((*(i8 *)A(x_parmptr))) != 44) && (i16)((i16)((*(i8 *)A(x_parmptr))) != 10)) && (i16)((i16)((*(i8 *)A(x_parmptr))) != 59))) {
                                        {
                                            ({ ptr *v_ = &x_parmptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        }
                                    }
                                    if ((i16)((i16)((i16)((*(i8 *)A(x_parmptr))) == 10) || (i16)((i16)((*(i8 *)A(x_parmptr))) == 59))) {
                                        {
                                            goto L_copy;
                                        }
                                    }
                                    else {
                                        {
                                            ({ ptr *v_ = &x_parmptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                            while ((i16)((i16)((i16)((*(i8 *)A(x_parmptr))) == 32) || (i16)((i16)((*(i8 *)A(x_parmptr))) == 9))) {
                                                {
                                                    ({ ptr *v_ = &x_parmptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                }
                                            }
                                            ({ i16 *v_ = &x_parmnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                            (x_wordptr = x_wordbuf);
                                            (x_differs = 0);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if ((i16)((i16)((i16)((*(i8 *)A(x_parmptr))) == 10) && (i16)((i16)((*(i8 *)A(x_wordptr))) == 0))) {
                        {
                            goto L_found;
                        }
                    }
                    goto L_copy;
                    L_found:;
                    x_macputc((i8)((i16)((i16)(x_parmnum & 255) | 128)));
                    if ((i16)(x_macfull == 1)) {
                        {
                            (x_objerror = 1);
                            goto L_done;
                        }
                    }
                    goto L_next;
                }
            }
            L_copy:;
            (x_wordptr = x_wordbuf);
            while ((i16)((i16)((*(i8 *)A(x_wordptr))) != 0)) {
                {
                    x_macputc((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_wordptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                    if ((i16)(x_macfull == 1)) {
                        {
                            (x_objerror = 1);
                            goto L_done;
                        }
                    }
                }
            }
            L_next:;
            if ((i16)((i16)((*(i8 *)A(x_lineptr))) != 10)) {
                {
                    while ((i16)(x_wordnext != x_lineptr)) {
                        {
                            x_macputc((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                            if ((i16)(x_macfull == 1)) {
                                {
                                    (x_objerror = 1);
                                    goto L_done;
                                }
                            }
                        }
                    }
                }
            }
            goto L_nextword;
        }
    }
    L_endline:;
    (x_g_char = 10);
    x_macputc((i8)((i16)(x_g_char)));
    if ((i16)(x_macfull == 1)) {
        {
            (x_objerror = 1);
        }
    }
    if ((i16)((i16)(x_macdef) == 0)) {
        {
            (x_g_char = 127);
            x_macputc((i8)((i16)(x_g_char)));
            (x_g_char = 10);
            x_macputc((i8)((i16)(x_g_char)));
            if ((i16)(x_macfull == 1)) {
                {
                    (x_objerror = 1);
                }
            }
        }
    }
    L_done:;
    (x_noaddr = 1);
    return 0;
}

i16 x_maccall(void)
{
    i16 l_found;
    (x_nomore = 0);
    (l_found = 0);
    (x_g_count = (i16)((*(i8 *)A(NEAR(AD(x_value), 0)))));
    if ((i16)((i16)(x_g_count >= 65) && (i16)(x_g_count <= 90))) {
        {
            ({ i16 r23_ = 65; i16 *l22_ = &x_g_count; *l22_ = (i16)(*l22_ - r23_); });
        }
    }
    else {
        {
            (x_g_count = 26);
        }
    }
    (x_g_ptr = (*(ptr *)A(NEAR(AD(x_mactab), (x_g_count) * 4))));
    (x_nameblk = x_g_ptr);
    if ((i16)(x_g_ptr == 0)) {
        {
            goto L_done;
        }
    }
    ({ i16 r25_ = 8; ptr *l24_ = &x_g_ptr; *l24_ = NEAR(*l24_, r25_); });
    while ((i16)((i16)(l_found == 0) && (i16)(x_nomore == 0))) {
        {
            (x_symp = NEAR(x_g_ptr, 16));
            (x_g_ptr2 = AD(x_mnemonic));
            ({ i8 r26_ = (*(i8 *)A(({ ptr *v_ = &x_symp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r26_; });
            ({ i8 r27_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r27_; });
            while ((i16)((i16)((i16)(x_g_char) == (i16)(x_g_char2)) && (i16)((i16)(x_g_char) != 0))) {
                {
                    ({ i8 r28_ = (*(i8 *)A(({ ptr *v_ = &x_symp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r28_; });
                    ({ i8 r29_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r29_; });
                }
            }
            if ((i16)((i16)((i16)(x_g_char) == 0) && (i16)((i16)(x_g_char2) == 0))) {
                {
                    (l_found = 1);
                }
            }
            else {
                {
                    ({ i16 r31_ = 56; ptr *l30_ = &x_g_ptr; *l30_ = NEAR(*l30_, r31_); });
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 16)))) & 254) == 254)) {
                        {
                            (x_g_long = (*(i32 *)A(x_nameblk)));
                            (x_g_ptr = (ptr)(x_g_long));
                            if ((i16)(x_g_ptr == 0)) {
                                {
                                    (x_nomore = 1);
                                }
                            }
                            (x_nameblk = x_g_ptr);
                            ({ i16 r33_ = 8; ptr *l32_ = &x_g_ptr; *l32_ = NEAR(*l32_, r33_); });
                        }
                    }
                }
            }
        }
    }
    if ((i16)(l_found == 1)) {
        {
            (x_macargp = x_macframe);
            (x_g_long = (i32)(x_mactext));
            ((*(i32 *)A(x_macargp)) = x_g_long);
            ({ i16 r35_ = 8; ptr *l34_ = &x_macargp; *l34_ = NEAR(*l34_, r35_); });
            (x_g_long = (i32)(x_macblk));
            ((*(i32 *)A(x_macargp)) = x_g_long);
            ({ i16 r37_ = 8; ptr *l36_ = &x_macargp; *l36_ = NEAR(*l36_, r37_); });
            (x_g_long = (i32)(x_macprev));
            ((*(i32 *)A(x_macargp)) = x_g_long);
            ({ i16 r39_ = 8; ptr *l38_ = &x_macargp; *l38_ = NEAR(*l38_, r39_); });
            (x_g_long = (i32)(x_macsave1));
            ((*(i32 *)A(x_macargp)) = x_g_long);
            ({ i16 r41_ = 8; ptr *l40_ = &x_macargp; *l40_ = NEAR(*l40_, r41_); });
            (x_g_long = (i32)(x_macsave2));
            ((*(i32 *)A(x_macargp)) = x_g_long);
            ({ i16 r43_ = 15; ptr *l42_ = &x_macargp; *l42_ = NEAR(*l42_, r43_); });
            while ((i16)((i16)((*(i8 *)A(x_macargp))) != 10)) {
                {
                    ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            while ((i16)(x_macframe != x_macargp)) {
                {
                    x_macpush((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; }))))));
                }
            }
            x_macpush((i8)((i16)((*(i8 *)A(x_macargp)))));
            (x_macexp = 1);
            ({ i16 *v_ = &x_maccount; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_curmac = (u16)(x_maccount));
            (x_macargp = x_macframe);
            (x_g_long = (*(i32 *)A(x_g_ptr)));
            ((*(i32 *)A(x_macargp)) = x_g_long);
            ({ i16 r45_ = 8; ptr *l44_ = &x_macargp; *l44_ = NEAR(*l44_, r45_); });
            (x_mactext = (ptr)(x_g_long));
            ({ i16 r47_ = 8; ptr *l46_ = &x_g_ptr; *l46_ = NEAR(*l46_, r47_); });
            (x_g_long = (*(i32 *)A(x_g_ptr)));
            (x_macblk = (ptr)(x_g_long));
            ((*(i32 *)A(x_macargp)) = x_g_long);
            ({ i16 r49_ = 8; ptr *l48_ = &x_macargp; *l48_ = NEAR(*l48_, r49_); });
            ({ i16 r51_ = 8; ptr *l50_ = &x_macargp; *l50_ = NEAR(*l50_, r51_); });
            ({ i16 r53_ = 8; ptr *l52_ = &x_macargp; *l52_ = NEAR(*l52_, r53_); });
            ({ i16 r55_ = 8; ptr *l54_ = &x_macargp; *l54_ = NEAR(*l54_, r55_); });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_curmac));
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((u16)(SHR_u16(x_curmac, (u16)(8)) & 255)));
            (x_callif = x_iflevel);
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_callif));
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((u16)(SHR_u16(x_callif, (u16)(8)) & 255)));
            (x_callels = x_elslevel);
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_callels));
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)((u16)(SHR_u16(x_callels, (u16)(8)) & 255)));
            (x_callcond = x_condflag);
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_callcond);
            ({ i8 r56_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r56_; });
            while ((i16)((i16)((i16)(x_g_char) != 10) && (i16)((i16)(x_g_char) != 59))) {
                {
                    if ((i16)((i16)(x_g_char) == 39)) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                            ({ i8 r57_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r57_; });
                            while ((i16)((i16)((i16)(x_g_char) != 39) && (i16)((i16)(x_g_char) != 10))) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                                    ({ i8 r58_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r58_; });
                                }
                            }
                            if ((i16)((i16)(x_g_char) == 10)) {
                                {
                                    x_errsyn();
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                                    ({ i8 r59_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r59_; });
                                }
                            }
                        }
                    }
                    else {
                        if ((i16)((i16)(x_g_char) == 34)) {
                            {
                                ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                                ({ i8 r60_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r60_; });
                                while ((i16)((i16)((i16)(x_g_char) != 34) && (i16)((i16)(x_g_char) != 10))) {
                                    {
                                        ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                                        ({ i8 r61_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r61_; });
                                    }
                                }
                                if ((i16)((i16)(x_g_char) == 10)) {
                                    {
                                        x_errsyn();
                                    }
                                }
                                else {
                                    {
                                        ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                                        ({ i8 r62_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r62_; });
                                    }
                                }
                            }
                        }
                        else {
                            if ((i16)((i16)(x_g_char) == (i16)(x_delim1))) {
                                {
                                    while ((i16)((i16)((i16)(x_g_char) != (i16)(x_delim2)) && (i16)((i16)(x_g_char) != 10))) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                                            ({ i8 r63_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r63_; });
                                        }
                                    }
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                                    ({ i8 r64_ = (*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r64_; });
                                }
                            }
                        }
                    }
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
        }
    }
    L_done:;
    return l_found;
    return 0;
}

i16 x_macread(void)
{
    i8 l_ended;
    ptr l_start;
    (x_g_ptr = x_srcline);
    (x_g_char = 0);
    while ((i16)((i16)(x_g_char) != 10)) {
        {
            (l_ended = 0);
            ({ i8 r65_ = (*(i8 *)A(({ ptr *v_ = &x_mactext; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r65_; });
            if ((i16)((i16)((i16)(x_g_char) & 254) == 254)) {
                {
                    (x_macprev = x_macblk);
                    (x_g_long = (*(i32 *)A(x_macblk)));
                    (x_mactext = (ptr)(x_g_long));
                    (x_macblk = x_mactext);
                    ({ i16 r67_ = 8; ptr *l66_ = &x_mactext; *l66_ = NEAR(*l66_, r67_); });
                    ({ i8 r68_ = (*(i8 *)A(({ ptr *v_ = &x_mactext; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char = r68_; });
                }
            }
            if ((i16)((i16)((i16)(x_g_char) & 128) == 128)) {
                {
                    (x_g_count = (i16)((i16)(x_g_char) & 127));
                    (x_g_index = 0);
                    (x_macargp = NEAR(x_macframe, 47));
                    while ((i16)(x_g_index != x_g_count)) {
                        {
                            ({ i8 r69_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r69_; });
                            if ((i16)((i16)(x_g_char2) == 39)) {
                                {
                                    if ((i16)((i16)((*(i8 *)A(x_macargp))) != 39)) {
                                        {
                                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        }
                                    }
                                    ({ i8 r70_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r70_; });
                                    L_quote1:;
                                    while ((i16)((i16)((i16)(x_g_char2) != 39) && (i16)((i16)(x_g_char2) != 10))) {
                                        {
                                            ({ i8 r71_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r71_; });
                                        }
                                    }
                                    if ((i16)((i16)((i16)(x_g_char2) == 39) && (i16)((i16)((*(i8 *)A(x_macargp))) == 39))) {
                                        {
                                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                            ({ i8 r72_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r72_; });
                                            goto L_quote1;
                                        }
                                    }
                                    ({ i8 r73_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r73_; });
                                    while ((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char2) != 44) && (i16)((i16)(x_g_char2) != 10)) && (i16)((i16)(x_g_char2) != 59)) && (i16)((i16)(x_g_char2) != 32)) && (i16)((i16)(x_g_char2) != 9))) {
                                        {
                                            ({ i8 r74_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r74_; });
                                        }
                                    }
                                    if ((i16)((i16)(x_g_char2) == 10)) {
                                        {
                                            (l_ended = 1);
                                            if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1) == 0) && (i16)((i16)(x_fewparms) == 0))) {
                                                {
                                                    x_errparm();
                                                }
                                            }
                                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                            (x_g_char2 = (*(i8 *)A(x_macargp)));
                                        }
                                    }
                                }
                            }
                            else {
                                if ((i16)((i16)(x_g_char2) == 34)) {
                                    {
                                        if ((i16)((i16)((*(i8 *)A(x_macargp))) != 34)) {
                                            {
                                                ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                            }
                                        }
                                        ({ i8 r75_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r75_; });
                                        L_quote2:;
                                        while ((i16)((i16)((i16)(x_g_char2) != 34) && (i16)((i16)(x_g_char2) != 10))) {
                                            {
                                                ({ i8 r76_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r76_; });
                                            }
                                        }
                                        if ((i16)((i16)((i16)(x_g_char2) == 34) && (i16)((i16)((*(i8 *)A(x_macargp))) == 34))) {
                                            {
                                                ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                ({ i8 r77_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r77_; });
                                                goto L_quote2;
                                            }
                                        }
                                        ({ i8 r78_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r78_; });
                                        while ((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char2) != 44) && (i16)((i16)(x_g_char2) != 10)) && (i16)((i16)(x_g_char2) != 59)) && (i16)((i16)(x_g_char2) != 32)) && (i16)((i16)(x_g_char2) != 9))) {
                                            {
                                                ({ i8 r79_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r79_; });
                                            }
                                        }
                                        if ((i16)((i16)(x_g_char2) == 10)) {
                                            {
                                                (l_ended = 1);
                                                if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1) == 0) && (i16)((i16)(x_fewparms) == 0))) {
                                                    {
                                                        x_errparm();
                                                    }
                                                }
                                                ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                                (x_g_char2 = (*(i8 *)A(x_macargp)));
                                            }
                                        }
                                    }
                                }
                                else {
                                    {
                                        while ((i16)((i16)((i16)(x_g_char2) != 44) && (i16)((i16)(x_g_char2) != 10))) {
                                            {
                                                if ((i16)((i16)(x_g_char2) == (i16)(x_delim1))) {
                                                    {
                                                        ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                        while ((i16)((i16)((i16)(x_g_char2) != (i16)(x_delim2)) && (i16)((i16)(x_g_char2) != 10))) {
                                                            {
                                                                ({ i8 r80_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r80_; });
                                                            }
                                                        }
                                                        if ((i16)((i16)(x_g_char2) == 10)) {
                                                            {
                                                                x_errdelim();
                                                                ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                                            }
                                                        }
                                                    }
                                                }
                                                ({ i8 r81_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r81_; });
                                            }
                                        }
                                        if ((i16)((i16)(x_g_char2) == 10)) {
                                            {
                                                (l_ended = 1);
                                                if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1) == 0) && (i16)((i16)(x_fewparms) == 0))) {
                                                    {
                                                        x_errparm();
                                                    }
                                                }
                                                ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                                (x_g_char2 = (*(i8 *)A(x_macargp)));
                                            }
                                        }
                                        if ((i16)((i16)(x_g_char2) == 44)) {
                                            {
                                                ({ i8 r82_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r82_; });
                                                while ((i16)((i16)((i16)(x_g_char2) == 32) || (i16)((i16)(x_g_char2) == 9))) {
                                                    {
                                                        ({ i8 r83_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r83_; });
                                                    }
                                                }
                                                ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                            }
                                        }
                                    }
                                }
                            }
                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    (x_g_char2 = (*(i8 *)A(x_macargp)));
                    if ((i16)((i16)(x_g_char2) == 10)) {
                        {
                            (l_ended = 1);
                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                            if ((i16)((i16)((*(i8 *)A(x_macargp))) == 44)) {
                                {
                                    ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                }
                            }
                            else {
                                if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1) == 0) && (i16)((i16)(x_fewparms) == 0))) {
                                    {
                                        x_errparm();
                                    }
                                }
                            }
                            (x_g_char2 = (*(i8 *)A(x_macargp)));
                        }
                    }
                    if ((i16)((i16)(x_g_char2) == 39)) {
                        {
                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                            ({ i8 r84_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r84_; });
                            L_quote3:;
                            while ((i16)((i16)((i16)(x_g_char2) != 39) && (i16)((i16)(x_g_char2) != 10))) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                    ({ i8 r85_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r85_; });
                                }
                            }
                            if ((i16)((i16)((i16)(x_g_char2) == 39) && (i16)((i16)((*(i8 *)A(x_macargp))) == 39))) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                    ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ i8 r86_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r86_; });
                                    goto L_quote3;
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                            ({ i8 r87_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r87_; });
                            while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char2) != 44) && (i16)((i16)(x_g_char2) != 10)) && (i16)((i16)(x_g_char2) != 59)) && (i16)((i16)(x_g_char2) != 32)) && (i16)((i16)(x_g_char2) != 9)) && (i16)((i16)(x_g_char2) != 0))) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                    ({ i8 r88_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r88_; });
                                }
                            }
                        }
                    }
                    else {
                        if ((i16)((i16)(x_g_char2) == 34)) {
                            {
                                ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                ({ i8 r89_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r89_; });
                                L_quote4:;
                                while ((i16)((i16)((i16)(x_g_char2) != 34) && (i16)((i16)(x_g_char2) != 10))) {
                                    {
                                        ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                        ({ i8 r90_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r90_; });
                                    }
                                }
                                if ((i16)((i16)((i16)(x_g_char2) == 34) && (i16)((i16)((*(i8 *)A(x_macargp))) == 34))) {
                                    {
                                        ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                        ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                        ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        ({ i8 r91_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r91_; });
                                        goto L_quote4;
                                    }
                                }
                                ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                ({ i8 r92_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r92_; });
                                while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char2) != 44) && (i16)((i16)(x_g_char2) != 10)) && (i16)((i16)(x_g_char2) != 59)) && (i16)((i16)(x_g_char2) != 32)) && (i16)((i16)(x_g_char2) != 9)) && (i16)((i16)(x_g_char2) != 0))) {
                                    {
                                        ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                        ({ i8 r93_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r93_; });
                                    }
                                }
                            }
                        }
                        else {
                            if ((i16)((i16)(x_g_char2) == (i16)(x_delim1))) {
                                {
                                    ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    while ((i16)((i16)((i16)(x_g_char2) != (i16)(x_delim2)) && (i16)((i16)(x_g_char2) != 10))) {
                                        {
                                            ({ i8 r94_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r94_; });
                                            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                        }
                                    }
                                    if ((i16)((i16)(x_g_char2) == 10)) {
                                        {
                                            x_errdelim();
                                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                        }
                                    }
                                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                }
                            }
                            else {
                                if ((i16)((i16)(x_g_char2) == 44)) {
                                    {
                                        (x_g_char2 = (*(i8 *)A(x_macargp)));
                                        ((*(i8 *)A(x_g_ptr)) = x_g_char2);
                                    }
                                }
                                else {
                                    {
                                        while ((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char2) != 44) && (i16)((i16)(x_g_char2) != 10)) && (i16)((i16)(x_g_char2) != 59)) && (i16)((i16)(x_g_char2) != 32)) && (i16)((i16)(x_g_char2) != 9))) {
                                            {
                                                ({ i8 r95_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r95_; });
                                                ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char2);
                                            }
                                        }
                                        if (l_ended) {
                                            {
                                                while ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, -1)))) == 10) && (i16)((i16)(x_fewparms) == 1))) {
                                                    {
                                                        ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                                    }
                                                }
                                                if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, -1)))) != 32) && (i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, -1)))) != 9)) && (i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, -1)))) != 44))) {
                                                    {
                                                        ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                                    }
                                                }
                                            }
                                        }
                                        else {
                                            {
                                                ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            else {
                if ((i16)((i16)(x_g_char) != 124)) {
                    {
                        ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                    }
                }
                else {
                    if ((i16)((i16)((*(i8 *)A(x_mactext))) == 60)) {
                        {
                            ({ ptr *v_ = &x_mactext; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            (l_start = x_g_ptr);
                            while ((i16)((i16)((i16)((*(i8 *)A(x_mactext))) != 62) && (i16)((i16)((*(i8 *)A(x_mactext))) != 10))) {
                                {
                                    if ((i16)((i16)((*(i8 *)A(x_mactext))) & 128)) {
                                        {
                                            (x_g_index3 = (i16)((*(i8 *)A(x_mactext))));
                                            ({ i16 r97_ = 127; i16 *l96_ = &x_g_index3; *l96_ = (i16)(*l96_ & r97_); });
                                            (x_macargp = NEAR(x_macframe, 47));
                                            (x_g_index2 = 0);
                                            (x_g_char2 = (*(i8 *)A(x_macargp)));
                                            while ((i16)(x_g_index2 != x_g_index3)) {
                                                {
                                                    ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                    (x_g_char2 = (*(i8 *)A(x_macargp)));
                                                    while ((i16)((i16)((i16)(x_g_char2) != 44) && (i16)((i16)(x_g_char2) != 10))) {
                                                        {
                                                            if ((i16)((i16)(x_g_char2) == (i16)(x_delim1))) {
                                                                {
                                                                    ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                                    while ((i16)((i16)((i16)(x_g_char2) != (i16)(x_delim2)) && (i16)((i16)(x_g_char2) != 10))) {
                                                                        {
                                                                            ({ i8 r98_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r98_; });
                                                                        }
                                                                    }
                                                                    if ((i16)((i16)(x_g_char2) == 10)) {
                                                                        {
                                                                            x_errdelim();
                                                                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                            ({ i8 r99_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r99_; });
                                                        }
                                                    }
                                                    if ((i16)((i16)(x_g_char2) == 10)) {
                                                        {
                                                            (l_ended = 1);
                                                            if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_condstk), 0)))) & 1) == 0) && (i16)((i16)(x_fewparms) == 0))) {
                                                                {
                                                                    x_errparm();
                                                                }
                                                            }
                                                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                                            (x_g_char2 = (*(i8 *)A(x_macargp)));
                                                        }
                                                    }
                                                    if ((i16)((i16)(x_g_char2) == 44)) {
                                                        {
                                                            ({ i8 r100_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r100_; });
                                                            while ((i16)((i16)((i16)(x_g_char2) == 32) || (i16)((i16)(x_g_char2) == 9))) {
                                                                {
                                                                    ({ i8 r101_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); x_g_char2 = r101_; });
                                                                }
                                                            }
                                                            ({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                                                        }
                                                    }
                                                }
                                            }
                                            while ((i16)((i16)((i16)((i16)((i16)((i16)((i16)(x_g_char2) != 0) && (i16)((i16)(x_g_char2) != 44)) && (i16)((i16)(x_g_char2) != 10)) && (i16)((i16)(x_g_char2) != 59)) && (i16)((i16)(x_g_char2) != 32)) && (i16)((i16)(x_g_char2) != 9))) {
                                                {
                                                    ({ i8 r103_ = (*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l102_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l102_ = r103_; });
                                                    (x_g_char2 = (*(i8 *)A(x_macargp)));
                                                }
                                            }
                                            ({ ptr *v_ = &x_mactext; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                        }
                                    }
                                    else {
                                        {
                                            ({ i8 r105_ = (*(i8 *)A(({ ptr *v_ = &x_mactext; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l104_ = &(*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l104_ = r105_; });
                                        }
                                    }
                                }
                            }
                            ((*(i8 *)A(x_g_ptr)) = 10);
                            (x_lineptr = l_start);
                            (x_symok = 1);
                            x_exprval2();
                            (x_g_long = 0);
                            for ((x_g_count = 9); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_value), x_g_count)))));
                                    ({ i16 r107_ = 255; u16 *l106_ = &x_itemp; *l106_ = (u16)(*l106_ & 255); });
                                    ({ i16 r109_ = 8; i32 *l108_ = &x_g_long; *l108_ = SHL_i32(*l108_, (u16)(r109_)); });
                                    ({ u16 r111_ = x_itemp; i32 *l110_ = &x_g_long; *l110_ = (i32)(*l110_ | (i32)(r111_)); });
                                }
                            }
                            (x_g_ptr = l_start);
                            x_sprintf(x_g_ptr, AD(t_macro_1), (const u16[]){(u16)((u32)(x_g_long)), (u16)((u32)(x_g_long) >> 16), 0, 0});
                            while ((i16)((i16)((*(i8 *)A(x_g_ptr))) != 0)) {
                                {
                                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                }
                            }
                            if ((i16)((i16)((*(i8 *)A(x_mactext))) == 10)) {
                                {
                                    x_errangle();
                                    (x_g_char = 10);
                                }
                            }
                            else {
                                {
                                    ({ ptr *v_ = &x_mactext; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    (x_g_char = 0);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    ((*(i8 *)A(x_g_ptr)) = 10);
    ((*(i8 *)A(NEAR(x_g_ptr, 1))) = 0);
    (x_lineend = x_g_ptr);
    (x_lineptr = x_srcline);
    (x_hashsep = 0);
    while ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 10) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 59))) {
        {
            x_macword();
            if ((i16)((i16)((i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -1)))) == 35) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -2)))) != 32)) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -2)))) != 9)) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -2)))) != 44)) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -2)))) != 34)) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -2)))) != 35)) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, -2)))) != 39))) {
                {
                    (x_g_count = (i16)((i16)(((i32)LOW(x_lineend) - (i32)LOW(x_lineptr)) / 1) + 1));
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                    (x_g_ptr2 = x_lineend);
                    while ((i16)(x_g_count != 0)) {
                        {
                            ((*(i8 *)A(NEAR(x_g_ptr2, 3))) = (*(i8 *)A(x_g_ptr2)));
                            ({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                        }
                    }
                    ({ i16 r113_ = 4; ptr *l112_ = &x_lineend; *l112_ = NEAR(*l112_, r113_); });
                    x_sprintf(AD(x_value), AD(t_macro_2), (const u16[]){(u16)((u32)(x_curmac)), 0, 0});
                    (x_g_ptr2 = AD(x_value));
                    while ((i16)((i16)((*(i8 *)A(x_g_ptr2))) != 0)) {
                        {
                            ({ ptr *v_ = &x_g_ptr2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_g_ptr2, -4))));
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_g_ptr2, -3))));
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_g_ptr2, -2))));
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_g_ptr2, -1))));
                }
            }
            else {
                if ((i16)((i16)((i16)((*(i8 *)A(x_lineptr))) != 10) && (i16)((i16)((*(i8 *)A(x_lineptr))) != 59))) {
                    {
                        ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    }
                }
            }
        }
    }
    (x_hashsep = 1);
    if ((i16)((i16)(x_lstmac) == 0)) {
        {
            (x_nolist = 1);
        }
    }
    if ((i16)((i16)((*(i8 *)A(x_srcline))) == 127)) {
        {
            x_printf(AD(t_macro_3), (const u16[]){0, 0});
            (x_objerror = 1);
        }
    }
    return 0;
}

i16 x_macend(void)
{
    if ((i16)((i16)(x_macexp) == 0)) {
        {
            x_errendm();
        }
    }
    else {
        {
            (x_macargp = x_macframe);
            for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r114_ = x_macpop(); x_g_char = r114_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r115_ = x_macpop(); x_g_char = r115_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r116_ = x_macpop(); x_g_char = r116_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r117_ = x_macpop(); x_g_char = r117_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r118_ = x_macpop(); x_g_char = r118_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                }
            }
            ({ u16 r119_ = (u16)(x_macpop()); x_itemp = r119_; });
            ({ i16 r121_ = 255; u16 *l120_ = &x_itemp; *l120_ = (u16)(*l120_ & 255); });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp));
            ({ u16 r122_ = (u16)(x_macpop()); x_itemp2 = r122_; });
            ({ i16 r124_ = 255; u16 *l123_ = &x_itemp2; *l123_ = (u16)(*l123_ & 255); });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp2));
            (x_curmac = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ u16 r125_ = (u16)(x_macpop()); x_itemp = r125_; });
            ({ i16 r127_ = 255; u16 *l126_ = &x_itemp; *l126_ = (u16)(*l126_ & 255); });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp));
            ({ u16 r128_ = (u16)(x_macpop()); x_itemp2 = r128_; });
            ({ i16 r130_ = 255; u16 *l129_ = &x_itemp2; *l129_ = (u16)(*l129_ & 255); });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp2));
            (x_callif = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ u16 r131_ = (u16)(x_macpop()); x_itemp = r131_; });
            ({ i16 r133_ = 255; u16 *l132_ = &x_itemp; *l132_ = (u16)(*l132_ & 255); });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp));
            ({ u16 r134_ = (u16)(x_macpop()); x_itemp2 = r134_; });
            ({ i16 r136_ = 255; u16 *l135_ = &x_itemp2; *l135_ = (u16)(*l135_ & 255); });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp2));
            (x_callels = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ i8 r137_ = x_macpop(); x_callcond = r137_; });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_callcond);
            (x_g_char = 0);
            while ((i16)((i16)(x_g_char) != 10)) {
                {
                    ({ i8 r138_ = x_macpop(); x_g_char = r138_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                }
            }
            (x_g_ptr = x_macframe);
            (x_g_long = (*(i32 *)A(x_g_ptr)));
            (x_mactext = (ptr)(x_g_long));
            ({ i16 r140_ = 8; ptr *l139_ = &x_g_ptr; *l139_ = NEAR(*l139_, r140_); });
            (x_g_long = (*(i32 *)A(x_g_ptr)));
            (x_macblk = (ptr)(x_g_long));
            ({ i16 r142_ = 8; ptr *l141_ = &x_g_ptr; *l141_ = NEAR(*l141_, r142_); });
            (x_g_long = (*(i32 *)A(x_g_ptr)));
            (x_macprev = (ptr)(x_g_long));
            ({ i16 r144_ = 8; ptr *l143_ = &x_g_ptr; *l143_ = NEAR(*l143_, r144_); });
            (x_g_long = (*(i32 *)A(x_g_ptr)));
            (x_macsave1 = (ptr)(x_g_long));
            ({ i16 r146_ = 8; ptr *l145_ = &x_g_ptr; *l145_ = NEAR(*l145_, r146_); });
            (x_g_long = (*(i32 *)A(x_g_ptr)));
            (x_macsave2 = (ptr)(x_g_long));
            if ((i16)(x_mactext == 0)) {
                {
                    (x_macexp = 0);
                }
            }
            if ((i16)((i16)(x_lstmac) == 0)) {
                {
                    (x_nolist = 1);
                }
            }
            (x_macline = 1);
        }
    }
    return 0;
}

i16 x_macexit(void)
{
    while ((i16)(x_iflevel > x_callif)) {
        {
            x_condpop();
            ({ u16 *v_ = &x_iflevel; u16 o_ = (*v_); (*v_) = (u16)((*v_) - 1); o_; });
        }
    }
    (x_elslevel = x_callels);
    (x_condflag = x_callcond);
    (x_macargp = x_macframe);
    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r147_ = x_macpop(); x_g_char = r147_; });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r148_ = x_macpop(); x_g_char = r148_; });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r149_ = x_macpop(); x_g_char = r149_; });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r150_ = x_macpop(); x_g_char = r150_; });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 8); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r151_ = x_macpop(); x_g_char = r151_; });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
        }
    }
    ({ u16 r152_ = (u16)(x_macpop()); x_itemp = r152_; });
    ({ i16 r154_ = 255; u16 *l153_ = &x_itemp; *l153_ = (u16)(*l153_ & 255); });
    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp));
    ({ u16 r155_ = (u16)(x_macpop()); x_itemp2 = r155_; });
    ({ i16 r157_ = 255; u16 *l156_ = &x_itemp2; *l156_ = (u16)(*l156_ & 255); });
    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp2));
    (x_curmac = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
    ({ u16 r158_ = (u16)(x_macpop()); x_itemp = r158_; });
    ({ i16 r160_ = 255; u16 *l159_ = &x_itemp; *l159_ = (u16)(*l159_ & 255); });
    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp));
    ({ u16 r161_ = (u16)(x_macpop()); x_itemp2 = r161_; });
    ({ i16 r163_ = 255; u16 *l162_ = &x_itemp2; *l162_ = (u16)(*l162_ & 255); });
    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp2));
    (x_callif = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
    ({ u16 r164_ = (u16)(x_macpop()); x_itemp = r164_; });
    ({ i16 r166_ = 255; u16 *l165_ = &x_itemp; *l165_ = (u16)(*l165_ & 255); });
    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp));
    ({ u16 r167_ = (u16)(x_macpop()); x_itemp2 = r167_; });
    ({ i16 r169_ = 255; u16 *l168_ = &x_itemp2; *l168_ = (u16)(*l168_ & 255); });
    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (i8)(x_itemp2));
    (x_callels = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
    ({ i8 r170_ = x_macpop(); x_callcond = r170_; });
    ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_callcond);
    (x_condline = 1);
    (x_g_char = 0);
    while ((i16)((i16)(x_g_char) != 10)) {
        {
            ({ i8 r171_ = x_macpop(); x_g_char = r171_; });
            ((*(i8 *)A(({ ptr *v_ = &x_macargp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
        }
    }
    (x_g_ptr = x_macframe);
    (x_g_long = (*(i32 *)A(x_g_ptr)));
    (x_mactext = (ptr)(x_g_long));
    ({ i16 r173_ = 8; ptr *l172_ = &x_g_ptr; *l172_ = NEAR(*l172_, r173_); });
    (x_g_long = (*(i32 *)A(x_g_ptr)));
    (x_macblk = (ptr)(x_g_long));
    ({ i16 r175_ = 8; ptr *l174_ = &x_g_ptr; *l174_ = NEAR(*l174_, r175_); });
    (x_g_long = (*(i32 *)A(x_g_ptr)));
    (x_macprev = (ptr)(x_g_long));
    ({ i16 r177_ = 8; ptr *l176_ = &x_g_ptr; *l176_ = NEAR(*l176_, r177_); });
    (x_g_long = (*(i32 *)A(x_g_ptr)));
    (x_macsave1 = (ptr)(x_g_long));
    ({ i16 r179_ = 8; ptr *l178_ = &x_g_ptr; *l178_ = NEAR(*l178_, r179_); });
    (x_g_long = (*(i32 *)A(x_g_ptr)));
    (x_macsave2 = (ptr)(x_g_long));
    if ((i16)(x_mactext == 0)) {
        {
            (x_macexp = 0);
        }
    }
    if ((i16)((i16)(x_lstmac) == 0)) {
        {
            (x_nolist = 1);
        }
    }
    return 0;
}

i16 x_macputc(i8 l_c)
{
    if ((i16)(x_textptr == x_textend)) {
        {
            (x_g_ptr = x_textblk);
            (x_g_ptr2 = x_textend);
            (x_symp = x_textptr);
            ({ ptr r180_ = x_alloc((x_g_long = 8202)); x_textblk = r180_; });
            if ((i16)(x_memerr == 1)) {
                {
                    ({ i16 r181_ = (x_macfull = 1); x_objerror = r181_; });
                    goto L_done;
                }
            }
            (x_textptr = NEAR(x_textblk, 8));
            (x_textend = NEAR(x_textblk, 8192));
            (x_g_long2 = (i32)(x_textblk));
            ((*(i32 *)A(x_g_ptr)) = x_g_long2);
            ({ ptr *v_ = &x_symp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
            while ((i16)((i16)((*(i8 *)A(x_symp))) != 10)) {
                {
                    ({ ptr *v_ = &x_symp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                }
            }
            ({ ptr *v_ = &x_symp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
            (x_g_ptr3 = x_symp);
            while ((i16)(x_g_ptr2 != x_symp)) {
                {
                    ({ i8 r183_ = (*(i8 *)A(({ ptr *v_ = &x_symp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l182_ = &(*(i8 *)A(({ ptr *v_ = &x_textptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l182_ = r183_; });
                }
            }
            ((*(i8 *)A(x_g_ptr3)) = (-2));
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_textptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = l_c);
    L_done:;
    ;
    return 0;
}

i16 x_macword(void)
{
    ptr l_start;
    (x_wordend = 0);
    x_skipws();
    (x_linepos = x_lineptr);
    while ((i16)(x_wordend == 0)) {
        {
            (l_start = x_lineptr);
            (x_g_char3 = (*(i8 *)A(x_lineptr)));
            if ((i16)((i16)((i16)(x_g_char3) == 124) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) == 60))) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    (x_wordnext = NEAR(x_lineptr, 1));
                    break;
                }
            }
            if ((i16)((i16)(x_g_char3) == 62)) {
                {
                    (x_wordnext = NEAR(x_lineptr, 1));
                    break;
                }
            }
            if ((i16)((i16)((i16)(x_g_char3) == (i16)(x_delim1)) || (i16)((i16)(x_g_char3) == (i16)(x_delim2)))) {
                {
                    (x_wordnext = NEAR(x_lineptr, 1));
                    break;
                }
            }
            if ((i16)((i16)((i16)(x_g_char3) == 124) || (i16)((i16)(x_g_char3) == 58))) {
                {
                    (x_wordnext = NEAR(x_lineptr, 1));
                    break;
                }
            }
            if ((i16)((i16)(x_g_char3) == 64)) {
                {
                    (x_wordnext = NEAR(x_lineptr, 1));
                    break;
                }
            }
            if ((i16)((i16)((i16)(x_hashsep) != 0) && (i16)((i16)(x_g_char3) == 35))) {
                {
                    (x_wordnext = NEAR(x_lineptr, 1));
                    break;
                }
            }
            if ((i16)((i16)((i16)((i16)((i16)(x_g_char3) == 32) || (i16)((i16)(x_g_char3) == 9)) || (i16)((i16)(x_g_char3) == 44)) || (i16)((i16)(x_g_char3) == 59))) {
                {
                    ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    x_skipws();
                    (x_wordnext = x_lineptr);
                    break;
                }
            }
            if ((i16)((i16)(x_g_char3) == 10)) {
                {
                    (x_wordnext = x_lineptr);
                    break;
                }
            }
            ({ i16 r184_ = x_isoper(); x_wordend = r184_; });
            if ((i16)(x_wordend == 1)) {
                {
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 0)))) == 42) && (i16)((i16)((*(i8 *)A(NEAR(x_lineptr, 1)))) == 42))) {
                        {
                            (x_wordnext = NEAR(x_lineptr, 2));
                        }
                    }
                    else {
                        {
                            (x_wordnext = NEAR(x_lineptr, 1));
                        }
                    }
                }
            }
            else {
                {
                    (x_regstart = x_lineptr);
                    ({ i16 r185_ = x_iswordop(); x_wordend = r185_; });
                    if ((i16)(x_wordend == 0)) {
                        {
                            (x_lineptr = x_regstart);
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    else {
                        {
                            (x_wordnext = x_lineptr);
                            (x_lineptr = x_regstart);
                        }
                    }
                }
            }
        }
    }
    (x_lineptr = l_start);
    return 0;
}

i16 x_macpush(i8 l_c)
{
    if ((i16)(LOW(x_macsp) <= LOW(x_macspmin))) {
        {
            x_errstack();
            (x_objerror = 1);
        }
    }
    else {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_macsp; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; }))) = l_c);
        }
    }
    return 0;
}

i8 x_macpop(void)
{
    return (*(i8 *)A(({ ptr *v_ = &x_macsp; (*v_) = NEAR((*v_), 1); })));
    return 0;
}

i16 x_errangle(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_macro_4));
        }
    }
    return 0;
}

i16 x_errendm(void)
{
    if ((i16)((i16)(x_lineerr) == 0)) {
        {
            (x_lineerr = 1);
            (x_errmsg = AD(t_macro_5));
        }
    }
    return 0;
}

void setup_macro(void)
{
}
