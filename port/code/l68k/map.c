// Made by port/translate.py from src/l68k/map.c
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
extern i8 x_mapmore;
extern i8 x_mapsect;
extern ptr x_savptr;
extern i16 x_savleft;
extern i16 x_savnum;
extern i16 x_mapopen;
extern i8 x_lastadr[];
extern i8 x_mapseg[];
extern i8 x_mapstart[];
extern i8 x_mapend[];
extern i8 x_mapsize[];
extern i8 x_recseg[];
extern i8 x_recadr[];
extern i8 x_wantadr[];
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
DATA i8 t_map_1[] = {42, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 32, 79, 32, 65, 32, 68, 32, 32, 32, 32, 32, 32, 77, 32, 65, 32, 80, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 42, 10, 0};
DATA i8 t_map_2[] = {42, 32, 32, 32, 32, 83, 101, 99, 116, 105, 111, 110, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 83, 116, 97, 114, 116, 105, 110, 103, 32, 65, 100, 100, 114, 101, 115, 115, 32, 32, 32, 32, 69, 110, 100, 105, 110, 103, 32, 65, 100, 100, 114, 101, 115, 115, 32, 32, 32, 32, 83, 105, 122, 101, 32, 32, 32, 32, 42, 10, 0};
DATA i8 t_map_3[] = {66, 97, 100, 32, 76, 111, 97, 100, 32, 77, 97, 112, 32, 68, 97, 116, 97, 10, 0};

i16 x_mapexe(void)
{
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    x_lstline(AD(t_map_1));
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    x_lstline(AD(t_map_2));
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    x_lstline(x_linebuf);
    for ((x_filenum = 0); (i16)(x_filenum != x_nfiles); ({ i16 *v_ = &x_filenum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
            ((*(i8 *)A(x_lineptr)) = 0);
            x_lstline(x_linebuf);
            ({ i16 r1_ = x_putfname(x_filenum); x_g_index2 = r1_; });
            while ((i16)(x_g_index2 < 75)) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                    ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            ((*(i8 *)A(x_lineptr)) = 0);
            x_lstline(x_linebuf);
            (x_sectp = (*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))));
            for ((x_g_count = 0); (i16)(x_g_count != (*(i16 *)A(NEAR(AD(x_sectcnt), (x_filenum) * 2)))); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_g_count2 = 0);
                    for ((x_g_index = 0); (i16)(x_g_index != 10); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r3_ = (*(i8 *)A(NEAR(NEAR(x_sectp, 72), x_g_index))); i16 *l2_ = &x_g_count2; *l2_ = (i16)(*l2_ | (i16)(r3_)); });
                        }
                    }
                    if ((i16)(x_g_count2 != 0)) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                            for ((x_g_index2 = 0); (i16)(x_g_index2 != 3); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            if ((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 33)))) == 1)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 45);
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            for ((x_g_index2 = 0); (i16)((i16)((*(i8 *)A(NEAR(x_sectp, x_g_index2)))) != 0); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_sectp, x_g_index2))));
                                }
                            }
                            while ((i16)((i16)((i16)(32 - x_outabyte) + 2) > x_g_index2)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            for ((x_g_index2 = 0); (i16)(x_g_index2 != x_outabyte); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(NEAR(x_sectp, 47), (i16)((i16)(x_outabyte - x_g_index2) - 1)))))));
                                }
                            }
                            for ((x_g_index2 = 0); (i16)(x_g_index2 != (i16)(19 - x_outadigs)); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            (x_carry = 0);
                            for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 47), x_g_index2)))));
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 72), x_g_index2)))));
                                    (x_itemp = (u16)((u16)((u16)(x_itemp & 255) + (u16)(x_itemp2 & 255)) + x_carry));
                                    ((*(i8 *)A(NEAR(AD(x_lastadr), x_g_index2))) = (i8)(x_itemp));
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
                            (x_borrow = 1);
                            for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_lastadr), x_g_index2)))));
                                    (x_itemp = (u16)((u16)(x_itemp & 255) - (u16)(x_borrow)));
                                    ((*(i8 *)A(NEAR(AD(x_lastadr), x_g_index2))) = (i8)(x_itemp));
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
                            for ((x_g_index2 = 0); (i16)(x_g_index2 != x_outabyte); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_lastadr), (i16)((i16)(x_outabyte - x_g_index2) - 1)))))));
                                }
                            }
                            for ((x_g_index2 = 0); (i16)(x_g_index2 != (i16)(13 - x_outadigs)); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            for ((x_g_index2 = 0); (i16)(x_g_index2 != x_outabyte); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(NEAR(x_sectp, 72), (i16)((i16)(x_outabyte - x_g_index2) - 1)))))));
                                }
                            }
                            for ((x_g_index2 = 0); (i16)(x_g_index2 != (i16)(6 - x_outabyte)); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(x_lineptr)) = 0);
                            x_lstline(x_linebuf);
                        }
                    }
                    ({ i16 r5_ = 89; ptr *l4_ = &x_sectp; *l4_ = NEAR(*l4_, r5_); });
                }
            }
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    return 0;
}

i16 x_maphex(void)
{
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    x_lstline(AD(t_map_1));
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    x_lstline(AD(t_map_2));
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    x_lstline(x_linebuf);
    (x_recnum = 0);
    (x_recptr = (*(ptr *)A(NEAR(AD(x_recblk), 0))));
    (x_recleft = 1280);
    (x_mapmore = 1);
    (x_g_index3 = 0);
    while ((i16)((i16)(x_mapmore) == 1)) {
        {
            (x_mapmore = 0);
            while ((i16)(x_g_index3 != 127)) {
                {
                    ({ i16 r6_ = (i16)(x_getrec()); x_g_index3 = r6_; });
                    ({ i16 r8_ = 255; i16 *l7_ = &x_g_index3; *l7_ = (i16)(*l7_ & r8_); });
                    switch (x_g_index3) {
                        {
                            case 1:;
                            if ((i16)((i16)(x_mapmore) != 0)) {
                                {
                                    (x_g_index3 = 127);
                                    break;
                                }
                            }
                            (x_g_index = 0);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                            do {
                                {
                                    ({ i8 r9_ = x_getrec(); x_g_byte = r9_; });
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_byte);
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            } while ((i16)((i16)(x_g_byte) != 0));
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                            while ((i16)(x_g_index != 75)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(x_lineptr)) = 0);
                            x_lstline(x_linebuf);
                            (x_mapsect = 0);
                            (x_savptr = x_recptr);
                            (x_savleft = x_recleft);
                            (x_savnum = x_recnum);
                            break;
                            case 2:;
                            ({ i8 r10_ = x_getrec(); x_g_byte = r10_; });
                            if ((i16)((i16)(x_g_byte) != (i16)(x_mapsect))) {
                                {
                                    (x_itemp = (u16)(x_g_byte));
                                    ({ i16 r12_ = 255; u16 *l11_ = &x_itemp; *l11_ = (u16)(*l11_ & 255); });
                                    (x_itemp2 = (u16)(x_mapsect));
                                    ({ i16 r14_ = 255; u16 *l13_ = &x_itemp2; *l13_ = (u16)(*l13_ & 255); });
                                    if ((i16)(x_itemp > x_itemp2)) {
                                        {
                                            (x_mapmore = 1);
                                        }
                                    }
                                    (x_g_byte = (-1));
                                    while ((i16)((i16)(x_g_byte) != 0)) {
                                        {
                                            ({ i8 r15_ = x_getrec(); x_g_byte = r15_; });
                                        }
                                    }
                                    ({ i8 r16_ = x_getrec(); x_g_byte = r16_; });
                                    if ((i16)((i16)(x_g_byte) != 3)) {
                                        {
                                            goto L_bad;
                                        }
                                    }
                                    (x_g_index = 0);
                                    while ((i16)(x_g_index != x_outabyte)) {
                                        {
                                            ({ i8 r17_ = x_getrec(); x_g_byte = r17_; });
                                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ({ i8 r18_ = x_getrec(); x_g_byte = r18_; });
                                    if ((i16)((i16)(x_g_byte) != 4)) {
                                        {
                                            goto L_bad;
                                        }
                                    }
                                    (x_g_index = 0);
                                    while ((i16)(x_g_index != x_outabyte)) {
                                        {
                                            ({ i8 r19_ = x_getrec(); x_g_byte = r19_; });
                                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    break;
                                }
                            }
                            (x_g_index = 0);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                            ({ i8 r20_ = x_getrec(); x_g_byte = r20_; });
                            if ((i16)((i16)(x_g_byte) == 45)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 45);
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_byte);
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            do {
                                {
                                    ({ i8 r21_ = x_getrec(); x_g_byte = r21_; });
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_byte);
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            } while ((i16)((i16)(x_g_byte) != 0));
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                            while ((i16)((i16)((i16)(32 - x_outabyte) + 2) > x_g_index)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ({ i8 r22_ = x_getrec(); x_g_byte = r22_; });
                            if ((i16)((i16)(x_g_byte) != 3)) {
                                {
                                    goto L_bad;
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ({ i8 r23_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_mapstart), (i16)((i16)(x_outabyte - 1) - x_g_index)))) = r23_; });
                                }
                            }
                            ({ i8 r24_ = x_getrec(); x_g_byte = r24_; });
                            if ((i16)((i16)(x_g_byte) != 4)) {
                                {
                                    goto L_bad;
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ({ i8 r25_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_mapend), (i16)((i16)(x_outabyte - 1) - x_g_index)))) = r25_; });
                                }
                            }
                            (x_g_index4 = 0);
                            while ((i16)((i16)(x_g_index4 != 127) && (i16)(x_g_index4 != 1))) {
                                {
                                    ({ i16 r26_ = (i16)(x_getrec()); x_g_index4 = r26_; });
                                    ({ i16 r28_ = 255; i16 *l27_ = &x_g_index4; *l27_ = (i16)(*l27_ & r28_); });
                                    switch (x_g_index4) {
                                        {
                                            case 1:;
                                            break;
                                            case 127:;
                                            break;
                                            case 3:;
                                            (x_g_index = 0);
                                            while ((i16)(x_g_index != x_outabyte)) {
                                                {
                                                    ({ i8 r29_ = x_getrec(); x_g_byte2 = r29_; });
                                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                }
                                            }
                                            break;
                                            case 4:;
                                            (x_g_index = 0);
                                            while ((i16)(x_g_index != x_outabyte)) {
                                                {
                                                    ({ i8 r30_ = x_getrec(); x_g_byte2 = r30_; });
                                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                }
                                            }
                                            break;
                                            case 2:;
                                            ({ i8 r31_ = x_getrec(); x_g_byte2 = r31_; });
                                            (x_g_byte3 = (-1));
                                            while ((i16)((i16)(x_g_byte3) != 0)) {
                                                {
                                                    ({ i8 r32_ = x_getrec(); x_g_byte3 = r32_; });
                                                }
                                            }
                                            ({ i8 r33_ = x_getrec(); x_g_byte3 = r33_; });
                                            if ((i16)((i16)(x_g_byte3) != 3)) {
                                                {
                                                    goto L_bad;
                                                }
                                            }
                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ({ i8 r34_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_recadr), (i16)((i16)(x_outabyte - 1) - x_g_index)))) = r34_; });
                                                }
                                            }
                                            if ((i16)((i16)(x_g_byte2) == (i16)(x_mapsect))) {
                                                {
                                                    (x_carry = 1);
                                                    for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                        {
                                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_mapend), x_g_index)))));
                                                            ({ i16 r36_ = 255; u16 *l35_ = &x_itemp; *l35_ = (u16)(*l35_ & 255); });
                                                            ({ u16 r38_ = x_carry; u16 *l37_ = &x_itemp; *l37_ = (u16)(*l37_ + r38_); });
                                                            ((*(i8 *)A(NEAR(AD(x_wantadr), x_g_index))) = (i8)(x_itemp));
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
                                                    ({ i8 r39_ = x_getrec(); x_g_byte2 = r39_; });
                                                    if ((i16)((i16)(x_g_byte2) != 4)) {
                                                        {
                                                            goto L_bad;
                                                        }
                                                    }
                                                    (x_differs = 0);
                                                    for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                        {
                                                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_recadr), x_g_index)))) != (i16)((*(i8 *)A(NEAR(AD(x_wantadr), x_g_index)))))) {
                                                                {
                                                                    (x_differs = 1);
                                                                }
                                                            }
                                                        }
                                                    }
                                                    if ((i16)(x_differs == 0)) {
                                                        {
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ({ i8 r40_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_mapend), (i16)((i16)(x_outabyte - 1) - x_g_index)))) = r40_; });
                                                                }
                                                            }
                                                        }
                                                    }
                                                    else {
                                                        {
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapstart), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(19 - x_outadigs)); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapend), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(13 - x_outadigs)); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                                }
                                                            }
                                                            (x_borrow = 0);
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_mapstart), x_g_index)))));
                                                                    ({ i16 r42_ = 255; u16 *l41_ = &x_itemp; *l41_ = (u16)(*l41_ & 255); });
                                                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_mapend), x_g_index)))));
                                                                    ({ i16 r44_ = 255; u16 *l43_ = &x_itemp2; *l43_ = (u16)(*l43_ & 255); });
                                                                    (x_itemp = (u16)((u16)(x_itemp2 - x_itemp) - (u16)(x_borrow)));
                                                                    ((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index))) = (i8)(x_itemp));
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
                                                            (x_carry = 1);
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index)))));
                                                                    ({ i16 r46_ = 255; u16 *l45_ = &x_itemp; *l45_ = (u16)(*l45_ & 255); });
                                                                    ({ u16 r48_ = x_carry; u16 *l47_ = &x_itemp; *l47_ = (u16)(*l47_ + r48_); });
                                                                    ((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index))) = (i8)(x_itemp));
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
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapsize), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(6 - x_outabyte)); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                                }
                                                            }
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                                                            x_lstline(x_linebuf);
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                                                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(38 - x_outabyte)); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(NEAR(AD(x_mapstart), x_g_index))) = (*(i8 *)A(NEAR(AD(x_recadr), x_g_index))));
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ({ i8 r49_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_mapend), (i16)((i16)(x_outabyte - 1) - x_g_index)))) = r49_; });
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                            break;
                                        }
                                    }
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapstart), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(19 - x_outadigs)); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapend), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(13 - x_outadigs)); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            (x_borrow = 0);
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_mapstart), x_g_index)))));
                                    ({ i16 r51_ = 255; u16 *l50_ = &x_itemp; *l50_ = (u16)(*l50_ & 255); });
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_mapend), x_g_index)))));
                                    ({ i16 r53_ = 255; u16 *l52_ = &x_itemp2; *l52_ = (u16)(*l52_ & 255); });
                                    (x_itemp = (u16)((u16)(x_itemp2 - x_itemp) - (u16)(x_borrow)));
                                    ((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index))) = (i8)(x_itemp));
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
                            (x_carry = 1);
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index)))));
                                    ({ i16 r55_ = 255; u16 *l54_ = &x_itemp; *l54_ = (u16)(*l54_ & 255); });
                                    ({ u16 r57_ = x_carry; u16 *l56_ = &x_itemp; *l56_ = (u16)(*l56_ + r57_); });
                                    ((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index))) = (i8)(x_itemp));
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
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapsize), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(6 - x_outabyte)); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                            x_lstline(x_linebuf);
                            ({ i16 r59_ = 1; i8 *l58_ = &x_mapsect; *l58_ = (i8)((i16)((i16)(*l58_) + r59_)); });
                            (x_recptr = x_savptr);
                            (x_recleft = x_savleft);
                            (x_recnum = x_savnum);
                            break;
                            case 127:;
                            break;
                        }
                    }
                    if ((i16)(x_memerr == 1)) {
                        {
                            goto L_done;
                        }
                    }
                }
            }
            if ((i16)((i16)(x_mapmore) == 1)) {
                {
                    ({ i16 r61_ = 1; i8 *l60_ = &x_mapsect; *l60_ = (i8)((i16)((i16)(*l60_) + r61_)); });
                    (x_recptr = x_savptr);
                    (x_recleft = x_savleft);
                    (x_recnum = x_savnum);
                    (x_g_index3 = 0);
                }
            }
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    goto L_done;
    L_bad:;
    x_printf(AD(t_map_3), (const u16[]){0, 0});
    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    (x_ineof = 1);
    L_done:;
    ;
    return 0;
}

i16 x_mapxhex(void)
{
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    x_lstline(AD(t_map_1));
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    x_lstline(AD(t_map_2));
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    x_lstline(x_linebuf);
    (x_recnum = 0);
    (x_recptr = (*(ptr *)A(NEAR(AD(x_recblk), 0))));
    (x_recleft = 1280);
    (x_mapmore = 1);
    (x_g_index3 = 0);
    while ((i16)((i16)(x_mapmore) == 1)) {
        {
            (x_mapmore = 0);
            while ((i16)(x_g_index3 != 127)) {
                {
                    ({ i16 r62_ = (i16)(x_getrec()); x_g_index3 = r62_; });
                    ({ i16 r64_ = 255; i16 *l63_ = &x_g_index3; *l63_ = (i16)(*l63_ & r64_); });
                    switch (x_g_index3) {
                        {
                            case 1:;
                            if ((i16)((i16)(x_mapmore) != 0)) {
                                {
                                    (x_g_index3 = 127);
                                    break;
                                }
                            }
                            (x_g_index = 0);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                            do {
                                {
                                    ({ i8 r65_ = x_getrec(); x_g_byte = r65_; });
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_byte);
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            } while ((i16)((i16)(x_g_byte) != 0));
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                            while ((i16)(x_g_index != 75)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(x_lineptr)) = 0);
                            x_lstline(x_linebuf);
                            (x_mapsect = 0);
                            (x_savptr = x_recptr);
                            (x_savleft = x_recleft);
                            (x_savnum = x_recnum);
                            break;
                            case 2:;
                            ({ i8 r66_ = x_getrec(); x_g_byte = r66_; });
                            if ((i16)((i16)(x_g_byte) != (i16)(x_mapsect))) {
                                {
                                    (x_itemp = (u16)(x_g_byte));
                                    ({ i16 r68_ = 255; u16 *l67_ = &x_itemp; *l67_ = (u16)(*l67_ & 255); });
                                    (x_itemp2 = (u16)(x_mapsect));
                                    ({ i16 r70_ = 255; u16 *l69_ = &x_itemp2; *l69_ = (u16)(*l69_ & 255); });
                                    if ((i16)(x_itemp > x_itemp2)) {
                                        {
                                            (x_mapmore = 1);
                                        }
                                    }
                                    (x_g_byte = (-1));
                                    while ((i16)((i16)(x_g_byte) != 0)) {
                                        {
                                            ({ i8 r71_ = x_getrec(); x_g_byte = r71_; });
                                        }
                                    }
                                    ({ i8 r72_ = x_getrec(); x_g_byte = r72_; });
                                    if ((i16)((i16)(x_g_byte) != 3)) {
                                        {
                                            goto L_bad;
                                        }
                                    }
                                    (x_g_index = 0);
                                    while ((i16)(x_g_index != (i16)(x_outabyte + x_outsbyte))) {
                                        {
                                            ({ i8 r73_ = x_getrec(); x_g_byte = r73_; });
                                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ({ i8 r74_ = x_getrec(); x_g_byte = r74_; });
                                    if ((i16)((i16)(x_g_byte) != 4)) {
                                        {
                                            goto L_bad;
                                        }
                                    }
                                    (x_g_index = 0);
                                    while ((i16)(x_g_index != x_outabyte)) {
                                        {
                                            ({ i8 r75_ = x_getrec(); x_g_byte = r75_; });
                                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    break;
                                }
                            }
                            (x_g_index = 0);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                            ({ i8 r76_ = x_getrec(); x_g_byte = r76_; });
                            if ((i16)((i16)(x_g_byte) == 45)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 45);
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_byte);
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            do {
                                {
                                    ({ i8 r77_ = x_getrec(); x_g_byte = r77_; });
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_byte);
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            } while ((i16)((i16)(x_g_byte) != 0));
                            ({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                            while ((i16)((i16)((i16)(32 - (i16)(x_outabyte + x_outsbyte)) + 2) > x_g_index)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ({ i8 r78_ = x_getrec(); x_g_byte = r78_; });
                            if ((i16)((i16)(x_g_byte) != 3)) {
                                {
                                    goto L_bad;
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != x_outsbyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ({ i8 r79_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_mapseg), (i16)((i16)(x_outsbyte - 1) - x_g_index)))) = r79_; });
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ({ i8 r80_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_mapstart), (i16)((i16)(x_outabyte - 1) - x_g_index)))) = r80_; });
                                }
                            }
                            ({ i8 r81_ = x_getrec(); x_g_byte = r81_; });
                            if ((i16)((i16)(x_g_byte) != 4)) {
                                {
                                    goto L_bad;
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ({ i8 r82_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_mapend), (i16)((i16)(x_outabyte - 1) - x_g_index)))) = r82_; });
                                }
                            }
                            (x_g_index4 = 0);
                            while ((i16)((i16)(x_g_index4 != 127) && (i16)(x_g_index4 != 1))) {
                                {
                                    ({ i16 r83_ = (i16)(x_getrec()); x_g_index4 = r83_; });
                                    ({ i16 r85_ = 255; i16 *l84_ = &x_g_index4; *l84_ = (i16)(*l84_ & r85_); });
                                    switch (x_g_index4) {
                                        {
                                            case 1:;
                                            break;
                                            case 127:;
                                            break;
                                            case 3:;
                                            (x_g_index = 0);
                                            while ((i16)(x_g_index != (i16)(x_outabyte + x_outsbyte))) {
                                                {
                                                    ({ i8 r86_ = x_getrec(); x_g_byte2 = r86_; });
                                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                }
                                            }
                                            break;
                                            case 4:;
                                            (x_g_index = 0);
                                            while ((i16)(x_g_index != x_outabyte)) {
                                                {
                                                    ({ i8 r87_ = x_getrec(); x_g_byte2 = r87_; });
                                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                }
                                            }
                                            break;
                                            case 2:;
                                            ({ i8 r88_ = x_getrec(); x_g_byte2 = r88_; });
                                            (x_g_byte3 = (-1));
                                            while ((i16)((i16)(x_g_byte3) != 0)) {
                                                {
                                                    ({ i8 r89_ = x_getrec(); x_g_byte3 = r89_; });
                                                }
                                            }
                                            ({ i8 r90_ = x_getrec(); x_g_byte3 = r90_; });
                                            if ((i16)((i16)(x_g_byte3) != 3)) {
                                                {
                                                    goto L_bad;
                                                }
                                            }
                                            for ((x_g_index = 0); (i16)(x_g_index != x_outsbyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ({ i8 r91_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_recseg), (i16)((i16)(x_outsbyte - 1) - x_g_index)))) = r91_; });
                                                }
                                            }
                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ({ i8 r92_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_recadr), (i16)((i16)(x_outabyte - 1) - x_g_index)))) = r92_; });
                                                }
                                            }
                                            if ((i16)((i16)(x_g_byte2) == (i16)(x_mapsect))) {
                                                {
                                                    (x_carry = 1);
                                                    for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                        {
                                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_mapend), x_g_index)))));
                                                            ({ i16 r94_ = 255; u16 *l93_ = &x_itemp; *l93_ = (u16)(*l93_ & 255); });
                                                            ({ u16 r96_ = x_carry; u16 *l95_ = &x_itemp; *l95_ = (u16)(*l95_ + r96_); });
                                                            ((*(i8 *)A(NEAR(AD(x_wantadr), x_g_index))) = (i8)(x_itemp));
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
                                                    ({ i8 r97_ = x_getrec(); x_g_byte2 = r97_; });
                                                    if ((i16)((i16)(x_g_byte2) != 4)) {
                                                        {
                                                            goto L_bad;
                                                        }
                                                    }
                                                    (x_differs = 0);
                                                    for ((x_g_index = 0); (i16)(x_g_index != x_outsbyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                        {
                                                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_recseg), x_g_index)))) != (i16)((*(i8 *)A(NEAR(AD(x_mapseg), x_g_index)))))) {
                                                                {
                                                                    (x_differs = 1);
                                                                }
                                                            }
                                                        }
                                                    }
                                                    for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                        {
                                                            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_recadr), x_g_index)))) != (i16)((*(i8 *)A(NEAR(AD(x_wantadr), x_g_index)))))) {
                                                                {
                                                                    (x_differs = 1);
                                                                }
                                                            }
                                                        }
                                                    }
                                                    if ((i16)(x_differs == 0)) {
                                                        {
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ({ i8 r98_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_mapend), (i16)((i16)(x_outabyte - 1) - x_g_index)))) = r98_; });
                                                                }
                                                            }
                                                        }
                                                    }
                                                    else {
                                                        {
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outsbyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapseg), (i16)((i16)(x_outsbyte - 1) - x_g_index)))))));
                                                                }
                                                            }
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapstart), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(17 - (i16)(x_outadigs + x_outsdigs))); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outsbyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapseg), (i16)((i16)(x_outsbyte - 1) - x_g_index)))))));
                                                                }
                                                            }
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapend), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(15 - (i16)(x_outadigs + x_outsdigs))); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                                }
                                                            }
                                                            (x_borrow = 0);
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_mapstart), x_g_index)))));
                                                                    ({ i16 r100_ = 255; u16 *l99_ = &x_itemp; *l99_ = (u16)(*l99_ & 255); });
                                                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_mapend), x_g_index)))));
                                                                    ({ i16 r102_ = 255; u16 *l101_ = &x_itemp2; *l101_ = (u16)(*l101_ & 255); });
                                                                    (x_itemp = (u16)((u16)(x_itemp2 - x_itemp) - (u16)(x_borrow)));
                                                                    ((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index))) = (i8)(x_itemp));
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
                                                            (x_carry = 1);
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index)))));
                                                                    ({ i16 r104_ = 255; u16 *l103_ = &x_itemp; *l103_ = (u16)(*l103_ & 255); });
                                                                    ({ u16 r106_ = x_carry; u16 *l105_ = &x_itemp; *l105_ = (u16)(*l105_ + r106_); });
                                                                    ((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index))) = (i8)(x_itemp));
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
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapsize), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(6 - x_outabyte)); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                                }
                                                            }
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                                                            x_lstline(x_linebuf);
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                                                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(38 - (i16)(x_outabyte + x_outsbyte))); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outsbyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(NEAR(AD(x_mapseg), x_g_index))) = (*(i8 *)A(NEAR(AD(x_recseg), x_g_index))));
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ((*(i8 *)A(NEAR(AD(x_mapstart), x_g_index))) = (*(i8 *)A(NEAR(AD(x_recadr), x_g_index))));
                                                                }
                                                            }
                                                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                {
                                                                    ({ i8 r107_ = x_getrec(); (*(i8 *)A(NEAR(AD(x_mapend), (i16)((i16)(x_outabyte - 1) - x_g_index)))) = r107_; });
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                            break;
                                        }
                                    }
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != x_outsbyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapseg), (i16)((i16)(x_outsbyte - 1) - x_g_index)))))));
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapstart), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(17 - (i16)(x_outadigs + x_outsdigs))); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != x_outsbyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapseg), (i16)((i16)(x_outsbyte - 1) - x_g_index)))))));
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 58);
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapend), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(15 - (i16)(x_outadigs + x_outsdigs))); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            (x_borrow = 0);
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_mapstart), x_g_index)))));
                                    ({ i16 r109_ = 255; u16 *l108_ = &x_itemp; *l108_ = (u16)(*l108_ & 255); });
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_mapend), x_g_index)))));
                                    ({ i16 r111_ = 255; u16 *l110_ = &x_itemp2; *l110_ = (u16)(*l110_ & 255); });
                                    (x_itemp = (u16)((u16)(x_itemp2 - x_itemp) - (u16)(x_borrow)));
                                    ((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index))) = (i8)(x_itemp));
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
                            (x_carry = 1);
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index)))));
                                    ({ i16 r113_ = 255; u16 *l112_ = &x_itemp; *l112_ = (u16)(*l112_ & 255); });
                                    ({ u16 r115_ = x_carry; u16 *l114_ = &x_itemp; *l114_ = (u16)(*l114_ + r115_); });
                                    ((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index))) = (i8)(x_itemp));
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
                            for ((x_g_index = 0); (i16)(x_g_index != x_outabyte); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    x_puthex((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapsize), (i16)((i16)(x_outabyte - 1) - x_g_index)))))));
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != (i16)(6 - x_outabyte)); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
                            x_lstline(x_linebuf);
                            ({ i16 r117_ = 1; i8 *l116_ = &x_mapsect; *l116_ = (i8)((i16)((i16)(*l116_) + r117_)); });
                            (x_recptr = x_savptr);
                            (x_recleft = x_savleft);
                            (x_recnum = x_savnum);
                            break;
                            case 127:;
                            break;
                        }
                    }
                    if ((i16)(x_memerr == 1)) {
                        {
                            goto L_done;
                        }
                    }
                }
            }
            if ((i16)((i16)(x_mapmore) == 1)) {
                {
                    ({ i16 r119_ = 1; i8 *l118_ = &x_mapsect; *l118_ = (i8)((i16)((i16)(*l118_) + r119_)); });
                    (x_recptr = x_savptr);
                    (x_recleft = x_savleft);
                    (x_recnum = x_savnum);
                    (x_g_index3 = 0);
                }
            }
        }
    }
    for ((x_g_count = 0); (i16)(x_g_count != 78); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 42);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
    ((*(i8 *)A(x_lineptr)) = 0);
    x_lstline(x_linebuf);
    goto L_done;
    L_bad:;
    x_printf(AD(t_map_3), (const u16[]){0, 0});
    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    (x_ineof = 1);
    L_done:;
    ;
    return 0;
}

i16 x_putrec(i8 l_c)
{
    if ((i16)(x_recleft == 0)) {
        {
            (x_ltemp = 1290);
            ({ ptr r120_ = x_alloc(x_ltemp); x_recptr = r120_; });
            if ((i16)(x_memerr == 1)) {
                {
                    goto L_nomem;
                }
            }
            ({ i16 *v_ = &x_recnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            ((*(ptr *)A(NEAR(AD(x_recblk), (x_recnum) * 4))) = x_recptr);
            (x_recleft = 1280);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_recptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = l_c);
    ({ i16 *v_ = &x_recleft; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
    L_nomem:;
    ;
    return 0;
}

i8 x_getrec(void)
{
    i8 l_c;
    ({ i8 r121_ = (*(i8 *)A(({ ptr *v_ = &x_recptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); l_c = r121_; });
    ({ i16 *v_ = &x_recleft; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
    if ((i16)(x_recleft == 0)) {
        {
            ({ i16 *v_ = &x_recnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_recptr = (*(ptr *)A(NEAR(AD(x_recblk), (x_recnum) * 4))));
            (x_recleft = 1280);
        }
    }
    return l_c;
    return 0;
}

i16 x_puthex(i8 l_c)
{
    ({ i8 *l122_ = &(*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r123_ = x_hexchar((i8)((i16)(SHR_i16(l_c, (u16)(4)) & 15))); *l122_ = r123_; });
    ({ i8 *l124_ = &(*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 r125_ = x_hexchar((i8)((i16)((i16)(l_c) & 15))); *l124_ = r125_; });
    return 0;
}

void setup_map(void)
{
}
