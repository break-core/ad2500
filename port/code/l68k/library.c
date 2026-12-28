// Made by port/translate.py from src/l68k/library.c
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
extern i8 x_hostvms;
extern i8 x_incname[];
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
DATA i8 t_library_1[] = {77, 117, 108, 116, 105, 112, 108, 101, 32, 68, 101, 102, 105, 110, 101, 100, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 58, 32, 0};
DATA i8 t_library_2[] = {10, 70, 111, 117, 110, 100, 32, 105, 110, 32, 70, 105, 108, 101, 115, 32, 39, 0};
DATA i8 t_library_3[] = {39, 32, 32, 38, 32, 32, 39, 0};
DATA i8 t_library_4[] = {10, 69, 114, 114, 111, 114, 32, 82, 101, 97, 100, 105, 110, 103, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 115, 32, 105, 110, 32, 58, 32, 37, 115, 10, 0};
DATA i8 t_library_5[] = {10, 78, 111, 116, 32, 69, 110, 111, 117, 103, 104, 32, 77, 101, 109, 111, 114, 121, 10, 10, 0};
DATA i8 t_library_6[] = {67, 97, 110, 39, 116, 32, 79, 112, 101, 110, 32, 70, 105, 108, 101, 32, 58, 32, 37, 115, 32, 10, 0};
DATA i8 t_library_7[] = {69, 114, 114, 111, 114, 32, 82, 101, 97, 100, 105, 110, 103, 32, 76, 105, 98, 114, 97, 114, 121, 32, 58, 32, 37, 115, 10, 0};
DATA i8 t_library_8[] = {69, 114, 114, 111, 114, 32, 82, 101, 97, 100, 105, 110, 103, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 83, 121, 109, 98, 111, 108, 115, 32, 105, 110, 32, 58, 32, 37, 115, 10, 0};
DATA i8 t_library_9[] = {10, 0};
DATA i8 t_library_10[] = {76, 105, 98, 114, 97, 114, 121, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_library_11[] = {67, 97, 110, 39, 116, 32, 70, 105, 110, 100, 32, 70, 105, 108, 101, 32, 32, 58, 32, 37, 115, 32, 10, 0};
DATA i8 t_library_12[] = {83, 121, 109, 98, 111, 108, 32, 84, 97, 98, 108, 101, 32, 66, 117, 102, 102, 101, 114, 32, 83, 101, 99, 116, 105, 111, 110, 32, 79, 118, 101, 114, 102, 108, 111, 119, 10, 10, 0};
DATA i8 t_library_13[] = {77, 97, 120, 105, 109, 117, 109, 32, 70, 105, 108, 101, 32, 67, 111, 117, 110, 116, 32, 69, 120, 99, 101, 101, 100, 101, 100, 32, 58, 32, 37, 115, 10, 0};
extern i8 x_msgmult[34];
static const i8 first_msgmult[34] = {77, 117, 108, 116, 105, 112, 108, 101, 32, 68, 101, 102, 105, 110, 101, 100, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 58, 32, 0};
extern i8 x_msgfound[18];
static const i8 first_msgfound[18] = {10, 70, 111, 117, 110, 100, 32, 105, 110, 32, 70, 105, 108, 101, 115, 32, 39, 0};
extern i8 x_msgand[8];
static const i8 first_msgand[8] = {39, 32, 32, 38, 32, 32, 39, 0};
extern i8 x_msglobs[39];
static const i8 first_msglobs[39] = {10, 69, 114, 114, 111, 114, 32, 82, 101, 97, 100, 105, 110, 103, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 115, 32, 105, 110, 32, 58, 32, 37, 115, 10, 0};
extern i8 x_msgmem[21];
static const i8 first_msgmem[21] = {10, 78, 111, 116, 32, 69, 110, 111, 117, 103, 104, 32, 77, 101, 109, 111, 114, 121, 10, 10, 0};
extern i8 x_msgopen[23];
static const i8 first_msgopen[23] = {67, 97, 110, 39, 116, 32, 79, 112, 101, 110, 32, 70, 105, 108, 101, 32, 58, 32, 37, 115, 32, 10, 0};
extern i8 x_msglib[28];
static const i8 first_msglib[28] = {69, 114, 114, 111, 114, 32, 82, 101, 97, 100, 105, 110, 103, 32, 76, 105, 98, 114, 97, 114, 121, 32, 58, 32, 37, 115, 10, 0};
extern i8 x_msgexts[40];
static const i8 first_msgexts[40] = {69, 114, 114, 111, 114, 32, 82, 101, 97, 100, 105, 110, 103, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 83, 121, 109, 98, 111, 108, 115, 32, 105, 110, 32, 58, 32, 37, 115, 10, 0};

i16 x_asklibs(void)
{
    i16 l_ok;
    i16 l_fd;
    i16 l_asked;
    (l_ok = 1);
    (x_libsdone = 0);
    ({ i16 r1_ = (l_fd = 0); l_asked = r1_; });
    while ((i16)((i16)(x_libsdone) == 0)) {
        {
            ({ i16 *v_ = &l_asked; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            if ((i16)((i16)((i16)(x_fromargs) == 0) && (i16)((i16)(x_quiet) == 0))) {
                {
                    if ((i16)((i16)((i16)(x_hostvms) != 0) && (i16)(l_asked == 1))) {
                        {
                            x_printf(AD(t_library_9), (const u16[]){0, 0});
                        }
                    }
                    x_printf(AD(t_library_10), (const u16[]){0, 0});
                }
            }
            if ((i16)((i16)(x_fromargs) == 1)) {
                {
                    if ((i16)((i16)(x_argp != 0) && (i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(x_argp, 0)))) == 45) && (i16)((i16)((*(i8 *)A(NEAR(x_argp, 1)))) == 76)) || (i16)((i16)((i16)((*(i8 *)A(NEAR(x_argp, 0)))) == 45) && (i16)((i16)((*(i8 *)A(NEAR(x_argp, 1)))) == 66))))) {
                        {
                            ({ i16 r3_ = 2; ptr *l2_ = &x_argp; *l2_ = NEAR(*l2_, r3_); });
                            (x_g_index4 = 0);
                            while ((i16)((i16)((*(i8 *)A(x_argp))) != 0)) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4))) = (*(i8 *)A(x_argp)));
                                    ({ ptr *v_ = &x_argp; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                                    ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4))) = 10);
                            ((*(i8 *)A(NEAR(AD(x_cmdline), (i16)(x_g_index4 + 1)))) = 0);
                            ({ ptr r4_ = (*(ptr *)A(({ ptr *v_ = &x_argvec; ptr o_ = (*v_); (*v_) = NEAR((*v_), 4); o_; }))); x_argp = r4_; });
                        }
                    }
                    else {
                        {
                            ((*(i8 *)A(NEAR(AD(x_cmdline), 0))) = 10);
                            ((*(i8 *)A(NEAR(AD(x_cmdline), 1))) = 0);
                        }
                    }
                }
            }
            else {
                {
                    x_readline(AD(x_cmdline));
                }
            }
            if ((i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), 0)))) == 10)) {
                {
                    (x_libsdone = 1);
                }
            }
            if ((i16)((i16)(x_libsdone) == 0)) {
                {
                    ({ i16 r5_ = x_setext(AD(x_cmdline), 108, 105, 98); x_g_count = r5_; });
                    if ((i16)(x_g_count == 0)) {
                        {
                            ({ i16 r6_ = x_findinc(AD(x_cmdline)); l_fd = r6_; });
                            if ((i16)(l_fd == (-1))) {
                                {
                                    x_printf(AD(t_library_11), (const u16[]){(u16)((u32)(AD(x_cmdline))), (u16)((u32)(AD(x_cmdline)) >> 16), 0, 0});
                                    if ((i16)((i16)((i16)(x_fromargs) == 1) || (i16)((i16)(x_fromfile) == 1))) {
                                        {
                                            (l_ok = 0);
                                            break;
                                        }
                                    }
                                }
                            }
                            else {
                                {
                                    for ((x_g_index = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_incname), x_g_index)))) != 0); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ((*(i8 *)A(NEAR(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50)))), x_g_index))) = (*(i8 *)A(NEAR(AD(x_incname), x_g_index))));
                                        }
                                    }
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50)))), x_g_index))) = 0);
                                    ({ i16 *v_ = &x_libnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    ({ i16 *v_ = &x_nlibs; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    if ((i16)(x_libnum == 50)) {
                                        {
                                            (x_libsdone = 1);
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
    return l_ok;
    return 0;
}

i16 x_rdglobs(i16 l_fd, i16 l_n)
{
    i16 l_ok;
    (l_ok = 1);
    (x_ltemp = (*(i32 *)A(NEAR(AD(x_globpos), (l_n) * 4))));
    x_lseek(l_fd, x_ltemp, 0);
    ({ i16 r7_ = (i16)x_read(l_fd, AD(x_g_byte), 1); x_g_index = r7_; });
    ({ i16 r8_ = (i16)x_read(l_fd, AD(x_g_byte2), 1); x_g_index2 = r8_; });
    if ((i16)((i16)(x_g_index != 1) || (i16)(x_g_index2 != 1))) {
        {
            x_printf(AD(x_msglobs), (const u16[]){(u16)((u32)(NEAR(x_filename, (i16)(l_n * 50)))), (u16)((u32)(NEAR(x_filename, (i16)(l_n * 50))) >> 16), 0, 0});
            (l_ok = 0);
        }
    }
    else {
        {
            (x_itemp = (u16)(x_g_byte));
            ({ i16 r10_ = 255; u16 *l9_ = &x_itemp; *l9_ = (u16)(*l9_ & 255); });
            (x_itemp2 = (u16)(x_g_byte2));
            ({ i16 r12_ = 255; u16 *l11_ = &x_itemp2; *l11_ = (u16)(*l11_ & 255); });
            (x_nglobs = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            for ((x_g_index2 = 0); (i16)(x_g_index2 != x_nglobs); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i16 r13_ = (i16)x_read(l_fd, AD(x_cmdline), 59); x_g_count2 = r13_; });
                    if ((i16)(x_g_count2 != 59)) {
                        {
                            x_printf(AD(x_msglobs), (const u16[]){(u16)((u32)(NEAR(x_filename, (i16)(l_n * 50)))), (u16)((u32)(NEAR(x_filename, (i16)(l_n * 50))) >> 16), 0, 0});
                            (l_ok = 0);
                        }
                    }
                    else {
                        {
                            ((*(i8 *)A(NEAR(AD(x_cmdline), 59))) = (i8)((i16)(l_n & 255)));
                            ((*(i8 *)A(NEAR(AD(x_cmdline), 60))) = (i8)((i16)(SHR_i16(l_n, (u16)(8)) & 255)));
                            ({ i16 r14_ = x_lookup(AD(x_cmdline)); x_g_count2 = r14_; });
                            if ((i16)(x_g_count2 == 1)) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 59)))));
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 60)))));
                                    (x_g_count3 = (i16)((u16)((u16)(SHL_u16(x_itemp2, (u16)(8)) & 255) | (u16)(x_itemp & 255))));
                                    for ((x_g_count2 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgmult), x_g_count2)))) != 0); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgmult), x_g_count2))));
                                        }
                                    }
                                    for ((x_g_count2 = 0); (i16)((i16)(x_g_count2 != 32) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_count2)))) != 0)); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_cmdline), x_g_count2))));
                                        }
                                    }
                                    for ((x_g_count2 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgfound), x_g_count2)))) != 0); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgfound), x_g_count2))));
                                        }
                                    }
                                    x_putfname(x_g_count3);
                                    for ((x_g_count2 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgand), x_g_count2)))) != 0); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgand), x_g_count2))));
                                        }
                                    }
                                    x_putfname(l_n);
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 39);
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(x_lineptr)) = 0);
                                    x_lstline(x_linebuf);
                                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            (x_g_ptr = AD(x_cmdline));
                            (x_hash = (i16)((i16)((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(x_g_ptr, 0)))) + (i16)((*(i8 *)A(NEAR(x_g_ptr, 1))))) + (i16)((*(i8 *)A(NEAR(x_g_ptr, 3))))) + (i16)((*(i8 *)A(NEAR(x_g_ptr, 5))))) + (i16)((*(i8 *)A(NEAR(x_g_ptr, 7))))) + (i16)((*(i8 *)A(NEAR(x_g_ptr, 9))))));
                            ({ i16 r16_ = 63; i16 *l15_ = &x_hash; *l15_ = (i16)(*l15_ & r16_); });
                            (x_newsym = (*(struct S_bucket *)A(NEAR(x_hashtab, (x_hash) * 152))).m_next);
                            if ((i16)((i16)((*(struct S_bucket *)A(NEAR(x_hashtab, (x_hash) * 152))).m_last == 5) || (i16)((i16)((*(struct S_bucket *)A(NEAR(x_hashtab, (x_hash) * 152))).m_last == 0) && (i16)((*(struct S_bucket *)A(NEAR(x_hashtab, (x_hash) * 152))).m_nblk == (-1))))) {
                                {
                                    (x_ltemp = 305);
                                    ({ ptr r17_ = x_alloc(x_ltemp); x_newsym = r17_; });
                                    if ((i16)(x_memerr == 1)) {
                                        {
                                            x_printf(AD(x_msgmem), (const u16[]){0, 0});
                                            (l_ok = 0);
                                        }
                                    }
                                    else {
                                        {
                                            ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, (x_hash) * 152))).m_nblk; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                            if ((i16)((*(struct S_bucket *)A(NEAR(x_hashtab, (x_hash) * 152))).m_nblk == 35)) {
                                                {
                                                    x_printf(AD(t_library_12), (const u16[]){0, 0});
                                                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                    (l_ok = 0);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_g_index = (*(struct S_bucket *)A(NEAR(x_hashtab, (x_hash) * 152))).m_nblk);
                                                    ((*(ptr *)A(NEAR(AD((*(struct S_bucket *)A(NEAR(x_hashtab, (x_hash) * 152))).m_blk), (x_g_index) * 4))) = x_newsym);
                                                    ((*(struct S_bucket *)A(NEAR(x_hashtab, (x_hash) * 152))).m_last = 0);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            if ((i16)(l_ok != 0)) {
                                {
                                    ((*(struct S_bucket *)A(NEAR(x_hashtab, (x_hash) * 152))).m_next = NEAR(x_newsym, 61));
                                    ({ i16 *v_ = &(*(struct S_bucket *)A(NEAR(x_hashtab, (x_hash) * 152))).m_last; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    (x_text1 = x_newsym);
                                    ((*(i8 *)A(NEAR(x_g_ptr, 58))) = (i8)(l_n));
                                    for ((x_g_count2 = 0); (i16)(x_g_count2 != 61); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            ({ i8 r19_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); i8 *l18_ = &(*(i8 *)A(({ ptr *v_ = &x_text1; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); *l18_ = r19_; });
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
    return l_ok;
    return 0;
}

i16 x_relsym(void)
{
    if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 1) != 0) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 48)))) & 16) == 0))) {
        {
            ((*(i8 *)A(NEAR(x_cursym, 48))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 48)))) | 16)));
            (x_g_count3 = (i16)((*(i8 *)A(NEAR(x_cursym, 58)))));
            ({ i16 r21_ = 255; i16 *l20_ = &x_g_count3; *l20_ = (i16)(*l20_ & r21_); });
            (x_relsect = (*(ptr *)A(NEAR(AD(x_sectlist), (x_g_count3) * 4))));
            (x_relno = (u16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 44)))) & 255)));
            ({ u16 r23_ = (u16)(x_relno * 89); ptr *l22_ = &x_relsect; *l22_ = NEAR(*l22_, r23_); });
            (x_itemp = 0);
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))) & 255)));
                    (x_itemp2 = (u16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))) & 255)));
                    ({ u16 r25_ = (u16)(x_itemp2 + x_carry); u16 *l24_ = &x_itemp; *l24_ = (u16)(*l24_ + r25_); });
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
                }
            }
            (x_itemp = 0);
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), x_g_index3)))) & 255)));
                    ({ u16 r27_ = (u16)((u16)((u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_index3)))) + x_carry) & 255); u16 *l26_ = &x_itemp; *l26_ = (u16)(*l26_ + r27_); });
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
                }
            }
        }
    }
    return 0;
}

i16 x_findmod(ptr l_name)
{
    i16 l_ok;
    i16 l_order;
    i16 l_high;
    i16 l_low;
    i16 l_middle;
    (l_ok = 1);
    ({ i16 r28_ = (x_symfound = 0); x_libnum = r28_; });
    for (; (i16)(x_libnum != x_nlibs); ({ i16 *v_ = &x_libnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i16 r29_ = x_openraw(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50)))), 0); x_libfd = r29_; });
            if ((i16)(x_libfd < 0)) {
                {
                    (l_ok = 0);
                    x_printf(AD(x_msgopen), (const u16[]){(u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50)))))), (u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50))))) >> 16), 0, 0});
                }
            }
            else {
                {
                    (x_ltemp = 59);
                    x_lseek(x_libfd, x_ltemp, 0);
                    ({ i16 r30_ = (i16)x_read(x_libfd, AD(x_incname), 4); x_g_count = r30_; });
                    if ((i16)(x_g_count != 4)) {
                        {
                            (l_ok = 0);
                            x_printf(AD(x_msglib), (const u16[]){(u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50)))))), (u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50))))) >> 16), 0, 0});
                            break;
                        }
                    }
                    (x_ltemp2 = 0);
                    for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i32 r31_ = (x_ltemp = SHL_i32(x_ltemp2, (u16)(8))); x_ltemp2 = r31_; });
                            (x_g_index4 = (i16)(3 - x_g_index));
                            ({ i16 r33_ = (i16)((i16)((*(i8 *)A(NEAR(AD(x_incname), x_g_index4)))) & 255); i32 *l32_ = &x_ltemp2; *l32_ = (i32)(*l32_ | (i32)(r33_)); });
                        }
                    }
                    ({ i32 r34_ = x_lseek(x_libfd, x_ltemp2, 0); x_ltemp = r34_; });
                    ({ i16 r35_ = (i16)x_read(x_libfd, AD(x_g_byte), 1); x_g_index = r35_; });
                    ({ i16 r36_ = (i16)x_read(x_libfd, AD(x_g_byte2), 1); x_g_index2 = r36_; });
                    if ((i16)((i16)(x_g_index != 1) || (i16)(x_g_index2 != 1))) {
                        {
                            (l_ok = 0);
                            x_printf(AD(x_msglib), (const u16[]){(u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50)))))), (u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50))))) >> 16), 0, 0});
                            break;
                        }
                    }
                    (x_itemp = (u16)(x_g_byte));
                    ({ i16 r38_ = 255; u16 *l37_ = &x_itemp; *l37_ = (u16)(*l37_ & 255); });
                    (x_itemp2 = (u16)(x_g_byte2));
                    ({ i16 r40_ = 255; u16 *l39_ = &x_itemp2; *l39_ = (u16)(*l39_ & 255); });
                    (l_high = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
                    (l_low = 1);
                    ({ i32 r41_ = x_lseek(x_libfd, 0, 1); x_ltemp2 = r41_; });
                    while ((i16)(l_low <= l_high)) {
                        {
                            (l_middle = (i16)((i16)(l_low + l_high) / 2));
                            (x_ltemp = (i32)((i16)((i16)(l_middle - 1) * 70)));
                            ({ i32 r43_ = x_ltemp2; i32 *l42_ = &x_ltemp; *l42_ = (i32)(*l42_ + r43_); });
                            x_lseek(x_libfd, x_ltemp, 0);
                            ({ i16 r44_ = (i16)x_read(x_libfd, AD(x_incname), 32); x_g_count = r44_; });
                            if ((i16)(x_g_count != 32)) {
                                {
                                    (l_ok = 0);
                                    x_printf(AD(x_msglib), (const u16[]){(u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50)))))), (u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50))))) >> 16), 0, 0});
                                    break;
                                }
                            }
                            ((*(i8 *)A(NEAR(AD(x_incname), 32))) = 0);
                            ({ i16 r45_ = x_strncmp(l_name, AD(x_incname), 32); l_order = r45_; });
                            if ((i16)(l_order > 0)) {
                                {
                                    (l_low = (i16)(l_middle + 1));
                                }
                            }
                            else {
                                if ((i16)(l_order < 0)) {
                                    {
                                        (l_high = (i16)(l_middle - 1));
                                    }
                                }
                                else {
                                    {
                                        (x_symfound = 1);
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if ((i16)(x_symfound != 0)) {
                {
                    x_strcpy(NEAR(x_filename, (i16)(x_nfiles * 50)), l_name);
                    ((*(i16 *)A(NEAR(AD(x_filelib), (x_nfiles) * 2))) = x_libnum);
                    ({ i16 r46_ = x_addmod(); x_g_count = r46_; });
                    if ((i16)(x_g_count == 0)) {
                        {
                            (l_ok = 0);
                        }
                    }
                    ({ i16 *v_ = &x_nfiles; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    x_close(x_libfd);
                    break;
                }
            }
            x_close(x_libfd);
        }
    }
    return l_ok;
    return 0;
}

i16 x_addmod(void)
{
    i16 l_ok;
    i32 l_pos;
    (l_ok = 1);
    x_lseek(x_libfd, 8, 1);
    ({ i16 r47_ = (i16)x_read(x_libfd, AD(x_cmdline), 12); x_g_index = r47_; });
    if ((i16)(x_g_index != 12)) {
        {
            (l_ok = 0);
            x_printf(AD(x_msglib), (const u16[]){(u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50)))))), (u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50))))) >> 16), 0, 0});
        }
    }
    else {
        {
            ((*(i32 *)A(NEAR(AD(x_extpos), (x_nfiles) * 4))) = 0);
            (x_sectpos = 0);
            for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (l_pos = SHL_i32((*(i32 *)A(NEAR(AD(x_extpos), (x_nfiles) * 4))), (u16)(8)));
                    ((*(i32 *)A(NEAR(AD(x_extpos), (x_nfiles) * 4))) = l_pos);
                    (x_g_index4 = (i16)(3 - x_g_index));
                    ({ i16 r49_ = (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4)))) & 255); i32 *l48_ = &(*(i32 *)A(NEAR(AD(x_extpos), (x_nfiles) * 4))); *l48_ = (i32)(*l48_ | (i32)(r49_)); });
                    (l_pos = SHL_i32(x_sectpos, (u16)(8)));
                    (x_sectpos = l_pos);
                    (x_g_index4 = (i16)(7 - x_g_index));
                    ({ i16 r51_ = (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4)))) & 255); i32 *l50_ = &x_sectpos; *l50_ = (i32)(*l50_ | (i32)(r51_)); });
                }
            }
        }
    }
    ({ i16 r52_ = (i16)x_read(x_libfd, AD(x_cmdline), 16); x_g_index = r52_; });
    if ((i16)(x_g_index != 16)) {
        {
            (l_ok = 0);
            x_printf(AD(x_msglib), (const u16[]){(u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50)))))), (u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50))))) >> 16), 0, 0});
        }
    }
    else {
        {
            ((*(i32 *)A(NEAR(AD(x_codepos), (x_nfiles) * 4))) = 0);
            ((*(i32 *)A(NEAR(AD(x_globpos), (x_nfiles) * 4))) = 0);
            ((*(i32 *)A(NEAR(AD(x_allpos), (x_nfiles) * 4))) = 0);
            for ((x_g_index = 0); (i16)(x_g_index != 4); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (l_pos = SHL_i32((*(i32 *)A(NEAR(AD(x_codepos), (x_nfiles) * 4))), (u16)(8)));
                    ((*(i32 *)A(NEAR(AD(x_codepos), (x_nfiles) * 4))) = l_pos);
                    (x_g_index4 = (i16)(3 - x_g_index));
                    ({ i16 r54_ = (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4)))) & 255); i32 *l53_ = &(*(i32 *)A(NEAR(AD(x_codepos), (x_nfiles) * 4))); *l53_ = (i32)(*l53_ | (i32)(r54_)); });
                    (l_pos = SHL_i32((*(i32 *)A(NEAR(AD(x_globpos), (x_nfiles) * 4))), (u16)(8)));
                    ((*(i32 *)A(NEAR(AD(x_globpos), (x_nfiles) * 4))) = l_pos);
                    (x_g_index4 = (i16)(7 - x_g_index));
                    ({ i16 r56_ = (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4)))) & 255); i32 *l55_ = &(*(i32 *)A(NEAR(AD(x_globpos), (x_nfiles) * 4))); *l55_ = (i32)(*l55_ | (i32)(r56_)); });
                    (l_pos = SHL_i32((*(i32 *)A(NEAR(AD(x_allpos), (x_nfiles) * 4))), (u16)(8)));
                    ((*(i32 *)A(NEAR(AD(x_allpos), (x_nfiles) * 4))) = l_pos);
                    (x_g_index4 = (i16)(15 - x_g_index));
                    ({ i16 r58_ = (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index4)))) & 255); i32 *l57_ = &(*(i32 *)A(NEAR(AD(x_allpos), (x_nfiles) * 4))); *l57_ = (i32)(*l57_ | (i32)(r58_)); });
                }
            }
            x_lseek(x_libfd, (*(i32 *)A(NEAR(AD(x_allpos), (x_nfiles) * 4))), 0);
            (i16)x_read(x_libfd, AD(x_g_byte), 1);
            if ((i16)((i16)(x_g_byte) == 127)) {
                {
                    ((*(i32 *)A(NEAR(AD(x_allpos), (x_nfiles) * 4))) = 0);
                }
            }
            x_lseek(x_libfd, x_sectpos, 0);
            ({ i16 r59_ = (i16)x_read(x_libfd, AD(x_g_byte), 1); x_g_index = r59_; });
            if ((i16)(x_g_index != 1)) {
                {
                    (l_ok = 0);
                    x_printf(AD(x_msglib), (const u16[]){(u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50)))))), (u16)((u32)(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_libnum) * 50))))) >> 16), 0, 0});
                }
            }
            else {
                {
                    (x_itemp = (u16)(x_g_byte));
                    ({ i16 r61_ = 255; u16 *l60_ = &x_itemp; *l60_ = (u16)(*l60_ & 255); });
                    ((*(i16 *)A(NEAR(AD(x_sectcnt), (x_nfiles) * 2))) = (i16)(x_itemp));
                    for ((x_g_count = 0); (i16)(x_g_count != (*(i16 *)A(NEAR(AD(x_sectcnt), (x_nfiles) * 2)))); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i16 r62_ = x_rdsect(x_libfd, x_g_count); l_ok = r62_; });
                            if ((i16)(l_ok == 0)) {
                                {
                                    break;
                                }
                            }
                            ({ i8 r63_ = (x_g_byte = 0); x_g_byte2 = r63_; });
                            for ((x_g_index = 0); (i16)(x_g_index != 10); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ({ i8 r65_ = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_val), x_g_index))); i8 *l64_ = &x_g_byte; *l64_ = (i8)((i16)((i16)(*l64_) | (i16)(r65_))); });
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != 2); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ({ i8 r67_ = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (x_g_count) * 70))).m_seg), x_g_index))); i8 *l66_ = &x_g_byte2; *l66_ = (i8)((i16)((i16)(*l66_) | (i16)(r67_))); });
                                }
                            }
                            if ((i16)((i16)((i16)(x_g_byte) == 0) && (i16)((i16)(x_g_byte2) == 0))) {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 0);
                                    ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 1);
                                    ((*(i8 *)A(NEAR(AD(x_sectf21), x_g_count))) = 0);
                                }
                            }
                            else {
                                {
                                    ((*(i8 *)A(NEAR(AD(x_hasaddr), x_g_count))) = 1);
                                    ((*(i8 *)A(NEAR(AD(x_sectflg), x_g_count))) = 0);
                                    ((*(i8 *)A(NEAR(AD(x_sectf21), x_g_count))) = 0);
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != 2); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[2])A(NEAR(AD(x_startseg), (x_g_count) * 2)))), x_g_index))) = 0);
                                }
                            }
                            for ((x_g_index = 0); (i16)(x_g_index != 10); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_startadr), (x_g_count) * 10)))), x_g_index))) = 0);
                                }
                            }
                        }
                    }
                    if ((i16)(l_ok != 0)) {
                        {
                            (x_ltemp = (i32)((i16)((*(i16 *)A(NEAR(AD(x_sectcnt), (x_nfiles) * 2))) * 89)));
                            ({ ptr r68_ = x_alloc(x_ltemp); x_g_ptr = r68_; });
                            if ((i16)(x_memerr == 1)) {
                                {
                                    x_printf(AD(x_msgmem), (const u16[]){0, 0});
                                    (l_ok = 0);
                                }
                            }
                            else {
                                {
                                    ((*(ptr *)A(NEAR(AD(x_sectlist), (x_nfiles) * 4))) = x_g_ptr);
                                    (x_newsect = x_g_ptr);
                                    for ((x_g_count = 0); (i16)(x_g_count != (*(i16 *)A(NEAR(AD(x_sectcnt), (x_nfiles) * 2)))); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            x_mksect(x_g_count);
                                        }
                                    }
                                    ({ i16 r69_ = x_rdglobs(x_libfd, x_nfiles); l_ok = r69_; });
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return l_ok;
    return 0;
}

i16 x_rdexts(i16 l_n)
{
    i16 l_ok;
    (l_ok = 1);
    if ((i16)((*(i32 *)A(NEAR(AD(x_extpos), (l_n) * 4))) == 0)) {
        {
            if ((i16)(x_nfiles > 10)) {
                {
                    ({ i16 r70_ = x_openraw(NEAR(x_filename, (i16)(l_n * 50)), 0); x_infd = r70_; });
                }
            }
            else {
                {
                    (x_infd = (*(i16 *)A(NEAR(AD(x_filefd), (l_n) * 2))));
                }
            }
            (x_ltemp = 315);
        }
    }
    else {
        {
            (x_g_count = (*(i16 *)A(NEAR(AD(x_filelib), (l_n) * 2))));
            ({ i16 r71_ = x_openraw(AD((*(i8 (*)[50])A(NEAR(x_libname, (x_g_count) * 50)))), 0); x_infd = r71_; });
            (x_ltemp = (*(i32 *)A(NEAR(AD(x_extpos), (l_n) * 4))));
        }
    }
    x_lseek(x_infd, x_ltemp, 0);
    ({ i16 r72_ = (i16)x_read(x_infd, AD(x_g_byte), 1); x_g_index = r72_; });
    ({ i16 r73_ = (i16)x_read(x_infd, AD(x_g_byte2), 1); x_g_index2 = r73_; });
    if ((i16)((i16)(x_g_index != 1) || (i16)(x_g_index2 != 1))) {
        {
            x_printf(AD(x_msgexts), (const u16[]){(u16)((u32)(NEAR(x_filename, (i16)(l_n * 50)))), (u16)((u32)(NEAR(x_filename, (i16)(l_n * 50))) >> 16), 0, 0});
            (l_ok = 0);
        }
    }
    else {
        {
            (x_itemp = (u16)(x_g_byte));
            ({ i16 r75_ = 255; u16 *l74_ = &x_itemp; *l74_ = (u16)(*l74_ & 255); });
            (x_itemp2 = (u16)(x_g_byte2));
            ({ i16 r77_ = 255; u16 *l76_ = &x_itemp2; *l76_ = (u16)(*l76_ & 255); });
            (x_nexts = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            if ((i16)(x_nexts != 0)) {
                {
                    (x_g_index = (i16)(x_nexts * 59));
                    (x_extp = x_extlist);
                    if ((i16)((i16)(x_g_index & (-32768)) == 0)) {
                        {
                            ({ i16 r78_ = (i16)x_read(x_infd, x_extp, (u16)(x_g_index)); x_g_index2 = r78_; });
                            if ((i16)(x_g_index2 != x_g_index)) {
                                {
                                    x_printf(AD(x_msgexts), (const u16[]){(u16)((u32)(NEAR(x_filename, (i16)(l_n * 50)))), (u16)((u32)(NEAR(x_filename, (i16)(l_n * 50))) >> 16), 0, 0});
                                    (l_ok = 0);
                                }
                            }
                        }
                    }
                    else {
                        {
                            (x_g_count2 = 32767);
                            ({ i16 r79_ = (i16)x_read(x_infd, x_extp, (u16)(x_g_count2)); x_g_index2 = r79_; });
                            if ((i16)(x_g_index2 != x_g_count2)) {
                                {
                                    x_printf(AD(x_msgexts), (const u16[]){(u16)((u32)(NEAR(x_filename, (i16)(l_n * 50)))), (u16)((u32)(NEAR(x_filename, (i16)(l_n * 50))) >> 16), 0, 0});
                                    (l_ok = 0);
                                }
                            }
                            else {
                                {
                                    ({ i16 r81_ = x_g_count2; ptr *l80_ = &x_extp; *l80_ = NEAR(*l80_, r81_); });
                                    (x_g_count2 = (i16)(x_g_index - x_g_count2));
                                    ({ i16 r82_ = (i16)x_read(x_infd, x_extp, (u16)(x_g_count2)); x_g_index2 = r82_; });
                                    if ((i16)(x_g_index2 != x_g_count2)) {
                                        {
                                            x_printf(AD(x_msgexts), (const u16[]){(u16)((u32)(NEAR(x_filename, (i16)(l_n * 50)))), (u16)((u32)(NEAR(x_filename, (i16)(l_n * 50))) >> 16), 0, 0});
                                            (l_ok = 0);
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
    return l_ok;
    return 0;
}

i16 x_needmods(i16 l_n)
{
    i16 l_ok;
    i16 l_i;
    (l_ok = 1);
    for ((l_i = 0); (i16)(l_i != x_nexts); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_extp = NEAR(x_extlist, (i16)(l_i * 59)));
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 8) == 0)) {
                {
                    (x_g_ptr = x_extp);
                    for ((x_g_index3 = 0); (i16)(x_g_index3 != 59); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3))) = (*(i8 *)A(x_g_ptr)));
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                        }
                    }
                    ((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3))) = 0);
                    ({ i16 r83_ = x_lookup(AD(x_cmdline)); x_g_index3 = r83_; });
                    if ((i16)(x_g_index3 != 1)) {
                        {
                            ({ i16 r84_ = x_findmod(AD(x_cmdline)); x_g_index3 = r84_; });
                            if ((i16)(x_g_index3 != 1)) {
                                {
                                    (l_ok = 0);
                                }
                            }
                            if ((i16)((i16)(x_nfiles == 256) && (i16)(l_i != x_nexts))) {
                                {
                                    (l_ok = 0);
                                    x_printf(AD(t_library_13), (const u16[]){(u16)((u32)(NEAR(x_filename, (i16)(l_n * 50)))), (u16)((u32)(NEAR(x_filename, (i16)(l_n * 50))) >> 16), 0, 0});
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return l_ok;
    return 0;
}

i16 x_rdsect(i16 l_fd, i16 l_n)
{
    i16 l_ok;
    (l_ok = 1);
    ({ i16 r85_ = (i16)x_read(l_fd, AD((*(struct S_sect *)A(NEAR(x_secttab, (l_n) * 70))).m_name), 32); x_g_index = r85_; });
    if ((i16)(x_g_index != 32)) {
        {
            (l_ok = 0);
        }
    }
    else {
        {
            ({ i16 r86_ = (i16)x_read(l_fd, AD((*(struct S_sect *)A(NEAR(x_secttab, (l_n) * 70))).m_val), 10); x_g_index = r86_; });
            if ((i16)(x_g_index != 10)) {
                {
                    (l_ok = 0);
                }
            }
            else {
                {
                    ({ i16 r87_ = (i16)x_read(l_fd, AD((*(struct S_sect *)A(NEAR(x_secttab, (l_n) * 70))).m_seg), 2); x_g_index = r87_; });
                    if ((i16)(x_g_index != 2)) {
                        {
                            (l_ok = 0);
                        }
                    }
                    else {
                        {
                            ({ i16 r88_ = (i16)x_read(l_fd, AD((*(struct S_sect *)A(NEAR(x_secttab, (l_n) * 70))).m_size), 10); x_g_index = r88_; });
                            if ((i16)(x_g_index != 10)) {
                                {
                                    (l_ok = 0);
                                }
                            }
                            else {
                                {
                                    ({ i16 r89_ = (i16)x_read(l_fd, AD((*(struct S_sect *)A(NEAR(x_secttab, (l_n) * 70))).m_flags), 1); x_g_index = r89_; });
                                    if ((i16)(x_g_index != 1)) {
                                        {
                                            (l_ok = 0);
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
    return l_ok;
    return 0;
}

i16 x_mksect(i16 l_n)
{
    (x_g_ptr = x_newsect);
    for ((x_g_index2 = 0); (i16)(x_g_index2 != 32); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_n) * 70))).m_name), x_g_index2))));
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_hasaddr), l_n))));
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_sectf21), l_n))));
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_sectflg), l_n))));
    for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_n) * 70))).m_val), x_g_index2))));
        }
    }
    for ((x_g_index2 = 0); (i16)(x_g_index2 != 2); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_n) * 70))).m_seg), x_g_index2))));
        }
    }
    for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_startadr), (l_n) * 10)))), x_g_index2))));
        }
    }
    for ((x_g_index2 = 0); (i16)(x_g_index2 != 2); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(i8 (*)[2])A(NEAR(AD(x_startseg), (l_n) * 2)))), x_g_index2))));
        }
    }
    for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    for ((x_g_index2 = 0); (i16)(x_g_index2 != 2); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    for ((x_g_index2 = 0); (i16)(x_g_index2 != 10); ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD((*(struct S_sect *)A(NEAR(x_secttab, (l_n) * 70))).m_size), x_g_index2))));
        }
    }
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 1);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 0);
    ((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_sectf58), l_n))));
    (x_newsect = x_g_ptr);
    return 0;
}

void setup_library(void)
{
    memcpy(&x_msgmult, &first_msgmult, sizeof first_msgmult);
    memcpy(&x_msgfound, &first_msgfound, sizeof first_msgfound);
    memcpy(&x_msgand, &first_msgand, sizeof first_msgand);
    memcpy(&x_msglobs, &first_msglobs, sizeof first_msglobs);
    memcpy(&x_msgmem, &first_msgmem, sizeof first_msgmem);
    memcpy(&x_msgopen, &first_msgopen, sizeof first_msgopen);
    memcpy(&x_msglib, &first_msglib, sizeof first_msglib);
    memcpy(&x_msgexts, &first_msgexts, sizeof first_msgexts);
}
