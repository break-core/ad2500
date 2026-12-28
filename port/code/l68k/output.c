// Made by port/translate.py from src/l68k/output.c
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
extern i8 x_nocode;
extern i8 x_fromrec;
extern i16 x_noout;
extern i16 x_atorg;
extern i16 x_hexend;
extern i16 x_gapleft;
extern i16 x_notzero;
extern i8 x_savcode;
extern i16 x_tempfd[];
extern i32 x_temppos[];
extern ptr x_tempbuf[];
extern ptr x_tempptr[];
extern i8 x_codeloc[][10];
extern i16 x_firstout;
extern i16 x_lowsect;
extern i8 x_lastadr[];
extern i8 x_entryadr[];
extern i8 x_entryseg[];
extern i8 x_gapsize[];
extern i8 x_orgsize[];
extern i8 x_curadr[];
extern i8 x_recsum;
extern i8 x_hidigit;
extern i16 x_segcnt;
extern i32 x_ltemp3;
extern i16 x_memerr;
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
DATA i8 t_output_1[] = {10, 67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 84, 101, 109, 112, 111, 114, 97, 114, 121, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 10, 0};
DATA i8 t_output_2[] = {10, 67, 97, 110, 39, 116, 32, 79, 112, 101, 110, 32, 84, 101, 109, 112, 111, 114, 97, 114, 121, 32, 79, 98, 106, 101, 99, 116, 32, 70, 105, 108, 101, 10, 0};
DATA i8 t_output_3[] = {10, 69, 114, 114, 111, 114, 32, 79, 112, 101, 110, 105, 110, 103, 32, 84, 101, 109, 112, 111, 114, 97, 114, 121, 32, 70, 105, 108, 101, 10, 0};
DATA i8 t_output_4[] = {10, 79, 118, 101, 114, 108, 97, 112, 112, 105, 110, 103, 32, 65, 100, 100, 114, 101, 115, 115, 101, 115, 46, 32, 32, 76, 105, 110, 107, 32, 84, 101, 114, 109, 105, 110, 97, 116, 101, 100, 10, 0};
DATA i8 t_output_5[] = {10, 69, 114, 114, 111, 114, 32, 87, 114, 105, 116, 105, 110, 103, 32, 79, 117, 116, 112, 117, 116, 32, 70, 105, 108, 101, 10, 0};

i16 x_outcode(i8 l_c)
{
    if ((i16)((i16)(x_nocode) == 1)) {
        {
            if ((i16)((i16)(x_fromrec) == 1)) {
                {
                    if ((i16)(x_noout == 0)) {
                        {
                            if ((i16)((i16)((i16)((i16)((i16)((i16)(x_outfmt == 2) || (i16)(x_outfmt == 3)) || (i16)(x_outfmt == 7)) || (i16)(x_outfmt == 4)) || (i16)(x_outfmt == 5)) || (i16)(x_outfmt == 6))) {
                                {
                                    (x_carry = 1);
                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3)))));
                                            ({ i16 r2_ = 255; u16 *l1_ = &x_itemp; *l1_ = (u16)(*l1_ & 255); });
                                            ({ u16 r4_ = x_carry; u16 *l3_ = &x_itemp; *l3_ = (u16)(*l3_ + r4_); });
                                            ((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3))) = (i8)(x_itemp));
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
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            goto L_done;
        }
    }
    if ((i16)(x_outfmt == 1)) {
        {
            if ((i16)(x_secnew == 0)) {
                {
                    if ((i16)((*(ptr *)A(NEAR(AD(x_tempptr), (x_cursec) * 4))) == NEAR((*(ptr *)A(NEAR(AD(x_tempbuf), (x_cursec) * 4))), 512))) {
                        {
                            (x_g_index = 512);
                            ({ i16 r5_ = (i16)x_write((*(i16 *)A(NEAR(AD(x_tempfd), (x_cursec) * 2))), (*(ptr *)A(NEAR(AD(x_tempbuf), (x_cursec) * 4))), (u16)(x_g_index)); x_g_count = r5_; });
                            if ((i16)(x_g_count != 512)) {
                                {
                                    ({ i16 r6_ = (x_wrerr = 1); x_outerr = r6_; });
                                    (x_ineof = 2);
                                    goto L_done;
                                }
                            }
                            ((*(ptr *)A(NEAR(AD(x_tempptr), (x_cursec) * 4))) = (*(ptr *)A(NEAR(AD(x_tempbuf), (x_cursec) * 4))));
                        }
                    }
                }
            }
            if ((i16)(x_secchg == 1)) {
                {
                    if ((i16)((i16)(x_secfirst == 0) && (i16)(x_cursec != x_prevsec))) {
                        {
                            ({ i32 r7_ = x_lseek((*(i16 *)A(NEAR(AD(x_tempfd), (x_prevsec) * 2))), 0, 1); (*(i32 *)A(NEAR(AD(x_temppos), (x_prevsec) * 4))) = r7_; });
                            x_close((*(i16 *)A(NEAR(AD(x_tempfd), (x_prevsec) * 2))));
                        }
                    }
                    (x_secchg = 0);
                    if ((i16)(x_secnew == 1)) {
                        {
                            ({ i16 r8_ = x_creatraw(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_cursec) * 57))))); (*(i16 *)A(NEAR(AD(x_tempfd), (x_cursec) * 2))) = r8_; });
                            if ((i16)((*(i16 *)A(NEAR(AD(x_tempfd), (x_cursec) * 2))) == (-1))) {
                                {
                                    x_printf(AD(t_output_1), (const u16[]){0, 0});
                                    ({ i16 r9_ = (x_wrerr = 1); x_outerr = r9_; });
                                    (x_ineof = 2);
                                    goto L_done;
                                }
                            }
                            ((*(i8 *)A(NEAR(AD(x_filemark), x_cursec))) = 1);
                            ((*(i32 *)A(NEAR(AD(x_temppos), (x_cursec) * 4))) = 0);
                            x_close((*(i16 *)A(NEAR(AD(x_tempfd), (x_cursec) * 2))));
                        }
                    }
                    if ((i16)((i16)(x_secfirst == 1) || (i16)(x_cursec != x_prevsec))) {
                        {
                            ({ i16 r10_ = x_openraw(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_cursec) * 57)))), 2); (*(i16 *)A(NEAR(AD(x_tempfd), (x_cursec) * 2))) = r10_; });
                            if ((i16)((*(i16 *)A(NEAR(AD(x_tempfd), (x_cursec) * 2))) == (-1))) {
                                {
                                    (x_itemp = 0);
                                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ({ i8 r12_ = (*(i8 *)A(NEAR(NEAR(x_relsect, 72), x_g_count))); u16 *l11_ = &x_itemp; *l11_ = (u16)(*l11_ | (u16)(r12_)); });
                                        }
                                    }
                                    if ((i16)(x_itemp != 0)) {
                                        {
                                            x_printf(AD(t_output_2), (const u16[]){0, 0});
                                            ({ i16 r13_ = (x_wrerr = 1); x_outerr = r13_; });
                                            (x_ineof = 2);
                                            goto L_done;
                                        }
                                    }
                                }
                            }
                            x_lseek((*(i16 *)A(NEAR(AD(x_tempfd), (x_cursec) * 2))), (*(i32 *)A(NEAR(AD(x_temppos), (x_cursec) * 4))), 0);
                        }
                    }
                    (x_secfirst = 0);
                    if ((i16)(x_secnew == 1)) {
                        {
                            (x_ltemp3 = 512);
                            ({ ptr r14_ = x_alloc(x_ltemp3); (*(ptr *)A(NEAR(AD(x_tempbuf), (x_cursec) * 4))) = r14_; });
                            if ((i16)(x_memerr == 1)) {
                                {
                                    ({ i16 r15_ = (x_wrerr = 1); x_outerr = r15_; });
                                    (x_ineof = 3);
                                    goto L_done;
                                }
                            }
                            ((*(ptr *)A(NEAR(AD(x_tempptr), (x_cursec) * 4))) = (*(ptr *)A(NEAR(AD(x_tempbuf), (x_cursec) * 4))));
                            (x_secnew = 0);
                        }
                    }
                    (x_borrow = 0);
                    (x_notzero = 0);
                    if ((i16)((i16)(x_atorg == 0) && (i16)(x_noout == 0))) {
                        {
                            for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_codeloc), (x_cursec) * 10)))), x_g_count3)))));
                                    ({ i16 r17_ = 255; u16 *l16_ = &x_itemp; *l16_ = (u16)(*l16_ & 255); });
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectaddr), (x_cursec) * 10)))), x_g_count3)))));
                                    ({ i16 r19_ = 255; u16 *l18_ = &x_itemp2; *l18_ = (u16)(*l18_ & 255); });
                                    (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
                                    ((*(i8 *)A(NEAR(AD(x_gapsize), x_g_count3))) = (i8)(x_itemp));
                                    ({ u16 r21_ = (u16)(x_itemp & 255); i16 *l20_ = &x_notzero; *l20_ = (i16)((u16)((u16)(*l20_) | r21_)); });
                                    if ((i16)((u16)(x_itemp & 256) == 256)) {
                                        {
                                            (x_borrow = 1);
                                        }
                                    }
                                    else {
                                        {
                                            (x_borrow = 0);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if ((i16)(x_notzero != 0)) {
                        {
                            (x_savcode = l_c);
                            (x_gapleft = 1);
                            while ((i16)(x_gapleft != 0)) {
                                {
                                    x_outcode((i8)((i16)(x_fillchar)));
                                    if ((i16)(x_outerr == 1)) {
                                        {
                                            goto L_done;
                                        }
                                    }
                                    (x_gapleft = 0);
                                    (x_borrow = 1);
                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_gapsize), x_g_count3)))));
                                            ({ i16 r23_ = 255; u16 *l22_ = &x_itemp; *l22_ = (u16)(*l22_ & 255); });
                                            ({ i16 r25_ = x_borrow; u16 *l24_ = &x_itemp; *l24_ = (u16)(*l24_ - (u16)(r25_)); });
                                            ((*(i8 *)A(NEAR(AD(x_gapsize), x_g_count3))) = (i8)(x_itemp));
                                            ({ u16 r27_ = (u16)(x_itemp & 255); i16 *l26_ = &x_gapleft; *l26_ = (i16)((u16)((u16)(*l26_) | r27_)); });
                                            if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                {
                                                    (x_borrow = 1);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_borrow = 0);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            (l_c = x_savcode);
                        }
                    }
                }
            }
            if ((i16)((i16)(x_codedone == 0) && (i16)(x_noout == 0))) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &(*(ptr *)A(NEAR(AD(x_tempptr), (x_cursec) * 4))); ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = l_c);
                    if ((i16)((*(ptr *)A(NEAR(AD(x_tempptr), (x_cursec) * 4))) == NEAR((*(ptr *)A(NEAR(AD(x_tempbuf), (x_cursec) * 4))), 512))) {
                        {
                            (x_g_index = 512);
                            ({ i16 r28_ = (i16)x_write((*(i16 *)A(NEAR(AD(x_tempfd), (x_cursec) * 2))), (*(ptr *)A(NEAR(AD(x_tempbuf), (x_cursec) * 4))), (u16)(x_g_index)); x_g_count = r28_; });
                            if ((i16)(x_g_count != 512)) {
                                {
                                    ({ i16 r29_ = (x_wrerr = 1); x_outerr = r29_; });
                                    (x_ineof = 2);
                                    goto L_done;
                                }
                            }
                            ((*(ptr *)A(NEAR(AD(x_tempptr), (x_cursec) * 4))) = (*(ptr *)A(NEAR(AD(x_tempbuf), (x_cursec) * 4))));
                        }
                    }
                    (x_carry = 1);
                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectaddr), (x_cursec) * 10)))), x_g_count3)))));
                            ({ i16 r31_ = 255; u16 *l30_ = &x_itemp; *l30_ = (u16)(*l30_ & 255); });
                            ({ u16 r33_ = x_carry; u16 *l32_ = &x_itemp; *l32_ = (u16)(*l32_ + r33_); });
                            ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectaddr), (x_cursec) * 10)))), x_g_count3))) = (i8)(x_itemp));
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
                        }
                    }
                }
            }
        }
    }
    if ((i16)((i16)((i16)(x_outfmt == 2) || (i16)(x_outfmt == 3)) && (i16)(x_noout == 0))) {
        {
            if ((i16)(LOW(x_outend) <= LOW(x_outptr))) {
                {
                    ({ i16 r34_ = (i16)x_write(x_outfd, x_outbuf, (u16)((i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1))); x_g_count = r34_; });
                    if ((i16)(x_g_count != (i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1))) {
                        {
                            ({ i16 r35_ = (x_wrerr = 1); x_outerr = r35_; });
                            (x_ineof = 2);
                        }
                    }
                    (x_outptr = x_outbuf);
                }
            }
            if ((i16)(x_hexend == 0)) {
                {
                    ({ i8 *l36_ = &(*(i8 *)A(({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r37_ = x_hexchar((i8)((i16)(SHR_i16(l_c, (u16)(4)) & 15))); *l36_ = r37_; });
                    ({ i8 *l38_ = &(*(i8 *)A(({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r39_ = x_hexchar((i8)((i16)((i16)(l_c) & 15))); *l38_ = r39_; });
                    ({ i8 r41_ = l_c; i16 *l40_ = &x_hexcnt; *l40_ = (i16)(*l40_ + (i16)(r41_)); });
                    ({ i16 r43_ = 1; i8 *l42_ = &x_hexfull; *l42_ = (i8)((i16)((i16)(*l42_) + r43_)); });
                    (x_carry = 1);
                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3)))));
                            ({ i16 r45_ = 255; u16 *l44_ = &x_itemp; *l44_ = (u16)(*l44_ & 255); });
                            ({ u16 r47_ = x_carry; u16 *l46_ = &x_itemp; *l46_ = (u16)(*l46_ + r47_); });
                            ((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3))) = (i8)(x_itemp));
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
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)(x_hexfull) == (i16)(x_recsize)) || (i16)(x_hexend == 1))) {
                {
                    if ((i16)((i16)(x_hexfull) != 0)) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                            ({ i8 *l48_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r49_ = x_hexchar((i8)((i16)(SHR_i16(x_hexfull, (u16)(4)) & 15))); *l48_ = r49_; });
                            ({ i8 *l50_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r51_ = x_hexchar((i8)((i16)((i16)(x_hexfull) & 15))); *l50_ = r51_; });
                            ({ i8 r53_ = x_hexfull; i16 *l52_ = &x_hexcnt; *l52_ = (i16)(*l52_ + (i16)(r53_)); });
                            (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 1))));
                            ({ i8 *l54_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r55_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l54_ = r55_; });
                            ({ i8 *l56_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r57_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l56_ = r57_; });
                            ({ i8 r59_ = x_g_char; i16 *l58_ = &x_hexcnt; *l58_ = (i16)(*l58_ + (i16)(r59_)); });
                            (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 0))));
                            ({ i8 *l60_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r61_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l60_ = r61_; });
                            ({ i8 *l62_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r63_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l62_ = r63_; });
                            ({ i8 r65_ = x_g_char; i16 *l64_ = &x_hexcnt; *l64_ = (i16)(*l64_ + (i16)(r65_)); });
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                            (x_g_index4 = (i16)(((i32)LOW(x_hexptr) - (i32)LOW(x_hexbuf)) / 1));
                            (x_hexptr = x_hexbuf);
                            while ((i16)(x_g_index4 != 0)) {
                                {
                                    ((*(i8 *)A(x_outptr)) = (*(i8 *)A(x_hexptr)));
                                    ({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                }
                            }
                            (x_hexcnt = (i16)-(x_hexcnt));
                            ({ i8 *l66_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r67_ = x_hexchar((i8)((i16)(SHR_i16(x_hexcnt, (u16)(4)) & 15))); *l66_ = r67_; });
                            ({ i8 *l68_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r69_ = x_hexchar((i8)((i16)(x_hexcnt & 15))); *l68_ = r69_; });
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                        }
                    }
                    (x_hexptr = x_hexbuf);
                    (x_hexcnt = 0);
                    (x_hexfull = 0);
                    for ((x_g_index4 = 0); (i16)(x_g_index4 != 10); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_newaddr), x_g_index4))) = (*(i8 *)A(NEAR(AD(x_hexaddr), x_g_index4))));
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)(x_atend == 0) && (i16)(x_hexend == 1)) && (i16)(x_outfmt == 3))) {
                {
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_hexseg), 0)))) != (i16)((*(i8 *)A(NEAR(AD(x_newseg), 0))))) || (i16)((i16)((*(i8 *)A(NEAR(AD(x_hexseg), 1)))) != (i16)((*(i8 *)A(NEAR(AD(x_newseg), 1))))))) {
                        ;
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 50);
                    (x_segcnt = 2);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 50);
                    ({ i16 r71_ = 2; i16 *l70_ = &x_segcnt; *l70_ = (i16)(*l70_ + r71_); });
                    (x_g_char = (*(i8 *)A(NEAR(AD(x_hexseg), 1))));
                    ({ i8 *l72_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r73_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l72_ = r73_; });
                    ({ i8 *l74_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r75_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l74_ = r75_; });
                    ({ i8 r77_ = x_g_char; i16 *l76_ = &x_segcnt; *l76_ = (i16)(*l76_ + (i16)(r77_)); });
                    (x_g_char = (*(i8 *)A(NEAR(AD(x_hexseg), 0))));
                    ({ i8 *l78_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r79_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l78_ = r79_; });
                    ({ i8 *l80_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r81_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l80_ = r81_; });
                    ({ i8 r83_ = x_g_char; i16 *l82_ = &x_segcnt; *l82_ = (i16)(*l82_ + (i16)(r83_)); });
                    (x_segcnt = (i16)-(x_segcnt));
                    ({ i8 *l84_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r85_ = x_hexchar((i8)((i16)(SHR_i16(x_segcnt, (u16)(4)) & 15))); *l84_ = r85_; });
                    ({ i8 *l86_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r87_ = x_hexchar((i8)((i16)(x_segcnt & 15))); *l86_ = r87_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(NEAR(AD(x_newseg), 0))) = (*(i8 *)A(NEAR(AD(x_hexseg), 0))));
                    ((*(i8 *)A(NEAR(AD(x_newseg), 1))) = (*(i8 *)A(NEAR(AD(x_hexseg), 1))));
                }
            }
            (x_hexend = 0);
        }
    }
    if ((i16)((i16)(x_outfmt == 4) && (i16)(x_noout == 0))) {
        {
            if ((i16)(LOW(x_outend) <= LOW(x_outptr))) {
                {
                    ({ i16 r88_ = (i16)x_write(x_outfd, x_outbuf, (u16)((i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1))); x_g_count = r88_; });
                    if ((i16)(x_g_count != (i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1))) {
                        {
                            ({ i16 r89_ = (x_wrerr = 1); x_outerr = r89_; });
                            (x_ineof = 2);
                        }
                    }
                    (x_outptr = x_outbuf);
                }
            }
            if ((i16)(x_hexend == 0)) {
                {
                    ({ i8 *l90_ = &(*(i8 *)A(({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r91_ = x_hexchar((i8)((i16)(SHR_i16(l_c, (u16)(4)) & 15))); *l90_ = r91_; });
                    ({ i8 *l92_ = &(*(i8 *)A(({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r93_ = x_hexchar((i8)((i16)((i16)(l_c) & 15))); *l92_ = r93_; });
                    ({ i8 r95_ = l_c; i16 *l94_ = &x_hexcnt; *l94_ = (i16)(*l94_ + (i16)(r95_)); });
                    ({ i16 r97_ = 1; i8 *l96_ = &x_hexfull; *l96_ = (i8)((i16)((i16)(*l96_) + r97_)); });
                    if ((i16)((i16)(x_ishead) == 0)) {
                        {
                            (x_carry = 1);
                            for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3)))));
                                    ({ i16 r99_ = 255; u16 *l98_ = &x_itemp; *l98_ = (u16)(*l98_ & 255); });
                                    ({ u16 r101_ = x_carry; u16 *l100_ = &x_itemp; *l100_ = (u16)(*l100_ + r101_); });
                                    ((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3))) = (i8)(x_itemp));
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
                                }
                            }
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)(x_hexfull) == (i16)(x_recsize)) || (i16)(x_hexend == 1))) {
                {
                    if ((i16)((i16)(x_hexfull) != 0)) {
                        {
                            if ((i16)((i16)(x_ishead) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 83);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 83);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 49);
                                }
                            }
                            ({ i16 r103_ = 3; i8 *l102_ = &x_hexfull; *l102_ = (i8)((i16)((i16)(*l102_) + r103_)); });
                            ({ i8 *l104_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r105_ = x_hexchar((i8)((i16)(SHR_i16(x_hexfull, (u16)(4)) & 15))); *l104_ = r105_; });
                            ({ i8 *l106_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r107_ = x_hexchar((i8)((i16)((i16)(x_hexfull) & 15))); *l106_ = r107_; });
                            ({ i8 r109_ = x_hexfull; i16 *l108_ = &x_hexcnt; *l108_ = (i16)(*l108_ + (i16)(r109_)); });
                            if ((i16)((i16)(x_ishead) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                }
                            }
                            else {
                                {
                                    (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 1))));
                                    ({ i8 *l110_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r111_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l110_ = r111_; });
                                    ({ i8 *l112_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r113_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l112_ = r113_; });
                                    ({ i8 r115_ = x_g_char; i16 *l114_ = &x_hexcnt; *l114_ = (i16)(*l114_ + (i16)(r115_)); });
                                    (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 0))));
                                    ({ i8 *l116_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r117_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l116_ = r117_; });
                                    ({ i8 *l118_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r119_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l118_ = r119_; });
                                    ({ i8 r121_ = x_g_char; i16 *l120_ = &x_hexcnt; *l120_ = (i16)(*l120_ + (i16)(r121_)); });
                                }
                            }
                            (x_g_index4 = (i16)(((i32)LOW(x_hexptr) - (i32)LOW(x_hexbuf)) / 1));
                            (x_hexptr = x_hexbuf);
                            while ((i16)(x_g_index4 != 0)) {
                                {
                                    ((*(i8 *)A(x_outptr)) = (*(i8 *)A(x_hexptr)));
                                    ({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                }
                            }
                            (x_hexcnt = (i16)~(x_hexcnt));
                            ({ i8 *l122_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r123_ = x_hexchar((i8)((i16)(SHR_i16(x_hexcnt, (u16)(4)) & 15))); *l122_ = r123_; });
                            ({ i8 *l124_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r125_ = x_hexchar((i8)((i16)(x_hexcnt & 15))); *l124_ = r125_; });
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                        }
                    }
                    (x_hexptr = x_hexbuf);
                    (x_hexcnt = 0);
                    (x_hexend = 0);
                    (x_hexfull = 0);
                    for ((x_g_index4 = 0); (i16)(x_g_index4 != 10); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_newaddr), x_g_index4))) = (*(i8 *)A(NEAR(AD(x_hexaddr), x_g_index4))));
                        }
                    }
                }
            }
        }
    }
    if ((i16)((i16)(x_outfmt == 5) && (i16)(x_noout == 0))) {
        {
            if ((i16)(LOW(x_outend) <= LOW(x_outptr))) {
                {
                    ({ i16 r126_ = (i16)x_write(x_outfd, x_outbuf, (u16)((i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1))); x_g_count = r126_; });
                    if ((i16)(x_g_count != (i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1))) {
                        {
                            ({ i16 r127_ = (x_wrerr = 1); x_outerr = r127_; });
                            (x_ineof = 2);
                        }
                    }
                    (x_outptr = x_outbuf);
                }
            }
            if ((i16)(x_hexend == 0)) {
                {
                    ({ i8 *l128_ = &(*(i8 *)A(({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r129_ = x_hexchar((i8)((i16)(SHR_i16(l_c, (u16)(4)) & 15))); *l128_ = r129_; });
                    ({ i8 *l130_ = &(*(i8 *)A(({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r131_ = x_hexchar((i8)((i16)((i16)(l_c) & 15))); *l130_ = r131_; });
                    ({ i8 r133_ = l_c; i16 *l132_ = &x_hexcnt; *l132_ = (i16)(*l132_ + (i16)(r133_)); });
                    ({ i16 r135_ = 1; i8 *l134_ = &x_hexfull; *l134_ = (i8)((i16)((i16)(*l134_) + r135_)); });
                    if ((i16)((i16)(x_ishead) == 0)) {
                        {
                            (x_carry = 1);
                            for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3)))));
                                    ({ i16 r137_ = 255; u16 *l136_ = &x_itemp; *l136_ = (u16)(*l136_ & 255); });
                                    ({ u16 r139_ = x_carry; u16 *l138_ = &x_itemp; *l138_ = (u16)(*l138_ + r139_); });
                                    ((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3))) = (i8)(x_itemp));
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
                                }
                            }
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)(x_hexfull) == (i16)(x_recsize)) || (i16)(x_hexend == 1))) {
                {
                    if ((i16)((i16)(x_hexfull) != 0)) {
                        {
                            if ((i16)((i16)(x_ishead) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 83);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 83);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 50);
                                }
                            }
                            ({ i16 r141_ = 4; i8 *l140_ = &x_hexfull; *l140_ = (i8)((i16)((i16)(*l140_) + r141_)); });
                            ({ i8 *l142_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r143_ = x_hexchar((i8)((i16)(SHR_i16(x_hexfull, (u16)(4)) & 15))); *l142_ = r143_; });
                            ({ i8 *l144_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r145_ = x_hexchar((i8)((i16)((i16)(x_hexfull) & 15))); *l144_ = r145_; });
                            ({ i8 r147_ = x_hexfull; i16 *l146_ = &x_hexcnt; *l146_ = (i16)(*l146_ + (i16)(r147_)); });
                            if ((i16)((i16)(x_ishead) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                }
                            }
                            else {
                                {
                                    (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 2))));
                                    ({ i8 *l148_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r149_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l148_ = r149_; });
                                    ({ i8 *l150_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r151_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l150_ = r151_; });
                                    ({ i8 r153_ = x_g_char; i16 *l152_ = &x_hexcnt; *l152_ = (i16)(*l152_ + (i16)(r153_)); });
                                    (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 1))));
                                    ({ i8 *l154_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r155_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l154_ = r155_; });
                                    ({ i8 *l156_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r157_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l156_ = r157_; });
                                    ({ i8 r159_ = x_g_char; i16 *l158_ = &x_hexcnt; *l158_ = (i16)(*l158_ + (i16)(r159_)); });
                                    (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 0))));
                                    ({ i8 *l160_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r161_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l160_ = r161_; });
                                    ({ i8 *l162_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r163_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l162_ = r163_; });
                                    ({ i8 r165_ = x_g_char; i16 *l164_ = &x_hexcnt; *l164_ = (i16)(*l164_ + (i16)(r165_)); });
                                }
                            }
                            (x_g_index4 = (i16)(((i32)LOW(x_hexptr) - (i32)LOW(x_hexbuf)) / 1));
                            (x_hexptr = x_hexbuf);
                            while ((i16)(x_g_index4 != 0)) {
                                {
                                    ((*(i8 *)A(x_outptr)) = (*(i8 *)A(x_hexptr)));
                                    ({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                }
                            }
                            (x_hexcnt = (i16)~(x_hexcnt));
                            ({ i8 *l166_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r167_ = x_hexchar((i8)((i16)(SHR_i16(x_hexcnt, (u16)(4)) & 15))); *l166_ = r167_; });
                            ({ i8 *l168_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r169_ = x_hexchar((i8)((i16)(x_hexcnt & 15))); *l168_ = r169_; });
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                        }
                    }
                    (x_hexptr = x_hexbuf);
                    (x_hexcnt = 0);
                    (x_hexend = 0);
                    (x_hexfull = 0);
                    for ((x_g_index4 = 0); (i16)(x_g_index4 != 10); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_newaddr), x_g_index4))) = (*(i8 *)A(NEAR(AD(x_hexaddr), x_g_index4))));
                        }
                    }
                }
            }
        }
    }
    if ((i16)((i16)(x_outfmt == 6) && (i16)(x_noout == 0))) {
        {
            if ((i16)(LOW(x_outend) <= LOW(x_outptr))) {
                {
                    ({ i16 r170_ = (i16)x_write(x_outfd, x_outbuf, (u16)((i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1))); x_g_count = r170_; });
                    if ((i16)(x_g_count != (i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1))) {
                        {
                            ({ i16 r171_ = (x_wrerr = 1); x_outerr = r171_; });
                            (x_ineof = 2);
                        }
                    }
                    (x_outptr = x_outbuf);
                }
            }
            if ((i16)(x_hexend == 0)) {
                {
                    ({ i8 *l172_ = &(*(i8 *)A(({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r173_ = x_hexchar((i8)((i16)(SHR_i16(l_c, (u16)(4)) & 15))); *l172_ = r173_; });
                    ({ i8 *l174_ = &(*(i8 *)A(({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r175_ = x_hexchar((i8)((i16)((i16)(l_c) & 15))); *l174_ = r175_; });
                    ({ i8 r177_ = l_c; i16 *l176_ = &x_hexcnt; *l176_ = (i16)(*l176_ + (i16)(r177_)); });
                    ({ i16 r179_ = 1; i8 *l178_ = &x_hexfull; *l178_ = (i8)((i16)((i16)(*l178_) + r179_)); });
                    if ((i16)((i16)(x_ishead) == 0)) {
                        {
                            (x_carry = 1);
                            for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3)))));
                                    ({ i16 r181_ = 255; u16 *l180_ = &x_itemp; *l180_ = (u16)(*l180_ & 255); });
                                    ({ u16 r183_ = x_carry; u16 *l182_ = &x_itemp; *l182_ = (u16)(*l182_ + r183_); });
                                    ((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3))) = (i8)(x_itemp));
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
                                }
                            }
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)(x_hexfull) == (i16)(x_recsize)) || (i16)(x_hexend == 1))) {
                {
                    if ((i16)((i16)(x_hexfull) != 0)) {
                        {
                            if ((i16)((i16)(x_ishead) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 83);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 83);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 51);
                                }
                            }
                            ({ i16 r185_ = 5; i8 *l184_ = &x_hexfull; *l184_ = (i8)((i16)((i16)(*l184_) + r185_)); });
                            ({ i8 *l186_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r187_ = x_hexchar((i8)((i16)(SHR_i16(x_hexfull, (u16)(4)) & 15))); *l186_ = r187_; });
                            ({ i8 *l188_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r189_ = x_hexchar((i8)((i16)((i16)(x_hexfull) & 15))); *l188_ = r189_; });
                            ({ i8 r191_ = x_hexfull; i16 *l190_ = &x_hexcnt; *l190_ = (i16)(*l190_ + (i16)(r191_)); });
                            if ((i16)((i16)(x_ishead) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                                }
                            }
                            else {
                                {
                                    (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 3))));
                                    ({ i8 *l192_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r193_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l192_ = r193_; });
                                    ({ i8 *l194_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r195_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l194_ = r195_; });
                                    ({ i8 r197_ = x_g_char; i16 *l196_ = &x_hexcnt; *l196_ = (i16)(*l196_ + (i16)(r197_)); });
                                    (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 2))));
                                    ({ i8 *l198_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r199_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l198_ = r199_; });
                                    ({ i8 *l200_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r201_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l200_ = r201_; });
                                    ({ i8 r203_ = x_g_char; i16 *l202_ = &x_hexcnt; *l202_ = (i16)(*l202_ + (i16)(r203_)); });
                                    (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 1))));
                                    ({ i8 *l204_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r205_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l204_ = r205_; });
                                    ({ i8 *l206_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r207_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l206_ = r207_; });
                                    ({ i8 r209_ = x_g_char; i16 *l208_ = &x_hexcnt; *l208_ = (i16)(*l208_ + (i16)(r209_)); });
                                    (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 0))));
                                    ({ i8 *l210_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r211_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l210_ = r211_; });
                                    ({ i8 *l212_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r213_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l212_ = r213_; });
                                    ({ i8 r215_ = x_g_char; i16 *l214_ = &x_hexcnt; *l214_ = (i16)(*l214_ + (i16)(r215_)); });
                                }
                            }
                            (x_g_index4 = (i16)(((i32)LOW(x_hexptr) - (i32)LOW(x_hexbuf)) / 1));
                            (x_hexptr = x_hexbuf);
                            while ((i16)(x_g_index4 != 0)) {
                                {
                                    ((*(i8 *)A(x_outptr)) = (*(i8 *)A(x_hexptr)));
                                    ({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                }
                            }
                            (x_hexcnt = (i16)~(x_hexcnt));
                            ({ i8 *l216_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r217_ = x_hexchar((i8)((i16)(SHR_i16(x_hexcnt, (u16)(4)) & 15))); *l216_ = r217_; });
                            ({ i8 *l218_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r219_ = x_hexchar((i8)((i16)(x_hexcnt & 15))); *l218_ = r219_; });
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                        }
                    }
                    (x_hexptr = x_hexbuf);
                    (x_hexcnt = 0);
                    (x_hexend = 0);
                    (x_hexfull = 0);
                    for ((x_g_index4 = 0); (i16)(x_g_index4 != 10); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_newaddr), x_g_index4))) = (*(i8 *)A(NEAR(AD(x_hexaddr), x_g_index4))));
                        }
                    }
                }
            }
        }
    }
    if ((i16)((i16)(x_outfmt == 7) && (i16)(x_noout == 0))) {
        {
            if ((i16)(LOW(x_outend) <= LOW(x_outptr))) {
                {
                    ({ i16 r220_ = (i16)x_write(x_outfd, x_outbuf, (u16)((i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1))); x_g_count = r220_; });
                    if ((i16)(x_g_count != (i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1))) {
                        {
                            ({ i16 r221_ = (x_wrerr = 1); x_outerr = r221_; });
                            (x_ineof = 2);
                        }
                    }
                    (x_outptr = x_outbuf);
                }
            }
            if ((i16)(x_hexend == 0)) {
                {
                    (x_hidigit = (i8)(SHR_i16(l_c, (u16)(4))));
                    ({ i16 r223_ = 15; i8 *l222_ = &x_hidigit; *l222_ = (i8)((i16)((i16)(*l222_) & r223_)); });
                    ({ i16 r225_ = 15; i8 *l224_ = &l_c; *l224_ = (i8)((i16)((i16)(*l224_) & r225_)); });
                    ({ i16 r227_ = (i16)((i16)(x_hidigit) + (i16)(l_c)); i16 *l226_ = &x_hexcnt; *l226_ = (i16)(*l226_ + r227_); });
                    ({ i8 *l228_ = &(*(i8 *)A(({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r229_ = x_hexchar((i8)((i16)(x_hidigit))); *l228_ = r229_; });
                    ({ i8 *l230_ = &(*(i8 *)A(({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r231_ = x_hexchar((i8)((i16)(l_c))); *l230_ = r231_; });
                    ({ i16 r233_ = 1; i8 *l232_ = &x_hexfull; *l232_ = (i8)((i16)((i16)(*l232_) + r233_)); });
                    (x_carry = 1);
                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3)))));
                            ({ i16 r235_ = 255; u16 *l234_ = &x_itemp; *l234_ = (u16)(*l234_ & 255); });
                            ({ u16 r237_ = x_carry; u16 *l236_ = &x_itemp; *l236_ = (u16)(*l236_ + r237_); });
                            ((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3))) = (i8)(x_itemp));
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
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)(x_hexfull) == (i16)(x_recsize)) || (i16)(x_hexend == 1))) {
                {
                    if ((i16)((i16)(x_hexfull) != 0)) {
                        {
                            (x_recsum = 0);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 47);
                            (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 1))));
                            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
                            ({ i16 r239_ = 15; i8 *l238_ = &x_g_char; *l238_ = (i8)((i16)((i16)(*l238_) & r239_)); });
                            ({ i16 r241_ = 15; i8 *l240_ = &x_hidigit; *l240_ = (i8)((i16)((i16)(*l240_) & r241_)); });
                            ({ i16 r243_ = (i16)((i16)(x_g_char) + (i16)(x_hidigit)); i8 *l242_ = &x_recsum; *l242_ = (i8)((i16)((i16)(*l242_) + r243_)); });
                            ({ i8 *l244_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r245_ = x_hexchar((i8)((i16)(x_hidigit))); *l244_ = r245_; });
                            ({ i8 *l246_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r247_ = x_hexchar((i8)((i16)(x_g_char))); *l246_ = r247_; });
                            (x_g_char = (*(i8 *)A(NEAR(AD(x_newaddr), 0))));
                            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
                            ({ i16 r249_ = 15; i8 *l248_ = &x_g_char; *l248_ = (i8)((i16)((i16)(*l248_) & r249_)); });
                            ({ i16 r251_ = 15; i8 *l250_ = &x_hidigit; *l250_ = (i8)((i16)((i16)(*l250_) & r251_)); });
                            ({ i16 r253_ = (i16)((i16)(x_g_char) + (i16)(x_hidigit)); i8 *l252_ = &x_recsum; *l252_ = (i8)((i16)((i16)(*l252_) + r253_)); });
                            ({ i8 *l254_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r255_ = x_hexchar((i8)((i16)(x_hidigit))); *l254_ = r255_; });
                            ({ i8 *l256_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r257_ = x_hexchar((i8)((i16)(x_g_char))); *l256_ = r257_; });
                            (x_g_char = x_hexfull);
                            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
                            ({ i16 r259_ = 15; i8 *l258_ = &x_g_char; *l258_ = (i8)((i16)((i16)(*l258_) & r259_)); });
                            ({ i16 r261_ = 15; i8 *l260_ = &x_hidigit; *l260_ = (i8)((i16)((i16)(*l260_) & r261_)); });
                            ({ i16 r263_ = (i16)((i16)(x_g_char) + (i16)(x_hidigit)); i8 *l262_ = &x_recsum; *l262_ = (i8)((i16)((i16)(*l262_) + r263_)); });
                            ({ i8 *l264_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r265_ = x_hexchar((i8)((i16)(x_hidigit))); *l264_ = r265_; });
                            ({ i8 *l266_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r267_ = x_hexchar((i8)((i16)(x_g_char))); *l266_ = r267_; });
                            ({ i8 *l268_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r269_ = x_hexchar((i8)((i16)(SHR_i16(x_recsum, (u16)(4)) & 15))); *l268_ = r269_; });
                            ({ i8 *l270_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r271_ = x_hexchar((i8)((i16)((i16)(x_recsum) & 15))); *l270_ = r271_; });
                            (x_g_index4 = (i16)(((i32)LOW(x_hexptr) - (i32)LOW(x_hexbuf)) / 1));
                            (x_hexptr = x_hexbuf);
                            while ((i16)(x_g_index4 != 0)) {
                                {
                                    ((*(i8 *)A(x_outptr)) = (*(i8 *)A(x_hexptr)));
                                    ({ ptr *v_ = &x_hexptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                }
                            }
                            ({ i8 *l272_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r273_ = x_hexchar((i8)((i16)(SHR_i16(x_hexcnt, (u16)(4)) & 15))); *l272_ = r273_; });
                            ({ i8 *l274_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r275_ = x_hexchar((i8)((i16)(x_hexcnt & 15))); *l274_ = r275_; });
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                        }
                    }
                    (x_hexptr = x_hexbuf);
                    (x_hexcnt = 0);
                    (x_hexend = 0);
                    (x_hexfull = 0);
                    for ((x_g_index4 = 0); (i16)(x_g_index4 != 10); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_newaddr), x_g_index4))) = (*(i8 *)A(NEAR(AD(x_hexaddr), x_g_index4))));
                        }
                    }
                }
            }
        }
    }
    L_done:;
    ;
    return 0;
}

i16 x_outflush(void)
{
    if ((i16)(x_outfmt == 1)) {
        {
            ({ i32 r276_ = x_lseek((*(i16 *)A(NEAR(AD(x_tempfd), (x_cursec) * 2))), 0, 1); (*(i32 *)A(NEAR(AD(x_temppos), (x_cursec) * 4))) = r276_; });
            x_close((*(i16 *)A(NEAR(AD(x_tempfd), (x_cursec) * 2))));
            for ((x_g_count = 0); (i16)(x_g_count != x_sectno); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    if ((i16)((*(ptr *)A(NEAR(AD(x_tempptr), (x_g_count) * 4))) != (*(ptr *)A(NEAR(AD(x_tempbuf), (x_g_count) * 4))))) {
                        {
                            (x_g_index2 = (i16)(((i32)LOW((*(ptr *)A(NEAR(AD(x_tempptr), (x_g_count) * 4)))) - (i32)LOW((*(ptr *)A(NEAR(AD(x_tempbuf), (x_g_count) * 4))))) / 1));
                            ({ i16 r277_ = x_openraw(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_g_count) * 57)))), 2); (*(i16 *)A(NEAR(AD(x_tempfd), (x_g_count) * 2))) = r277_; });
                            if ((i16)((*(i16 *)A(NEAR(AD(x_tempfd), (x_g_count) * 2))) != (-1))) {
                                {
                                    x_lseek((*(i16 *)A(NEAR(AD(x_tempfd), (x_g_count) * 2))), (*(i32 *)A(NEAR(AD(x_temppos), (x_g_count) * 4))), 0);
                                    ({ i16 r278_ = (i16)x_write((*(i16 *)A(NEAR(AD(x_tempfd), (x_g_count) * 2))), (*(ptr *)A(NEAR(AD(x_tempbuf), (x_g_count) * 4))), (u16)(x_g_index2)); x_g_index = r278_; });
                                    if ((i16)(x_g_index != x_g_index2)) {
                                        {
                                            ({ i16 r279_ = (x_wrerr = 1); x_outerr = r279_; });
                                            (x_ineof = 2);
                                            goto L_done;
                                        }
                                    }
                                    ({ i16 r281_ = x_g_index; i32 *l280_ = &(*(i32 *)A(NEAR(AD(x_temppos), (x_g_count) * 4))); *l280_ = (i32)(*l280_ + (i32)(r281_)); });
                                    x_close((*(i16 *)A(NEAR(AD(x_tempfd), (x_g_count) * 2))));
                                }
                            }
                        }
                    }
                    if ((i16)((*(i32 *)A(NEAR(AD(x_temppos), (x_g_count) * 4))) == 0)) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_secdone), x_g_count))) = 1);
                        }
                    }
                }
            }
            goto L_done;
        }
    }
    if ((i16)((i16)(x_outfmt == 2) || (i16)(x_outfmt == 3))) {
        {
            if ((i16)(x_hasentry != 0)) {
                {
                    if ((i16)(x_outfmt == 3)) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 50);
                            (x_hexcnt = 2);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 50);
                            ({ i16 r283_ = 2; i16 *l282_ = &x_hexcnt; *l282_ = (i16)(*l282_ + r283_); });
                            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryseg), 1))));
                            ({ i8 *l284_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r285_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l284_ = r285_; });
                            ({ i8 *l286_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r287_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l286_ = r287_; });
                            ({ i8 r289_ = x_g_char; i16 *l288_ = &x_hexcnt; *l288_ = (i16)(*l288_ + (i16)(r289_)); });
                            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryseg), 0))));
                            ({ i8 *l290_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r291_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l290_ = r291_; });
                            ({ i8 *l292_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r293_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l292_ = r293_; });
                            ({ i8 r295_ = x_g_char; i16 *l294_ = &x_hexcnt; *l294_ = (i16)(*l294_ + (i16)(r295_)); });
                            (x_hexcnt = (i16)-(x_hexcnt));
                            ({ i8 *l296_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r297_ = x_hexchar((i8)((i16)(SHR_i16(x_hexcnt, (u16)(4)) & 15))); *l296_ = r297_; });
                            ({ i8 *l298_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r299_ = x_hexchar((i8)((i16)(x_hexcnt & 15))); *l298_ = r299_; });
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
                            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            (x_hexcnt = 0);
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 50);
                    (x_hexcnt = 2);
                    (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 1))));
                    ({ i8 *l300_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r301_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l300_ = r301_; });
                    ({ i8 *l302_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r303_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l302_ = r303_; });
                    ({ i8 r305_ = x_g_char; i16 *l304_ = &x_hexcnt; *l304_ = (i16)(*l304_ + (i16)(r305_)); });
                    (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 0))));
                    ({ i8 *l306_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r307_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l306_ = r307_; });
                    ({ i8 *l308_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r309_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l308_ = r309_; });
                    ({ i8 r311_ = x_g_char; i16 *l310_ = &x_hexcnt; *l310_ = (i16)(*l310_ + (i16)(r311_)); });
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 51);
                    ({ i16 r313_ = 3; i16 *l312_ = &x_hexcnt; *l312_ = (i16)(*l312_ + r313_); });
                    (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 1))));
                    ({ i8 *l314_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r315_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l314_ = r315_; });
                    ({ i8 *l316_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r317_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l316_ = r317_; });
                    ({ i8 r319_ = x_g_char; i16 *l318_ = &x_hexcnt; *l318_ = (i16)(*l318_ + (i16)(r319_)); });
                    (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 0))));
                    ({ i8 *l320_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r321_ = x_hexchar((i8)((i16)(SHR_i16(x_g_char, (u16)(4)) & 15))); *l320_ = r321_; });
                    ({ i8 *l322_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r323_ = x_hexchar((i8)((i16)((i16)(x_g_char) & 15))); *l322_ = r323_; });
                    ({ i8 r325_ = x_g_char; i16 *l324_ = &x_hexcnt; *l324_ = (i16)(*l324_ + (i16)(r325_)); });
                    (x_hexcnt = (i16)-(x_hexcnt));
                    ({ i8 *l326_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r327_ = x_hexchar((i8)((i16)(SHR_i16(x_hexcnt, (u16)(4)) & 15))); *l326_ = r327_; });
                    ({ i8 *l328_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r329_ = x_hexchar((i8)((i16)(x_hexcnt & 15))); *l328_ = r329_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
                    ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    (x_hexcnt = 0);
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 49);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 70);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 70);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            if ((i16)(x_outptr != x_outbuf)) {
                {
                    (x_g_count = (i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1));
                    ({ i16 r330_ = (i16)x_write(x_outfd, x_outbuf, (u16)(x_g_count)); x_g_index = r330_; });
                    if ((i16)(x_g_index != x_g_count)) {
                        {
                            ({ i16 r331_ = (x_wrerr = 1); x_outerr = r331_; });
                            (x_ineof = 2);
                            goto L_done;
                        }
                    }
                }
            }
            goto L_done;
        }
    }
    if ((i16)(x_outfmt == 4)) {
        {
            if ((i16)(x_hasentry == 0)) {
                {
                    ({ i8 r332_ = ((*(i8 *)A(NEAR(AD(x_entryadr), 1))) = 0); (*(i8 *)A(NEAR(AD(x_entryadr), 0))) = r332_; });
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 83);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 57);
            (x_recsum = 3);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 51);
            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 1))));
            ({ i8 r334_ = x_g_char; i8 *l333_ = &x_recsum; *l333_ = (i8)((i16)((i16)(*l333_) + (i16)(r334_))); });
            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
            ({ i16 r336_ = 15; i8 *l335_ = &x_g_char; *l335_ = (i8)((i16)((i16)(*l335_) & r336_)); });
            ({ i16 r338_ = 15; i8 *l337_ = &x_hidigit; *l337_ = (i8)((i16)((i16)(*l337_) & r338_)); });
            ({ i8 *l339_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r340_ = x_hexchar((i8)((i16)(x_hidigit))); *l339_ = r340_; });
            ({ i8 *l341_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r342_ = x_hexchar((i8)((i16)(x_g_char))); *l341_ = r342_; });
            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 0))));
            ({ i8 r344_ = x_g_char; i8 *l343_ = &x_recsum; *l343_ = (i8)((i16)((i16)(*l343_) + (i16)(r344_))); });
            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
            ({ i16 r346_ = 15; i8 *l345_ = &x_g_char; *l345_ = (i8)((i16)((i16)(*l345_) & r346_)); });
            ({ i16 r348_ = 15; i8 *l347_ = &x_hidigit; *l347_ = (i8)((i16)((i16)(*l347_) & r348_)); });
            ({ i8 *l349_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r350_ = x_hexchar((i8)((i16)(x_hidigit))); *l349_ = r350_; });
            ({ i8 *l351_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r352_ = x_hexchar((i8)((i16)(x_g_char))); *l351_ = r352_; });
            (x_recsum = (i8)((i16)~(x_recsum)));
            (x_hidigit = (i8)(SHR_i16(x_recsum, (u16)(4))));
            ({ i16 r354_ = 15; i8 *l353_ = &x_recsum; *l353_ = (i8)((i16)((i16)(*l353_) & r354_)); });
            ({ i16 r356_ = 15; i8 *l355_ = &x_hidigit; *l355_ = (i8)((i16)((i16)(*l355_) & r356_)); });
            ({ i8 *l357_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r358_ = x_hexchar((i8)((i16)(x_hidigit))); *l357_ = r358_; });
            ({ i8 *l359_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r360_ = x_hexchar((i8)((i16)(x_recsum))); *l359_ = r360_; });
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            if ((i16)(x_outptr != x_outbuf)) {
                {
                    (x_g_count = (i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1));
                    ({ i16 r361_ = (i16)x_write(x_outfd, x_outbuf, (u16)(x_g_count)); x_g_index = r361_; });
                    if ((i16)(x_g_index != x_g_count)) {
                        {
                            ({ i16 r362_ = (x_wrerr = 1); x_outerr = r362_; });
                            (x_ineof = 2);
                            goto L_done;
                        }
                    }
                }
            }
            goto L_done;
        }
    }
    if ((i16)(x_outfmt == 5)) {
        {
            if ((i16)(x_hasentry == 0)) {
                {
                    ({ i8 r364_ = ({ i8 r363_ = ((*(i8 *)A(NEAR(AD(x_entryadr), 2))) = 0); (*(i8 *)A(NEAR(AD(x_entryadr), 1))) = r363_; }); (*(i8 *)A(NEAR(AD(x_entryadr), 0))) = r364_; });
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 83);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 56);
            (x_recsum = 4);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 52);
            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 2))));
            ({ i8 r366_ = x_g_char; i8 *l365_ = &x_recsum; *l365_ = (i8)((i16)((i16)(*l365_) + (i16)(r366_))); });
            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
            ({ i16 r368_ = 15; i8 *l367_ = &x_g_char; *l367_ = (i8)((i16)((i16)(*l367_) & r368_)); });
            ({ i16 r370_ = 15; i8 *l369_ = &x_hidigit; *l369_ = (i8)((i16)((i16)(*l369_) & r370_)); });
            ({ i8 *l371_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r372_ = x_hexchar((i8)((i16)(x_hidigit))); *l371_ = r372_; });
            ({ i8 *l373_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r374_ = x_hexchar((i8)((i16)(x_g_char))); *l373_ = r374_; });
            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 1))));
            ({ i8 r376_ = x_g_char; i8 *l375_ = &x_recsum; *l375_ = (i8)((i16)((i16)(*l375_) + (i16)(r376_))); });
            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
            ({ i16 r378_ = 15; i8 *l377_ = &x_g_char; *l377_ = (i8)((i16)((i16)(*l377_) & r378_)); });
            ({ i16 r380_ = 15; i8 *l379_ = &x_hidigit; *l379_ = (i8)((i16)((i16)(*l379_) & r380_)); });
            ({ i8 *l381_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r382_ = x_hexchar((i8)((i16)(x_hidigit))); *l381_ = r382_; });
            ({ i8 *l383_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r384_ = x_hexchar((i8)((i16)(x_g_char))); *l383_ = r384_; });
            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 0))));
            ({ i8 r386_ = x_g_char; i8 *l385_ = &x_recsum; *l385_ = (i8)((i16)((i16)(*l385_) + (i16)(r386_))); });
            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
            ({ i16 r388_ = 15; i8 *l387_ = &x_g_char; *l387_ = (i8)((i16)((i16)(*l387_) & r388_)); });
            ({ i16 r390_ = 15; i8 *l389_ = &x_hidigit; *l389_ = (i8)((i16)((i16)(*l389_) & r390_)); });
            ({ i8 *l391_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r392_ = x_hexchar((i8)((i16)(x_hidigit))); *l391_ = r392_; });
            ({ i8 *l393_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r394_ = x_hexchar((i8)((i16)(x_g_char))); *l393_ = r394_; });
            (x_recsum = (i8)((i16)~(x_recsum)));
            (x_hidigit = (i8)(SHR_i16(x_recsum, (u16)(4))));
            ({ i16 r396_ = 15; i8 *l395_ = &x_recsum; *l395_ = (i8)((i16)((i16)(*l395_) & r396_)); });
            ({ i16 r398_ = 15; i8 *l397_ = &x_hidigit; *l397_ = (i8)((i16)((i16)(*l397_) & r398_)); });
            ({ i8 *l399_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r400_ = x_hexchar((i8)((i16)(x_hidigit))); *l399_ = r400_; });
            ({ i8 *l401_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r402_ = x_hexchar((i8)((i16)(x_recsum))); *l401_ = r402_; });
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            if ((i16)(x_outptr != x_outbuf)) {
                {
                    (x_g_count = (i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1));
                    ({ i16 r403_ = (i16)x_write(x_outfd, x_outbuf, (u16)(x_g_count)); x_g_index = r403_; });
                    if ((i16)(x_g_index != x_g_count)) {
                        {
                            ({ i16 r404_ = (x_wrerr = 1); x_outerr = r404_; });
                            (x_ineof = 2);
                            goto L_done;
                        }
                    }
                }
            }
            goto L_done;
        }
    }
    if ((i16)(x_outfmt == 6)) {
        {
            if ((i16)(x_hasentry == 0)) {
                {
                    ({ i8 r407_ = ({ i8 r406_ = ({ i8 r405_ = ((*(i8 *)A(NEAR(AD(x_entryadr), 3))) = 0); (*(i8 *)A(NEAR(AD(x_entryadr), 2))) = r405_; }); (*(i8 *)A(NEAR(AD(x_entryadr), 1))) = r406_; }); (*(i8 *)A(NEAR(AD(x_entryadr), 0))) = r407_; });
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 83);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 55);
            (x_recsum = 5);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 53);
            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 3))));
            ({ i8 r409_ = x_g_char; i8 *l408_ = &x_recsum; *l408_ = (i8)((i16)((i16)(*l408_) + (i16)(r409_))); });
            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
            ({ i16 r411_ = 15; i8 *l410_ = &x_g_char; *l410_ = (i8)((i16)((i16)(*l410_) & r411_)); });
            ({ i16 r413_ = 15; i8 *l412_ = &x_hidigit; *l412_ = (i8)((i16)((i16)(*l412_) & r413_)); });
            ({ i8 *l414_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r415_ = x_hexchar((i8)((i16)(x_hidigit))); *l414_ = r415_; });
            ({ i8 *l416_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r417_ = x_hexchar((i8)((i16)(x_g_char))); *l416_ = r417_; });
            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 2))));
            ({ i8 r419_ = x_g_char; i8 *l418_ = &x_recsum; *l418_ = (i8)((i16)((i16)(*l418_) + (i16)(r419_))); });
            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
            ({ i16 r421_ = 15; i8 *l420_ = &x_g_char; *l420_ = (i8)((i16)((i16)(*l420_) & r421_)); });
            ({ i16 r423_ = 15; i8 *l422_ = &x_hidigit; *l422_ = (i8)((i16)((i16)(*l422_) & r423_)); });
            ({ i8 *l424_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r425_ = x_hexchar((i8)((i16)(x_hidigit))); *l424_ = r425_; });
            ({ i8 *l426_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r427_ = x_hexchar((i8)((i16)(x_g_char))); *l426_ = r427_; });
            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 1))));
            ({ i8 r429_ = x_g_char; i8 *l428_ = &x_recsum; *l428_ = (i8)((i16)((i16)(*l428_) + (i16)(r429_))); });
            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
            ({ i16 r431_ = 15; i8 *l430_ = &x_g_char; *l430_ = (i8)((i16)((i16)(*l430_) & r431_)); });
            ({ i16 r433_ = 15; i8 *l432_ = &x_hidigit; *l432_ = (i8)((i16)((i16)(*l432_) & r433_)); });
            ({ i8 *l434_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r435_ = x_hexchar((i8)((i16)(x_hidigit))); *l434_ = r435_; });
            ({ i8 *l436_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r437_ = x_hexchar((i8)((i16)(x_g_char))); *l436_ = r437_; });
            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 0))));
            ({ i8 r439_ = x_g_char; i8 *l438_ = &x_recsum; *l438_ = (i8)((i16)((i16)(*l438_) + (i16)(r439_))); });
            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
            ({ i16 r441_ = 15; i8 *l440_ = &x_g_char; *l440_ = (i8)((i16)((i16)(*l440_) & r441_)); });
            ({ i16 r443_ = 15; i8 *l442_ = &x_hidigit; *l442_ = (i8)((i16)((i16)(*l442_) & r443_)); });
            ({ i8 *l444_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r445_ = x_hexchar((i8)((i16)(x_hidigit))); *l444_ = r445_; });
            ({ i8 *l446_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r447_ = x_hexchar((i8)((i16)(x_g_char))); *l446_ = r447_; });
            (x_recsum = (i8)((i16)~(x_recsum)));
            (x_hidigit = (i8)(SHR_i16(x_recsum, (u16)(4))));
            ({ i16 r449_ = 15; i8 *l448_ = &x_recsum; *l448_ = (i8)((i16)((i16)(*l448_) & r449_)); });
            ({ i16 r451_ = 15; i8 *l450_ = &x_hidigit; *l450_ = (i8)((i16)((i16)(*l450_) & r451_)); });
            ({ i8 *l452_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r453_ = x_hexchar((i8)((i16)(x_hidigit))); *l452_ = r453_; });
            ({ i8 *l454_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r455_ = x_hexchar((i8)((i16)(x_recsum))); *l454_ = r455_; });
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            if ((i16)(x_outptr != x_outbuf)) {
                {
                    (x_g_count = (i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1));
                    ({ i16 r456_ = (i16)x_write(x_outfd, x_outbuf, (u16)(x_g_count)); x_g_index = r456_; });
                    if ((i16)(x_g_index != x_g_count)) {
                        {
                            ({ i16 r457_ = (x_wrerr = 1); x_outerr = r457_; });
                            (x_ineof = 2);
                            goto L_done;
                        }
                    }
                }
            }
            goto L_done;
        }
    }
    if ((i16)(x_outfmt == 7)) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 47);
            if ((i16)(x_hasentry == 0)) {
                {
                    ({ i8 r458_ = ((*(i8 *)A(NEAR(AD(x_entryadr), 1))) = 0); (*(i8 *)A(NEAR(AD(x_entryadr), 0))) = r458_; });
                }
            }
            (x_recsum = 0);
            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 1))));
            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
            ({ i16 r460_ = 15; i8 *l459_ = &x_g_char; *l459_ = (i8)((i16)((i16)(*l459_) & r460_)); });
            ({ i16 r462_ = 15; i8 *l461_ = &x_hidigit; *l461_ = (i8)((i16)((i16)(*l461_) & r462_)); });
            ({ i16 r464_ = (i16)((i16)(x_g_char) + (i16)(x_hidigit)); i8 *l463_ = &x_recsum; *l463_ = (i8)((i16)((i16)(*l463_) + r464_)); });
            ({ i8 *l465_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r466_ = x_hexchar((i8)((i16)(x_hidigit))); *l465_ = r466_; });
            ({ i8 *l467_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r468_ = x_hexchar((i8)((i16)(x_g_char))); *l467_ = r468_; });
            (x_g_char = (*(i8 *)A(NEAR(AD(x_entryadr), 0))));
            (x_hidigit = (i8)(SHR_i16(x_g_char, (u16)(4))));
            ({ i16 r470_ = 15; i8 *l469_ = &x_g_char; *l469_ = (i8)((i16)((i16)(*l469_) & r470_)); });
            ({ i16 r472_ = 15; i8 *l471_ = &x_hidigit; *l471_ = (i8)((i16)((i16)(*l471_) & r472_)); });
            ({ i16 r474_ = (i16)((i16)(x_g_char) + (i16)(x_hidigit)); i8 *l473_ = &x_recsum; *l473_ = (i8)((i16)((i16)(*l473_) + r474_)); });
            ({ i8 *l475_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r476_ = x_hexchar((i8)((i16)(x_hidigit))); *l475_ = r476_; });
            ({ i8 *l477_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r478_ = x_hexchar((i8)((i16)(x_g_char))); *l477_ = r478_; });
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ({ i8 *l479_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r480_ = x_hexchar((i8)((i16)(SHR_i16(x_recsum, (u16)(4)) & 15))); *l479_ = r480_; });
            ({ i8 *l481_ = &(*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r482_ = x_hexchar((i8)((i16)((i16)(x_recsum) & 15))); *l481_ = r482_; });
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 48);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 13);
            ((*(i8 *)A(({ ptr *v_ = &x_outptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            if ((i16)(x_outptr != x_outbuf)) {
                {
                    (x_g_count = (i16)(((i32)LOW(x_outptr) - (i32)LOW(x_outbuf)) / 1));
                    ({ i16 r483_ = (i16)x_write(x_outfd, x_outbuf, (u16)(x_g_count)); x_g_index = r483_; });
                    if ((i16)(x_g_index != x_g_count)) {
                        {
                            ({ i16 r484_ = (x_wrerr = 1); x_outerr = r484_; });
                            (x_ineof = 2);
                            goto L_done;
                        }
                    }
                }
            }
            goto L_done;
        }
    }
    L_done:;
    ;
    return 0;
}

i16 x_outclose(void)
{
    if ((i16)(x_outfmt == 1)) {
        {
            (x_firstout = 1);
            for ((x_g_count = 0); (i16)(x_g_count != x_sectno); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_g_index = 0);
                    while ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_secdone), x_g_index)))) != 0) && (i16)(x_g_index != x_sectno))) {
                        {
                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    if ((i16)(x_g_index != x_sectno)) {
                        {
                            (x_lowsect = x_g_index);
                            if ((i16)((i16)(x_sectno - 1) != x_g_index)) {
                                {
                                    for ((x_g_index2 = (i16)(x_g_index + 1)); (i16)(x_g_index2 != x_sectno); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_secdone), x_g_index2)))) == 0)) {
                                                {
                                                    (x_borrow = 0);
                                                    (x_notzero = 0);
                                                    for ((x_g_count2 = 0); (i16)(x_g_count2 != 2); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                        {
                                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD((*(i8 (*)[2])A(NEAR(AD(x_sectseg), (x_g_index) * 2)))), x_g_count2)))));
                                                            ({ i16 r486_ = 255; u16 *l485_ = &x_itemp; *l485_ = (u16)(*l485_ & 255); });
                                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD((*(i8 (*)[2])A(NEAR(AD(x_sectseg), (x_g_index2) * 2)))), x_g_count2)))));
                                                            ({ i16 r488_ = 255; u16 *l487_ = &x_itemp2; *l487_ = (u16)(*l487_ & 255); });
                                                            (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
                                                            ({ u16 r490_ = (u16)(x_itemp & 255); i16 *l489_ = &x_notzero; *l489_ = (i16)((u16)((u16)(*l489_) | r490_)); });
                                                            if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                                {
                                                                    (x_borrow = 1);
                                                                }
                                                            }
                                                            else {
                                                                {
                                                                    (x_borrow = 0);
                                                                }
                                                            }
                                                        }
                                                    }
                                                    if ((i16)((i16)(x_notzero != 0) && (i16)(x_borrow == 0))) {
                                                        {
                                                            (x_lowsect = x_g_index2);
                                                            (x_g_index = x_g_index2);
                                                        }
                                                    }
                                                    else {
                                                        {
                                                            if ((i16)(x_notzero == 0)) {
                                                                {
                                                                    (x_borrow = 0);
                                                                    for ((x_g_count2 = 0); (i16)(x_g_count2 != 10); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                        {
                                                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectload), (x_g_index) * 10)))), x_g_count2)))));
                                                                            ({ i16 r492_ = 255; u16 *l491_ = &x_itemp; *l491_ = (u16)(*l491_ & 255); });
                                                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectload), (x_g_index2) * 10)))), x_g_count2)))));
                                                                            ({ i16 r494_ = 255; u16 *l493_ = &x_itemp2; *l493_ = (u16)(*l493_ & 255); });
                                                                            (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
                                                                            if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                                                {
                                                                                    (x_borrow = 1);
                                                                                }
                                                                            }
                                                                            else {
                                                                                {
                                                                                    (x_borrow = 0);
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                    if ((i16)(x_borrow == 0)) {
                                                                        {
                                                                            (x_lowsect = x_g_index2);
                                                                            (x_g_index = x_g_index2);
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
                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_filemark), x_lowsect)))) == 0)) {
                                {
                                    continue;
                                }
                            }
                            ({ i16 r495_ = x_openraw(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_lowsect) * 57)))), 2); (*(i16 *)A(NEAR(AD(x_tempfd), (x_lowsect) * 2))) = r495_; });
                            if ((i16)((*(i16 *)A(NEAR(AD(x_tempfd), (x_lowsect) * 2))) == (-1))) {
                                {
                                    x_printf(AD(t_output_3), (const u16[]){0, 0});
                                    ({ i16 r496_ = (x_wrerr = 1); x_outerr = r496_; });
                                    (x_ineof = 2);
                                    goto L_done;
                                }
                            }
                            if ((i16)(x_firstout == 0)) {
                                {
                                    (x_borrow = 0);
                                    for ((x_g_index4 = 0); (i16)(x_g_index4 != 10); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectload), (x_lowsect) * 10)))), x_g_index4)))));
                                            ({ i16 r498_ = 255; u16 *l497_ = &x_itemp; *l497_ = (u16)(*l497_ & 255); });
                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_lastadr), x_g_index4)))));
                                            ({ i16 r500_ = 255; u16 *l499_ = &x_itemp2; *l499_ = (u16)(*l499_ & 255); });
                                            (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
                                            ((*(i8 *)A(NEAR(AD(x_gapsize), x_g_index4))) = (i8)(x_itemp));
                                            if ((i16)((u16)(x_itemp & 256) == 256)) {
                                                {
                                                    (x_borrow = 1);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_borrow = 0);
                                                }
                                            }
                                        }
                                    }
                                    (x_ltemp3 = 0);
                                    for ((x_g_index4 = 3); (i16)(x_g_index4 >= 0); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_gapsize), x_g_index4)))));
                                            ({ i16 r502_ = 255; u16 *l501_ = &x_itemp; *l501_ = (u16)(*l501_ & 255); });
                                            (x_ltemp3 = (i32)(SHL_i32(x_ltemp3, (u16)(8)) | (i32)(x_itemp)));
                                        }
                                    }
                                    if ((i16)((*(i32 *)A(NEAR(AD(x_temppos), (x_lowsect) * 4))) == 0)) {
                                        {
                                            (x_ltemp3 = 0);
                                        }
                                    }
                                    if ((i16)(x_ltemp3 < 0)) {
                                        {
                                            x_printf(AD(t_output_4), (const u16[]){0, 0});
                                            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                            (x_wrerr = 3);
                                            goto L_done;
                                        }
                                    }
                                    (x_g_char = x_fillchar);
                                    while ((i16)(x_ltemp3 != 0)) {
                                        {
                                            ({ i16 r503_ = (i16)x_write(x_outfd, AD(x_g_char), 1); x_g_index4 = r503_; });
                                            if ((i16)(x_g_index4 != 1)) {
                                                {
                                                    x_printf(AD(t_output_5), (const u16[]){0, 0});
                                                    ({ i16 r504_ = (x_wrerr = 1); x_outerr = r504_; });
                                                    (x_ineof = 2);
                                                    goto L_done;
                                                }
                                            }
                                            ({ i32 *v_ = &x_ltemp3; i32 o_ = (*v_); (*v_) = (i32)((*v_) - 1); o_; });
                                        }
                                    }
                                }
                            }
                            for ((x_g_index4 = 0); (i16)(x_g_index4 != 10); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_lastadr), x_g_index4))) = (*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectload), (x_lowsect) * 10)))), x_g_index4))));
                                }
                            }
                            (x_inlast = 0);
                            while ((i16)(x_inlast == 0)) {
                                {
                                    ({ i16 r505_ = (i16)x_read((*(i16 *)A(NEAR(AD(x_tempfd), (x_lowsect) * 2))), (*(ptr *)A(NEAR(AD(x_tempbuf), (x_lowsect) * 4))), 512); x_g_index3 = r505_; });
                                    if ((i16)(x_g_index3 != 512)) {
                                        {
                                            (x_inlast = 1);
                                        }
                                    }
                                    ({ i16 r506_ = (i16)x_write(x_outfd, (*(ptr *)A(NEAR(AD(x_tempbuf), (x_lowsect) * 4))), (u16)(x_g_index3)); x_g_count3 = r506_; });
                                    if ((i16)(x_g_count3 != x_g_index3)) {
                                        {
                                            x_printf(AD(t_output_5), (const u16[]){0, 0});
                                            ({ i16 r507_ = (x_wrerr = 1); x_outerr = r507_; });
                                            (x_ineof = 2);
                                            goto L_done;
                                        }
                                    }
                                    (x_carry = 0);
                                    (x_ltemp3 = (i32)(x_g_index3));
                                    ({ i32 r509_ = (-1); i32 *l508_ = &x_ltemp3; *l508_ = (i32)(*l508_ & r509_); });
                                    for ((x_g_index4 = 0); (i16)(x_g_index4 != 10); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_lastadr), x_g_index4)))));
                                            ({ i16 r511_ = 255; u16 *l510_ = &x_itemp; *l510_ = (u16)(*l510_ & 255); });
                                            (x_itemp = (u16)((i32)((i32)((i32)(x_itemp) + (i32)(x_ltemp3 & 255)) + (i32)(x_carry))));
                                            ((*(i8 *)A(NEAR(AD(x_lastadr), x_g_index4))) = (i8)(x_itemp));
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
                                            ({ i16 r513_ = 8; i32 *l512_ = &x_ltemp3; *l512_ = SHR_i32(*l512_, (u16)(r513_)); });
                                        }
                                    }
                                }
                            }
                            ((*(i8 *)A(NEAR(AD(x_secdone), x_lowsect))) = 1);
                            (x_firstout = 0);
                            x_close((*(i16 *)A(NEAR(AD(x_tempfd), (x_lowsect) * 2))));
                            ({ x_delfile(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_lowsect) * 57))))); (i16)0; });
                            ((*(i8 *)A(NEAR(AD(x_filemark), x_lowsect))) = 0);
                        }
                    }
                }
            }
        }
    }
    L_done:;
    for ((x_g_count = 0); (i16)(x_g_count != 256); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_filemark), x_g_count)))) != 0)) {
                {
                    ({ x_delfile(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_g_count) * 57))))); (i16)0; });
                    ((*(i8 *)A(NEAR(AD(x_filemark), x_g_count))) = 0);
                }
            }
        }
    }
    return 0;
}

void setup_output(void)
{
}
