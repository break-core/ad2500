// Made by port/translate.py from src/l68k/util.c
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
DATA i8 t_util_1[] = {37, 99, 0};
DATA i8 t_util_2[] = {10, 77, 97, 120, 105, 109, 117, 109, 32, 78, 117, 109, 98, 101, 114, 32, 111, 102, 32, 68, 105, 102, 102, 101, 114, 101, 110, 116, 32, 83, 101, 99, 116, 105, 111, 110, 115, 32, 40, 37, 100, 41, 32, 69, 120, 99, 101, 101, 100, 101, 100, 46, 32, 32, 76, 105, 110, 107, 32, 84, 101, 114, 109, 105, 110, 97, 116, 101, 100, 46, 10, 10, 0};
extern i8 x_flag03b8;
static const i8 first_flag03b8 = 0;
extern i8 x_hostdos;
static const i8 first_hostdos = 0;
extern i8 x_hostvms;
static const i8 first_hostvms = 0;
extern i8 x_flag03bb;
static const i8 first_flag03bb = 0;
extern i8 x_flag03bc;
static const i8 first_flag03bc = 0;
extern i8 x_flag03bd;
static const i8 first_flag03bd = 0;
extern i8 x_nosymtab;
static const i8 first_nosymtab = 0;
extern i8 x_formfeed;
static const i8 first_formfeed = 0;
extern i16 x_nblocks;
static const i16 first_nblocks = 0;
extern i8 x_fmtchar[3];
static const i8 first_fmtchar[3] = {37, 99, 0};

i16 x_readline(ptr l_s)
{
    i16 l_ret;
    (l_ret = 0);
    if ((i16)((i16)(x_fromargs) == 1)) {
        {
            if ((i16)((i16)(x_argp != 0) && (i16)((i16)((*(i8 *)A(x_argp))) != 45))) {
                {
                    while ((i16)((i16)((*(i8 *)A(x_argp))) != 0)) {
                        {
                            ({ i8 r2_ = (*(i8 *)A(({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l1_ = &(*(i8 *)A(({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l1_ = r2_; });
                        }
                    }
                    (x_argp = (*(ptr *)A(x_argvec)));
                    ({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; });
                }
            }
        }
    }
    else {
        if ((i16)((i16)(x_fromfile) == 1)) {
            {
                while ((i16)((i16)((*(i8 *)A(x_cmdptr))) == 42)) {
                    {
                        while ((i16)((i16)((i16)((i16)((*(i8 *)A(x_cmdptr))) != 13) && (i16)((i16)((*(i8 *)A(x_cmdptr))) != 10)) && (i16)((i16)((*(i8 *)A(x_cmdptr))) != 0))) {
                            {
                                ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            }
                        }
                        if ((i16)((i16)((*(i8 *)A(x_cmdptr))) == 13)) {
                            {
                                ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            }
                        }
                        if ((i16)((i16)((*(i8 *)A(x_cmdptr))) == 10)) {
                            {
                                ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            }
                        }
                    }
                }
                if ((i16)((i16)((*(i8 *)A(x_cmdptr))) == 95)) {
                    {
                        ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    }
                }
                while ((i16)((i16)((i16)((i16)((*(i8 *)A(x_cmdptr))) != 13) && (i16)((i16)((*(i8 *)A(x_cmdptr))) != 10)) && (i16)((i16)((*(i8 *)A(x_cmdptr))) != 0))) {
                    {
                        ((*(i8 *)A(({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(x_cmdptr)));
                        if ((i16)((i16)(x_quiet) == 0)) {
                            {
                                x_fputc((i16)((*(i8 *)A(x_cmdptr))), AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                            }
                        }
                        ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    }
                }
                if ((i16)((i16)((*(i8 *)A(x_cmdptr))) == 13)) {
                    {
                        ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    }
                }
                if ((i16)((i16)((*(i8 *)A(x_cmdptr))) == 10)) {
                    {
                        ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    }
                }
                if ((i16)((i16)(x_quiet) == 0)) {
                    {
                        x_fputc(10, AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 2)))));
                    }
                }
            }
        }
        else {
            {
                while ((i16)((i16)(({ i8 r3_ = (i8)(x_fgetc(AD((*(struct S__iobuf *)A(NEAR(AD(x__iob), 0)))))); x_g_char = r3_; })) != 10)) {
                    {
                        if ((i16)((i16)((i16)(x_g_char) != 32) && (i16)((i16)(x_g_char) != 9))) {
                            {
                                ((*(i8 *)A(({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_char);
                            }
                        }
                    }
                }
            }
        }
    }
    ((*(i8 *)A(l_s)) = 10);
    ((*(i8 *)A(NEAR(l_s, 1))) = 0);
    return l_ret;
    return 0;
}

i16 x_upcase(ptr l_s)
{
    while ((i16)((i16)((i16)((*(i8 *)A(l_s))) != 0) && (i16)((i16)((*(i8 *)A(l_s))) != 10))) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(l_s))) >= 97) && (i16)((i16)((*(i8 *)A(l_s))) <= 122))) {
                {
                    ({ i16 r5_ = 32; i8 *l4_ = &(*(i8 *)A(l_s)); *l4_ = (i8)((i16)((i16)(*l4_) - r5_)); });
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
            ({ i16 r7_ = 32; i8 *l6_ = &l_c; *l6_ = (i8)((i16)((i16)(*l6_) - r7_)); });
        }
    }
    return l_c;
    return 0;
}

i16 x_skipws(ptr l_s)
{
    while ((i16)((i16)((i16)((*(i8 *)A(l_s))) == 32) || (i16)((i16)((*(i8 *)A(l_s))) == 9))) {
        {
            ({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    return 0;
}

i16 x_lstline(ptr l_s)
{
    i16 l_i;
    if ((i16)((i16)(x_lstflags) & 1)) {
        {
            for ((l_i = 0); (i16)((i16)((*(i8 *)A(NEAR(l_s, l_i)))) != 0); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    if ((i16)((i16)((*(i8 *)A(NEAR(l_s, l_i)))) != 12)) {
                        {
                            x_printf(AD(x_fmtchar), (const u16[]){(u16)((u32)((i16)((*(i8 *)A(NEAR(l_s, l_i)))))), 0, 0});
                        }
                    }
                    else {
                        {
                            x_printf(AD(x_fmtchar), (const u16[]){(u16)((u32)(10)), 0, 0});
                        }
                    }
                }
            }
        }
    }
    if ((i16)((i16)(x_lstflags) & 4)) {
        {
            x_lstout(l_s);
        }
    }
    (x_lineptr = x_linebuf);
    return 0;
}

i16 x_lstout(ptr l_s)
{
    i16 l_n;
    while ((i16)((i16)((*(i8 *)A(l_s))) != 0)) {
        {
            if ((i16)((i16)((*(i8 *)A(l_s))) == 10)) {
                {
                    ({ i16 r8_ = x_lstcrlf(x_lstptr); l_n = r8_; });
                    ({ i16 r10_ = l_n; ptr *l9_ = &x_lstptr; *l9_ = NEAR(*l9_, r10_); });
                    ({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            else {
                {
                    ({ i8 r12_ = (*(i8 *)A(({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l11_ = &(*(i8 *)A(({ ptr *v_ = &x_lstptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l11_ = r12_; });
                }
            }
            if ((i16)(LOW(x_lstptr) >= LOW(NEAR(x_lstend, 1)))) {
                {
                    (l_n = (i16)(((i32)LOW(x_lstptr) - (i32)LOW(x_lstbuf)) / 1));
                    (i16)x_write(x_lstfd, x_lstbuf, (u16)(l_n));
                    (x_lstptr = x_lstbuf);
                }
            }
        }
    }
    return 0;
}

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
    (x_symname = l_name);
    (x_symfound = 0);
    (l_nul = 0);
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
            (x_symp = (*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, (l_hash) * 152))).m_blk), (x_blkidx) * 4))));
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
    (l_t = AD((*(struct S_sym *)A(x_symp)).m_name));
    (l_n = 32);
    L_cmpsym:;
    if (({ i8 a13_ = (l_c1 = (*(i8 *)A(l_s))); i8 b14_ = (l_c2 = (*(i8 *)A(l_t))); (i16)((i16)(a13_) != (i16)(b14_)); })) {
        {
            ({ ptr *v_ = &x_symp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 61); o_; });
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
            goto L_found;
        }
    }
    if ((i16)(({ i16 r18_ = 1; i16 *l17_ = &l_n; *l17_ = (i16)(*l17_ - r18_); }) == 0)) {
        {
            goto L_found;
        }
    }
    ({ ptr *v_ = &l_s; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    ({ ptr *v_ = &l_t; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    goto L_cmpsym;
    L_found:;
    (x_symfound = 1);
    (x_cursym = x_symp);
    L_notfound:;
    return x_symfound;
    return 0;
}

i8 x_readbyte(void)
{
    if ((i16)(x_inptr == x_inend)) {
        {
            if ((i16)(x_inlast != 1)) {
                {
                    ({ i16 r19_ = (i16)x_read(x_infd, x_inbuf, 8192); x_inread = r19_; });
                    if ((i16)(x_inread != 8192)) {
                        {
                            (x_inlast = 1);
                        }
                    }
                    (x_inptr = x_inbuf);
                }
            }
            else {
                {
                    ({ i16 r20_ = (x_ineof2 = 1); x_ineof = r20_; });
                    (x_inptr = x_inbuf);
                }
            }
        }
    }
    (x_g_char = (*(i8 *)A(x_inptr)));
    ({ ptr *v_ = &x_inptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
    return x_g_char;
    return 0;
}

i16 x_setaddrs(void)
{
    (x_sectno = (-1));
    for ((x_filenum = 0); (i16)(x_filenum != x_nfiles); ({ i16 *v_ = &x_filenum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_sectp = (*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))));
            for ((x_g_count = 0); (i16)(x_g_count != (*(i16 *)A(NEAR(AD(x_sectcnt), (x_filenum) * 2)))); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    if ((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 71)))) == 0)) {
                        {
                            if ((i16)(x_sectno == 256)) {
                                {
                                    x_printf(AD(t_util_2), (const u16[]){(u16)((u32)(256)), 0, 0});
                                    return 1;
                                }
                            }
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 32)))) != 0) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 34)))) & 2) == 0))) {
                                {
                                    ({ i16 r22_ = 1; i16 *l21_ = &x_sectno; *l21_ = (i16)(*l21_ + r22_); });
                                    ((*(i8 *)A(NEAR(x_sectp, 82))) = 1);
                                    ((*(i8 *)A(NEAR(x_sectp, 85))) = 1);
                                    ((*(i8 *)A(NEAR(x_sectp, 86))) = 1);
                                    ((*(i8 *)A(NEAR(x_sectp, 84))) = (i8)(x_sectno));
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 0))) = 84);
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 1))) = 69);
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 2))) = 77);
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 3))) = 80);
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 4))) = 46);
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 5))) = (*(i8 *)A(NEAR(AD(x_tmpchr), 0))));
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 6))) = (*(i8 *)A(NEAR(AD(x_tmpchr), 1))));
                                    (x_g_count2 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_tmpext), x_g_count2)))) != 0)) {
                                        {
                                            ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), (i16)(x_g_count2 + 7)))) = (*(i8 *)A(NEAR(AD(x_tmpext), x_g_count2))));
                                            ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), (i16)(x_g_count2 + 7)))) = 0);
                                    if ((i16)((i16)(({ i16 r24_ = 1; i8 *l23_ = &(*(i8 *)A(NEAR(AD(x_tmpchr), 1))); *l23_ = (i8)((i16)((i16)(*l23_) + r24_)); })) > 90)) {
                                        {
                                            ({ i16 r26_ = 1; i8 *l25_ = &(*(i8 *)A(NEAR(AD(x_tmpchr), 0))); *l25_ = (i8)((i16)((i16)(*l25_) + r26_)); });
                                            ((*(i8 *)A(NEAR(AD(x_tmpchr), 1))) = 65);
                                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_tmpchr), 0)))) > 90) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_tmpchr), 0)))) < 97))) {
                                                {
                                                    ((*(i8 *)A(NEAR(AD(x_tmpchr), 0))) = 97);
                                                }
                                            }
                                        }
                                    }
                                    (x_carry = 0);
                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 2); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 57), x_g_count3)))));
                                            ({ i16 r28_ = 255; u16 *l27_ = &x_itemp; *l27_ = (u16)(*l27_ & 255); });
                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 45), x_g_count3)))));
                                            ({ i16 r30_ = 255; u16 *l29_ = &x_itemp2; *l29_ = (u16)(*l29_ & 255); });
                                            ({ u16 r32_ = (u16)(x_itemp2 + x_carry); u16 *l31_ = &x_itemp; *l31_ = (u16)(*l31_ + r32_); });
                                            ((*(i8 *)A(NEAR(NEAR(x_sectp, 69), x_g_count3))) = (*(i8 *)A(NEAR(NEAR(x_sectp, 57), x_g_count3))));
                                            ((*(i8 *)A(NEAR(NEAR(x_sectp, 57), x_g_count3))) = (i8)(x_itemp));
                                            ((*(i8 *)A(NEAR(AD((*(i8 (*)[2])A(NEAR(AD(x_sectseg), (x_sectno) * 2)))), x_g_count3))) = (i8)(x_itemp));
                                            ((*(i8 *)A(NEAR(AD(x_nextseg), x_g_count3))) = (i8)(x_itemp));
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
                                    (x_carry = 0);
                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 47), x_g_count3)))));
                                            ({ i16 r34_ = 255; u16 *l33_ = &x_itemp; *l33_ = (u16)(*l33_ & 255); });
                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 35), x_g_count3)))));
                                            ({ i16 r36_ = 255; u16 *l35_ = &x_itemp2; *l35_ = (u16)(*l35_ & 255); });
                                            ({ u16 r38_ = (u16)(x_itemp2 + x_carry); u16 *l37_ = &x_itemp; *l37_ = (u16)(*l37_ + r38_); });
                                            ((*(i8 *)A(NEAR(NEAR(x_sectp, 59), x_g_count3))) = (*(i8 *)A(NEAR(NEAR(x_sectp, 47), x_g_count3))));
                                            ((*(i8 *)A(NEAR(NEAR(x_sectp, 47), x_g_count3))) = (i8)(x_itemp));
                                            ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectload), (x_sectno) * 10)))), x_g_count3))) = (i8)(x_itemp));
                                            ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectaddr), (x_sectno) * 10)))), x_g_count3))) = (i8)(x_itemp));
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
                                    (x_carry = 0);
                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 47), x_g_count3)))));
                                            ({ i16 r40_ = 255; u16 *l39_ = &x_itemp; *l39_ = (u16)(*l39_ & 255); });
                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 72), x_g_count3)))));
                                            ({ i16 r42_ = 255; u16 *l41_ = &x_itemp2; *l41_ = (u16)(*l41_ & 255); });
                                            ({ u16 r44_ = (u16)(x_itemp2 + x_carry); u16 *l43_ = &x_itemp; *l43_ = (u16)(*l43_ + r44_); });
                                            ((*(i8 *)A(NEAR(AD(x_nextaddr), x_g_count3))) = (i8)(x_itemp));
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
                                    ((*(i8 *)A(NEAR(AD(x_secdone), x_sectno))) = 0);
                                }
                            }
                            if ((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 34)))) != 0)) {
                                {
                                    ({ i16 r46_ = 1; i16 *l45_ = &x_sectno; *l45_ = (i16)(*l45_ + r46_); });
                                    ((*(i8 *)A(NEAR(x_sectp, 82))) = 1);
                                    ((*(i8 *)A(NEAR(x_sectp, 85))) = 1);
                                    ((*(i8 *)A(NEAR(x_sectp, 86))) = 1);
                                    ((*(i8 *)A(NEAR(x_sectp, 84))) = (i8)((i16)(x_sectno & 255)));
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 0))) = 84);
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 1))) = 69);
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 2))) = 77);
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 3))) = 80);
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 4))) = 46);
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 5))) = (*(i8 *)A(NEAR(AD(x_tmpchr), 0))));
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), 6))) = (*(i8 *)A(NEAR(AD(x_tmpchr), 1))));
                                    (x_g_count2 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_tmpext), x_g_count2)))) != 0)) {
                                        {
                                            ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), (i16)(x_g_count2 + 7)))) = (*(i8 *)A(NEAR(AD(x_tmpext), x_g_count2))));
                                            ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[57])A(NEAR(AD(x_tempname), (x_sectno) * 57)))), (i16)(x_g_count2 + 7)))) = 0);
                                    if ((i16)((i16)(({ i16 r48_ = 1; i8 *l47_ = &(*(i8 *)A(NEAR(AD(x_tmpchr), 1))); *l47_ = (i8)((i16)((i16)(*l47_) + r48_)); })) > 90)) {
                                        {
                                            ({ i16 r50_ = 1; i8 *l49_ = &(*(i8 *)A(NEAR(AD(x_tmpchr), 0))); *l49_ = (i8)((i16)((i16)(*l49_) + r50_)); });
                                            ((*(i8 *)A(NEAR(AD(x_tmpchr), 1))) = 65);
                                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_tmpchr), 0)))) > 90) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_tmpchr), 0)))) < 97))) {
                                                {
                                                    ((*(i8 *)A(NEAR(AD(x_tmpchr), 0))) = 97);
                                                }
                                            }
                                        }
                                    }
                                    (x_carry = 0);
                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 2); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 34)))) & 2) == 0)) {
                                                {
                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_nextseg), x_g_count3)))));
                                                }
                                            }
                                            else {
                                                if ((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 32)))) != 0)) {
                                                    {
                                                        (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 57), x_g_count3)))));
                                                        ((*(i8 *)A(NEAR(AD(x_loadseg), x_g_count3))) = (i8)(x_itemp));
                                                    }
                                                }
                                                else {
                                                    {
                                                        (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_loadseg), x_g_count3)))));
                                                    }
                                                }
                                            }
                                            ({ i16 r52_ = 255; u16 *l51_ = &x_itemp; *l51_ = (u16)(*l51_ & 255); });
                                            ((*(i8 *)A(NEAR(NEAR(x_sectp, 69), x_g_count3))) = (i8)(x_itemp));
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_nextseg), x_g_count3)))));
                                            ({ i16 r54_ = 255; u16 *l53_ = &x_itemp; *l53_ = (u16)(*l53_ & 255); });
                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 45), x_g_count3)))));
                                            ({ i16 r56_ = 255; u16 *l55_ = &x_itemp2; *l55_ = (u16)(*l55_ & 255); });
                                            ({ u16 r58_ = (u16)(x_itemp2 + x_carry); u16 *l57_ = &x_itemp; *l57_ = (u16)(*l57_ + r58_); });
                                            ((*(i8 *)A(NEAR(NEAR(x_sectp, 57), x_g_count3))) = (i8)(x_itemp));
                                            ((*(i8 *)A(NEAR(AD((*(i8 (*)[2])A(NEAR(AD(x_sectseg), (x_sectno) * 2)))), x_g_count3))) = (i8)(x_itemp));
                                            ((*(i8 *)A(NEAR(AD(x_nextseg), x_g_count3))) = (i8)(x_itemp));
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
                                    (x_carry = 0);
                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 34)))) & 2) == 0)) {
                                                {
                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_nextaddr), x_g_count3)))));
                                                }
                                            }
                                            else {
                                                if ((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 32)))) != 0)) {
                                                    {
                                                        (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 47), x_g_count3)))));
                                                        ((*(i8 *)A(NEAR(AD(x_loadaddr), x_g_count3))) = (i8)(x_itemp));
                                                    }
                                                }
                                                else {
                                                    {
                                                        (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_loadaddr), x_g_count3)))));
                                                    }
                                                }
                                            }
                                            ({ i16 r60_ = 255; u16 *l59_ = &x_itemp; *l59_ = (u16)(*l59_ & 255); });
                                            ((*(i8 *)A(NEAR(NEAR(x_sectp, 59), x_g_count3))) = (i8)(x_itemp));
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_nextaddr), x_g_count3)))));
                                            ({ i16 r62_ = 255; u16 *l61_ = &x_itemp; *l61_ = (u16)(*l61_ & 255); });
                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 35), x_g_count3)))));
                                            ({ i16 r64_ = 255; u16 *l63_ = &x_itemp2; *l63_ = (u16)(*l63_ & 255); });
                                            ({ u16 r66_ = (u16)(x_itemp2 + x_carry); u16 *l65_ = &x_itemp; *l65_ = (u16)(*l65_ + r66_); });
                                            ((*(i8 *)A(NEAR(NEAR(x_sectp, 47), x_g_count3))) = (i8)(x_itemp));
                                            ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectload), (x_sectno) * 10)))), x_g_count3))) = (i8)(x_itemp));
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
                                    (x_carry = 0);
                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 47), x_g_count3)))));
                                            ({ i16 r68_ = 255; u16 *l67_ = &x_itemp; *l67_ = (u16)(*l67_ & 255); });
                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 72), x_g_count3)))));
                                            ({ i16 r70_ = 255; u16 *l69_ = &x_itemp2; *l69_ = (u16)(*l69_ & 255); });
                                            ({ u16 r72_ = (u16)(x_itemp2 + x_carry); u16 *l71_ = &x_itemp; *l71_ = (u16)(*l71_ + r72_); });
                                            ((*(i8 *)A(NEAR(AD(x_nextaddr), x_g_count3))) = (i8)(x_itemp));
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
                                    if ((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 34)))) & 2)) {
                                        {
                                            (x_carry = 0);
                                            for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_loadaddr), x_g_count3)))));
                                                    ({ i16 r74_ = 255; u16 *l73_ = &x_itemp; *l73_ = (u16)(*l73_ & 255); });
                                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_sectp, 72), x_g_count3)))));
                                                    ({ i16 r76_ = 255; u16 *l75_ = &x_itemp2; *l75_ = (u16)(*l75_ & 255); });
                                                    ({ u16 r78_ = (u16)(x_itemp2 + x_carry); u16 *l77_ = &x_itemp; *l77_ = (u16)(*l77_ + r78_); });
                                                    ((*(i8 *)A(NEAR(AD(x_loadaddr), x_g_count3))) = (i8)(x_itemp));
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
                            ((*(i8 *)A(NEAR(x_sectp, 71))) = 1);
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 32)))) != 0) || (i16)((i16)((*(i8 *)A(NEAR(x_sectp, 34)))) != 0))) {
                                {
                                    (x_g_ptr = x_sectp);
                                    (x_lastfile = x_filenum);
                                    (x_differs = 0);
                                    for ((x_g_index = (i16)(x_lastfile + 1)); (i16)(x_g_index != x_nfiles); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_differs = 0);
                                            (x_g_ptr2 = (*(ptr *)A(NEAR(AD(x_sectlist), (x_g_index) * 4))));
                                            for ((x_g_index2 = 0); (i16)((i16)(x_differs == 0) && (i16)(x_g_index2 != (*(i16 *)A(NEAR(AD(x_sectcnt), (x_g_index) * 2))))); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    (x_text1 = x_g_ptr);
                                                    (x_text2 = x_g_ptr2);
                                                    if ((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr2, 71)))) != 0)) {
                                                        {
                                                            (x_differs = 1);
                                                        }
                                                    }
                                                    while ((i16)((i16)((i16)(x_differs == 0) && (i16)((i16)((*(i8 *)A(x_text1))) != 0)) && (i16)((i16)((*(i8 *)A(x_text2))) != 0))) {
                                                        {
                                                            if ((i16)((i16)((*(i8 *)A(x_text1))) != (i16)((*(i8 *)A(x_text2))))) {
                                                                {
                                                                    (x_differs = 1);
                                                                }
                                                            }
                                                            ({ ptr *v_ = &x_text1; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                            ({ ptr *v_ = &x_text2; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                                        }
                                                    }
                                                    if ((i16)((i16)((*(i8 *)A(x_text1))) != (i16)((*(i8 *)A(x_text2))))) {
                                                        {
                                                            (x_differs = 1);
                                                        }
                                                    }
                                                    if ((i16)(x_differs == 1)) {
                                                        {
                                                            ({ i16 r80_ = 89; ptr *l79_ = &x_g_ptr2; *l79_ = NEAR(*l79_, r80_); });
                                                            (x_differs = 0);
                                                        }
                                                    }
                                                    else {
                                                        {
                                                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 33)))) != 0) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr2, 34)))) & 4) != 0))) {
                                                                {
                                                                    ((*(i8 *)A(NEAR(x_g_ptr2, 33))) = 1);
                                                                }
                                                            }
                                                            if ((i16)((i16)((*(i32 *)A(NEAR(AD(x_extpos), (x_g_index) * 4))) != 0) && (i16)((i16)((*(i8 *)A(NEAR(x_sectp, 33)))) != 0))) {
                                                                {
                                                                    ((*(i8 *)A(NEAR(x_g_ptr2, 33))) = 1);
                                                                }
                                                            }
                                                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr2, 32)))) != 0) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr2, 34)))) & 2) == 0))) {
                                                                {
                                                                    ((*(i8 *)A(NEAR(x_g_ptr2, 84))) = (i8)(x_sectno));
                                                                    (x_carry = 0);
                                                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 2); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                        {
                                                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 57), x_g_count3)))));
                                                                            ({ i16 r82_ = 255; u16 *l81_ = &x_itemp; *l81_ = (u16)(*l81_ & 255); });
                                                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 45), x_g_count3)))));
                                                                            ({ i16 r84_ = 255; u16 *l83_ = &x_itemp2; *l83_ = (u16)(*l83_ & 255); });
                                                                            ({ u16 r86_ = (u16)(x_itemp2 + x_carry); u16 *l85_ = &x_itemp; *l85_ = (u16)(*l85_ + r86_); });
                                                                            ((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 69), x_g_count3))) = (*(i8 *)A(NEAR(NEAR(x_g_ptr2, 57), x_g_count3))));
                                                                            ((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 57), x_g_count3))) = (i8)(x_itemp));
                                                                            ((*(i8 *)A(NEAR(AD(x_nextseg), x_g_count3))) = (i8)(x_itemp));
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
                                                                    (x_carry = 0);
                                                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                        {
                                                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 47), x_g_count3)))));
                                                                            ({ i16 r88_ = 255; u16 *l87_ = &x_itemp; *l87_ = (u16)(*l87_ & 255); });
                                                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 35), x_g_count3)))));
                                                                            ({ i16 r90_ = 255; u16 *l89_ = &x_itemp2; *l89_ = (u16)(*l89_ & 255); });
                                                                            ({ u16 r92_ = (u16)(x_itemp2 + x_carry); u16 *l91_ = &x_itemp; *l91_ = (u16)(*l91_ + r92_); });
                                                                            ((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 59), x_g_count3))) = (*(i8 *)A(NEAR(NEAR(x_g_ptr2, 47), x_g_count3))));
                                                                            ((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 47), x_g_count3))) = (i8)(x_itemp));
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
                                                                    (x_carry = 0);
                                                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                        {
                                                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 47), x_g_count3)))));
                                                                            ({ i16 r94_ = 255; u16 *l93_ = &x_itemp; *l93_ = (u16)(*l93_ & 255); });
                                                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 72), x_g_count3)))));
                                                                            ({ i16 r96_ = 255; u16 *l95_ = &x_itemp2; *l95_ = (u16)(*l95_ & 255); });
                                                                            ({ u16 r98_ = (u16)(x_itemp2 + x_carry); u16 *l97_ = &x_itemp; *l97_ = (u16)(*l97_ + r98_); });
                                                                            ((*(i8 *)A(NEAR(AD(x_nextaddr), x_g_count3))) = (i8)(x_itemp));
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
                                                            if ((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr2, 34)))) != 0)) {
                                                                {
                                                                    ((*(i8 *)A(NEAR(x_g_ptr2, 84))) = (i8)(x_sectno));
                                                                    (x_carry = 0);
                                                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 2); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                        {
                                                                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 34)))) & 2) == 0)) {
                                                                                {
                                                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_nextseg), x_g_count3)))));
                                                                                }
                                                                            }
                                                                            else {
                                                                                {
                                                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_loadseg), x_g_count3)))));
                                                                                }
                                                                            }
                                                                            ({ i16 r100_ = 255; u16 *l99_ = &x_itemp; *l99_ = (u16)(*l99_ & 255); });
                                                                            ((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 69), x_g_count3))) = (i8)(x_itemp));
                                                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_nextseg), x_g_count3)))));
                                                                            ({ i16 r102_ = 255; u16 *l101_ = &x_itemp; *l101_ = (u16)(*l101_ & 255); });
                                                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 45), x_g_count3)))));
                                                                            ({ i16 r104_ = 255; u16 *l103_ = &x_itemp2; *l103_ = (u16)(*l103_ & 255); });
                                                                            ({ u16 r106_ = (u16)(x_itemp2 + x_carry); u16 *l105_ = &x_itemp; *l105_ = (u16)(*l105_ + r106_); });
                                                                            ((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 57), x_g_count3))) = (i8)(x_itemp));
                                                                            ((*(i8 *)A(NEAR(AD(x_nextseg), x_g_count3))) = (i8)(x_itemp));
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
                                                                    (x_carry = 0);
                                                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                        {
                                                                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 34)))) & 2) == 0)) {
                                                                                {
                                                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_nextaddr), x_g_count3)))));
                                                                                }
                                                                            }
                                                                            else {
                                                                                {
                                                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_loadaddr), x_g_count3)))));
                                                                                }
                                                                            }
                                                                            ({ i16 r108_ = 255; u16 *l107_ = &x_itemp; *l107_ = (u16)(*l107_ & 255); });
                                                                            ((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 59), x_g_count3))) = (i8)(x_itemp));
                                                                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_nextaddr), x_g_count3)))));
                                                                            ({ i16 r110_ = 255; u16 *l109_ = &x_itemp; *l109_ = (u16)(*l109_ & 255); });
                                                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 35), x_g_count3)))));
                                                                            ({ i16 r112_ = 255; u16 *l111_ = &x_itemp2; *l111_ = (u16)(*l111_ & 255); });
                                                                            ({ u16 r114_ = (u16)(x_itemp2 + x_carry); u16 *l113_ = &x_itemp; *l113_ = (u16)(*l113_ + r114_); });
                                                                            ((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 47), x_g_count3))) = (i8)(x_itemp));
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
                                                                    (x_carry = 0);
                                                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                        {
                                                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 47), x_g_count3)))));
                                                                            ({ i16 r116_ = 255; u16 *l115_ = &x_itemp; *l115_ = (u16)(*l115_ & 255); });
                                                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 72), x_g_count3)))));
                                                                            ({ i16 r118_ = 255; u16 *l117_ = &x_itemp2; *l117_ = (u16)(*l117_ & 255); });
                                                                            ({ u16 r120_ = (u16)(x_itemp2 + x_carry); u16 *l119_ = &x_itemp; *l119_ = (u16)(*l119_ + r120_); });
                                                                            ((*(i8 *)A(NEAR(AD(x_nextaddr), x_g_count3))) = (i8)(x_itemp));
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
                                                                    if ((i16)((i16)((*(i8 *)A(NEAR(x_sectp, 34)))) & 2)) {
                                                                        {
                                                                            (x_carry = 0);
                                                                            for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                                                {
                                                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_loadaddr), x_g_count3)))));
                                                                                    ({ i16 r122_ = 255; u16 *l121_ = &x_itemp; *l121_ = (u16)(*l121_ & 255); });
                                                                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_g_ptr2, 72), x_g_count3)))));
                                                                                    ({ i16 r124_ = 255; u16 *l123_ = &x_itemp2; *l123_ = (u16)(*l123_ & 255); });
                                                                                    ({ u16 r126_ = (u16)(x_itemp2 + x_carry); u16 *l125_ = &x_itemp; *l125_ = (u16)(*l125_ + r126_); });
                                                                                    ((*(i8 *)A(NEAR(AD(x_loadaddr), x_g_count3))) = (i8)(x_itemp));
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
                                                            ((*(i8 *)A(NEAR(x_g_ptr2, 71))) = 1);
                                                            (x_g_ptr = x_g_ptr2);
                                                            (x_lastfile = x_g_index);
                                                            (x_differs = 1);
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
                    ({ i16 r128_ = 89; ptr *l127_ = &x_sectp; *l127_ = NEAR(*l127_, r128_); });
                }
            }
        }
    }
    ({ i16 *v_ = &x_sectno; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    return 0;
    return 0;
}

i16 x_putfname(i16 l_n)
{
    i16 l_i;
    for ((l_i = 0); (i16)((i16)(l_i != 50) && (i16)((i16)((*(i8 *)A(NEAR(NEAR(x_filename, (i16)(l_n * 50)), l_i)))) != 0)); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(NEAR(x_filename, (i16)(l_n * 50)), l_i))));
        }
    }
    return l_i;
    return 0;
}

i8 x_hexchar(i8 l_c)
{
    ({ i16 r130_ = 48; i8 *l129_ = &l_c; *l129_ = (i8)((i16)((i16)(*l129_) + r130_)); });
    if ((i16)((i16)(l_c) > 57)) {
        {
            ({ i16 r132_ = 7; i8 *l131_ = &l_c; *l131_ = (i8)((i16)((i16)(*l131_) + r132_)); });
        }
    }
    return l_c;
    return 0;
}

i8 x_hexval(i8 l_c)
{
    ({ i16 r134_ = 48; i8 *l133_ = &l_c; *l133_ = (i8)((i16)((i16)(*l133_) - r134_)); });
    if ((i16)((i16)(l_c) > 9)) {
        {
            ({ i16 r136_ = 7; i8 *l135_ = &l_c; *l135_ = (i8)((i16)((i16)(*l135_) - r136_)); });
        }
    }
    return l_c;
    return 0;
}

void setup_util(void)
{
    memcpy(&x_flag03b8, &first_flag03b8, sizeof first_flag03b8);
    memcpy(&x_hostdos, &first_hostdos, sizeof first_hostdos);
    memcpy(&x_hostvms, &first_hostvms, sizeof first_hostvms);
    memcpy(&x_flag03bb, &first_flag03bb, sizeof first_flag03bb);
    memcpy(&x_flag03bc, &first_flag03bc, sizeof first_flag03bc);
    memcpy(&x_flag03bd, &first_flag03bd, sizeof first_flag03bd);
    memcpy(&x_nosymtab, &first_nosymtab, sizeof first_nosymtab);
    memcpy(&x_formfeed, &first_formfeed, sizeof first_formfeed);
    memcpy(&x_nblocks, &first_nblocks, sizeof first_nblocks);
    memcpy(&x_fmtchar, &first_fmtchar, sizeof first_fmtchar);
}
