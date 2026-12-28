// Made by port/translate.py from src/common/dosio.c
// Changes belong in that file

#include "lattice.h"

struct S__iobuf {
    i16 m_id;
};
_Static_assert(sizeof(struct S__iobuf) == 2, "layout");
struct S_XREG {
    i16 m_ax;
    i16 m_bx;
    i16 m_cx;
    i16 m_dx;
    i16 m_si;
    i16 m_di;
};
_Static_assert(sizeof(struct S_XREG) == 12, "layout");
union S_REGS {
    struct S_XREG m_x;
};
_Static_assert(sizeof(union S_REGS) == 12, "layout");
struct S_SREGS {
    i16 m_es;
    i16 m_cs;
    i16 m_ss;
    i16 m_ds;
};
_Static_assert(sizeof(struct S_SREGS) == 8, "layout");

extern ptr x_g_ptr;
extern i16 x_g_count;
extern i8 x_lstflags;
extern i8 x_lstfcond;
extern i8 x_lstmode;
extern i8 x_lsterror;
extern u16 x_lstlines;
extern u16 x_lstwidth;
extern u16 x_pagelen;
extern i16 x_lstfd;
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
extern i16 x_objfd;
extern i8 x_incname[];
extern ptr x_memptr;
extern u16 x_memleft;
extern i16 x_memerr;
extern i16 x_nblocks;
extern ptr x_blocks[];
extern i8 x_lstfile[];
extern i16 x_kbmask;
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
DATA i8 t_dosio_1[] = {76, 105, 115, 116, 105, 110, 103, 32, 68, 101, 115, 116, 105, 110, 97, 116, 105, 111, 110, 32, 32, 40, 78, 44, 32, 84, 44, 32, 68, 44, 32, 69, 44, 32, 76, 44, 32, 80, 44, 32, 60, 67, 82, 62, 32, 61, 32, 78, 41, 32, 58, 32, 0};
DATA i8 t_dosio_2[] = {69, 114, 114, 111, 114, 32, 79, 110, 108, 121, 32, 76, 105, 115, 116, 105, 110, 103, 32, 68, 101, 115, 116, 105, 110, 97, 116, 105, 111, 110, 32, 32, 40, 84, 44, 32, 68, 44, 32, 80, 44, 32, 60, 67, 82, 62, 32, 61, 32, 84, 41, 32, 58, 32, 0};
DATA i8 t_dosio_3[] = {76, 73, 83, 84, 32, 79, 78, 47, 79, 70, 70, 32, 76, 105, 115, 116, 105, 110, 103, 32, 68, 101, 115, 116, 105, 110, 97, 116, 105, 111, 110, 32, 32, 40, 84, 44, 32, 68, 44, 32, 80, 44, 32, 60, 67, 82, 62, 32, 61, 32, 84, 41, 32, 58, 32, 0};
DATA i8 t_dosio_4[] = {10, 10, 69, 110, 116, 101, 114, 32, 82, 117, 110, 32, 84, 105, 109, 101, 32, 83, 101, 108, 101, 99, 116, 105, 111, 110, 32, 58, 32, 0};
DATA i8 t_dosio_5[] = {10, 0};
DATA i8 t_dosio_6[] = {65, 115, 115, 101, 109, 98, 108, 121, 32, 84, 101, 114, 109, 105, 110, 97, 116, 101, 100, 32, 66, 121, 32, 79, 112, 101, 114, 97, 116, 111, 114, 10, 10, 0};
DATA i8 t_dosio_7[] = {67, 97, 110, 39, 116, 32, 67, 114, 101, 97, 116, 101, 32, 68, 105, 115, 107, 32, 76, 105, 115, 116, 105, 110, 103, 32, 70, 105, 108, 101, 10, 0};
DATA i8 t_dosio_8[] = {10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 42, 42, 42, 42, 42, 32, 65, 99, 116, 105, 118, 101, 32, 67, 111, 109, 109, 97, 110, 100, 115, 32, 42, 42, 42, 42, 42, 10, 10, 0};
DATA i8 t_dosio_9[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 67, 116, 114, 108, 32, 83, 32, 61, 32, 83, 116, 111, 112, 32, 79, 117, 116, 112, 117, 116, 10, 0};
DATA i8 t_dosio_10[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 67, 116, 114, 108, 32, 81, 32, 61, 32, 83, 116, 97, 114, 116, 32, 79, 117, 116, 112, 117, 116, 10, 0};
DATA i8 t_dosio_11[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 69, 115, 99, 32, 32, 67, 32, 61, 32, 83, 116, 111, 112, 32, 65, 115, 115, 101, 109, 98, 108, 121, 10, 0};
DATA i8 t_dosio_12[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 69, 115, 99, 32, 32, 84, 32, 61, 32, 84, 101, 114, 109, 105, 110, 97, 108, 32, 79, 117, 116, 112, 117, 116, 10, 0};
DATA i8 t_dosio_13[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 69, 115, 99, 32, 32, 80, 32, 61, 32, 80, 114, 105, 110, 116, 101, 114, 32, 79, 117, 116, 112, 117, 116, 10, 0};
DATA i8 t_dosio_14[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 69, 115, 99, 32, 32, 68, 32, 61, 32, 68, 105, 115, 107, 32, 79, 117, 116, 112, 117, 116, 10, 0};
DATA i8 t_dosio_15[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 69, 115, 99, 32, 32, 77, 32, 61, 32, 77, 117, 108, 116, 105, 112, 108, 101, 32, 79, 117, 116, 112, 117, 116, 10, 0};
DATA i8 t_dosio_16[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 69, 115, 99, 32, 32, 78, 32, 61, 32, 78, 111, 32, 79, 117, 116, 112, 117, 116, 10, 10, 0};
DATA i8 t_dosio_17[] = {82, 101, 110, 97, 109, 101, 32, 70, 105, 108, 101, 32, 69, 114, 114, 111, 114, 10, 0};
DATA i8 t_dosio_18[] = {80, 97, 103, 101, 32, 37, 52, 117, 0};
DATA i8 t_dosio_19[] = {76, 73, 66, 0};
extern i8 x_dirsep;
static const i8 first_dirsep = 92;
extern i8 x_lstask[53];
static const i8 first_lstask[53] = {76, 105, 115, 116, 105, 110, 103, 32, 68, 101, 115, 116, 105, 110, 97, 116, 105, 111, 110, 32, 32, 40, 78, 44, 32, 84, 44, 32, 68, 44, 32, 69, 44, 32, 76, 44, 32, 80, 44, 32, 60, 67, 82, 62, 32, 61, 32, 78, 41, 32, 58, 32, 0};
extern i8 x_errask[55];
static const i8 first_errask[55] = {69, 114, 114, 111, 114, 32, 79, 110, 108, 121, 32, 76, 105, 115, 116, 105, 110, 103, 32, 68, 101, 115, 116, 105, 110, 97, 116, 105, 111, 110, 32, 32, 40, 84, 44, 32, 68, 44, 32, 80, 44, 32, 60, 67, 82, 62, 32, 61, 32, 84, 41, 32, 58, 32, 0};
extern i8 x_onoffask[56];
static const i8 first_onoffask[56] = {76, 73, 83, 84, 32, 79, 78, 47, 79, 70, 70, 32, 76, 105, 115, 116, 105, 110, 103, 32, 68, 101, 115, 116, 105, 110, 97, 116, 105, 111, 110, 32, 32, 40, 84, 44, 32, 68, 44, 32, 80, 44, 32, 60, 67, 82, 62, 32, 61, 32, 84, 41, 32, 58, 32, 0};

void x_initio(void)
{
    (x_hostdos = 1);
    (x_memleft = 0);
}

void x_setlong(void)
{
    if ((i16)(x_nerrors == 0)) {
        {
            (x_exitcode = 0);
        }
    }
    else {
        {
            (x_exitcode = 1);
        }
    }
}

i16 x_openraw(ptr l_name, i16 l_mode)
{
    i16 l_fd;
    return x_open(l_name, (i16)(l_mode | (-32768)));
    return 0;
}

i16 x_openrd(ptr l_name)
{
    return x_open(l_name, 0);
    return 0;
}

void x_nullfn2(void)
{
}

void x_nullfn3(void)
{
}

i16 x_creatraw(ptr l_name)
{
    return x_open(l_name, (-32000));
    return 0;
}

void x_prtputc(i8 l_c)
{
    union S_REGS l_out;
    union S_REGS l_in;
    struct S_SREGS l_segs;
    ({ x_segread(AD(l_segs)); (i16)0; });
    (l_in.m_x.m_ax = 1280);
    (l_in.m_x.m_dx = (i16)(l_c));
    x_intdosx(AD(l_in), AD(l_out), AD(l_segs));
}

void x_prtnl(void)
{
    x_prtputc(13);
    x_prtputc(10);
}

void x_setdefa(void)
{
    ((*(i8 *)A(NEAR(AD(x_tmpext), 0))) = 0);
    ({ i8 r1_ = ((*(i8 *)A(NEAR(AD(x_tmpchr), 0))) = 65); (*(i8 *)A(NEAR(AD(x_tmpchr), 1))) = r1_; });
}

void x_getsrc(void)
{
    i8 l_c;
    (x_g_ptr = x_srcline);
    if ((i16)((i16)(x_incflag) == 1)) {
        {
            if ((i16)((i16)(x_eofflag) != 0)) {
                {
                    ((*(i8 *)A(x_g_ptr)) = 10);
                    x_close(x_incfd);
                    ({ i8 r2_ = (x_incflag = 0); x_eofflag = r2_; });
                    goto L_done;
                }
            }
            L_incnext:;
            (l_c = (*(i8 *)A(x_incptr)));
            switch ((i16)(l_c)) {
                {
                    case 26:;
                    ({ i16 r3_ = (i16)x_read(x_incfd, x_incbuf, 8192); x_g_count = r3_; });
                    if ((i16)(x_g_count == 0)) {
                        {
                            (x_incflag = 0);
                            ((*(i8 *)A(x_g_ptr)) = 10);
                            x_close(x_incfd);
                            goto L_done;
                        }
                    }
                    if ((i16)(x_g_count != 8192)) {
                        {
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                            while ((i16)((i16)((*(i8 *)A(NEAR(x_incbuf, x_g_count)))) == 26)) {
                                {
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                }
                            }
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            ((*(i8 *)A(NEAR(x_incbuf, x_g_count))) = 10);
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    ((*(i8 *)A(NEAR(x_incbuf, x_g_count))) = 26);
                    (x_incptr = x_incbuf);
                    if ((i16)((i16)((l_c = (*(i8 *)A(x_incptr)))) == 10)) {
                        {
                            ({ ptr *v_ = &x_incptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ((*(i8 *)A(NEAR(x_g_ptr, -1))) = l_c);
                            goto L_done;
                        }
                    }
                    default:;
                    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = l_c);
                    ({ ptr *v_ = &x_incptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    goto L_incnext;
                    case 10:;
                    if ((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, -1)))) == 13)) {
                        {
                            ((*(i8 *)A(NEAR(x_g_ptr, -1))) = 10);
                            ({ ptr *v_ = &x_incptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    else {
                        {
                            ((*(i8 *)A(x_g_ptr)) = 10);
                            ({ ptr *v_ = &x_incptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    break;
                }
            }
        }
    }
    else {
        {
            if ((i16)((i16)(x_srceof) != 0)) {
                {
                    goto L_done;
                }
            }
            if ((i16)((i16)(x_eofflag) != 0)) {
                {
                    (x_srceof = 1);
                    (x_eofflag = 0);
                    goto L_done;
                }
            }
            L_srcnext:;
            (l_c = (*(i8 *)A(x_srcptr)));
            switch ((i16)(l_c)) {
                {
                    case 26:;
                    ({ i16 r5_ = ({ i16 r4_ = (i16)x_read(x_srcfd, x_srcbuf, 8192); x_srcread = r4_; }); x_g_count = r5_; });
                    if ((i16)(x_srcread == 0)) {
                        {
                            (x_srceof = 1);
                            (x_eofflag = 0);
                            goto L_done;
                        }
                    }
                    if ((i16)(x_srcread != 8192)) {
                        {
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                            while ((i16)((i16)((*(i8 *)A(NEAR(x_srcbuf, x_g_count)))) == 26)) {
                                {
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                }
                            }
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                            ((*(i8 *)A(NEAR(x_srcbuf, x_g_count))) = 10);
                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    ((*(i8 *)A(NEAR(x_srcbuf, x_g_count))) = 26);
                    ({ i32 r6_ = x_lseek(x_srcfd, 0, 1); x_srcpos = r6_; });
                    (x_srcptr = x_srcbuf);
                    if ((i16)((i16)((l_c = (*(i8 *)A(x_srcptr)))) == 10)) {
                        {
                            ({ ptr *v_ = &x_srcptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                            ((*(i8 *)A(NEAR(x_g_ptr, -1))) = l_c);
                            goto L_done;
                        }
                    }
                    default:;
                    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = l_c);
                    ({ ptr *v_ = &x_srcptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                    goto L_srcnext;
                    case 10:;
                    if ((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, -1)))) == 13)) {
                        {
                            ((*(i8 *)A(NEAR(x_g_ptr, -1))) = 10);
                            ({ ptr *v_ = &x_srcptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    else {
                        {
                            ((*(i8 *)A(x_g_ptr)) = 10);
                            ({ ptr *v_ = &x_srcptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    break;
                }
            }
        }
    }
    L_done:;
    ;
}

i16 x_setext(ptr l_name, i8 l_e1, i8 l_e2, i8 l_e3)
{
    ptr l_start;
    ptr l_end;
    i16 l_result;
    (l_result = 0);
    (l_start = l_name);
    while ((i16)((i16)((*(i8 *)A(l_name))) != 10)) {
        {
            ({ ptr *v_ = &l_name; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
        }
    }
    (l_end = l_name);
    while ((i16)((i16)((i16)((i16)((*(i8 *)A(l_name))) != 46) && (i16)((i16)((*(i8 *)A(l_name))) != (i16)(x_dirsep))) && (i16)(l_name != l_start))) {
        {
            ({ ptr *v_ = &l_name; ptr o_ = (*v_); (*v_) = NEAR((*v_), -1); o_; });
        }
    }
    if ((i16)((i16)((*(i8 *)A(l_name))) == 92)) {
        {
            while ((i16)((i16)((*(i8 *)A(l_name))) != 10)) {
                {
                    ({ ptr *v_ = &l_name; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
        }
    }
    if ((i16)((i16)((*(i8 *)A(l_name))) != 46)) {
        {
            ((*(i8 *)A(NEAR(l_end, 0))) = 46);
            ((*(i8 *)A(NEAR(l_end, 1))) = l_e1);
            ((*(i8 *)A(NEAR(l_end, 2))) = l_e2);
            ((*(i8 *)A(NEAR(l_end, 3))) = l_e3);
            ((*(i8 *)A(NEAR(l_end, 4))) = 0);
        }
    }
    else {
        {
            ((*(i8 *)A(l_end)) = 0);
        }
    }
    return l_result;
    return 0;
}

ptr x_getblk(i32 l_size)
{
    ptr l_block;
    u16 l_length;
    (x_memerr = 0);
    (l_length = (u16)((i32)((i32)(l_size | 3) + 1)));
    ({ ptr r7_ = x_malloc(l_length); (*(ptr *)A(NEAR(AD(x_blocks), (x_nblocks) * 4))) = r7_; });
    if ((i16)(({ ptr r8_ = (*(ptr *)A(NEAR(AD(x_blocks), (({ i16 *v_ = &x_nblocks; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) * 4))); l_block = r8_; }) == 0)) {
        {
            (x_memerr = 1);
        }
    }
    return l_block;
    return 0;
}

ptr x_alloc(i32 l_size)
{
    ptr l_block;
    u16 l_length;
    (x_memerr = 0);
    (l_length = (u16)(l_size));
    (l_length = (u16)((u16)(l_length | 3) + 1));
    if ((i16)(x_memleft >= (u16)(l_length + 4))) {
        {
            (l_block = x_memptr);
            (x_memptr = NEAR(NEAR(x_memptr, l_length), 4));
            ({ u16 r10_ = (u16)(l_length + 4); u16 *l9_ = &x_memleft; *l9_ = (u16)(*l9_ - r10_); });
        }
    }
    else {
        if ((u16)(l_length & 32768)) {
            {
                ({ ptr r11_ = x_getblk(l_size); l_block = r11_; });
            }
        }
        else {
            {
                ({ ptr r12_ = x_malloc(32767); (*(ptr *)A(NEAR(AD(x_blocks), (x_nblocks) * 4))) = r12_; });
                if ((i16)(({ ptr r14_ = ({ ptr r13_ = (*(ptr *)A(NEAR(AD(x_blocks), (({ i16 *v_ = &x_nblocks; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) * 4))); x_memptr = r13_; }); l_block = r14_; }) == 0)) {
                    {
                        (x_memerr = 1);
                    }
                }
                (x_memptr = NEAR(NEAR(x_memptr, l_length), 4));
                (x_memleft = (u16)(32767 - (u16)(l_length + 4)));
            }
        }
    }
    return l_block;
    return 0;
}

i16 x_lstcrlf(ptr l_p)
{
    ((*(i8 *)A(NEAR(l_p, 0))) = 13);
    ((*(i8 *)A(NEAR(l_p, 1))) = 10);
    return 2;
    return 0;
}

void x_getdate(void)
{
    u16 l_n;
    union S_REGS l_in;
    union S_REGS l_out;
    struct S_SREGS l_segs;
    ({ x_segread(AD(l_segs)); (i16)0; });
    (l_in.m_x.m_ax = 10752);
    x_intdosx(AD(l_in), AD(l_out), AD(l_segs));
    switch ((l_n = (u16)((i16)(l_out.m_x.m_ax & 255)))) {
        {
            case 0:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 0))) = 83);
            ((*(i8 *)A(NEAR(AD(x_datestr), 1))) = 117);
            ((*(i8 *)A(NEAR(AD(x_datestr), 2))) = 110);
            break;
            case 1:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 0))) = 77);
            ((*(i8 *)A(NEAR(AD(x_datestr), 1))) = 111);
            ((*(i8 *)A(NEAR(AD(x_datestr), 2))) = 110);
            break;
            case 2:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 0))) = 84);
            ((*(i8 *)A(NEAR(AD(x_datestr), 1))) = 117);
            ((*(i8 *)A(NEAR(AD(x_datestr), 2))) = 101);
            break;
            case 3:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 0))) = 87);
            ((*(i8 *)A(NEAR(AD(x_datestr), 1))) = 101);
            ((*(i8 *)A(NEAR(AD(x_datestr), 2))) = 100);
            break;
            case 4:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 0))) = 84);
            ((*(i8 *)A(NEAR(AD(x_datestr), 1))) = 104);
            ((*(i8 *)A(NEAR(AD(x_datestr), 2))) = 117);
            break;
            case 5:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 0))) = 70);
            ((*(i8 *)A(NEAR(AD(x_datestr), 1))) = 114);
            ((*(i8 *)A(NEAR(AD(x_datestr), 2))) = 105);
            break;
            case 6:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 0))) = 83);
            ((*(i8 *)A(NEAR(AD(x_datestr), 1))) = 97);
            ((*(i8 *)A(NEAR(AD(x_datestr), 2))) = 116);
            break;
            default:;
            goto L_done;
        }
    }
    ((*(i8 *)A(NEAR(AD(x_datestr), 3))) = 32);
    switch ((l_n = (u16)((i16)(SHR_i16(l_out.m_x.m_dx, (u16)(8)) & 255)))) {
        {
            case 1:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 74);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 97);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 110);
            break;
            case 2:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 70);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 101);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 98);
            break;
            case 3:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 77);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 97);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 114);
            break;
            case 4:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 65);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 112);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 114);
            break;
            case 5:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 77);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 97);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 121);
            break;
            case 6:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 74);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 117);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 110);
            break;
            case 7:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 74);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 117);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 108);
            break;
            case 8:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 65);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 117);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 103);
            break;
            case 9:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 83);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 101);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 112);
            break;
            case 10:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 79);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 99);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 116);
            break;
            case 11:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 78);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 111);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 118);
            break;
            case 12:;
            ((*(i8 *)A(NEAR(AD(x_datestr), 4))) = 68);
            ((*(i8 *)A(NEAR(AD(x_datestr), 5))) = 101);
            ((*(i8 *)A(NEAR(AD(x_datestr), 6))) = 99);
            break;
            default:;
            goto L_done;
        }
    }
    ((*(i8 *)A(NEAR(AD(x_datestr), 7))) = 32);
    if ((i16)((l_n = (u16)((i16)(l_out.m_x.m_dx & 255))) > 9)) {
        {
            ((*(i8 *)A(NEAR(AD(x_datestr), 8))) = (i8)((u16)((u16)(l_n / 10) + 48)));
            ((*(i8 *)A(NEAR(AD(x_datestr), 9))) = (i8)((u16)((u16)(l_n % 10) + 48)));
        }
    }
    else {
        {
            ((*(i8 *)A(NEAR(AD(x_datestr), 8))) = 32);
            ((*(i8 *)A(NEAR(AD(x_datestr), 9))) = (i8)((u16)(l_n + 48)));
        }
    }
    ((*(i8 *)A(NEAR(AD(x_datestr), 10))) = 32);
    (l_n = (u16)(l_out.m_x.m_cx));
    ((*(i8 *)A(NEAR(AD(x_datestr), 11))) = (i8)((u16)((u16)(l_n / 1000) + 48)));
    (l_n = (u16)(l_n % 1000));
    ((*(i8 *)A(NEAR(AD(x_datestr), 12))) = (i8)((u16)((u16)(l_n / 100) + 48)));
    (l_n = (u16)(l_n % 100));
    ((*(i8 *)A(NEAR(AD(x_datestr), 13))) = (i8)((u16)((u16)(l_n / 10) + 48)));
    ((*(i8 *)A(NEAR(AD(x_datestr), 14))) = (i8)((u16)((u16)(l_n % 10) + 48)));
    ((*(i8 *)A(NEAR(AD(x_datestr), 15))) = 32);
    (l_in.m_x.m_ax = 11264);
    ({ x_segread(AD(l_segs)); (i16)0; });
    x_intdosx(AD(l_in), AD(l_out), AD(l_segs));
    (l_n = (u16)((i16)(SHR_i16(l_out.m_x.m_cx, (u16)(8)) & 255)));
    ((*(i8 *)A(NEAR(AD(x_datestr), 16))) = (i8)((u16)((u16)(l_n / 10) + 48)));
    ((*(i8 *)A(NEAR(AD(x_datestr), 17))) = (i8)((u16)((u16)(l_n % 10) + 48)));
    ((*(i8 *)A(NEAR(AD(x_datestr), 18))) = 58);
    (l_n = (u16)((i16)(l_out.m_x.m_cx & 255)));
    ((*(i8 *)A(NEAR(AD(x_datestr), 19))) = (i8)((u16)((u16)(l_n / 10) + 48)));
    ((*(i8 *)A(NEAR(AD(x_datestr), 20))) = (i8)((u16)((u16)(l_n % 10) + 48)));
    ((*(i8 *)A(NEAR(AD(x_datestr), 21))) = 0);
    L_done:;
    ;
}

void x_kbclear(void)
{
    (x_kbstop = 0);
}

void x_escape(void)
{
    (x_kbstop = 0);
    x_printf(AD(t_dosio_4), (const u16[]){0, 0});
    x_readline(AD(x_cmdline));
    x_printf(AD(t_dosio_5), (const u16[]){0, 0});
    x_upcase(AD(x_cmdline));
    switch ((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0))))) {
        {
            case 67:;
            (x_kbstop = (-1));
            x_close(x_objfd);
            x_unlink(AD(x_objfile));
            if ((i16)((i16)(x_lstopnd) == 1)) {
                {
                    x_close(x_lstfd);
                    x_unlink(AD(x_lstfile));
                }
            }
            x_printf(AD(t_dosio_6), (const u16[]){0, 0});
            break;
            case 80:;
            ({ i8 r16_ = ({ i8 r15_ = (x_lstflags = 2); x_lstfcond = r15_; }); x_lstmode = r16_; });
            (x_kbmask = 0);
            (x_lsterror = 1);
            break;
            case 78:;
            ({ i8 r17_ = (x_lstflags = 0); x_lstfcond = r17_; });
            (x_lstmode = 1);
            (x_lsterror = 0);
            (x_kbmask = 32);
            x_lsthelp();
            break;
            case 84:;
            ({ i8 r18_ = (x_lstflags = 1); x_lstfcond = r18_; });
            (x_lstmode = 2);
            (x_kbmask = 0);
            (x_lsterror = 1);
            break;
            case 68:;
            x_lstopen();
            ({ i8 r19_ = (x_lstflags = 4); x_lstfcond = r19_; });
            (x_lstmode = 2);
            (x_lsterror = 1);
            (x_kbmask = 32);
            x_lsthelp();
            break;
            case 77:;
            x_lstopen();
            ({ i8 r20_ = (x_lstflags = 5); x_lstfcond = r20_; });
            (x_lstmode = 2);
            (x_kbmask = 0);
            (x_lsterror = 1);
            break;
        }
    }
}

void x_lstopen(void)
{
    if ((i16)((i16)(x_lstopnd) == 0)) {
        {
            if ((i16)(({ i16 r21_ = x_creat(AD(x_lstfile), 511); x_lstfd = r21_; }) == (-1))) {
                {
                    x_printf(AD(t_dosio_7), (const u16[]){0, 0});
                    (x_kbstop = (-1));
                }
            }
            (x_lstopnd = 1);
        }
    }
}

void x_kbcheck(void)
{
    i8 l_c;
    if ((u16)(x_lineno & (u16)(x_kbmask))) {
        {
            return;
        }
    }
    if ((i16)(({ i16 r22_ = x_kbhit(); x_g_count = r22_; }) != 0)) {
        {
            if ((i16)((i16)(({ i8 r23_ = (i8)(x_getch()); l_c = r23_; })) == 27)) {
                {
                    (x_kbstop = 1);
                }
            }
            else {
                {
                    (x_kbstop = 0);
                }
            }
        }
    }
    else {
        {
            (x_kbstop = 0);
        }
    }
}

void x_lsthelp(void)
{
    if ((i16)((i16)(x_quiet) == 0)) {
        {
            x_printf(AD(t_dosio_8), (const u16[]){0, 0});
            x_printf(AD(t_dosio_9), (const u16[]){0, 0});
            x_printf(AD(t_dosio_10), (const u16[]){0, 0});
            x_printf(AD(t_dosio_11), (const u16[]){0, 0});
            x_printf(AD(t_dosio_12), (const u16[]){0, 0});
            x_printf(AD(t_dosio_13), (const u16[]){0, 0});
            x_printf(AD(t_dosio_14), (const u16[]){0, 0});
            x_printf(AD(t_dosio_15), (const u16[]){0, 0});
            x_printf(AD(t_dosio_16), (const u16[]){0, 0});
        }
    }
}

void x_delfile(ptr l_name)
{
    x_unlink(l_name);
}

i16 x_copyfile(ptr l_from, ptr l_to)
{
    i16 l_error;
    i16 l_in;
    i16 l_out;
    (l_error = 0);
    if ((i16)((i16)(({ i16 r24_ = x_openraw(l_from, 0); l_in = r24_; }) != (-1)) && (i16)(({ i16 r25_ = x_creatraw(l_to); l_out = r25_; }) != (-1)))) {
        {
            for ((x_g_count = (-1)); (i16)(x_g_count != 0); ) {
                {
                    if ((i16)(({ i16 r26_ = (i16)x_read(l_in, x_srcbuf, 8192); x_g_count = r26_; }) != 0)) {
                        {
                            (i16)x_write(l_out, x_srcbuf, (u16)(x_g_count));
                        }
                    }
                }
            }
            x_close(l_out);
            x_close(l_in);
            x_unlink(l_from);
        }
    }
    else {
        {
            x_printf(AD(t_dosio_17), (const u16[]){0, 0});
            (l_error = 1);
        }
    }
    return l_error;
    return 0;
}

i16 x_always1(void)
{
    return 1;
    return 0;
}

void x_lsthead(void)
{
    x_kbcheck();
    if ((i16)((i16)(x_kbstop) != 0)) {
        {
            x_escape();
            if ((i16)((i16)((i16)(x_kbstop) & 255) == 255)) {
                {
                    goto L_done;
                }
            }
        }
    }
    if ((i16)((i16)((i16)(x_lstflags) != 0) && (i16)(x_lstlines >= x_pagelen))) {
        {
            if ((i16)((i16)(x_pageno > 1) || (i16)((i16)(x_formfeed) != 0))) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 12);
                    (x_formfeed = 0);
                }
            }
            for (({ i16 r27_ = (i16)((x_lstlines = 0)); x_g_count = r27_; }); (i16)(x_g_count != (i16)(x_topmarg)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                }
            }
            for ((x_g_ptr = AD(x_datestr)); (i16)((i16)((*(i8 *)A(x_g_ptr))) != 0); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r29_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l28_ = &(*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l28_ = r29_; });
                }
            }
            while ((i16)((u16)(x_g_count) != (u16)(x_lstwidth - 11))) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 32);
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            x_sprintf(x_hdrptr, AD(t_dosio_18), (const u16[]){(u16)((u32)(x_pageno)), 0, 0});
            while ((i16)((i16)((*(i8 *)A(x_hdrptr))) != 0)) {
                {
                    ({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            if ((i16)((i16)(x_lstflags) != 0)) {
                {
                    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_title), x_g_count)))) != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_title), x_g_count))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_count = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_subttl), x_g_count)))) != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_subttl), x_g_count))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(({ ptr *v_ = &x_hdrptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(x_hdrptr)) = 0);
                    ({ u16 *v_ = &x_pageno; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
                    x_lstline(x_hdrbuf);
                    (x_hdrptr = x_hdrbuf);
                }
            }
        }
    }
    L_done:;
    ;
}

i16 x_findinc(ptr l_name)
{
    i16 l_i;
    i16 l_found;
    ptr l_path;
    i8 l_sep;
    (l_sep = 58);
    if ((i16)(({ i16 r30_ = x_exists(l_name, 0); l_found = r30_; }) < 0)) {
        {
            ({ ptr r31_ = x_getenv(AD(t_dosio_19)); l_path = r31_; });
            if (x_hostdos) {
                {
                    (l_sep = 59);
                }
            }
            if ((i16)((i16)(l_path != 0) && (i16)(l_name != 0))) {
                {
                    while ((i16)((i16)(l_found < 0) && (i16)((i16)((*(i8 *)A(l_path))) != 0))) {
                        {
                            (l_i = 0);
                            while ((i16)((i16)((i16)((*(i8 *)A(l_path))) != 0) && (i16)((i16)((*(i8 *)A(l_path))) != (i16)(l_sep)))) {
                                {
                                    ({ i8 r33_ = (*(i8 *)A(({ ptr *v_ = &l_path; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l32_ = &(*(i8 *)A(NEAR(AD(x_incname), ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); *l32_ = r33_; });
                                }
                            }
                            if ((i16)((i16)((*(i8 *)A(l_path))) == (i16)(l_sep))) {
                                {
                                    ({ ptr *v_ = &l_path; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                }
                            }
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_incname), (i16)(l_i - 1))))) != (i16)(x_dirsep)) && (i16)((i16)((*(i8 *)A(l_name))) != (i16)(x_dirsep)))) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_incname), l_i))) = x_dirsep);
                                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(NEAR(AD(x_incname), l_i))) = 0);
                            x_strcat(AD(x_incname), l_name);
                            ({ i16 r34_ = x_exists(AD(x_incname), 0); l_found = r34_; });
                        }
                    }
                }
            }
        }
    }
    else {
        {
            x_strcpy(AD(x_incname), l_name);
        }
    }
    return l_found;
    return 0;
}

i16 x_exists(ptr l_name, i16 l_mode)
{
    i16 l_fd;
    if ((i16)(({ i16 r35_ = x_open(l_name, l_mode); l_fd = r35_; }) >= 0)) {
        {
            x_close(l_fd);
            (l_fd = 1);
        }
    }
    return l_fd;
    return 0;
}

void x_abortasm(void)
{
    (x_kbstop = (-1));
    x_close(x_objfd);
    x_unlink(AD(x_objfile));
    if ((i16)((i16)(x_lstopnd) == 1)) {
        {
            x_close(x_lstfd);
            x_unlink(AD(x_lstfile));
        }
    }
    (x_quiet = 1);
}

void setup_dosio(void)
{
    memcpy(&x_dirsep, &first_dirsep, sizeof first_dirsep);
    memcpy(&x_lstask, &first_lstask, sizeof first_lstask);
    memcpy(&x_errask, &first_errask, sizeof first_errask);
    memcpy(&x_onoffask, &first_onoffask, sizeof first_onoffask);
}
