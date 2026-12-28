// Made by port/translate.py from src/lib/library.c
// Changes belong in that file

#include "lattice.h"

struct S_module {
    u8 m_name[33];
    u8 m_date[9];
    i16 m_num;
    i16 m_infile;
    i16 m_flags;
    ptr m_next;
    ptr m_prev;
};
_Static_assert(sizeof(struct S_module) == 56, "layout");
struct S_symbol {
    u8 m_name[61];
    ptr m_next;
};
_Static_assert(sizeof(struct S_symbol) == 65, "layout");

extern i16 x_scrfail;
extern i16 x_iserror;
extern i16 x_showarg;
extern i16 x_quitting;
extern i16 x_redraw;
extern i16 x_isnew;
extern i16 x_libopen;
extern i16 x_nmods;
extern i16 x_nexterns;
extern i16 x_nglobals;
extern i16 x_nsects;
extern i16 x_nextnum;
extern i16 x_nomem;
extern i16 x_nused;
extern i16 x_isall;
extern i16 x_corrupt;
extern i16 x_isdup;
extern i16 x_incmd;
extern i16 x_g_index;
extern u16 x_memleft;
extern u8 x_recsize;
extern u8 x_fillchar;
extern ptr x_errmsg;
extern ptr x_cmdptr;
extern ptr x_badname;
extern ptr x_iobuf;
extern ptr x_iobuf2;
extern u8 x_argname[];
extern u8 x_cmdline[];
extern u8 x_libname[];
extern u8 x_tmpname[];
extern u8 x_modname[];
extern u8 x_datestr[];
extern i32 x_ltemp;
extern ptr x_curmod;
extern ptr x_topmod;
extern ptr x_botmod;
extern ptr x_firstmod;
extern i16 x_prefixed;
extern i16 x_ispacked;
extern i16 x_exists;
extern i16 x_g_count2;
extern i16 x_g_index2;
extern i16 x_g_count;
extern i16 x_sectcnt[];
extern i16 x_extcount[];
extern i16 x_globcnt[];
extern u8 x_recbyte;
extern ptr x_g_ptr;
extern u8 x_symbuf[];
extern u8 x_objname[];
extern u8 x_filetab[][50];
extern i32 x_globpos[];
extern i16 x_cputype;
extern i16 x_addrdig;
extern i16 x_segdig;
extern i16 x_g_1a38;
extern u8 x_linkopts[];
extern i16 x_outfd;
extern i16 x_infd;
extern i16 x_g_num;
extern i16 x_g_index3;
extern i16 x_itemp;
extern i16 x_itemp2;
extern u8 x_g_byte;
extern u8 x_g_byte2;
extern ptr x_bufptr;
extern i32 x_nextpos;
extern i32 x_libglobs;
extern i32 x_libsects;
extern i32 x_libsyms;
extern i32 x_libmods;
extern i32 x_sympos[];
extern i32 x_codepos[];
extern i32 x_sectpos[];
extern i32 x_extpos[];
extern i32 x_symlen[];
extern i32 x_codelen[];
extern u8 x_msgsave[];
i16 x_docmd(void);
i16 x_cmdadd(void);
i16 x_cmddel(void);
i16 x_cmdnew(void);
i16 x_cmdstat(void);
i16 x_cmdhelp(void);
i16 x_cmdquit(void);
i16 x_cmdexit(void);
i16 x_cmdrep(void);
i16 x_cmdtop(void);
i16 x_cmdbot(void);
i16 x_opendisp(void);
i16 x_heading(void);
i16 x_closdisp(void);
i16 x_showlist(void);
i16 x_prompt(ptr, i16);
i16 x_readline(ptr);
i16 x_curleft(void);
i16 x_curright(void);
i16 x_showval(ptr, i16);
i16 x_showhelp(i16);
i16 x_showstat(void);
i16 x_clrlist(void);
i16 x_drawlist(void);
i16 x_barup(void);
i16 x_bardown(void);
i16 x_unshow(ptr);
i16 x_showmod(ptr);
i16 x_ask(ptr, i16);
i16 x_showerr(void);
i16 x_setdate(i32);
i16 x_tobcd(i16);
i16 x_newfile(ptr, i16);
i16 x_openfile(ptr, i16);
i16 x_swaplibs(void);
i16 x_setext(ptr, u8, u8, u8);
ptr x_getmem(i16);
i16 x_wrhead(void);
i16 x_savelib(void);
i16 x_wrmods(void);
i16 x_wrlong(i32);
i16 x_wrsyms(void);
i16 x_loadlib(void);
i16 x_rdmods(i16);
i16 x_readobj(i16, i16);
i16 x_findobj(i16);
i16 x_nextobj(i16, i16);
i16 x_firstobj(i16);
i16 x_main(i16, ptr);
i16 x_errline(void);
i16 x_errcmd(void);
i16 x_errread(ptr);
i16 x_errwrite(ptr);
i16 x_erropen(ptr);
i16 x_errfind(void);
i16 x_errundef(void);
i16 x_errmem(void);
i16 x_errfname(void);
i16 x_errseek(ptr);
i16 x_errdel(void);
i16 x_errnew(void);
i16 x_errobj(ptr);
i16 x_errargs(void);
i16 x_errpack(void);
i16 x_errmult(void);
i16 x_errmax(void);
i16 x_erropt(void);
i16 x_errrec(void);
i16 x_errchar(void);
i16 x_errhelp(void);
i16 x_errcorr(ptr);
ptr x_newmod(void);
ptr x_findmod(ptr);
i16 x_insmod(ptr);
i16 x_unlinkm(ptr);
i16 x_freemods(void);
i16 x_delglobs(ptr);
i16 x_openobj(void);
i16 x_getname(void);
i16 x_addmods(void);
i16 x_addobjs(i16);
i16 x_basename(ptr);
i16 x_repmods(void);
i16 x_repobjs(i16);
i16 x_hash(ptr);
ptr x_findsym(ptr);
ptr x_addsym(ptr);
i16 x_delsym(ptr);
i16 x_freesyms(void);
i16 x_freechn(ptr);
i16 x_copysym(ptr, ptr);
DATA u8 t_library_1[] = {32, 105, 110, 32, 102, 105, 108, 101, 32, 0};
DATA u8 t_library_2[] = {32, 105, 110, 32, 102, 105, 108, 101, 32, 0};
DATA u8 t_library_3[] = {32, 105, 110, 32, 102, 105, 108, 101, 32, 0};
extern ptr x_cursym;

i16 x_wrhead(void)
{
    i16 l_ok;
    (l_ok = 1);
    (x_g_byte = 91);
    ({ i16 r1_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r1_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            goto L_out;
        }
    }
    (x_g_byte = (u8)(x_cputype));
    ({ i16 r2_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r2_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            goto L_out;
        }
    }
    (x_g_byte = (u8)(x_segdig));
    ({ i16 r3_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r3_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            goto L_out;
        }
    }
    (x_g_byte = (u8)(x_addrdig));
    ({ i16 r4_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r4_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            goto L_out;
        }
    }
    for ((x_g_index = 0); (i16)(x_g_index <= 11); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_g_byte = 0);
            ({ i16 r5_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_count2 = r5_; });
            if ((i16)(x_g_count2 != 1)) {
                {
                    (l_ok = 0);
                    goto L_out;
                }
            }
        }
    }
    (x_g_byte = (u8)(x_g_1a38));
    ({ i16 r6_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r6_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            goto L_out;
        }
    }
    ({ i16 r7_ = (i16)x_write(x_outfd, AD(x_recsize), 1); x_g_index = r7_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            goto L_out;
        }
    }
    ({ i16 r8_ = (i16)x_write(x_outfd, AD(x_fillchar), 1); x_g_index = r8_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            goto L_out;
        }
    }
    for ((x_g_index = 0); (i16)(x_g_index <= 39); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i16 r9_ = (i16)x_write(x_outfd, AD((*(u8 *)A(FAR(AD(x_linkopts), x_g_index)))), 1); x_g_count2 = r9_; });
            if ((i16)(x_g_count2 != 1)) {
                {
                    (l_ok = 0);
                    goto L_out;
                }
            }
        }
    }
    for ((x_g_index = 0); (i16)(x_g_index <= 255); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_g_byte = 0);
            ({ i16 r10_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_count2 = r10_; });
            if ((i16)(x_g_count2 != 1)) {
                {
                    (l_ok = 0);
                    goto L_out;
                }
            }
        }
    }
    L_out:;
    return l_ok;
    return 0;
}

i16 x_savelib(void)
{
    i16 l_ok;
    i32 l_left;
    ptr l_mod;
    (l_ok = 0);
    (l_mod = x_firstmod);
    (x_badname = AD(x_libname));
    x_ask(AD(x_msgsave), 5);
    ({ i16 r11_ = x_newfile(AD(x_tmpname), 511); x_outfd = r11_; });
    if ((i16)(x_outfd == (-1))) {
        {
            x_errnew();
            goto L_done;
        }
    }
    x_close(x_outfd);
    ({ i16 r12_ = x_openfile(AD(x_tmpname), 2); x_outfd = r12_; });
    ({ i16 r13_ = x_wrhead(); l_ok = r13_; });
    if ((i16)(l_ok == 0)) {
        {
            x_errwrite(AD(x_tmpname));
            goto L_done;
        }
    }
    (x_g_byte = (u8)(x_nexterns));
    ({ i16 r14_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r14_; });
    if ((i16)(x_g_index != 1)) {
        {
            x_errwrite(AD(x_tmpname));
            goto L_done;
        }
    }
    (x_g_byte = (u8)(SHR_i16(x_nexterns, (u16)(8))));
    ({ i16 r15_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r15_; });
    if ((i16)(x_g_index != 1)) {
        {
            x_errwrite(AD(x_tmpname));
            goto L_done;
        }
    }
    for (; ; ) {
        {
            if ((i16)(l_mod == 0)) {
                {
                    break;
                }
            }
            if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
                {
                    ({ i16 r16_ = x_openfile(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))), 0); x_infd = r16_; });
                }
            }
            else {
                {
                    ({ i16 r17_ = x_openfile(AD(x_libname), 0); x_infd = r17_; });
                }
            }
            if ((i16)(x_infd < 0)) {
                {
                    if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
                        {
                            x_erropen(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                        }
                    }
                    else {
                        {
                            x_erropen(AD(x_libname));
                        }
                    }
                    goto L_done;
                }
            }
            (x_ltemp = (*(i32 *)A(FAR(AD(x_extpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
            x_lseek(x_infd, x_ltemp, 0);
            ({ i32 r18_ = x_lseek(x_outfd, 0, 1); x_ltemp = r18_; });
            ((*(i32 *)A(FAR(AD(x_extpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = x_ltemp);
            if ((i16)((*(i16 *)A(FAR(AD(x_extcount), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2)))) != 0)) {
                {
                    (x_g_byte = (u8)((*(i16 *)A(FAR(AD(x_extcount), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2))))));
                    ({ i16 r19_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r19_; });
                    if ((i16)(x_g_index != 1)) {
                        {
                            x_errwrite(AD(x_tmpname));
                            goto L_fail;
                        }
                    }
                    (x_g_byte = (u8)(SHR_i16((*(i16 *)A(FAR(AD(x_extcount), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2)))), (u16)(8))));
                    ({ i16 r20_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r20_; });
                    if ((i16)(x_g_index != 1)) {
                        {
                            x_errwrite(AD(x_tmpname));
                            goto L_fail;
                        }
                    }
                    (x_g_count2 = (i16)((*(i16 *)A(FAR(AD(x_extcount), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2)))) * 59));
                    (x_bufptr = x_iobuf);
                    if ((i16)((i16)(x_g_count2 & (-32768)) == 0)) {
                        {
                            ({ i16 r21_ = (i16)x_read(x_infd, x_bufptr, (u16)(x_g_count2)); x_g_index2 = r21_; });
                            if ((i16)(x_g_index2 != x_g_count2)) {
                                {
                                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                    goto L_fail;
                                }
                            }
                            ({ i16 r22_ = (i16)x_write(x_outfd, x_bufptr, (u16)(x_g_count2)); x_g_index2 = r22_; });
                            if ((i16)(x_g_index2 != x_g_count2)) {
                                {
                                    x_errwrite(AD(x_tmpname));
                                    goto L_fail;
                                }
                            }
                        }
                    }
                    else {
                        {
                            (x_g_count = 32767);
                            ({ i16 r23_ = (i16)x_read(x_infd, x_bufptr, (u16)(x_g_count)); x_g_index2 = r23_; });
                            if ((i16)(x_g_index2 != x_g_count)) {
                                {
                                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                    goto L_fail;
                                }
                            }
                            ({ i16 r24_ = (i16)x_write(x_outfd, x_bufptr, (u16)(x_g_count)); x_g_index2 = r24_; });
                            if ((i16)(x_g_index2 != x_g_count)) {
                                {
                                    x_errwrite(AD(x_tmpname));
                                    goto L_fail;
                                }
                            }
                            ({ i16 r26_ = x_g_count; ptr *l25_ = &x_bufptr; *l25_ = FAR(*l25_, r26_); });
                            (x_g_count = (i16)(x_g_count2 - x_g_count));
                            ({ i16 r27_ = (i16)x_read(x_infd, x_bufptr, (u16)(x_g_count)); x_g_index2 = r27_; });
                            if ((i16)(x_g_index2 != x_g_count)) {
                                {
                                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                    goto L_fail;
                                }
                            }
                            ({ i16 r28_ = (i16)x_write(x_outfd, x_bufptr, (u16)(x_g_count)); x_g_index2 = r28_; });
                            if ((i16)(x_g_index2 != x_g_count)) {
                                {
                                    x_errwrite(AD(x_tmpname));
                                    goto L_fail;
                                }
                            }
                        }
                    }
                }
            }
            else {
                {
                    (x_g_byte = 0);
                    ({ i16 r29_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r29_; });
                    if ((i16)(x_g_index != 1)) {
                        {
                            x_errwrite(AD(x_tmpname));
                            goto L_fail;
                        }
                    }
                    ({ i16 r30_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r30_; });
                    if ((i16)(x_g_index != 1)) {
                        {
                            x_errwrite(AD(x_tmpname));
                            goto L_fail;
                        }
                    }
                }
            }
            x_close(x_infd);
            (l_mod = (*(struct S_module *)A(l_mod)).m_next);
        }
    }
    ({ i32 r31_ = x_lseek(x_outfd, 0, 1); x_libsects = r31_; });
    (x_g_byte = (u8)(x_nsects));
    ({ i16 r32_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r32_; });
    if ((i16)(x_g_index != 1)) {
        {
            x_errwrite(AD(x_tmpname));
            goto L_done;
        }
    }
    (x_g_byte = (u8)(SHR_i16(x_nsects, (u16)(8))));
    ({ i16 r33_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r33_; });
    if ((i16)(x_g_index != 1)) {
        {
            x_errwrite(AD(x_tmpname));
            goto L_done;
        }
    }
    (l_mod = x_firstmod);
    for (; ; ) {
        {
            if ((i16)(l_mod == 0)) {
                {
                    break;
                }
            }
            if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
                {
                    ({ i16 r34_ = x_openfile(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))), 0); x_infd = r34_; });
                }
            }
            else {
                {
                    ({ i16 r35_ = x_openfile(AD(x_libname), 0); x_infd = r35_; });
                }
            }
            if ((i16)(x_infd < 0)) {
                {
                    if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
                        {
                            x_erropen(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                        }
                    }
                    else {
                        {
                            x_erropen(AD(x_libname));
                        }
                    }
                    goto L_done;
                }
            }
            (x_ltemp = (*(i32 *)A(FAR(AD(x_sectpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
            x_lseek(x_infd, x_ltemp, 0);
            ({ i32 r36_ = x_lseek(x_outfd, 0, 1); x_ltemp = r36_; });
            ((*(i32 *)A(FAR(AD(x_sectpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = x_ltemp);
            (x_g_byte = (u8)((*(i16 *)A(FAR(AD(x_sectcnt), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2))))));
            ({ i16 r37_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r37_; });
            if ((i16)(x_g_index != 1)) {
                {
                    x_errwrite(AD(x_tmpname));
                    goto L_fail;
                }
            }
            (x_bufptr = x_iobuf);
            for ((x_g_index = 0); (i16)(x_g_index < (*(i16 *)A(FAR(AD(x_sectcnt), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2))))); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_g_count2 = 55);
                    ({ i16 r38_ = (i16)x_read(x_infd, x_bufptr, (u16)(x_g_count2)); x_g_index2 = r38_; });
                    if ((i16)(x_g_index2 != x_g_count2)) {
                        {
                            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                            goto L_fail;
                        }
                    }
                    ({ i16 r39_ = (i16)x_write(x_outfd, x_bufptr, (u16)(x_g_count2)); x_g_index2 = r39_; });
                    if ((i16)(x_g_index2 != x_g_count2)) {
                        {
                            x_errwrite(AD(x_tmpname));
                            goto L_fail;
                        }
                    }
                }
            }
            x_close(x_infd);
            (l_mod = (*(struct S_module *)A(l_mod)).m_next);
        }
    }
    (l_mod = x_firstmod);
    for (; ; ) {
        {
            if ((i16)(l_mod == 0)) {
                {
                    break;
                }
            }
            if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
                {
                    ({ i16 r40_ = x_openfile(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))), 0); x_infd = r40_; });
                }
            }
            else {
                {
                    ({ i16 r41_ = x_openfile(AD(x_libname), 0); x_infd = r41_; });
                }
            }
            if ((i16)(x_infd < 0)) {
                {
                    if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
                        {
                            x_erropen(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                        }
                    }
                    else {
                        {
                            x_erropen(AD(x_libname));
                        }
                    }
                    goto L_done;
                }
            }
            (l_left = (*(i32 *)A(FAR(AD(x_codepos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
            (x_ltemp = l_left);
            x_lseek(x_infd, x_ltemp, 0);
            ({ i32 r42_ = x_lseek(x_outfd, 0, 1); x_ltemp = r42_; });
            ((*(i32 *)A(FAR(AD(x_codepos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = x_ltemp);
            if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
                {
                    (l_left = (i32)((i32)((*(i32 *)A(FAR(AD(x_globpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) - l_left) - 2));
                    ((*(i32 *)A(FAR(AD(x_codelen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = l_left);
                }
            }
            else {
                {
                    (l_left = (*(i32 *)A(FAR(AD(x_codelen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
                }
            }
            while ((i16)(l_left != 0)) {
                {
                    if ((i16)(l_left <= 16384)) {
                        {
                            (x_g_count2 = (i16)(l_left));
                            ({ i16 r43_ = (i16)x_read(x_infd, x_iobuf2, (u16)(x_g_count2)); x_g_index2 = r43_; });
                            if ((i16)(x_g_index2 != x_g_count2)) {
                                {
                                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                    goto L_fail;
                                }
                            }
                            ({ i16 r44_ = (i16)x_write(x_outfd, x_iobuf2, (u16)(x_g_count2)); x_g_index2 = r44_; });
                            if ((i16)(x_g_index2 != x_g_count2)) {
                                {
                                    x_errwrite(AD(x_tmpname));
                                    goto L_fail;
                                }
                            }
                        }
                    }
                    else {
                        {
                            (x_g_count2 = 16384);
                            ({ i16 r45_ = (i16)x_read(x_infd, x_iobuf2, (u16)(x_g_count2)); x_g_index2 = r45_; });
                            if ((i16)(x_g_index2 != x_g_count2)) {
                                {
                                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                    goto L_fail;
                                }
                            }
                            ({ i16 r46_ = (i16)x_write(x_outfd, x_iobuf2, (u16)(x_g_count2)); x_g_index2 = r46_; });
                            if ((i16)(x_g_index2 != x_g_count2)) {
                                {
                                    x_errwrite(AD(x_tmpname));
                                    goto L_fail;
                                }
                            }
                        }
                    }
                    ({ i16 r48_ = x_g_count2; i32 *l47_ = &l_left; *l47_ = (i32)(*l47_ - (i32)(r48_)); });
                }
            }
            x_close(x_infd);
            (l_mod = (*(struct S_module *)A(l_mod)).m_next);
        }
    }
    ({ i32 r49_ = x_lseek(x_outfd, 0, 1); x_libglobs = r49_; });
    (x_g_byte = (u8)(x_nglobals));
    ({ i16 r50_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r50_; });
    if ((i16)(x_g_index != 1)) {
        {
            x_errwrite(AD(x_tmpname));
            goto L_done;
        }
    }
    (x_g_byte = (u8)(SHR_i16(x_nglobals, (u16)(8))));
    ({ i16 r51_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r51_; });
    if ((i16)(x_g_index != 1)) {
        {
            x_errwrite(AD(x_tmpname));
            goto L_done;
        }
    }
    (l_mod = x_firstmod);
    for (; ; ) {
        {
            if ((i16)(l_mod == 0)) {
                {
                    break;
                }
            }
            if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
                {
                    ({ i16 r52_ = x_openfile(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))), 0); x_infd = r52_; });
                }
            }
            else {
                {
                    ({ i16 r53_ = x_openfile(AD(x_libname), 0); x_infd = r53_; });
                }
            }
            if ((i16)(x_infd < 0)) {
                {
                    if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
                        {
                            x_erropen(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                        }
                    }
                    else {
                        {
                            x_erropen(AD(x_libname));
                        }
                    }
                    goto L_done;
                }
            }
            (x_ltemp = (*(i32 *)A(FAR(AD(x_globpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
            x_lseek(x_infd, x_ltemp, 0);
            ({ i32 r54_ = x_lseek(x_outfd, 0, 1); x_ltemp = r54_; });
            ((*(i32 *)A(FAR(AD(x_globpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = x_ltemp);
            if ((i16)((*(i16 *)A(FAR(AD(x_globcnt), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2)))) != 0)) {
                {
                    (x_g_byte = (u8)((*(i16 *)A(FAR(AD(x_globcnt), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2))))));
                    ({ i16 r55_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r55_; });
                    if ((i16)(x_g_index != 1)) {
                        {
                            x_errwrite(AD(x_tmpname));
                            goto L_fail;
                        }
                    }
                    (x_g_byte = (u8)(SHR_i16((*(i16 *)A(FAR(AD(x_globcnt), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2)))), (u16)(8))));
                    ({ i16 r56_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r56_; });
                    if ((i16)(x_g_index != 1)) {
                        {
                            x_errwrite(AD(x_tmpname));
                            goto L_fail;
                        }
                    }
                    (x_g_count2 = (i16)((*(i16 *)A(FAR(AD(x_globcnt), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2)))) * 59));
                    (x_bufptr = x_iobuf);
                    if ((i16)((i16)(x_g_count2 & (-32768)) == 0)) {
                        {
                            ({ i16 r57_ = (i16)x_read(x_infd, x_bufptr, (u16)(x_g_count2)); x_g_index2 = r57_; });
                            if ((i16)(x_g_index2 != x_g_count2)) {
                                {
                                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                    goto L_fail;
                                }
                            }
                            ({ i16 r58_ = (i16)x_write(x_outfd, x_bufptr, (u16)(x_g_count2)); x_g_index2 = r58_; });
                            if ((i16)(x_g_index2 != x_g_count2)) {
                                {
                                    x_errwrite(AD(x_tmpname));
                                    goto L_fail;
                                }
                            }
                        }
                    }
                    else {
                        {
                            (x_g_count = 32767);
                            ({ i16 r59_ = (i16)x_read(x_infd, x_bufptr, (u16)(x_g_count)); x_g_index2 = r59_; });
                            if ((i16)(x_g_index2 != x_g_count)) {
                                {
                                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                    goto L_fail;
                                }
                            }
                            ({ i16 r60_ = (i16)x_write(x_outfd, x_bufptr, (u16)(x_g_count)); x_g_index2 = r60_; });
                            if ((i16)(x_g_index2 != x_g_count)) {
                                {
                                    x_errwrite(AD(x_tmpname));
                                    goto L_fail;
                                }
                            }
                            ({ i16 r62_ = x_g_count; ptr *l61_ = &x_bufptr; *l61_ = FAR(*l61_, r62_); });
                            (x_g_count = (i16)(x_g_count2 - x_g_count));
                            ({ i16 r63_ = (i16)x_read(x_infd, x_bufptr, (u16)(x_g_count)); x_g_index2 = r63_; });
                            if ((i16)(x_g_index2 != x_g_count)) {
                                {
                                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                    goto L_fail;
                                }
                            }
                            ({ i16 r64_ = (i16)x_write(x_outfd, x_bufptr, (u16)(x_g_count)); x_g_index2 = r64_; });
                            if ((i16)(x_g_index2 != x_g_count)) {
                                {
                                    x_errwrite(AD(x_tmpname));
                                    goto L_fail;
                                }
                            }
                        }
                    }
                }
            }
            else {
                {
                    (x_g_byte = 0);
                    ({ i16 r65_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r65_; });
                    if ((i16)(x_g_index != 1)) {
                        {
                            x_errwrite(AD(x_tmpname));
                            goto L_fail;
                        }
                    }
                    ({ i16 r66_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r66_; });
                    if ((i16)(x_g_index != 1)) {
                        {
                            x_errwrite(AD(x_tmpname));
                            goto L_fail;
                        }
                    }
                }
            }
            x_close(x_infd);
            (l_mod = (*(struct S_module *)A(l_mod)).m_next);
        }
    }
    (l_mod = x_firstmod);
    ({ i32 r67_ = x_lseek(x_outfd, 0, 1); x_libsyms = r67_; });
    ({ i16 r68_ = x_wrsyms(); x_g_index = r68_; });
    if ((i16)(x_g_index == 0)) {
        {
            goto L_done;
        }
    }
    ({ i32 r69_ = x_lseek(x_outfd, 0, 1); x_libmods = r69_; });
    ({ i16 r70_ = x_wrmods(); x_g_index = r70_; });
    if ((i16)(x_g_index == 0)) {
        {
            goto L_done;
        }
    }
    ({ i32 r71_ = x_lseek(x_outfd, 4, 0); x_ltemp = r71_; });
    ({ i16 r72_ = x_wrlong(x_libglobs); x_g_index = r72_; });
    if ((i16)(x_g_index == 0)) {
        {
            x_errwrite(AD(x_tmpname));
            goto L_done;
        }
    }
    ({ i16 r73_ = x_wrlong(x_libsects); x_g_index = r73_; });
    if ((i16)(x_g_index == 0)) {
        {
            x_errwrite(AD(x_tmpname));
            goto L_done;
        }
    }
    ({ i16 r74_ = x_wrlong(x_libsyms); x_g_index = r74_; });
    if ((i16)(x_g_index == 0)) {
        {
            x_errwrite(AD(x_tmpname));
            goto L_done;
        }
    }
    (x_ltemp = 59);
    ({ i32 r75_ = x_lseek(x_outfd, x_ltemp, 0); x_ltemp = r75_; });
    ({ i16 r76_ = x_wrlong(x_libmods); x_g_index = r76_; });
    if ((i16)(x_g_index == 0)) {
        {
            x_errwrite(AD(x_tmpname));
        }
    }
    goto L_done;
    L_fail:;
    x_close(x_infd);
    L_done:;
    x_close(x_outfd);
    return 0;
}

i16 x_wrmods(void)
{
    i16 l_ok;
    ptr l_mod;
    (l_ok = 1);
    (l_mod = x_firstmod);
    (x_g_byte = (u8)(x_nmods));
    ({ i16 r77_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r77_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            x_errwrite(AD(x_tmpname));
            goto L_out;
        }
    }
    (x_g_byte = (u8)(SHR_i16(x_nmods, (u16)(8))));
    ({ i16 r78_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r78_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            x_errwrite(AD(x_tmpname));
            goto L_out;
        }
    }
    for (; ; ) {
        {
            if ((i16)(l_mod == 0)) {
                {
                    break;
                }
            }
            for ((x_g_index = 0); (i16)(x_g_index < 32); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_g_byte = (*(u8 *)A(FAR(AD((*(struct S_module *)A(l_mod)).m_name), x_g_index))));
                    ({ i16 r79_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_count2 = r79_; });
                    if ((i16)(x_g_count2 != 1)) {
                        {
                            (l_ok = 0);
                            x_errwrite(AD(x_tmpname));
                            goto L_out;
                        }
                    }
                }
            }
            for ((x_g_index = 0); (i16)(x_g_index < 8); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_g_byte = (*(u8 *)A(FAR(AD((*(struct S_module *)A(l_mod)).m_date), x_g_index))));
                    ({ i16 r80_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_count2 = r80_; });
                    if ((i16)(x_g_count2 != 1)) {
                        {
                            (l_ok = 0);
                            x_errwrite(AD(x_tmpname));
                            goto L_out;
                        }
                    }
                }
            }
            (x_ltemp = (*(i32 *)A(FAR(AD(x_extpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
            ({ i16 r81_ = x_wrlong(x_ltemp); l_ok = r81_; });
            if ((i16)(l_ok == 0)) {
                {
                    x_errwrite(AD(x_tmpname));
                    goto L_out;
                }
            }
            (x_ltemp = (*(i32 *)A(FAR(AD(x_sectpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
            ({ i16 r82_ = x_wrlong(x_ltemp); l_ok = r82_; });
            if ((i16)(l_ok == 0)) {
                {
                    x_errwrite(AD(x_tmpname));
                    goto L_out;
                }
            }
            (x_ltemp = (*(i32 *)A(FAR(AD(x_codelen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
            ({ i16 r83_ = x_wrlong(x_ltemp); l_ok = r83_; });
            if ((i16)(l_ok == 0)) {
                {
                    x_errwrite(AD(x_tmpname));
                    goto L_out;
                }
            }
            (x_ltemp = (*(i32 *)A(FAR(AD(x_codepos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
            ({ i16 r84_ = x_wrlong(x_ltemp); l_ok = r84_; });
            if ((i16)(l_ok == 0)) {
                {
                    x_errwrite(AD(x_tmpname));
                    goto L_out;
                }
            }
            (x_ltemp = (*(i32 *)A(FAR(AD(x_globpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
            ({ i16 r85_ = x_wrlong(x_ltemp); l_ok = r85_; });
            if ((i16)(l_ok == 0)) {
                {
                    x_errwrite(AD(x_tmpname));
                    goto L_out;
                }
            }
            (x_ltemp = (*(i32 *)A(FAR(AD(x_symlen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
            ({ i16 r86_ = x_wrlong(x_ltemp); l_ok = r86_; });
            if ((i16)(l_ok == 0)) {
                {
                    x_errwrite(AD(x_tmpname));
                    goto L_out;
                }
            }
            (x_ltemp = (*(i32 *)A(FAR(AD(x_sympos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
            ({ i16 r87_ = x_wrlong(x_ltemp); l_ok = r87_; });
            if ((i16)(l_ok == 0)) {
                {
                    x_errwrite(AD(x_tmpname));
                    goto L_out;
                }
            }
            (x_g_byte = (u8)((*(struct S_module *)A(l_mod)).m_flags));
            ({ i16 r88_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r88_; });
            if ((i16)(x_g_index != 1)) {
                {
                    (l_ok = 0);
                    x_errwrite(AD(x_tmpname));
                    goto L_out;
                }
            }
            (x_g_byte = (u8)(SHR_i16((*(struct S_module *)A(l_mod)).m_flags, (u16)(8))));
            ({ i16 r89_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r89_; });
            if ((i16)(x_g_index != 1)) {
                {
                    (l_ok = 0);
                    x_errwrite(AD(x_tmpname));
                    goto L_out;
                }
            }
            (l_mod = (*(struct S_module *)A(l_mod)).m_next);
        }
    }
    L_out:;
    return l_ok;
    return 0;
}

i16 x_wrlong(i32 l_n)
{
    i16 l_ok;
    (l_ok = 1);
    (x_g_byte = (u8)(l_n));
    ({ i16 r90_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r90_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            goto L_out;
        }
    }
    (x_g_byte = (u8)(SHR_i32(l_n, (u16)(8))));
    ({ i16 r91_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r91_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            goto L_out;
        }
    }
    (x_g_byte = (u8)(SHR_i32(l_n, (u16)(16))));
    ({ i16 r92_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r92_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
            goto L_out;
        }
    }
    (x_g_byte = (u8)(SHR_i32(l_n, (u16)(24))));
    ({ i16 r93_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r93_; });
    if ((i16)(x_g_index != 1)) {
        {
            (l_ok = 0);
        }
    }
    L_out:;
    return l_ok;
    return 0;
}

i16 x_wrsyms(void)
{
    i16 l_ok;
    i16 l_valsize;
    i32 l_len;
    ptr l_mod;
    (l_ok = 1);
    (l_mod = x_firstmod);
    (l_valsize = (i16)(x_segdig / 2));
    ({ i16 r95_ = (i16)(x_addrdig / 2); i16 *l94_ = &l_valsize; *l94_ = (i16)(*l94_ + r95_); });
    while ((i16)(l_mod != 0)) {
        {
            (l_len = 0);
            (x_bufptr = x_iobuf);
            if ((i16)((*(i32 *)A(FAR(AD(x_sympos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) != 0)) {
                {
                    if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
                        {
                            ({ i16 r96_ = x_openfile(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))), 0); x_infd = r96_; });
                        }
                    }
                    else {
                        {
                            ({ i16 r97_ = x_openfile(AD(x_libname), 0); x_infd = r97_; });
                        }
                    }
                    if ((i16)(x_infd < 0)) {
                        {
                            if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
                                {
                                    x_erropen(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                }
                            }
                            else {
                                {
                                    x_erropen(AD(x_libname));
                                }
                            }
                            goto L_out;
                        }
                    }
                    (x_ltemp = (*(i32 *)A(FAR(AD(x_sympos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
                    x_lseek(x_infd, x_ltemp, 0);
                    ({ i32 r98_ = x_lseek(x_outfd, 0, 1); x_ltemp = r98_; });
                    ((*(i32 *)A(FAR(AD(x_sympos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = x_ltemp);
                    for (; ; ) {
                        {
                            ({ i16 r99_ = (i16)x_read(x_infd, AD(x_g_byte), 1); x_g_index = r99_; });
                            if ((i16)(x_g_index != 1)) {
                                {
                                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                    (l_ok = 0);
                                    goto L_out;
                                }
                            }
                            ({ i16 r101_ = 1; i32 *l100_ = &l_len; *l100_ = (i32)(*l100_ + 1); });
                            if ((i16)((u16)(x_g_byte) == 127)) {
                                {
                                    ({ i16 r102_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r102_; });
                                    if ((i16)(x_g_index != 1)) {
                                        {
                                            x_errwrite(AD(x_tmpname));
                                        }
                                    }
                                    break;
                                }
                            }
                            ({ i16 r103_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r103_; });
                            if ((i16)(x_g_index != 1)) {
                                {
                                    x_errwrite(AD(x_tmpname));
                                    (l_ok = 0);
                                    goto L_out;
                                }
                            }
                            ({ i16 r104_ = (i16)x_read(x_infd, AD(x_g_byte), 1); x_g_index = r104_; });
                            if ((i16)(x_g_index != 1)) {
                                {
                                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                    (l_ok = 0);
                                    goto L_out;
                                }
                            }
                            ({ i16 r106_ = 1; i32 *l105_ = &l_len; *l105_ = (i32)(*l105_ + 1); });
                            ({ i16 r107_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r107_; });
                            if ((i16)(x_g_index != 1)) {
                                {
                                    x_errwrite(AD(x_tmpname));
                                    (l_ok = 0);
                                    goto L_out;
                                }
                            }
                            (x_g_count2 = (i16)(x_g_byte));
                            ({ i16 r109_ = (i16)(l_valsize + 7); i16 *l108_ = &x_g_count2; *l108_ = (i16)(*l108_ + r109_); });
                            ({ i16 r111_ = x_g_count2; i32 *l110_ = &l_len; *l110_ = (i32)(*l110_ + (i32)(r111_)); });
                            ({ i16 r112_ = (i16)x_read(x_infd, x_bufptr, (u16)(x_g_count2)); x_g_index = r112_; });
                            if ((i16)(x_g_index != x_g_count2)) {
                                {
                                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
                                    (l_ok = 0);
                                    goto L_out;
                                }
                            }
                            ({ i16 r113_ = (i16)x_write(x_outfd, x_bufptr, (u16)(x_g_count2)); x_g_index = r113_; });
                            if ((i16)(x_g_index != x_g_count2)) {
                                {
                                    x_errwrite(AD(x_tmpname));
                                    (l_ok = 0);
                                    goto L_out;
                                }
                            }
                        }
                    }
                    ((*(i32 *)A(FAR(AD(x_symlen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = l_len);
                    x_close(x_infd);
                }
            }
            else {
                {
                    ({ i32 r114_ = x_lseek(x_outfd, 0, 1); x_ltemp = r114_; });
                    ((*(i32 *)A(FAR(AD(x_sympos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = x_ltemp);
                    (x_g_byte = 127);
                    ({ i16 r115_ = (i16)x_write(x_outfd, AD(x_g_byte), 1); x_g_index = r115_; });
                    if ((i16)(x_g_index != 1)) {
                        {
                            x_errwrite(AD(x_tmpname));
                        }
                    }
                    ((*(i32 *)A(FAR(AD(x_symlen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = 1);
                }
            }
            (l_mod = (*(struct S_module *)A(l_mod)).m_next);
        }
    }
    L_out:;
    return l_ok;
    return 0;
}

i16 x_loadlib(void)
{
    i16 l_fd;
    i32 l_pos;
    (l_fd = (-1));
    ({ i16 r116_ = x_openfile(AD(x_libname), 0); l_fd = r116_; });
    if ((i16)(l_fd == (-1))) {
        {
            x_erropen(AD(x_libname));
            goto L_bad;
        }
    }
    ({ i16 r117_ = (i16)x_read(l_fd, AD(x_recbyte), 1); x_g_count2 = r117_; });
    if ((i16)(x_g_count2 != 1)) {
        {
            x_errread(AD(x_libname));
            goto L_bad;
        }
    }
    if ((i16)((u16)(x_recbyte) != 91)) {
        {
            x_errobj(AD(x_libname));
            goto L_bad;
        }
    }
    ({ i16 r118_ = (i16)x_read(l_fd, AD(x_symbuf), 3); x_g_count2 = r118_; });
    if ((i16)(x_g_count2 != 3)) {
        {
            x_errread(AD(x_libname));
            goto L_bad;
        }
    }
    (x_cputype = (i16)((*(u8 *)A(FAR(AD(x_symbuf), 0)))));
    ({ i16 r120_ = 255; i16 *l119_ = &x_cputype; *l119_ = (i16)(*l119_ & r120_); });
    (x_segdig = (i16)((*(u8 *)A(FAR(AD(x_symbuf), 1)))));
    ({ i16 r122_ = 255; i16 *l121_ = &x_segdig; *l121_ = (i16)(*l121_ & r122_); });
    (x_addrdig = (i16)((*(u8 *)A(FAR(AD(x_symbuf), 2)))));
    ({ i16 r124_ = 255; i16 *l123_ = &x_addrdig; *l123_ = (i16)(*l123_ & r124_); });
    ({ i16 r125_ = (i16)x_read(l_fd, AD(x_symbuf), 12); x_g_count2 = r125_; });
    if ((i16)(x_g_count2 != 12)) {
        {
            x_errread(AD(x_libname));
            goto L_bad;
        }
    }
    (x_libglobs = 0);
    (x_libsects = 0);
    for ((x_g_count2 = 0); (i16)(x_g_count2 != 4); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (l_pos = SHL_i32(x_libglobs, (u16)(8)));
            (x_libglobs = l_pos);
            (x_g_index3 = (i16)(3 - x_g_count2));
            ({ u16 r127_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l126_ = &x_libglobs; *l126_ = (i32)(*l126_ | (i32)(r127_)); });
            (l_pos = SHL_i32(x_libsects, (u16)(8)));
            (x_libsects = l_pos);
            (x_g_index3 = (i16)(7 - x_g_count2));
            ({ u16 r129_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l128_ = &x_libsects; *l128_ = (i32)(*l128_ | (i32)(r129_)); });
            (l_pos = SHL_i32(x_libsyms, (u16)(8)));
            (x_libsyms = l_pos);
            (x_g_index3 = (i16)(11 - x_g_count2));
            ({ u16 r131_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l130_ = &x_libsyms; *l130_ = (i32)(*l130_ | (i32)(r131_)); });
        }
    }
    ({ i16 r132_ = (i16)x_read(l_fd, AD(x_symbuf), 3); x_g_count2 = r132_; });
    if ((i16)(x_g_count2 != 3)) {
        {
            x_errread(AD(x_libname));
            goto L_bad;
        }
    }
    (x_g_1a38 = (i16)((*(u8 *)A(FAR(AD(x_symbuf), 0)))));
    ({ i16 r134_ = 255; i16 *l133_ = &x_g_1a38; *l133_ = (i16)(*l133_ & r134_); });
    (x_recsize = (*(u8 *)A(FAR(AD(x_symbuf), 1))));
    (x_fillchar = (*(u8 *)A(FAR(AD(x_symbuf), 2))));
    ({ i16 r135_ = (i16)x_read(l_fd, AD(x_symbuf), 40); x_g_count2 = r135_; });
    if ((i16)(x_g_count2 != 40)) {
        {
            x_errread(AD(x_libname));
            goto L_bad;
        }
    }
    for ((x_g_count2 = 0); (i16)(x_g_count2 != 40); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(u8 *)A(FAR(AD(x_linkopts), x_g_count2))) = (*(u8 *)A(FAR(AD(x_symbuf), x_g_count2))));
        }
    }
    ({ i16 r136_ = (i16)x_read(l_fd, AD(x_symbuf), 256); x_g_count2 = r136_; });
    if ((i16)(x_g_count2 != 256)) {
        {
            x_errread(AD(x_libname));
            goto L_bad;
        }
    }
    (x_libmods = 0);
    for ((x_g_count2 = 0); (i16)(x_g_count2 != 4); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (l_pos = SHL_i32(x_libmods, (u16)(8)));
            (x_libmods = l_pos);
            (x_g_index3 = (i16)(3 - x_g_count2));
            ({ u16 r138_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l137_ = &x_libmods; *l137_ = (i32)(*l137_ | (i32)(r138_)); });
        }
    }
    ({ i16 r139_ = (i16)x_read(l_fd, AD(x_g_byte), 1); x_g_count2 = r139_; });
    ({ i16 r140_ = (i16)x_read(l_fd, AD(x_g_byte2), 1); x_g_index2 = r140_; });
    if ((i16)((i16)(x_g_count2 != 1) || (i16)(x_g_index2 != 1))) {
        {
            x_errread(AD(x_libname));
            goto L_bad;
        }
    }
    (x_itemp = (i16)(x_g_byte));
    ({ i16 r142_ = 255; i16 *l141_ = &x_itemp; *l141_ = (i16)(*l141_ & r142_); });
    (x_itemp2 = (i16)(x_g_byte2));
    ({ i16 r144_ = 255; i16 *l143_ = &x_itemp2; *l143_ = (i16)(*l143_ & r144_); });
    (x_nexterns = (i16)(SHL_i16(x_itemp2, (u16)(8)) | x_itemp));
    x_lseek(l_fd, x_libsects, 0);
    ({ i16 r145_ = (i16)x_read(l_fd, AD(x_g_byte), 1); x_g_count2 = r145_; });
    ({ i16 r146_ = (i16)x_read(l_fd, AD(x_g_byte2), 1); x_g_index2 = r146_; });
    if ((i16)((i16)(x_g_count2 != 1) || (i16)(x_g_index2 != 1))) {
        {
            x_errread(AD(x_libname));
            goto L_bad;
        }
    }
    (x_itemp = (i16)(x_g_byte));
    ({ i16 r148_ = 255; i16 *l147_ = &x_itemp; *l147_ = (i16)(*l147_ & r148_); });
    (x_itemp2 = (i16)(x_g_byte2));
    ({ i16 r150_ = 255; i16 *l149_ = &x_itemp2; *l149_ = (i16)(*l149_ & r150_); });
    (x_nsects = (i16)(SHL_i16(x_itemp2, (u16)(8)) | x_itemp));
    ({ i32 r151_ = x_lseek(l_fd, x_libglobs, 0); x_ltemp = r151_; });
    ({ i16 r152_ = (i16)x_read(l_fd, AD(x_g_byte), 1); x_g_count2 = r152_; });
    ({ i16 r153_ = (i16)x_read(l_fd, AD(x_g_byte2), 1); x_g_index2 = r153_; });
    if ((i16)((i16)(x_g_count2 != 1) || (i16)(x_g_index2 != 1))) {
        {
            x_errread(AD(x_libname));
            goto L_bad;
        }
    }
    (x_itemp = (i16)(x_g_byte));
    ({ i16 r155_ = 255; i16 *l154_ = &x_itemp; *l154_ = (i16)(*l154_ & r155_); });
    (x_itemp2 = (i16)(x_g_byte2));
    ({ i16 r157_ = 255; i16 *l156_ = &x_itemp2; *l156_ = (i16)(*l156_ & r157_); });
    (x_nglobals = (i16)(SHL_i16(x_itemp2, (u16)(8)) | x_itemp));
    ({ i32 r158_ = x_lseek(l_fd, x_libmods, 0); x_ltemp = r158_; });
    ({ i16 r159_ = (i16)x_read(l_fd, AD(x_g_byte), 1); x_g_count2 = r159_; });
    ({ i16 r160_ = (i16)x_read(l_fd, AD(x_g_byte2), 1); x_g_index2 = r160_; });
    if ((i16)((i16)(x_g_count2 != 1) || (i16)(x_g_index2 != 1))) {
        {
            x_errread(AD(x_libname));
            goto L_bad;
        }
    }
    (x_itemp = (i16)(x_g_byte));
    ({ i16 r162_ = 255; i16 *l161_ = &x_itemp; *l161_ = (i16)(*l161_ & r162_); });
    (x_itemp2 = (i16)(x_g_byte2));
    ({ i16 r164_ = 255; i16 *l163_ = &x_itemp2; *l163_ = (i16)(*l163_ & r164_); });
    (x_nmods = (i16)(SHL_i16(x_itemp2, (u16)(8)) | x_itemp));
    x_rdmods(l_fd);
    goto L_done;
    L_bad:;
    (x_corrupt = 1);
    L_done:;
    x_close(l_fd);
    return 0;
}

i16 x_rdmods(i16 l_fd)
{
    i16 l_i;
    i32 l_pos;
    ptr l_mod;
    for ((l_i = 0); (i16)(l_i < x_nmods); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ ptr r165_ = x_newmod(); l_mod = r165_; });
            if ((i16)(l_mod == 0)) {
                {
                    x_errmem();
                }
            }
            else {
                {
                    ((*(struct S_module *)A(l_mod)).m_infile = 0);
                    ((*(struct S_module *)A(l_mod)).m_num = x_nextnum);
                    ((*(struct S_module *)A(l_mod)).m_flags = 0);
                    ((*(struct S_module *)A(l_mod)).m_next = 0);
                    ((*(struct S_module *)A(l_mod)).m_prev = 0);
                    ({ i16 r166_ = (i16)x_read(l_fd, AD((*(struct S_module *)A(l_mod)).m_name), 32); x_g_index = r166_; });
                    if ((i16)(x_g_index != 32)) {
                        {
                            x_errread(AD(x_libname));
                            x_free(l_mod);
                            goto L_bad;
                        }
                    }
                    ((*(u8 *)A(FAR(AD((*(struct S_module *)A(l_mod)).m_name), 32))) = 0);
                    ({ i16 r167_ = (i16)x_read(l_fd, AD((*(struct S_module *)A(l_mod)).m_date), 8); x_g_index = r167_; });
                    if ((i16)(x_g_index != 8)) {
                        {
                            x_errread(AD(x_libname));
                            x_free(l_mod);
                            goto L_bad;
                        }
                    }
                    ({ i16 r168_ = (i16)x_read(l_fd, AD(x_symbuf), 12); x_g_count2 = r168_; });
                    if ((i16)(x_g_count2 != 12)) {
                        {
                            x_errread(AD(x_libname));
                            x_free(l_mod);
                            goto L_bad;
                        }
                    }
                    ((*(i32 *)A(FAR(AD(x_extpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = 0);
                    ((*(i32 *)A(FAR(AD(x_sectpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = 0);
                    ((*(i32 *)A(FAR(AD(x_codelen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = 0);
                    for ((x_g_count2 = 0); (i16)(x_g_count2 != 4); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (l_pos = SHL_i32((*(i32 *)A(FAR(AD(x_extpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))), (u16)(8)));
                            ((*(i32 *)A(FAR(AD(x_extpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = l_pos);
                            (x_g_index3 = (i16)(3 - x_g_count2));
                            ({ u16 r170_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l169_ = &(*(i32 *)A(FAR(AD(x_extpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))); *l169_ = (i32)(*l169_ | (i32)(r170_)); });
                            (l_pos = SHL_i32((*(i32 *)A(FAR(AD(x_sectpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))), (u16)(8)));
                            ((*(i32 *)A(FAR(AD(x_sectpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = l_pos);
                            (x_g_index3 = (i16)(7 - x_g_count2));
                            ({ u16 r172_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l171_ = &(*(i32 *)A(FAR(AD(x_sectpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))); *l171_ = (i32)(*l171_ | (i32)(r172_)); });
                            (l_pos = SHL_i32((*(i32 *)A(FAR(AD(x_codelen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))), (u16)(8)));
                            ((*(i32 *)A(FAR(AD(x_codelen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = l_pos);
                            (x_g_index3 = (i16)(11 - x_g_count2));
                            ({ u16 r174_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l173_ = &(*(i32 *)A(FAR(AD(x_codelen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))); *l173_ = (i32)(*l173_ | (i32)(r174_)); });
                        }
                    }
                    ({ i16 r175_ = (i16)x_read(l_fd, AD(x_symbuf), 12); x_g_count2 = r175_; });
                    if ((i16)(x_g_count2 != 12)) {
                        {
                            x_errread(AD(x_libname));
                            x_free(l_mod);
                            goto L_bad;
                        }
                    }
                    ((*(i32 *)A(FAR(AD(x_codepos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = 0);
                    ((*(i32 *)A(FAR(AD(x_globpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = 0);
                    ((*(i32 *)A(FAR(AD(x_symlen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = 0);
                    for ((x_g_count2 = 0); (i16)(x_g_count2 != 4); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (l_pos = SHL_i32((*(i32 *)A(FAR(AD(x_codepos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))), (u16)(8)));
                            ((*(i32 *)A(FAR(AD(x_codepos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = l_pos);
                            (x_g_index3 = (i16)(3 - x_g_count2));
                            ({ u16 r177_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l176_ = &(*(i32 *)A(FAR(AD(x_codepos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))); *l176_ = (i32)(*l176_ | (i32)(r177_)); });
                            (l_pos = SHL_i32((*(i32 *)A(FAR(AD(x_globpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))), (u16)(8)));
                            ((*(i32 *)A(FAR(AD(x_globpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = l_pos);
                            (x_g_index3 = (i16)(7 - x_g_count2));
                            ({ u16 r179_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l178_ = &(*(i32 *)A(FAR(AD(x_globpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))); *l178_ = (i32)(*l178_ | (i32)(r179_)); });
                            (l_pos = SHL_i32((*(i32 *)A(FAR(AD(x_symlen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))), (u16)(8)));
                            ((*(i32 *)A(FAR(AD(x_symlen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = l_pos);
                            (x_g_index3 = (i16)(11 - x_g_count2));
                            ({ u16 r181_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l180_ = &(*(i32 *)A(FAR(AD(x_symlen), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))); *l180_ = (i32)(*l180_ | (i32)(r181_)); });
                        }
                    }
                    ({ i16 r182_ = (i16)x_read(l_fd, AD(x_symbuf), 4); x_g_count2 = r182_; });
                    if ((i16)(x_g_count2 != 4)) {
                        {
                            x_errread(AD(x_libname));
                            x_free(l_mod);
                            goto L_bad;
                        }
                    }
                    ((*(i32 *)A(FAR(AD(x_sympos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = 0);
                    for ((x_g_count2 = 0); (i16)(x_g_count2 != 4); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (l_pos = SHL_i32((*(i32 *)A(FAR(AD(x_sympos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))), (u16)(8)));
                            ((*(i32 *)A(FAR(AD(x_sympos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = l_pos);
                            (x_g_index3 = (i16)(3 - x_g_count2));
                            ({ u16 r184_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l183_ = &(*(i32 *)A(FAR(AD(x_sympos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))); *l183_ = (i32)(*l183_ | (i32)(r184_)); });
                        }
                    }
                    ({ i16 r185_ = (i16)x_read(l_fd, AD(x_g_byte), 1); x_g_count2 = r185_; });
                    ({ i16 r186_ = (i16)x_read(l_fd, AD(x_g_byte2), 1); x_g_index2 = r186_; });
                    if ((i16)((i16)(x_g_count2 != 1) || (i16)(x_g_index2 != 1))) {
                        {
                            x_errread(AD(x_libname));
                            x_free(l_mod);
                            goto L_bad;
                        }
                    }
                    (x_itemp = (i16)(x_g_byte));
                    ({ i16 r188_ = 255; i16 *l187_ = &x_itemp; *l187_ = (i16)(*l187_ & r188_); });
                    (x_itemp2 = (i16)(x_g_byte2));
                    ({ i16 r190_ = 255; i16 *l189_ = &x_itemp2; *l189_ = (i16)(*l189_ & r190_); });
                    ((*(struct S_module *)A(l_mod)).m_flags = (i16)(SHL_i16(x_itemp2, (u16)(8)) | x_itemp));
                    x_insmod(l_mod);
                    x_showlist();
                    ({ i32 r191_ = x_lseek(l_fd, 0, 1); l_pos = r191_; });
                    ({ i32 r192_ = x_lseek(l_fd, (*(i32 *)A(FAR(AD(x_extpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))), 0); x_ltemp = r192_; });
                    ({ i16 r193_ = (i16)x_read(l_fd, AD(x_g_byte), 1); x_g_count2 = r193_; });
                    ({ i16 r194_ = (i16)x_read(l_fd, AD(x_g_byte2), 1); x_g_index2 = r194_; });
                    if ((i16)((i16)(x_g_count2 != 1) || (i16)(x_g_index2 != 1))) {
                        {
                            x_errread(AD(x_libname));
                            x_free(l_mod);
                            goto L_bad;
                        }
                    }
                    (x_itemp = (i16)(x_g_byte));
                    ({ i16 r196_ = 255; i16 *l195_ = &x_itemp; *l195_ = (i16)(*l195_ & r196_); });
                    (x_itemp2 = (i16)(x_g_byte2));
                    ({ i16 r198_ = 255; i16 *l197_ = &x_itemp2; *l197_ = (i16)(*l197_ & r198_); });
                    ((*(i16 *)A(FAR(AD(x_extcount), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2)))) = (i16)(SHL_i16(x_itemp2, (u16)(8)) | x_itemp));
                    ({ i32 r199_ = x_lseek(l_fd, 0, 1); x_ltemp = r199_; });
                    ((*(i32 *)A(FAR(AD(x_extpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = x_ltemp);
                    x_lseek(l_fd, (*(i32 *)A(FAR(AD(x_sectpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))), 0);
                    (x_recbyte = 0);
                    ({ i16 r200_ = (i16)x_read(l_fd, AD(x_recbyte), 1); x_g_count2 = r200_; });
                    if ((i16)(x_g_count2 != 1)) {
                        {
                            x_errread(AD(x_libname));
                            x_free(l_mod);
                            goto L_bad;
                        }
                    }
                    ((*(i16 *)A(FAR(AD(x_sectcnt), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2)))) = (i16)(x_recbyte));
                    ({ i32 r201_ = x_lseek(l_fd, 0, 1); x_ltemp = r201_; });
                    ((*(i32 *)A(FAR(AD(x_sectpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = x_ltemp);
                    ({ i32 r202_ = x_lseek(l_fd, (*(i32 *)A(FAR(AD(x_globpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))), 0); x_ltemp = r202_; });
                    ({ i16 r203_ = (i16)x_read(l_fd, AD(x_g_byte), 1); x_g_count2 = r203_; });
                    ({ i16 r204_ = (i16)x_read(l_fd, AD(x_g_byte2), 1); x_g_index2 = r204_; });
                    if ((i16)((i16)(x_g_count2 != 1) || (i16)(x_g_index2 != 1))) {
                        {
                            x_errread(AD(x_libname));
                            x_free(l_mod);
                            goto L_bad;
                        }
                    }
                    (x_itemp = (i16)(x_g_byte));
                    ({ i16 r206_ = 255; i16 *l205_ = &x_itemp; *l205_ = (i16)(*l205_ & r206_); });
                    (x_itemp2 = (i16)(x_g_byte2));
                    ({ i16 r208_ = 255; i16 *l207_ = &x_itemp2; *l207_ = (i16)(*l207_ & r208_); });
                    ((*(i16 *)A(FAR(AD(x_globcnt), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2)))) = (i16)(SHL_i16(x_itemp2, (u16)(8)) | x_itemp));
                    ({ i32 r209_ = x_lseek(l_fd, 0, 1); x_ltemp = r209_; });
                    ((*(i32 *)A(FAR(AD(x_globpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))) = x_ltemp);
                    (x_g_index2 = 0);
                    while ((i16)(x_g_index2 != (*(i16 *)A(FAR(AD(x_globcnt), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2)))))) {
                        {
                            ({ i16 r210_ = (i16)x_read(l_fd, AD(x_symbuf), 59); x_g_count = r210_; });
                            if ((i16)(x_g_count != 59)) {
                                {
                                    x_errread(AD(x_libname));
                                    x_free(l_mod);
                                    goto L_bad;
                                }
                            }
                            ((*(u8 *)A(FAR(AD(x_symbuf), 59))) = (u8)((i16)((*(struct S_module *)A(l_mod)).m_num & 255)));
                            ((*(u8 *)A(FAR(AD(x_symbuf), 60))) = (u8)((i16)(SHR_i16((*(struct S_module *)A(l_mod)).m_num, (u16)(8)) & 255)));
                            ({ ptr r211_ = x_findsym(AD(x_symbuf)); x_cursym = r211_; });
                            if ((i16)(x_cursym != 0)) {
                                {
                                    (x_g_count = 0);
                                    while ((i16)((i16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_count)))) != 0) && (i16)(x_g_count != 32))) {
                                        {
                                            ((*(u8 *)A(FAR(AD(x_argname), x_g_count))) = (*(u8 *)A(FAR(AD(x_symbuf), x_g_count))));
                                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ((*(u8 *)A(FAR(AD(x_argname), x_g_count))) = 0);
                                    (i16)x_strcat(AD(x_argname), AD(t_library_1));
                                    (i16)x_strcat(AD(x_argname), AD(x_libname));
                                    x_errmult();
                                    x_free(l_mod);
                                    goto L_bad;
                                }
                            }
                            ({ ptr r212_ = x_addsym(AD(x_symbuf)); x_cursym = r212_; });
                            if ((i16)(x_cursym == 0)) {
                                {
                                    x_errmem();
                                    x_free(l_mod);
                                    goto L_bad;
                                }
                            }
                            ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    ({ i32 r213_ = x_lseek(l_fd, l_pos, 0); l_pos = r213_; });
                    if ((i16)(l_pos < 0)) {
                        {
                            x_errseek(AD(x_libname));
                            x_free(l_mod);
                            goto L_bad;
                        }
                    }
                    ({ i16 *v_ = &x_nextnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &x_nused; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
        }
    }
    goto L_done;
    L_bad:;
    (x_corrupt = 1);
    L_done:;
    ;
    return 0;
}

i16 x_readobj(i16 l_fd, i16 l_num)
{
    i16 l_cpu;
    i16 l_addrs;
    i16 l_segs;
    i32 l_pos;
    ({ i16 r214_ = (i16)x_read(l_fd, AD(x_symbuf), 3); x_g_count2 = r214_; });
    if ((i16)(x_g_count2 != 3)) {
        {
            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
            goto L_bad;
        }
    }
    (l_cpu = (i16)((u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), 0)))) & 255)));
    if ((i16)(x_nmods == 0)) {
        {
            (x_cputype = l_cpu);
        }
    }
    else {
        {
            if ((i16)(l_cpu != x_cputype)) {
                {
                    x_errobj(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
                    goto L_bad;
                }
            }
        }
    }
    (l_segs = (i16)((u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), 1)))) & 255)));
    (l_addrs = (i16)((u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), 2)))) & 255)));
    if ((i16)(x_nmods == 0)) {
        {
            (x_addrdig = l_addrs);
            (x_segdig = l_segs);
        }
    }
    ({ i16 r215_ = (i16)x_read(l_fd, AD(x_symbuf), 12); x_g_count2 = r215_; });
    if ((i16)(x_g_count2 != 12)) {
        {
            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
            goto L_bad;
        }
    }
    ((*(i32 *)A(FAR(AD(x_globpos), (i16)((l_num) * 4)))) = 0);
    ((*(i32 *)A(FAR(AD(x_sectpos), (i16)((l_num) * 4)))) = 0);
    for ((x_g_count2 = 0); (i16)(x_g_count2 != 4); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (l_pos = SHL_i32((*(i32 *)A(FAR(AD(x_globpos), (i16)((l_num) * 4)))), (u16)(8)));
            ((*(i32 *)A(FAR(AD(x_globpos), (i16)((l_num) * 4)))) = l_pos);
            (x_g_index3 = (i16)(3 - x_g_count2));
            ({ u16 r217_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l216_ = &(*(i32 *)A(FAR(AD(x_globpos), (i16)((l_num) * 4)))); *l216_ = (i32)(*l216_ | (i32)(r217_)); });
            (l_pos = SHL_i32((*(i32 *)A(FAR(AD(x_sectpos), (i16)((l_num) * 4)))), (u16)(8)));
            ((*(i32 *)A(FAR(AD(x_sectpos), (i16)((l_num) * 4)))) = l_pos);
            (x_g_index3 = (i16)(7 - x_g_count2));
            ({ u16 r219_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l218_ = &(*(i32 *)A(FAR(AD(x_sectpos), (i16)((l_num) * 4)))); *l218_ = (i32)(*l218_ | (i32)(r219_)); });
            (l_pos = SHL_i32((*(i32 *)A(FAR(AD(x_sympos), (i16)((l_num) * 4)))), (u16)(8)));
            ((*(i32 *)A(FAR(AD(x_sympos), (i16)((l_num) * 4)))) = l_pos);
            (x_g_index3 = (i16)(11 - x_g_count2));
            ({ u16 r221_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l220_ = &(*(i32 *)A(FAR(AD(x_sympos), (i16)((l_num) * 4)))); *l220_ = (i32)(*l220_ | (i32)(r221_)); });
        }
    }
    ({ i16 r222_ = (i16)x_read(l_fd, AD(x_symbuf), 3); x_g_count2 = r222_; });
    if ((i16)(x_g_count2 != 3)) {
        {
            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
            goto L_bad;
        }
    }
    (x_g_1a38 = (i16)((*(u8 *)A(FAR(AD(x_symbuf), 0)))));
    ({ i16 r224_ = 255; i16 *l223_ = &x_g_1a38; *l223_ = (i16)(*l223_ & r224_); });
    if ((i16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), 1)))) != 16)) {
        {
            (x_recsize = (*(u8 *)A(FAR(AD(x_symbuf), 1))));
        }
    }
    else {
        {
            (x_recsize = 16);
        }
    }
    if ((i16)((u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), 2)))) & 255) != 255)) {
        {
            (x_fillchar = (*(u8 *)A(FAR(AD(x_symbuf), 2))));
        }
    }
    else {
        {
            (x_fillchar = 255);
        }
    }
    ({ i16 r225_ = (i16)x_read(l_fd, AD(x_symbuf), 40); x_g_count2 = r225_; });
    if ((i16)(x_g_count2 != 40)) {
        {
            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
            goto L_bad;
        }
    }
    if ((i16)((i16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), 0)))) != 0) && (i16)(x_nmods == 0))) {
        {
            for ((x_g_count2 = 0); (i16)(x_g_count2 != 40); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(u8 *)A(FAR(AD(x_linkopts), x_g_count2))) = (*(u8 *)A(FAR(AD(x_symbuf), x_g_count2))));
                }
            }
        }
    }
    ({ i16 r226_ = (i16)x_read(l_fd, AD(x_symbuf), 256); x_g_count2 = r226_; });
    if ((i16)(x_g_count2 != 256)) {
        {
            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
            goto L_bad;
        }
    }
    if (x_isall) {
        {
            (x_nextpos = 0);
            for ((x_g_count2 = 0); (i16)(x_g_count2 != 4); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (l_pos = SHL_i32(x_nextpos, (u16)(8)));
                    (x_nextpos = l_pos);
                    (x_g_index3 = (i16)(7 - x_g_count2));
                    ({ u16 r228_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l227_ = &x_nextpos; *l227_ = (i32)(*l227_ | (i32)(r228_)); });
                }
            }
        }
    }
    ({ i16 r229_ = (i16)x_read(l_fd, AD(x_g_byte), 1); x_g_count2 = r229_; });
    ({ i16 r230_ = (i16)x_read(l_fd, AD(x_g_byte2), 1); x_g_index2 = r230_; });
    if ((i16)((i16)(x_g_count2 != 1) || (i16)(x_g_index2 != 1))) {
        {
            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
            goto L_bad;
        }
    }
    (x_itemp = (i16)(x_g_byte));
    ({ i16 r232_ = 255; i16 *l231_ = &x_itemp; *l231_ = (i16)(*l231_ & r232_); });
    (x_itemp2 = (i16)(x_g_byte2));
    ({ i16 r234_ = 255; i16 *l233_ = &x_itemp2; *l233_ = (i16)(*l233_ & r234_); });
    ((*(i16 *)A(FAR(AD(x_extcount), (i16)((l_num) * 2)))) = (i16)(SHL_i16(x_itemp2, (u16)(8)) | x_itemp));
    ({ i16 r236_ = (*(i16 *)A(FAR(AD(x_extcount), (i16)((l_num) * 2)))); i16 *l235_ = &x_nexterns; *l235_ = (i16)(*l235_ + r236_); });
    ({ i32 r237_ = x_lseek(l_fd, 0, 1); x_ltemp = r237_; });
    ((*(i32 *)A(FAR(AD(x_extpos), (i16)((l_num) * 4)))) = x_ltemp);
    x_lseek(l_fd, (*(i32 *)A(FAR(AD(x_sectpos), (i16)((l_num) * 4)))), 0);
    (x_recbyte = 0);
    ({ i16 r238_ = (i16)x_read(l_fd, AD(x_recbyte), 1); x_g_count2 = r238_; });
    if ((i16)(x_g_count2 != 1)) {
        {
            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
            goto L_bad;
        }
    }
    ((*(i16 *)A(FAR(AD(x_sectcnt), (i16)((l_num) * 2)))) = (i16)(x_recbyte));
    ({ i16 r240_ = 255; i16 *l239_ = &(*(i16 *)A(FAR(AD(x_sectcnt), (i16)((l_num) * 2)))); *l239_ = (i16)(*l239_ & r240_); });
    ({ i16 r242_ = (*(i16 *)A(FAR(AD(x_sectcnt), (i16)((l_num) * 2)))); i16 *l241_ = &x_nsects; *l241_ = (i16)(*l241_ + r242_); });
    ({ i32 r243_ = x_lseek(l_fd, 0, 1); x_ltemp = r243_; });
    ((*(i32 *)A(FAR(AD(x_sectpos), (i16)((l_num) * 4)))) = x_ltemp);
    (x_ltemp = (i32)((i16)((*(i16 *)A(FAR(AD(x_sectcnt), (i16)((l_num) * 2)))) * 55)));
    ({ i32 r244_ = x_lseek(l_fd, x_ltemp, 1); x_ltemp = r244_; });
    ({ i32 r245_ = x_lseek(l_fd, 0, 1); x_ltemp = r245_; });
    ((*(i32 *)A(FAR(AD(x_codepos), (i16)((l_num) * 4)))) = x_ltemp);
    ({ i32 r246_ = x_lseek(l_fd, (*(i32 *)A(FAR(AD(x_globpos), (i16)((l_num) * 4)))), 0); x_ltemp = r246_; });
    ({ i16 r247_ = (i16)x_read(l_fd, AD(x_g_byte), 1); x_g_count2 = r247_; });
    ({ i16 r248_ = (i16)x_read(l_fd, AD(x_g_byte2), 1); x_g_index2 = r248_; });
    if ((i16)((i16)(x_g_count2 != 1) || (i16)(x_g_index2 != 1))) {
        {
            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
            goto L_bad;
        }
    }
    (x_itemp = (i16)(x_g_byte));
    ({ i16 r250_ = 255; i16 *l249_ = &x_itemp; *l249_ = (i16)(*l249_ & r250_); });
    (x_itemp2 = (i16)(x_g_byte2));
    ({ i16 r252_ = 255; i16 *l251_ = &x_itemp2; *l251_ = (i16)(*l251_ & r252_); });
    ((*(i16 *)A(FAR(AD(x_globcnt), (i16)((l_num) * 2)))) = (i16)(SHL_i16(x_itemp2, (u16)(8)) | x_itemp));
    ({ i16 r254_ = (*(i16 *)A(FAR(AD(x_globcnt), (i16)((l_num) * 2)))); i16 *l253_ = &x_nglobals; *l253_ = (i16)(*l253_ + r254_); });
    ({ i32 r255_ = x_lseek(l_fd, 0, 1); x_ltemp = r255_; });
    ((*(i32 *)A(FAR(AD(x_globpos), (i16)((l_num) * 4)))) = x_ltemp);
    (x_g_index2 = 0);
    while ((i16)(x_g_index2 != (*(i16 *)A(FAR(AD(x_globcnt), (i16)((l_num) * 2)))))) {
        {
            ({ i16 r256_ = (i16)x_read(l_fd, AD(x_symbuf), 59); x_g_count = r256_; });
            if ((i16)(x_g_count != 59)) {
                {
                    x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
                    goto L_bad;
                }
            }
            ((*(u8 *)A(FAR(AD(x_symbuf), 59))) = (u8)((i16)(l_num & 255)));
            ((*(u8 *)A(FAR(AD(x_symbuf), 60))) = (u8)((i16)(SHR_i16(l_num, (u16)(8)) & 255)));
            (x_prefixed = 0);
            if ((i16)(x_ispacked == 0)) {
                {
                    ({ i16 r257_ = x_strncmp(AD(x_modname), AD(x_symbuf), 32); x_g_count = r257_; });
                    if ((i16)(x_g_count != 0)) {
                        {
                            (x_g_ptr = AD(x_symbuf));
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
                            ({ i16 r258_ = x_strncmp(AD(x_modname), x_g_ptr, 31); x_g_count = r258_; });
                            if ((i16)(x_g_count == 0)) {
                                {
                                    (x_prefixed = 1);
                                    (i16)x_strncpy(AD(x_modname), AD(x_symbuf), 32);
                                }
                            }
                        }
                    }
                }
            }
            ({ ptr r259_ = x_findsym(AD(x_symbuf)); x_cursym = r259_; });
            if ((i16)(x_cursym != 0)) {
                {
                    if ((i16)(x_exists == 0)) {
                        {
                            (x_g_count = 0);
                            while ((i16)((i16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_count)))) != 0) && (i16)(x_g_count != 32))) {
                                {
                                    ((*(u8 *)A(FAR(AD(x_argname), x_g_count))) = (*(u8 *)A(FAR(AD(x_symbuf), x_g_count))));
                                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(u8 *)A(FAR(AD(x_argname), x_g_count))) = 0);
                            (i16)x_strcat(AD(x_argname), AD(t_library_2));
                            (i16)x_strcat(AD(x_argname), AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
                            x_errmult();
                            goto L_bad;
                        }
                    }
                    else {
                        {
                            (x_g_num = (i16)((*(u8 *)A(FAR(AD((*(struct S_symbol *)A(x_cursym)).m_name), 59)))));
                            ({ i16 r261_ = 255; i16 *l260_ = &x_g_num; *l260_ = (i16)(*l260_ & r261_); });
                            ({ u16 r263_ = SHL_u16((*(u8 *)A(FAR(AD((*(struct S_symbol *)A(x_cursym)).m_name), 60))), (u16)(8)); i16 *l262_ = &x_g_num; *l262_ = (i16)((u16)((u16)(*l262_) | r263_)); });
                            if ((i16)(x_g_num != l_num)) {
                                {
                                    (x_g_count = 0);
                                    while ((i16)((i16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_count)))) != 0) && (i16)(x_g_count != 32))) {
                                        {
                                            ((*(u8 *)A(FAR(AD(x_argname), x_g_count))) = (*(u8 *)A(FAR(AD(x_symbuf), x_g_count))));
                                            ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ((*(u8 *)A(FAR(AD(x_argname), x_g_count))) = 0);
                                    (i16)x_strcat(AD(x_argname), AD(t_library_3));
                                    (i16)x_strcat(AD(x_argname), AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
                                    x_errmult();
                                    goto L_bad;
                                }
                            }
                        }
                    }
                }
            }
            if ((i16)(x_cursym == 0)) {
                {
                    ({ ptr r264_ = x_addsym(AD(x_symbuf)); x_cursym = r264_; });
                    if ((i16)(x_cursym == 0)) {
                        {
                            x_errmem();
                            goto L_bad;
                        }
                    }
                }
            }
            else {
                {
                    if ((i16)(x_exists != 0)) {
                        {
                            x_copysym(AD(x_symbuf), x_cursym);
                        }
                    }
                }
            }
            ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    goto L_done;
    L_bad:;
    (x_isdup = 1);
    L_done:;
    ;
    return 0;
}

i16 x_findobj(i16 l_fd)
{
    i16 l_count;
    i16 l_ok;
    i32 l_pos;
    i32 l_next;
    (l_ok = 0);
    x_lseek(l_fd, 0, 0);
    while ((i16)(l_ok == 0)) {
        {
            ({ i16 r265_ = (i16)x_read(l_fd, AD(x_g_byte), 1); l_count = r265_; });
            if ((i16)(l_count != 1)) {
                {
                    x_errread(AD(x_argname));
                    break;
                }
            }
            if ((i16)((u16)(x_g_byte) == 90)) {
                {
                    break;
                }
            }
            ({ i32 r266_ = x_lseek(l_fd, 0, 1); x_ltemp = r266_; });
            x_lseek(l_fd, 62, 1);
            ({ i16 r267_ = (i16)x_read(l_fd, AD(x_symbuf), 4); l_count = r267_; });
            if ((i16)(l_count != 4)) {
                {
                    x_errread(AD(x_argname));
                    break;
                }
            }
            (l_next = 0);
            for ((x_g_count2 = 0); (i16)(x_g_count2 != 4); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (l_pos = SHL_i32(l_next, (u16)(8)));
                    (l_next = l_pos);
                    (x_g_index3 = (i16)(3 - x_g_count2));
                    ({ u16 r269_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l268_ = &l_next; *l268_ = (i32)(*l268_ | (i32)(r269_)); });
                }
            }
            x_lseek(l_fd, 4, 1);
            ({ i16 r270_ = (i16)x_read(l_fd, AD(x_symbuf), 32); l_count = r270_; });
            if ((i16)(l_count != 32)) {
                {
                    x_errread(AD(x_argname));
                    break;
                }
            }
            ({ i16 r271_ = x_strncmp(AD(x_modname), AD(x_symbuf), 32); l_ok = r271_; });
            if ((i16)(l_ok == 0)) {
                {
                    (l_ok = 1);
                    x_lseek(l_fd, x_ltemp, 0);
                }
            }
            else {
                {
                    (l_ok = 0);
                    x_lseek(l_fd, l_next, 0);
                }
            }
        }
    }
    return l_ok;
    return 0;
}

i16 x_nextobj(i16 l_fd, i16 l_num)
{
    i16 l_count;
    i16 l_ok;
    i32 l_pos;
    (l_ok = 1);
    x_lseek(l_fd, x_nextpos, 0);
    ({ i16 r272_ = (i16)x_read(l_fd, AD(x_recbyte), 1); l_count = r272_; });
    if ((i16)(l_count != 1)) {
        {
            (l_ok = 0);
            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
            goto L_out;
        }
    }
    if ((i16)((u16)(x_recbyte) == 90)) {
        {
            (l_ok = 0);
            goto L_out;
        }
    }
    x_lseek(l_fd, 62, 1);
    ({ i16 r273_ = (i16)x_read(l_fd, AD(x_symbuf), 4); l_count = r273_; });
    if ((i16)(l_count != 4)) {
        {
            (l_ok = 0);
            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
            goto L_out;
        }
    }
    (x_ltemp = (i32)(x_nextpos + 1));
    (x_nextpos = 0);
    for ((x_g_count2 = 0); (i16)(x_g_count2 != 4); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (l_pos = SHL_i32(x_nextpos, (u16)(8)));
            (x_nextpos = l_pos);
            (x_g_index3 = (i16)(3 - x_g_count2));
            ({ u16 r275_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l274_ = &x_nextpos; *l274_ = (i32)(*l274_ | (i32)(r275_)); });
        }
    }
    x_lseek(l_fd, 4, 1);
    ({ i16 r276_ = (i16)x_read(l_fd, AD(x_symbuf), 32); l_count = r276_; });
    if ((i16)(l_count != 32)) {
        {
            (l_ok = 0);
            x_errread(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)((l_num) * 50))))));
        }
    }
    else {
        {
            (i16)x_strncpy(AD(x_modname), AD(x_symbuf), 32);
        }
    }
    x_lseek(l_fd, x_ltemp, 0);
    L_out:;
    return l_ok;
    return 0;
}

i16 x_firstobj(i16 l_fd)
{
    i16 l_count;
    i16 l_ok;
    i32 l_pos;
    (l_ok = 1);
    x_lseek(l_fd, 62, 1);
    ({ i16 r277_ = (i16)x_read(l_fd, AD(x_symbuf), 4); l_count = r277_; });
    if ((i16)(l_count != 4)) {
        {
            (l_ok = 0);
            x_errread(AD(x_argname));
            goto L_out;
        }
    }
    (x_nextpos = 0);
    for ((x_g_count2 = 0); (i16)(x_g_count2 != 4); ({ i16 *v_ = &x_g_count2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (l_pos = SHL_i32(x_nextpos, (u16)(8)));
            (x_nextpos = l_pos);
            (x_g_index3 = (i16)(3 - x_g_count2));
            ({ u16 r279_ = (u16)((u16)((*(u8 *)A(FAR(AD(x_symbuf), x_g_index3)))) & 255); i32 *l278_ = &x_nextpos; *l278_ = (i32)(*l278_ | (i32)(r279_)); });
        }
    }
    x_lseek(l_fd, 4, 1);
    ({ i16 r280_ = (i16)x_read(l_fd, AD(x_symbuf), 32); l_count = r280_; });
    if ((i16)(l_count != 32)) {
        {
            (l_ok = 0);
            x_errread(AD(x_argname));
        }
    }
    else {
        {
            (i16)x_strncpy(AD(x_modname), AD(x_symbuf), 32);
        }
    }
    x_lseek(l_fd, 1, 0);
    L_out:;
    return l_ok;
    return 0;
}

void setup_library(void)
{
}
