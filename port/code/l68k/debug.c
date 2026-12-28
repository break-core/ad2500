// Made by port/translate.py from src/l68k/debug.c
// Changes belong in that file

#include "lattice.h"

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
DATA i8 t_debug_1[] = {10, 69, 114, 114, 111, 114, 32, 87, 114, 105, 116, 105, 110, 103, 32, 68, 101, 98, 117, 103, 32, 73, 110, 102, 111, 114, 109, 97, 116, 105, 111, 110, 32, 32, 45, 32, 32, 68, 105, 115, 107, 32, 77, 97, 121, 32, 66, 101, 32, 70, 117, 108, 108, 10, 0};
extern i8 x_msgwrerr[55];
static const i8 first_msgwrerr[55] = {10, 69, 114, 114, 111, 114, 32, 87, 114, 105, 116, 105, 110, 103, 32, 68, 101, 98, 117, 103, 32, 73, 110, 102, 111, 114, 109, 97, 116, 105, 111, 110, 32, 32, 45, 32, 32, 68, 105, 115, 107, 32, 77, 97, 121, 32, 66, 101, 32, 70, 117, 108, 108, 10, 0};

i16 x_nextsym(void)
{
    i8 l_c;
    ptr l_best;
    ptr l_sp;
    i16 l_left;
    i16 l_bucket;
    i8 l_name[32];
    ptr l_bestsym;
    ({ ptr r1_ = (l_bestsym = 0); l_best = r1_; });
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
                            ({ i16 r3_ = 61; ptr *l2_ = &l_sp; *l2_ = NEAR(*l2_, r3_); });
                        }
                    } while ((i16)(({ i16 r5_ = 1; i16 *l4_ = &l_left; *l4_ = (i16)(*l4_ - r5_); }) != 0));
                }
            }
        }
    }
    goto L_found;
    L_compare:;
    (l_bestsym = l_best);
    for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r6_ = x_letter((i8)((i16)((*(i8 *)A(NEAR(l_best, x_g_count)))))); (*(i8 *)A(NEAR(AD(l_name), x_g_count))) = r6_; });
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
                                    ({ i16 r8_ = ({ i16 r7_ = (x_isabove = 0); x_isbelow = r7_; }); x_cmpcol = r8_; });
                                    while ((i16)((i16)((i16)(x_isabove == 0) && (i16)(x_isbelow == 0)) && (i16)(x_cmpcol != 32))) {
                                        {
                                            ({ i8 r9_ = x_letter((i8)((i16)((*(i8 *)A(l_sp))))); l_c = r9_; });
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
                                            ({ i16 *v_ = &x_cmpcol; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    (l_best = x_g_ptr);
                                    (l_sp = x_g_ptr2);
                                    if ((i16)(x_isabove == 0)) {
                                        {
                                            ({ ptr r10_ = (l_best = l_sp); l_bestsym = r10_; });
                                            for ((x_g_count = 0); (i16)(x_g_count != 32); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ({ i8 r11_ = x_letter((i8)((i16)((*(i8 *)A(NEAR(l_best, x_g_count)))))); (*(i8 *)A(NEAR(AD(l_name), x_g_count))) = r11_; });
                                                }
                                            }
                                            (l_best = AD(l_name));
                                        }
                                    }
                                }
                            }
                            ({ i16 r13_ = 61; ptr *l12_ = &l_sp; *l12_ = NEAR(*l12_, r13_); });
                        }
                    } while ((i16)(({ i16 r15_ = 1; i16 *l14_ = &l_left; *l14_ = (i16)(*l14_ - r15_); }) != 0));
                }
            }
        }
    }
    (l_best = l_bestsym);
    L_found:;
    (x_cursym = l_best);
    if ((i16)(x_cursym == 0)) {
        {
            (x_symfound = 0);
        }
    }
    else {
        {
            (x_symfound = 1);
            ((*(i8 *)A(NEAR(x_cursym, 48))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 48)))) | 64)));
        }
    }
    return x_symfound;
    return 0;
}

i16 x_putdbg(i8 l_c)
{
    i16 l_n;
    if ((i16)(x_dbgptr == x_dbgend)) {
        {
            ({ i16 r16_ = (i16)x_write(x_dbgfd, x_dbgbuf, 1280); l_n = r16_; });
            if ((i16)(l_n != 1280)) {
                {
                    x_printf(AD(x_msgwrerr), (const u16[]){0, 0});
                    (x_wrerr = 1);
                    goto L_done;
                }
            }
            (x_dbgptr = x_dbgbuf);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_dbgptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = l_c);
    L_done:;
    ;
    return 0;
}

i16 x_flushdbg(void)
{
    (x_g_count = (i16)(((i32)LOW(x_dbgptr) - (i32)LOW(x_dbgbuf)) / 1));
    if ((i16)(x_g_count != 0)) {
        {
            ({ i16 r17_ = (i16)x_write(x_dbgfd, x_dbgbuf, (u16)(x_g_count)); x_g_index = r17_; });
            if ((i16)(x_g_index != x_g_count)) {
                {
                    x_printf(AD(x_msgwrerr), (const u16[]){0, 0});
                    (x_wrerr = 1);
                }
            }
            else {
                {
                    (x_dbgptr = x_dbgbuf);
                }
            }
        }
    }
    return 0;
}

i16 x_dbghex(i8 l_c)
{
    x_putdbg((i8)((i16)(x_hexchar((i8)((i16)(SHR_i16(l_c, (u16)(4)) & 15))))));
    x_putdbg((i8)((i16)(x_hexchar((i8)((i16)((i16)(l_c) & 15))))));
    return 0;
}

i8 x_dbgtype(void)
{
    i8 l_type;
    if ((i16)((i16)(x_symb2f) & 1)) {
        {
            (l_type = 1);
        }
    }
    else {
        if ((i16)((i16)(x_symb2f) & 2)) {
            {
                (l_type = 2);
            }
        }
        else {
            if ((i16)((i16)(x_symb2f) & 4)) {
                {
                    (l_type = 3);
                }
            }
            else {
                if ((i16)((i16)(x_symb31) & 2)) {
                    {
                        (l_type = 4);
                    }
                }
                else {
                    if ((i16)((i16)(x_symb31) & 4)) {
                        {
                            (l_type = 5);
                        }
                    }
                    else {
                        if ((i16)((i16)(x_symb2e) & 16)) {
                            {
                                (l_type = 6);
                            }
                        }
                        else {
                            if ((i16)((i16)(x_symb2e) & 8)) {
                                {
                                    (l_type = 7);
                                }
                            }
                            else {
                                if ((i16)((i16)(x_symb2e) & 64)) {
                                    {
                                        (l_type = 8);
                                    }
                                }
                                else {
                                    if ((i16)((i16)(x_symb2d) & 12)) {
                                        {
                                            if ((i16)((i16)(x_symb2d) & 1)) {
                                                {
                                                    (l_type = 0);
                                                }
                                            }
                                            else {
                                                {
                                                    (l_type = 9);
                                                }
                                            }
                                        }
                                    }
                                    else {
                                        {
                                            (l_type = 0);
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
    return l_type;
    return 0;
}

void setup_debug(void)
{
    memcpy(&x_msgwrerr, &first_msgwrerr, sizeof first_msgwrerr);
}
