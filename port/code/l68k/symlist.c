// Made by port/translate.py from src/l68k/symlist.c
// Changes belong in that file

#include "lattice.h"

struct S__iobuf {
    i16 m_id;
};
_Static_assert(sizeof(struct S__iobuf) == 2, "layout");
struct S_sym {
    i8 m_name[32];
    i8 m_rest[29];
};
_Static_assert(sizeof(struct S_sym) == 61, "layout");
struct S_bucket {
    ptr m_blk[35];
    ptr m_next;
    i16 m_nblk;
    i16 m_f92;
    i16 m_last;
    i16 m_f96;
};
_Static_assert(sizeof(struct S_bucket) == 152, "layout");
struct S_sect {
    i8 m_name[32];
    i8 m_val[10];
    i8 m_seg[2];
    i8 m_f2c[12];
    i8 m_size[10];
    i8 m_flags;
    i8 m_unused[3];
};
_Static_assert(sizeof(struct S_sect) == 70, "layout");

extern i16 x_argcnt;
extern ptr x_argvec;
extern ptr x_envvec;
extern i16 x_nblocks;
extern i32 x_exitcode;
extern i16 x_nerrors;
extern i16 x_wrerr;
extern i8 x_fromargs;
extern i8 x_fromfile;
extern ptr x_argp;
extern ptr x_cmdptr;
extern i8 x_quiet;
extern i8 x_g_byte;
extern i8 x_g_byte2;
extern i8 x_g_byte3;
extern i8 x_g_char;
extern ptr x_g_ptr;
extern ptr x_g_ptr2;
extern ptr x_text1;
extern ptr x_text2;
extern i16 x_differs;
extern i16 x_g_count;
extern i16 x_g_index;
extern i16 x_g_index2;
extern i16 x_g_count2;
extern i16 x_g_count3;
extern i16 x_g_index3;
extern i16 x_g_index4;
extern u16 x_itemp;
extern u16 x_itemp2;
extern u16 x_itemp3;
extern u16 x_itemp4;
extern u16 x_itemp5;
extern u16 x_carry;
extern i32 x_ltemp;
extern i32 x_ltemp2;
extern i8 x_lstflags;
extern i16 x_lstfd;
extern ptr x_linebuf;
extern ptr x_lineptr;
extern ptr x_lstbuf;
extern ptr x_lstptr;
extern ptr x_lstend;
extern ptr x_hashtab;
extern ptr x_symname;
extern ptr x_symp;
extern ptr x_cursym;
extern i16 x_symfound;
extern i16 x_nblk;
extern i16 x_blkidx;
extern i16 x_nfiles;
extern i16 x_filenum;
extern i16 x_lastfile;
extern ptr x_filename;
extern i32 x_extpos[];
extern i16 x_infd;
extern i16 x_inread;
extern i16 x_inlast;
extern i16 x_ineof;
extern i16 x_ineof2;
extern ptr x_inbuf;
extern ptr x_inend;
extern ptr x_inptr;
extern ptr x_sectlist[];
extern i16 x_sectcnt[];
extern ptr x_sectp;
extern i16 x_sectno;
extern i8 x_sectload[][10];
extern i8 x_sectaddr[][10];
extern i8 x_sectseg[][2];
extern i8 x_tempname[][57];
extern i8 x_secdone[];
extern i8 x_nextaddr[];
extern i8 x_nextseg[];
extern i8 x_loadaddr[];
extern i8 x_loadseg[];
extern i8 x_tmpext[];
extern i8 x_tmpchr[];
extern ptr x_extlist;
extern ptr x_extp;
extern i8 x_nosym[];
extern i8 x_isneg;
extern i8 x_dirpage;
extern i8 x_cmdline[];
extern i8 x_xname[];
extern i8 x_xmsgseg2[];
extern i8 x_xextfile[];
extern i8 x_xmsgfar[];
extern i8 x_xmsglo[];
extern i8 x_xmsghi[];
extern i8 x_libsdone;
extern ptr x_libname;
extern i16 x_libnum;
extern i16 x_nlibs;
extern i16 x_libfd;
extern i16 x_filelib[];
extern i16 x_filefd[];
extern i32 x_globpos[];
extern i32 x_codepos[];
extern i32 x_allpos[];
extern i32 x_sectpos;
extern ptr x_newsym;
extern i16 x_nglobs;
extern i16 x_nexts;
extern i16 x_hash;
extern ptr x_secttab;
extern i8 x_hasaddr[];
extern i8 x_sectf58[];
extern i8 x_sectf21[];
extern i8 x_sectflg[];
extern i8 x_startadr[][10];
extern i8 x_startseg[][2];
extern ptr x_newsect;
extern ptr x_codebuf;
extern i8 x_codelst[];
extern i16 x_codeoff;
extern ptr x_relsect;
extern u16 x_relno;
extern i16 x_recline;
extern i16 x_cursect;
extern ptr x_codesect;
extern i8 x_adjust[];
extern i8 x_fieldpc[];
extern i8 x_field[];
extern i16 x_borrow;
extern u16 x_instaddr;
extern u16 x_destaddr;
extern u16 x_reladdr;
extern u16 x_codeaddr;
extern i8 x_curseg[];
extern i16 x_addrlen;
extern i16 x_cputype;
extern i8 x_msgfar[];
extern i8 x_linfar[];
extern i16 x_curfd;
extern i16 x_cmdfd;
extern ptr x_cmdfp;
extern i8 x_cmdfile[];
extern i8 x_linkopts[];
extern i8 x_lstname[];
extern i8 x_dbgname[];
extern i8 x_outname[];
extern i16 x_outfd;
extern i16 x_extres;
extern i8 x_ext1;
extern i8 x_ext2;
extern i8 x_ext3;
extern i8 x_asking;
extern i8 x_hascolon;
extern i8 x_skipofs;
extern i8 x_gotfirst;
extern i16 x_g_count4;
extern i16 x_outfmt;
extern i8 x_optmic;
extern i8 x_optext;
extern i8 x_optzax;
extern i16 x_optabbr;
extern i16 x_optsym;
extern i16 x_optlist;
extern i8 x_recsize;
extern i8 x_fillchar;
extern i16 x_segdigs;
extern i16 x_adrdigs;
extern i16 x_segbytes;
extern i16 x_outsdigs;
extern i16 x_outadigs;
extern i16 x_outsbyte;
extern i16 x_outabyte;
extern ptr x_fmtname;
extern ptr x_codeend;
extern ptr x_outbuf;
extern ptr x_outend;
extern ptr x_outptr;
extern ptr x_hexbuf;
extern ptr x_hexptr;
extern i16 x_hexcnt;
extern i8 x_hexfull;
extern i8 x_hexaddr[];
extern i8 x_hexseg[];
extern i8 x_newaddr[];
extern i8 x_newseg[];
extern i16 x_outerr;
extern ptr x_recptr;
extern ptr x_recblk[];
extern i16 x_recleft;
extern i16 x_recnum;
extern i16 x_cursec;
extern i16 x_prevsec;
extern i16 x_secchg;
extern i16 x_secnew;
extern i16 x_secfirst;
extern i16 x_nstarted;
extern i16 x_hasentry;
extern i16 x_atend;
extern i8 x_isfirst;
extern i8 x_ishead;
extern i16 x_codedone;
extern i8 x_filemark[];
extern i8 x_lstreloc;
extern i16 x_relfd;
extern i8 x_relname[];
extern i16 x_cmpcol;
extern i16 x_isabove;
extern i16 x_isbelow;
extern i16 x_dbgfd;
extern ptr x_dbgbuf;
extern ptr x_dbgend;
extern ptr x_dbgptr;
extern i32 x_dbgpos;
extern i8 x_symb2d;
extern i8 x_symb2e;
extern i8 x_symb2f;
extern i8 x_symb30;
extern i8 x_symb31;
extern i8 x_symb32;
extern i16 x_srcread;
extern i8 x_nosymtab;
i16 x_nextsym(void);
i16 x_putdbg(i8);
i16 x_flushdbg(void);
i16 x_dbghex(i8);
i8 x_dbgtype(void);
i16 x_relextrn(void);
i16 x_ext0a(void);
i16 x_ext0b(void);
i16 x_ext01(void);
i16 x_ext02(void);
i16 x_ext0f(void);
i16 x_ext04(void);
i16 x_ext06(void);
i16 x_ext26(void);
i16 x_ext05(void);
i16 x_ext11(void);
i16 x_ext1c(void);
i16 x_ext08(void);
i16 x_ext09(void);
i16 x_ext0d(void);
i16 x_ext22(void);
i16 x_ext20(void);
i16 x_ext21(void);
i16 x_ext23(void);
i16 x_ext0c(void);
i16 x_ext27(void);
i16 x_asklibs(void);
i16 x_rdglobs(i16, i16);
i16 x_relsym(void);
i16 x_findmod(ptr);
i16 x_addmod(void);
i16 x_rdexts(i16);
i16 x_needmods(i16);
i16 x_rdsect(i16, i16);
i16 x_mksect(i16);
i16 x_main(i16, ptr, ptr);
i16 x_nullfn1(void);
i16 x_mapexe(void);
i16 x_maphex(void);
i16 x_mapxhex(void);
i16 x_putrec(i8);
i8 x_getrec(void);
i16 x_puthex(i8);
i16 x_outcode(i8);
i16 x_outflush(void);
i16 x_outclose(void);
i16 x_rdcode(void);
i16 x_rel06(void);
i16 x_rpcrel(void);
i16 x_rel07(void);
i16 x_rel23(void);
i16 x_rel05(void);
i16 x_rel1d(void);
i16 x_rel09(void);
i16 x_rlong(void);
i16 x_rel0e(void);
i16 x_rel0d(void);
i16 x_relocate(void);
i16 x_link(void);
i16 x_symlist(void);
i16 x_readline(ptr);
i16 x_upcase(ptr);
i8 x_letter(i8);
i16 x_skipws(ptr);
i16 x_lstline(ptr);
i16 x_lstout(ptr);
i16 x_lookup(ptr);
i8 x_readbyte(void);
i16 x_setaddrs(void);
i16 x_putfname(i16);
i8 x_hexchar(i8);
i8 x_hexval(i8);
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
DATA i8 t_symlist_1[] = {10, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 86, 97, 108, 117, 101, 32, 32, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 10, 10, 0};
DATA i8 t_symlist_2[] = {10, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 86, 97, 108, 117, 101, 10, 10, 0};
DATA i8 t_symlist_3[] = {10, 10, 10, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_symlist_4[] = {78, 111, 32, 39, 83, 89, 77, 66, 79, 76, 83, 39, 32, 68, 105, 114, 101, 99, 116, 105, 118, 101, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_symlist_5[] = {10, 69, 114, 114, 111, 114, 32, 79, 112, 101, 110, 105, 110, 103, 32, 70, 105, 108, 101, 32, 70, 111, 114, 32, 77, 105, 99, 114, 111, 116, 101, 107, 32, 70, 111, 114, 109, 97, 116, 10, 0};
DATA i8 t_symlist_6[] = {10, 69, 114, 114, 111, 114, 32, 79, 112, 101, 110, 105, 110, 103, 32, 70, 105, 108, 101, 32, 70, 111, 114, 32, 90, 97, 120, 32, 70, 111, 114, 109, 97, 116, 10, 0};
extern i8 x_msgglob[67];
static const i8 first_msgglob[67] = {10, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 86, 97, 108, 117, 101, 32, 32, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 10, 10, 0};
extern i8 x_msgsym[47];
static const i8 first_msgsym[47] = {10, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 86, 97, 108, 117, 101, 10, 10, 0};
extern i8 x_msgfile[15];
static const i8 first_msgfile[15] = {10, 10, 10, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_msgnosym[34];
static const i8 first_msgnosym[34] = {78, 111, 32, 39, 83, 89, 77, 66, 79, 76, 83, 39, 32, 68, 105, 114, 101, 99, 116, 105, 118, 101, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};

i16 x_symlist(void)
{
    i16 l_stop;
    i32 l_skip;
    if ((i16)((i16)((i16)((i16)(x_optmic) == 0) && (i16)((i16)(x_optext) == 0)) && (i16)((i16)(x_optzax) == 0))) {
        {
            ({ i16 r2_ = 254; i8 *l1_ = &x_lstflags; *l1_ = (i8)((i16)((i16)(*l1_) & r2_)); });
            if ((i16)(x_nerrors != 0)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 12);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                    x_lstline(x_linebuf);
                }
            }
            x_lstline(AD(x_msgglob));
            if ((i16)((i16)(x_optsym == 1) && (i16)(x_optabbr == 0))) {
                {
                    x_putdbg((-32));
                }
            }
            (x_symfound = 1);
            while ((i16)(x_symfound == 1)) {
                {
                    x_nextsym();
                    if ((i16)(x_symfound == 1)) {
                        {
                            (x_g_count = 0);
                            while ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_count)))) != 0) && (i16)(x_g_count != 32))) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_count))));
                                    if ((i16)(x_optsym == 1)) {
                                        {
                                            if ((i16)(x_optabbr == 1)) {
                                                {
                                                    if ((i16)(x_g_count <= 9)) {
                                                        {
                                                            x_putdbg((i8)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_count))))));
                                                        }
                                                    }
                                                }
                                            }
                                            else {
                                                {
                                                    x_putdbg((i8)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_count))))));
                                                }
                                            }
                                        }
                                    }
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            if ((i16)(x_optsym == 1)) {
                                {
                                    (x_g_index = x_g_count);
                                    while ((i16)(x_g_index != 32)) {
                                        {
                                            if ((i16)(x_optabbr == 1)) {
                                                {
                                                    if ((i16)(x_g_index < 10)) {
                                                        {
                                                            x_putdbg(0);
                                                        }
                                                    }
                                                }
                                            }
                                            else {
                                                {
                                                    x_putdbg(0);
                                                }
                                            }
                                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                }
                            }
                            while ((i16)((i16)(36 - (i16)(x_addrlen + x_segbytes)) >= x_g_count)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 1) != 0) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 48)))) & 16) == 0))) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 59)))));
                                    ({ i16 r4_ = 255; u16 *l3_ = &x_itemp; *l3_ = (u16)(*l3_ & 255); });
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 60)))));
                                    ({ i16 r6_ = 255; u16 *l5_ = &x_itemp2; *l5_ = (u16)(*l5_ & 255); });
                                    (x_filenum = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
                                    (x_relsect = (*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))));
                                    (x_relno = (u16)((*(i8 *)A(NEAR(x_cursym, 44)))));
                                    ({ i16 r8_ = 255; u16 *l7_ = &x_relno; *l7_ = (u16)(*l7_ & 255); });
                                    ({ u16 r10_ = (u16)(x_relno * 89); ptr *l9_ = &x_relsect; *l9_ = NEAR(*l9_, r10_); });
                                    ({ i16 r11_ = (i16)((x_carry = 0)); x_g_index3 = r11_; });
                                    while ((i16)(x_g_index3 != x_addrlen)) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
                                            ({ i16 r13_ = 255; u16 *l12_ = &x_itemp; *l12_ = (u16)(*l12_ & 255); });
                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                                            ({ i16 r15_ = 255; u16 *l14_ = &x_itemp2; *l14_ = (u16)(*l14_ & 255); });
                                            ({ u16 r17_ = (u16)(x_itemp2 + x_carry); u16 *l16_ = &x_itemp; *l16_ = (u16)(*l16_ + r17_); });
                                            ((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))) = (i8)(x_itemp));
                                            if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                {
                                                    (x_carry = 1);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_carry = 0);
                                                }
                                            }
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ({ i16 r18_ = (i16)((x_carry = 0)); x_g_index3 = r18_; });
                                    while ((i16)(x_g_index3 != x_segbytes)) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), x_g_index3)))));
                                            ({ i16 r20_ = 255; u16 *l19_ = &x_itemp; *l19_ = (u16)(*l19_ & 255); });
                                            ({ u16 r22_ = (u16)((u16)((u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_index3)))) + x_carry) & 255); u16 *l21_ = &x_itemp; *l21_ = (u16)(*l21_ + r22_); });
                                            ((*(i8 *)A(NEAR(NEAR(x_cursym, 42), x_g_index3))) = (i8)(x_itemp));
                                            if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                {
                                                    (x_carry = 1);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_carry = 0);
                                                }
                                            }
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ((*(i8 *)A(NEAR(x_cursym, 48))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 48)))) | 16)));
                                }
                            }
                            if ((i16)(x_optsym != 0)) {
                                {
                                    (x_symb2d = (*(i8 *)A(NEAR(x_cursym, 45))));
                                    (x_symb2e = (*(i8 *)A(NEAR(x_cursym, 46))));
                                    (x_symb2f = (*(i8 *)A(NEAR(x_cursym, 47))));
                                    (x_symb30 = (*(i8 *)A(NEAR(x_cursym, 48))));
                                    (x_symb31 = (*(i8 *)A(NEAR(x_cursym, 49))));
                                    (x_symb32 = (*(i8 *)A(NEAR(x_cursym, 50))));
                                    (x_g_count = 0);
                                    while ((i16)(x_g_count != x_segbytes)) {
                                        {
                                            x_putdbg((i8)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), (i16)((i16)(x_segbytes - 1) - x_g_count)))))));
                                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                }
                            }
                            (x_g_count = 0);
                            while ((i16)(x_g_count != x_segbytes)) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), (i16)((i16)(x_segbytes - 1) - x_g_count)))))));
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            if ((i16)(x_segbytes != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                                }
                            }
                            if ((i16)(x_optsym != 0)) {
                                {
                                    (x_g_count = 0);
                                    while ((i16)(x_g_count != x_addrlen)) {
                                        {
                                            x_putdbg((i8)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), (i16)((i16)(x_addrlen - 1) - x_g_count)))))));
                                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                }
                            }
                            (x_g_count = 0);
                            while ((i16)(x_g_count != x_addrlen)) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), (i16)((i16)(x_addrlen - 1) - x_g_count)))))));
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            if ((i16)(x_optsym != 0)) {
                                {
                                    x_putdbg(0);
                                    x_putdbg((i8)((i16)(x_dbgtype())));
                                }
                            }
                            for ((x_g_count = 0); (i16)(x_g_count != (i16)(10 - (i16)(x_outabyte + x_outsbyte))); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            if ((i16)(x_outsbyte == 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 59)))));
                            ({ i16 r24_ = 255; u16 *l23_ = &x_itemp; *l23_ = (u16)(*l23_ & 255); });
                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 60)))));
                            ({ i16 r26_ = 255; u16 *l25_ = &x_itemp2; *l25_ = (u16)(*l25_ & 255); });
                            (x_g_index = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
                            x_putfname(x_g_index);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(x_lineptr)) = 0);
                            x_lstline(x_linebuf);
                        }
                    }
                }
            }
            if ((i16)(x_optsym != 0)) {
                {
                    x_putdbg((-1));
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
            x_lstline(x_linebuf);
            ({ i16 r28_ = 1; i8 *l27_ = &x_lstflags; *l27_ = (i8)((i16)((i16)(*l27_) | r28_)); });
        }
    }
    else {
        if ((i16)((i16)((i16)(x_optmic) != 0) || (i16)((i16)(x_optext) != 0))) {
            {
                ({ i16 r30_ = 254; i8 *l29_ = &x_lstflags; *l29_ = (i8)((i16)((i16)(*l29_) & r30_)); });
                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 12);
                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                x_lstline(x_linebuf);
                if ((i16)((i16)(x_optext) != 0)) {
                    {
                        x_putdbg((-16));
                    }
                }
                else {
                    {
                        x_putdbg((-2));
                    }
                }
                x_flushdbg();
                for ((x_filenum = 0); (i16)(x_filenum != x_nfiles); ({ i16 *v_ = &x_filenum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        if ((i16)((*(i32 *)A(NEAR(AD(x_allpos), (x_filenum) * 4))) == 0)) {
                            {
                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                                x_lstline(x_linebuf);
                                ({ i16 r32_ = 1; i8 *l31_ = &x_lstflags; *l31_ = (i8)((i16)((i16)(*l31_) | r32_)); });
                                (x_g_count = 0);
                                while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgnosym), x_g_count)))) != 0)) {
                                    {
                                        ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgnosym), x_g_count))));
                                        ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    }
                                }
                                x_putfname(x_filenum);
                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                ((*(i8 *)A(x_lineptr)) = 0);
                                x_lstline(x_linebuf);
                                ({ i16 r34_ = 254; i8 *l33_ = &x_lstflags; *l33_ = (i8)((i16)((i16)(*l33_) & r34_)); });
                                (x_nosymtab = 1);
                            }
                        }
                        else {
                            {
                                x_putdbg(0);
                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                                x_lstline(x_linebuf);
                                (x_g_count = 0);
                                while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgfile), x_g_count)))) != 0)) {
                                    {
                                        ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgfile), x_g_count))));
                                        ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    }
                                }
                                x_putfname(x_filenum);
                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                ((*(i8 *)A(x_lineptr)) = 0);
                                x_lstline(x_linebuf);
                                x_lstline(AD(x_msgsym));
                                (x_g_count = 0);
                                while ((i16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_count)))) != 0) && (i16)(x_g_count < 32))) {
                                    {
                                        (x_g_byte = (*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_count))));
                                        x_putdbg((i8)((i16)(x_g_byte)));
                                        ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    }
                                }
                                ((*(i8 *)A(x_dbgbuf)) = (i8)(x_g_count));
                                x_flushdbg();
                                ({ i32 r35_ = x_lseek(x_dbgfd, 0, 1); x_dbgpos = r35_; });
                                x_putdbg(0);
                                x_putdbg(0);
                                x_putdbg(0);
                                (x_ltemp = 0);
                                switch (x_cputype) {
                                    {
                                        case 7:;
                                        case 8:;
                                        case 9:;
                                        x_putdbg(4);
                                        (x_srcread = 13);
                                        break;
                                        case 33:;
                                        case 24:;
                                        case 27:;
                                        case 2:;
                                        x_putdbg(3);
                                        (x_srcread = 12);
                                        break;
                                        case 3:;
                                        x_putdbg(3);
                                        (x_srcread = 13);
                                        break;
                                        case 10:;
                                        case 16:;
                                        case 19:;
                                        x_putdbg(5);
                                        (x_srcread = 13);
                                        break;
                                        case 28:;
                                        x_putdbg(6);
                                        (x_srcread = 15);
                                        break;
                                        default:;
                                        x_putdbg(2);
                                        (x_srcread = 11);
                                        break;
                                    }
                                }
                                ({ i16 r37_ = 1; i32 *l36_ = &x_ltemp; *l36_ = (i32)(*l36_ + 1); });
                                if ((i16)((*(i32 *)A(NEAR(AD(x_extpos), (x_filenum) * 4))) == 0)) {
                                    {
                                        if ((i16)(x_nfiles > 10)) {
                                            {
                                                ({ i16 r38_ = x_openraw(NEAR(x_filename, (i16)(x_filenum * 50)), 0); x_curfd = r38_; });
                                                if ((i16)(x_curfd == (-1))) {
                                                    {
                                                        x_printf(AD(t_symlist_5), (const u16[]){0, 0});
                                                        (x_wrerr = 1);
                                                        goto L_done;
                                                    }
                                                }
                                            }
                                        }
                                        else {
                                            {
                                                (x_curfd = (*(i16 *)A(NEAR(AD(x_filefd), (x_filenum) * 2))));
                                            }
                                        }
                                    }
                                }
                                else {
                                    {
                                        (x_g_count = (*(i16 *)A(NEAR(AD(x_filelib), (x_filenum) * 2))));
                                        ({ i16 r39_ = x_openraw(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_g_count) * 50)))), 0); x_curfd = r39_; });
                                        if ((i16)(x_curfd == (-1))) {
                                            {
                                                x_printf(AD(t_symlist_5), (const u16[]){0, 0});
                                                (x_wrerr = 1);
                                                goto L_done;
                                            }
                                        }
                                    }
                                }
                                x_lseek(x_curfd, (*(i32 *)A(NEAR(AD(x_allpos), (x_filenum) * 4))), 0);
                                (l_stop = 0);
                                while ((i16)(l_stop == 0)) {
                                    {
                                        (i16)x_read(x_curfd, AD(x_g_byte), 1);
                                        switch ((i16)(x_g_byte)) {
                                            {
                                                case 14:;
                                                (l_skip = (i32)((i16)((i16)(x_segbytes + 5) + x_addrlen)));
                                                x_lseek(x_curfd, l_skip, 1);
                                                break;
                                                case 16:;
                                                (l_skip = 37);
                                                x_lseek(x_curfd, l_skip, 1);
                                                break;
                                                default:;
                                                (l_stop = 1);
                                                break;
                                            }
                                        }
                                    }
                                }
                                (i16)x_read(x_curfd, AD(x_g_byte2), 1);
                                if ((i16)((i16)(x_g_byte) != 7)) {
                                    {
                                        ({ i16 r41_ = 1; i8 *l40_ = &x_lstflags; *l40_ = (i8)((i16)((i16)(*l40_) | r41_)); });
                                        (x_g_count = 0);
                                        while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgnosym), x_g_count)))) != 0)) {
                                            {
                                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgnosym), x_g_count))));
                                                ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                            }
                                        }
                                        x_putfname(x_filenum);
                                        ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                        ((*(i8 *)A(x_lineptr)) = 0);
                                        x_lstline(x_linebuf);
                                        ({ i16 r43_ = 254; i8 *l42_ = &x_lstflags; *l42_ = (i8)((i16)((i16)(*l42_) & r43_)); });
                                        (x_nosymtab = 1);
                                        goto L_done;
                                    }
                                }
                                (l_stop = 0);
                                while ((i16)(l_stop == 0)) {
                                    {
                                        switch ((i16)(x_g_byte)) {
                                            {
                                                case 14:;
                                                (l_skip = (i32)((i16)((i16)(x_segbytes + 4) + x_addrlen)));
                                                x_lseek(x_curfd, l_skip, 1);
                                                (i16)x_read(x_curfd, AD(x_g_byte), 1);
                                                (i16)x_read(x_curfd, AD(x_g_byte2), 1);
                                                break;
                                                case 16:;
                                                (l_skip = 36);
                                                x_lseek(x_curfd, l_skip, 1);
                                                (i16)x_read(x_curfd, AD(x_g_byte), 1);
                                                (i16)x_read(x_curfd, AD(x_g_byte2), 1);
                                                break;
                                                case 7:;
                                                (i16)x_read(x_curfd, AD(x_cmdline), (u16)((i16)(x_srcread + (i16)(x_g_byte2))));
                                                x_putdbg((i8)((i16)(x_g_byte2)));
                                                ({ i16 r45_ = 1; i32 *l44_ = &x_ltemp; *l44_ = (i32)(*l44_ + 1); });
                                                (x_g_count = 0);
                                                while ((i16)((i16)(x_g_byte2) != x_g_count)) {
                                                    {
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        ({ i16 r47_ = 1; i32 *l46_ = &x_ltemp; *l46_ = (i32)(*l46_ + 1); });
                                                        ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))));
                                                        ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                    }
                                                }
                                                (x_g_index = x_g_count);
                                                while ((i16)((i16)(36 - (i16)(x_outabyte + x_outsbyte)) >= x_g_index)) {
                                                    {
                                                        ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                        ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                    }
                                                }
                                                (x_symb2d = (*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))));
                                                (x_symb2e = (*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))));
                                                (x_symb2f = (*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))));
                                                (x_symb30 = (*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))));
                                                (x_symb31 = (*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 4)))));
                                                (x_symb32 = (*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 5)))));
                                                if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count)))) & 1) != 0)) {
                                                    {
                                                        (x_relsect = (*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))));
                                                        (x_relno = (u16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 6))))));
                                                        ({ i16 r49_ = 255; u16 *l48_ = &x_relno; *l48_ = (u16)(*l48_ & 255); });
                                                        ({ u16 r51_ = (u16)(x_relno * 89); ptr *l50_ = &x_relsect; *l50_ = NEAR(*l50_, r51_); });
                                                        ({ u16 r52_ = (x_itemp = 0); x_carry = r52_; });
                                                        (x_g_index = (i16)((i16)(x_g_count + 7) + x_segbytes));
                                                        (x_g_index3 = 0);
                                                        while ((i16)(x_g_index3 != x_addrlen)) {
                                                            {
                                                                (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_index + x_g_index3))))));
                                                                ({ i16 r54_ = 255; u16 *l53_ = &x_itemp; *l53_ = (u16)(*l53_ & 255); });
                                                                (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                                                                ({ i16 r56_ = 255; u16 *l55_ = &x_itemp2; *l55_ = (u16)(*l55_ & 255); });
                                                                ({ u16 r58_ = (u16)(x_itemp2 + x_carry); u16 *l57_ = &x_itemp; *l57_ = (u16)(*l57_ + r58_); });
                                                                ((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_index + x_g_index3)))) = (i8)(x_itemp));
                                                                if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                                    {
                                                                        (x_carry = 1);
                                                                    }
                                                                }
                                                                else {
                                                                    {
                                                                        (x_carry = 0);
                                                                    }
                                                                }
                                                                ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                            }
                                                        }
                                                        ({ u16 r59_ = (x_itemp = 0); x_carry = r59_; });
                                                        (x_g_index = (i16)(x_g_count + 7));
                                                        (x_g_index3 = 0);
                                                        while ((i16)(x_g_index3 != x_segbytes)) {
                                                            {
                                                                (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_index + x_g_index3))))));
                                                                ({ i16 r61_ = 255; u16 *l60_ = &x_itemp; *l60_ = (u16)(*l60_ & 255); });
                                                                ({ u16 r63_ = (u16)((u16)((u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_index3)))) + x_carry) & 255); u16 *l62_ = &x_itemp; *l62_ = (u16)(*l62_ + r63_); });
                                                                ((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_index + x_g_index3)))) = (i8)(x_itemp));
                                                                if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                                    {
                                                                        (x_carry = 1);
                                                                    }
                                                                }
                                                                else {
                                                                    {
                                                                        (x_carry = 0);
                                                                    }
                                                                }
                                                                ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                            }
                                                        }
                                                    }
                                                }
                                                ({ i16 r65_ = 7; i16 *l64_ = &x_g_count; *l64_ = (i16)(*l64_ + r65_); });
                                                switch (x_cputype) {
                                                    {
                                                        case 7:;
                                                        case 8:;
                                                        case 9:;
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                        ({ i16 r67_ = 4; i32 *l66_ = &x_ltemp; *l66_ = (i32)(*l66_ + 4); });
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                        ({ i16 r69_ = 4; i16 *l68_ = &x_g_count; *l68_ = (i16)(*l68_ + r69_); });
                                                        break;
                                                        case 33:;
                                                        case 24:;
                                                        case 2:;
                                                        case 27:;
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                        ({ i16 r71_ = 3; i32 *l70_ = &x_ltemp; *l70_ = (i32)(*l70_ + 3); });
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        ({ i16 r73_ = 3; i16 *l72_ = &x_g_count; *l72_ = (i16)(*l72_ + r73_); });
                                                        break;
                                                        case 3:;
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        ({ i16 r75_ = 3; i32 *l74_ = &x_ltemp; *l74_ = (i32)(*l74_ + 3); });
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        ({ i16 r77_ = 4; i16 *l76_ = &x_g_count; *l76_ = (i16)(*l76_ + r77_); });
                                                        break;
                                                        case 10:;
                                                        case 16:;
                                                        case 19:;
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        ({ i16 r79_ = 4; i32 *l78_ = &x_ltemp; *l78_ = (i32)(*l78_ + 4); });
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        ({ i16 r81_ = 4; i16 *l80_ = &x_g_count; *l80_ = (i16)(*l80_ + r81_); });
                                                        break;
                                                        case 28:;
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 4)))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 5)))))));
                                                        ({ i16 r83_ = 6; i32 *l82_ = &x_ltemp; *l82_ = (i32)(*l82_ + 6); });
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 5)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 4)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                        ({ i16 r85_ = 6; i16 *l84_ = &x_g_count; *l84_ = (i16)(*l84_ + r85_); });
                                                        break;
                                                        default:;
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                        x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                        ({ i16 r87_ = 2; i32 *l86_ = &x_ltemp; *l86_ = (i32)(*l86_ + 2); });
                                                        ({ i16 r89_ = 2; i16 *l88_ = &x_g_count; *l88_ = (i16)(*l88_ + r89_); });
                                                        break;
                                                    }
                                                }
                                                if ((i16)((i16)(x_optext) != 0)) {
                                                    {
                                                        ({ i8 r90_ = x_dbgtype(); x_g_byte = r90_; });
                                                        x_putdbg((i8)((i16)(x_g_byte)));
                                                        ({ i16 r92_ = 1; i32 *l91_ = &x_ltemp; *l91_ = (i32)(*l91_ + 1); });
                                                    }
                                                }
                                                ({ i8 r93_ = (*(i8 *)A(NEAR(AD(x_cmdline), ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); x_g_byte = r93_; });
                                                (x_g_byte2 = (*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))));
                                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                                ((*(i8 *)A(x_lineptr)) = 0);
                                                x_lstline(x_linebuf);
                                                break;
                                                default:;
                                                (l_stop = 1);
                                                break;
                                            }
                                        }
                                    }
                                }
                                if ((i16)((i16)(x_optext) != 0)) {
                                    {
                                        x_putdbg((-16));
                                    }
                                }
                                else {
                                    {
                                        x_putdbg((-2));
                                    }
                                }
                                ({ i16 r95_ = 1; i32 *l94_ = &x_ltemp; *l94_ = (i32)(*l94_ + 1); });
                                x_flushdbg();
                                x_lseek(x_dbgfd, x_dbgpos, 0);
                                ((*(i8 *)A(NEAR(AD(x_cmdline), 0))) = (i8)(SHR_i32(x_ltemp, (u16)(16))));
                                ((*(i8 *)A(NEAR(AD(x_cmdline), 1))) = (i8)(SHR_i32(x_ltemp, (u16)(8))));
                                ((*(i8 *)A(NEAR(AD(x_cmdline), 2))) = (i8)(x_ltemp));
                                (i16)x_write(x_dbgfd, AD(x_cmdline), 3);
                                x_lseek(x_dbgfd, 0, 2);
                            }
                        }
                        if ((i16)((*(i32 *)A(NEAR(AD(x_extpos), (x_filenum) * 4))) == 0)) {
                            {
                                if ((i16)(x_nfiles > 10)) {
                                    {
                                        x_close(x_curfd);
                                    }
                                }
                                else {
                                    {
                                        ((*(i16 *)A(NEAR(AD(x_filefd), (x_filenum) * 2))) = x_curfd);
                                    }
                                }
                            }
                        }
                        else {
                            {
                                x_close(x_curfd);
                            }
                        }
                    }
                }
                x_putdbg((-1));
                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                x_lstline(x_linebuf);
                ({ i16 r97_ = 1; i8 *l96_ = &x_lstflags; *l96_ = (i8)((i16)((i16)(*l96_) | r97_)); });
            }
        }
        else {
            if ((i16)((i16)(x_optzax) != 0)) {
                {
                    ({ i16 r99_ = 254; i8 *l98_ = &x_lstflags; *l98_ = (i8)((i16)((i16)(*l98_) & r99_)); });
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 12);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                    x_lstline(x_linebuf);
                    for ((x_filenum = 0); (i16)(x_filenum != x_nfiles); ({ i16 *v_ = &x_filenum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            if ((i16)((*(i32 *)A(NEAR(AD(x_allpos), (x_filenum) * 4))) == 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                                    x_lstline(x_linebuf);
                                    ({ i16 r101_ = 1; i8 *l100_ = &x_lstflags; *l100_ = (i8)((i16)((i16)(*l100_) | r101_)); });
                                    (x_g_count = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgnosym), x_g_count)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgnosym), x_g_count))));
                                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    x_putfname(x_filenum);
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(x_lineptr)) = 0);
                                    x_lstline(x_linebuf);
                                    ({ i16 r103_ = 254; i8 *l102_ = &x_lstflags; *l102_ = (i8)((i16)((i16)(*l102_) & r103_)); });
                                    (x_nosymtab = 1);
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                                    x_lstline(x_linebuf);
                                    (x_g_count = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgfile), x_g_count)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgfile), x_g_count))));
                                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    x_putfname(x_filenum);
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(x_lineptr)) = 0);
                                    x_lstline(x_linebuf);
                                    x_lstline(AD(x_msgsym));
                                    x_putdbg(36);
                                    x_putdbg(36);
                                    x_putdbg(32);
                                    (x_g_count = 0);
                                    while ((i16)((i16)((i16)(x_g_count < 32) && (i16)((i16)((*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_count)))) != 0)) && (i16)((i16)((*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_count)))) != 46))) {
                                        {
                                            (x_g_byte = (*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_count))));
                                            x_putdbg((i8)((i16)(x_g_byte)));
                                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    x_putdbg(13);
                                    x_putdbg(10);
                                    switch (x_cputype) {
                                        {
                                            case 7:;
                                            case 8:;
                                            case 9:;
                                            (x_srcread = 13);
                                            break;
                                            case 33:;
                                            case 24:;
                                            case 27:;
                                            case 2:;
                                            (x_srcread = 12);
                                            break;
                                            case 3:;
                                            (x_srcread = 13);
                                            break;
                                            case 10:;
                                            case 16:;
                                            case 19:;
                                            (x_srcread = 13);
                                            break;
                                            case 28:;
                                            (x_srcread = 15);
                                            break;
                                            default:;
                                            (x_srcread = 11);
                                            break;
                                        }
                                    }
                                    if ((i16)((*(i32 *)A(NEAR(AD(x_extpos), (x_filenum) * 4))) == 0)) {
                                        {
                                            if ((i16)(x_nfiles > 10)) {
                                                {
                                                    ({ i16 r104_ = x_openraw(NEAR(x_filename, (i16)(x_filenum * 50)), 0); x_curfd = r104_; });
                                                    if ((i16)(x_curfd == (-1))) {
                                                        {
                                                            x_printf(AD(t_symlist_6), (const u16[]){0, 0});
                                                            (x_wrerr = 1);
                                                            goto L_done;
                                                        }
                                                    }
                                                }
                                            }
                                            else {
                                                {
                                                    (x_curfd = (*(i16 *)A(NEAR(AD(x_filefd), (x_filenum) * 2))));
                                                }
                                            }
                                        }
                                    }
                                    else {
                                        {
                                            (x_g_count = (*(i16 *)A(NEAR(AD(x_filelib), (x_filenum) * 2))));
                                            ({ i16 r105_ = x_openraw(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_g_count) * 50)))), 0); x_curfd = r105_; });
                                            if ((i16)(x_curfd == (-1))) {
                                                {
                                                    x_printf(AD(t_symlist_6), (const u16[]){0, 0});
                                                    (x_wrerr = 1);
                                                    goto L_done;
                                                }
                                            }
                                        }
                                    }
                                    x_lseek(x_curfd, (*(i32 *)A(NEAR(AD(x_allpos), (x_filenum) * 4))), 0);
                                    (l_stop = 0);
                                    while ((i16)(l_stop == 0)) {
                                        {
                                            (i16)x_read(x_curfd, AD(x_g_byte), 1);
                                            switch ((i16)(x_g_byte)) {
                                                {
                                                    case 14:;
                                                    (l_skip = (i32)((i16)((i16)(x_segbytes + 5) + x_addrlen)));
                                                    x_lseek(x_curfd, l_skip, 1);
                                                    break;
                                                    case 16:;
                                                    (l_skip = 37);
                                                    x_lseek(x_curfd, l_skip, 1);
                                                    break;
                                                    default:;
                                                    (l_stop = 1);
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    (i16)x_read(x_curfd, AD(x_g_byte2), 1);
                                    if ((i16)((i16)(x_g_byte) != 7)) {
                                        {
                                            ({ i16 r107_ = 1; i8 *l106_ = &x_lstflags; *l106_ = (i8)((i16)((i16)(*l106_) | r107_)); });
                                            (x_g_count = 0);
                                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgnosym), x_g_count)))) != 0)) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgnosym), x_g_count))));
                                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                }
                                            }
                                            x_putfname(x_filenum);
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                            ((*(i8 *)A(x_lineptr)) = 0);
                                            x_lstline(x_linebuf);
                                            ({ i16 r109_ = 254; i8 *l108_ = &x_lstflags; *l108_ = (i8)((i16)((i16)(*l108_) & r109_)); });
                                            (x_nosymtab = 1);
                                            goto L_done;
                                        }
                                    }
                                    (l_stop = 0);
                                    while ((i16)(l_stop == 0)) {
                                        {
                                            switch ((i16)(x_g_byte)) {
                                                {
                                                    case 14:;
                                                    (l_skip = (i32)((i16)((i16)(x_segbytes + 4) + x_addrlen)));
                                                    x_lseek(x_curfd, l_skip, 1);
                                                    (i16)x_read(x_curfd, AD(x_g_byte), 1);
                                                    (i16)x_read(x_curfd, AD(x_g_byte2), 1);
                                                    break;
                                                    case 16:;
                                                    (l_skip = 36);
                                                    x_lseek(x_curfd, l_skip, 1);
                                                    (i16)x_read(x_curfd, AD(x_g_byte), 1);
                                                    (i16)x_read(x_curfd, AD(x_g_byte2), 1);
                                                    break;
                                                    case 7:;
                                                    ({ i16 r110_ = (i16)x_read(x_curfd, AD(x_cmdline), (u16)((i16)(x_srcread + (i16)(x_g_byte2)))); x_g_count = r110_; });
                                                    x_putdbg(32);
                                                    (x_g_count = 0);
                                                    while ((i16)((i16)(x_g_byte2) != x_g_count)) {
                                                        {
                                                            x_putdbg((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))));
                                                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                        }
                                                    }
                                                    (x_g_index = x_g_count);
                                                    while ((i16)((i16)(36 - (i16)(x_outabyte + x_outsbyte)) >= x_g_index)) {
                                                        {
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                        }
                                                    }
                                                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count)))) & 1) != 0)) {
                                                        {
                                                            (x_relsect = (*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))));
                                                            (x_relno = (u16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 6))))));
                                                            ({ i16 r112_ = 255; u16 *l111_ = &x_relno; *l111_ = (u16)(*l111_ & 255); });
                                                            ({ u16 r114_ = (u16)(x_relno * 89); ptr *l113_ = &x_relsect; *l113_ = NEAR(*l113_, r114_); });
                                                            ({ u16 r115_ = (x_itemp = 0); x_carry = r115_; });
                                                            (x_g_index = (i16)((i16)(x_g_count + 7) + x_segbytes));
                                                            (x_g_index3 = 0);
                                                            while ((i16)(x_g_index3 != x_addrlen)) {
                                                                {
                                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_index + x_g_index3))))));
                                                                    ({ i16 r117_ = 255; u16 *l116_ = &x_itemp; *l116_ = (u16)(*l116_ & 255); });
                                                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                                                                    ({ i16 r119_ = 255; u16 *l118_ = &x_itemp2; *l118_ = (u16)(*l118_ & 255); });
                                                                    ({ u16 r121_ = (u16)(x_itemp2 + x_carry); u16 *l120_ = &x_itemp; *l120_ = (u16)(*l120_ + r121_); });
                                                                    ((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_index + x_g_index3)))) = (i8)(x_itemp));
                                                                    if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                                        {
                                                                            (x_carry = 1);
                                                                        }
                                                                    }
                                                                    else {
                                                                        {
                                                                            (x_carry = 0);
                                                                        }
                                                                    }
                                                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                                }
                                                            }
                                                            ({ u16 r122_ = (x_itemp = 0); x_carry = r122_; });
                                                            (x_g_index = (i16)(x_g_count + 7));
                                                            (x_g_index3 = 0);
                                                            while ((i16)(x_g_index3 != x_segbytes)) {
                                                                {
                                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_index + x_g_index3))))));
                                                                    ({ i16 r124_ = 255; u16 *l123_ = &x_itemp; *l123_ = (u16)(*l123_ & 255); });
                                                                    ({ u16 r126_ = (u16)((u16)((u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_index3)))) + x_carry) & 255); u16 *l125_ = &x_itemp; *l125_ = (u16)(*l125_ + r126_); });
                                                                    ((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_index + x_g_index3)))) = (i8)(x_itemp));
                                                                    if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                                        {
                                                                            (x_carry = 1);
                                                                        }
                                                                    }
                                                                    else {
                                                                        {
                                                                            (x_carry = 0);
                                                                        }
                                                                    }
                                                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                                }
                                                            }
                                                        }
                                                    }
                                                    ({ i16 r128_ = 7; i16 *l127_ = &x_g_count; *l127_ = (i16)(*l127_ + r128_); });
                                                    x_putdbg(32);
                                                    switch (x_cputype) {
                                                        {
                                                            case 7:;
                                                            case 8:;
                                                            case 9:;
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            x_putdbg(58);
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                            x_putdbg(72);
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                            ({ i16 r130_ = 4; i16 *l129_ = &x_g_count; *l129_ = (i16)(*l129_ + r130_); });
                                                            break;
                                                            case 33:;
                                                            case 24:;
                                                            case 27:;
                                                            case 2:;
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            x_putdbg(58);
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            x_putdbg(72);
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            ({ i16 r132_ = 3; i16 *l131_ = &x_g_count; *l131_ = (i16)(*l131_ + r132_); });
                                                            break;
                                                            case 3:;
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            x_putdbg(72);
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            ({ i16 r134_ = 4; i16 *l133_ = &x_g_count; *l133_ = (i16)(*l133_ + r134_); });
                                                            break;
                                                            case 10:;
                                                            case 16:;
                                                            case 19:;
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            x_putdbg(72);
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            ({ i16 r136_ = 4; i16 *l135_ = &x_g_count; *l135_ = (i16)(*l135_ + r136_); });
                                                            break;
                                                            case 28:;
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            x_putdbg(58);
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 5)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 4)))))));
                                                            x_putdbg(72);
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 3)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 2)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 5)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 4)))))));
                                                            ({ i16 r138_ = 6; i16 *l137_ = &x_g_count; *l137_ = (i16)(*l137_ + r138_); });
                                                            break;
                                                            default:;
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            x_dbghex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            x_putdbg(72);
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_count + 1)))))));
                                                            x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))))));
                                                            ({ i16 r140_ = 2; i16 *l139_ = &x_g_count; *l139_ = (i16)(*l139_ + r140_); });
                                                            break;
                                                        }
                                                    }
                                                    ({ i8 r141_ = (*(i8 *)A(NEAR(AD(x_cmdline), ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); x_g_byte = r141_; });
                                                    (x_g_byte2 = (*(i8 *)A(NEAR(AD(x_cmdline), x_g_count))));
                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                                    ((*(i8 *)A(x_lineptr)) = 0);
                                                    x_lstline(x_linebuf);
                                                    x_putdbg(13);
                                                    x_putdbg(10);
                                                    break;
                                                    default:;
                                                    (l_stop = 1);
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    x_putdbg(36);
                                    x_putdbg(36);
                                    x_putdbg(32);
                                    (x_g_count = 0);
                                    while ((i16)((i16)((i16)(x_g_count < 32) && (i16)((i16)((*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_count)))) != 0)) && (i16)((i16)((*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_count)))) != 46))) {
                                        {
                                            (x_g_byte = (*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_count))));
                                            x_putdbg((i8)((i16)(x_g_byte)));
                                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    x_putdbg(13);
                                    x_putdbg(10);
                                }
                            }
                            if ((i16)((*(i32 *)A(NEAR(AD(x_extpos), (x_filenum) * 4))) == 0)) {
                                {
                                    if ((i16)(x_nfiles > 10)) {
                                        {
                                            x_close(x_curfd);
                                        }
                                    }
                                    else {
                                        {
                                            ((*(i16 *)A(NEAR(AD(x_filefd), (x_filenum) * 2))) = x_curfd);
                                        }
                                    }
                                }
                            }
                            else {
                                {
                                    x_close(x_curfd);
                                }
                            }
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                    x_lstline(x_linebuf);
                    ({ i16 r143_ = 1; i8 *l142_ = &x_lstflags; *l142_ = (i8)((i16)((i16)(*l142_) | r143_)); });
                }
            }
        }
    }
    L_done:;
    ;
    return 0;
}

void setup_symlist(void)
{
    memcpy(&x_msgglob, &first_msgglob, sizeof first_msgglob);
    memcpy(&x_msgsym, &first_msgsym, sizeof first_msgsym);
    memcpy(&x_msgfile, &first_msgfile, sizeof first_msgfile);
    memcpy(&x_msgnosym, &first_msgnosym, sizeof first_msgnosym);
}
