// Made by port/translate.py from src/lib/modules.c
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
extern u8 x_msgadd[];
extern u8 x_msgrep[];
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
DATA u8 t_modules_1[] = {32, 105, 110, 32, 102, 105, 108, 101, 32, 0};
DATA u8 t_modules_2[] = {32, 105, 110, 32, 102, 105, 108, 101, 32, 0};

ptr x_newmod(void)
{
    ({ ptr r1_ = (ptr)x_calloc(1, 56); x_g_ptr = r1_; });
    return x_g_ptr;
    return 0;
}

ptr x_findmod(ptr l_name)
{
    ptr l_mod;
    i16 l_order;
    (l_order = 0);
    (l_mod = x_firstmod);
    for (; ; ) {
        {
            if ((i16)(l_mod == 0)) {
                {
                    break;
                }
            }
            ({ i16 r2_ = x_strcmp(l_name, AD((*(struct S_module *)A(l_mod)).m_name)); l_order = r2_; });
            if ((i16)(l_order == 0)) {
                {
                    break;
                }
            }
            else {
                {
                    (l_mod = (*(struct S_module *)A(l_mod)).m_next);
                }
            }
        }
    }
    return l_mod;
    return 0;
}

i16 x_insmod(ptr l_new)
{
    i16 l_order;
    ptr l_mod;
    (l_order = 0);
    (l_mod = x_firstmod);
    if ((i16)(l_mod == 0)) {
        {
            ({ ptr r3_ = (x_firstmod = l_new); x_topmod = r3_; });
            (x_curmod = x_firstmod);
            (x_botmod = x_firstmod);
        }
    }
    else {
        {
            for (; ; ) {
                {
                    ({ i16 r4_ = x_strcmp(AD((*(struct S_module *)A(l_new)).m_name), AD((*(struct S_module *)A(l_mod)).m_name)); l_order = r4_; });
                    if ((i16)(l_order > 0)) {
                        {
                            if ((i16)((*(struct S_module *)A(l_mod)).m_next != 0)) {
                                {
                                    (l_mod = (*(struct S_module *)A(l_mod)).m_next);
                                }
                            }
                            else {
                                {
                                    ((*(struct S_module *)A(l_mod)).m_next = l_new);
                                    ((*(struct S_module *)A(l_new)).m_prev = l_mod);
                                    break;
                                }
                            }
                        }
                    }
                    if ((i16)(l_order < 0)) {
                        {
                            ((*(struct S_module *)A(l_new)).m_next = l_mod);
                            ((*(struct S_module *)A(l_new)).m_prev = (*(struct S_module *)A(l_mod)).m_prev);
                            ((*(struct S_module *)A(l_mod)).m_prev = l_new);
                            if ((i16)((*(struct S_module *)A(l_new)).m_prev != 0)) {
                                {
                                    (l_mod = (*(struct S_module *)A(l_new)).m_prev);
                                    ((*(struct S_module *)A(l_mod)).m_next = l_new);
                                }
                            }
                            else {
                                {
                                    (x_firstmod = l_new);
                                }
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    x_showmod(l_new);
    return 0;
}

i16 x_unlinkm(ptr l_old)
{
    ptr l_mod;
    ({ i16 r6_ = (*(i16 *)A(FAR(AD(x_extcount), (i16)(((*(struct S_module *)A(l_old)).m_num) * 2)))); i16 *l5_ = &x_nexterns; *l5_ = (i16)(*l5_ - r6_); });
    ({ i16 r8_ = (*(i16 *)A(FAR(AD(x_globcnt), (i16)(((*(struct S_module *)A(l_old)).m_num) * 2)))); i16 *l7_ = &x_nglobals; *l7_ = (i16)(*l7_ - r8_); });
    ({ i16 r10_ = (*(i16 *)A(FAR(AD(x_sectcnt), (i16)(((*(struct S_module *)A(l_old)).m_num) * 2)))); i16 *l9_ = &x_nsects; *l9_ = (i16)(*l9_ - r10_); });
    if ((i16)((*(i16 *)A(FAR(AD(x_globcnt), (i16)(((*(struct S_module *)A(l_old)).m_num) * 2)))) != 0)) {
        {
            x_delglobs(l_old);
        }
    }
    if ((i16)(l_old == x_firstmod)) {
        {
            if ((i16)(x_nmods != 1)) {
                {
                    (l_mod = (*(struct S_module *)A(l_old)).m_next);
                    ((*(struct S_module *)A(l_mod)).m_prev = 0);
                    (x_firstmod = l_mod);
                }
            }
            else {
                {
                    ({ ptr r11_ = (x_firstmod = 0); x_curmod = r11_; });
                    (x_topmod = x_firstmod);
                    (x_botmod = x_firstmod);
                }
            }
        }
    }
    else {
        if ((i16)((*(struct S_module *)A(l_old)).m_next == 0)) {
            {
                (l_mod = (*(struct S_module *)A(l_old)).m_prev);
                ((*(struct S_module *)A(l_mod)).m_next = 0);
            }
        }
        else {
            {
                (l_mod = (*(struct S_module *)A(l_old)).m_prev);
                ((*(struct S_module *)A(l_mod)).m_next = (*(struct S_module *)A(l_old)).m_next);
                (l_mod = (*(struct S_module *)A(l_old)).m_next);
                ((*(struct S_module *)A(l_mod)).m_prev = (*(struct S_module *)A(l_old)).m_prev);
            }
        }
    }
    x_free(l_old);
    if ((i16)(({ i16 r13_ = 1; i16 *l12_ = &x_nmods; *l12_ = (i16)(*l12_ - r13_); }) == 0)) {
        {
            (x_redraw = 1);
        }
    }
    return 0;
}

i16 x_freemods(void)
{
    ptr l_mod;
    (l_mod = x_firstmod);
    while ((i16)(l_mod != 0)) {
        {
            (x_firstmod = (*(struct S_module *)A(l_mod)).m_next);
            x_free(l_mod);
            (l_mod = x_firstmod);
        }
    }
    (x_topmod = x_firstmod);
    (x_botmod = x_firstmod);
    (x_curmod = x_firstmod);
    return 0;
}

i16 x_delglobs(ptr l_mod)
{
    i16 l_fd;
    i16 l_count;
    ptr l_name;
    if ((i16)((*(struct S_module *)A(l_mod)).m_infile != 0)) {
        {
            ({ i16 r14_ = x_openfile(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))), 0); l_fd = r14_; });
            (l_name = AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))));
        }
    }
    else {
        {
            ({ i16 r15_ = x_openfile(AD(x_libname), 0); l_fd = r15_; });
            (l_name = AD(x_libname));
        }
    }
    (x_ltemp = (*(i32 *)A(FAR(AD(x_globpos), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 4)))));
    (l_count = (*(i16 *)A(FAR(AD(x_globcnt), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 2)))));
    ({ i32 r16_ = x_lseek(l_fd, x_ltemp, 0); x_ltemp = r16_; });
    (x_g_index2 = 0);
    while ((i16)(x_g_index2 != l_count)) {
        {
            ({ i16 r17_ = (i16)x_read(l_fd, AD(x_symbuf), 59); x_g_count = r17_; });
            if ((i16)(x_g_count != 59)) {
                {
                    x_errread(l_name);
                }
            }
            else {
                {
                    x_delsym(AD(x_symbuf));
                }
            }
            ({ i16 *v_ = &x_g_index2; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    x_close(l_fd);
    return 0;
}

i16 x_openobj(void)
{
    i16 l_num;
    i16 l_ok;
    (l_ok = 1);
    (l_num = 0);
    while ((i16)((u16)((*(u8 *)A(x_cmdptr))) != 0)) {
        {
            ({ u8 r18_ = (*(u8 *)A(({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; }))); (*(u8 *)A(FAR(AD(x_objname), l_num))) = r18_; });
            ({ i16 *v_ = &l_num; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    ((*(u8 *)A(FAR(AD(x_objname), l_num))) = 0);
    x_setext(AD(x_objname), 111, 98, 106);
    if ((i16)(x_strlen(AD(x_objname)) > 50)) {
        {
            x_errfname();
            (l_ok = 0);
        }
    }
    else {
        {
            ({ i16 r19_ = x_access(AD(x_objname), 4); x_g_index = r19_; });
            if ((i16)(x_g_index < 0)) {
                {
                    (x_g_ptr = AD(x_objname));
                    while ((i16)((u16)((*(u8 *)A(x_g_ptr))) != 46)) {
                        {
                            ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
                        }
                    }
                    ((*(u8 *)A(x_g_ptr)) = 0);
                    x_setext(AD(x_objname), 112, 97, 107);
                    ({ i16 r20_ = x_access(AD(x_objname), 4); x_g_index = r20_; });
                    if ((i16)(x_g_index < 0)) {
                        {
                            x_erropen(AD(x_objname));
                            (l_ok = 0);
                        }
                    }
                }
            }
        }
    }
    return l_ok;
    return 0;
}

i16 x_getname(void)
{
    i16 l_num;
    (l_num = 0);
    while ((i16)((u16)((*(u8 *)A(x_cmdptr))) != 0)) {
        {
            if ((i16)(l_num != 32)) {
                {
                    ((*(u8 *)A(FAR(AD(x_modname), l_num))) = (*(u8 *)A(x_cmdptr)));
                    ({ i16 *v_ = &l_num; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
        }
    }
    ((*(u8 *)A(FAR(AD(x_modname), l_num))) = 0);
    return 0;
}

i16 x_addmods(void)
{
    i16 l_fd;
    (x_ispacked = 0);
    ({ i16 r21_ = x_openfile(AD(x_objname), 0); l_fd = r21_; });
    if ((i16)(l_fd == (-1))) {
        {
            x_erropen(AD(x_objname));
        }
    }
    else {
        {
            ({ i16 r22_ = (i16)x_read(l_fd, AD(x_recbyte), 1); x_g_count2 = r22_; });
            if ((i16)(x_g_count2 != 1)) {
                {
                    x_errread(AD(x_objname));
                }
            }
            else {
                {
                    if ((i16)((i16)((u16)(x_recbyte) != 90) && (i16)((u16)(x_recbyte) != 92))) {
                        {
                            x_errobj(AD(x_objname));
                        }
                    }
                    else {
                        {
                            if ((i16)((i16)(x_isall != 0) && (i16)((u16)(x_recbyte) != 92))) {
                                {
                                    x_errpack();
                                }
                            }
                            else {
                                {
                                    if ((i16)((u16)(x_recbyte) == 92)) {
                                        {
                                            (x_ispacked = 1);
                                        }
                                    }
                                    x_addobjs(l_fd);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    x_close(l_fd);
    return 0;
}

i16 x_addobjs(i16 l_fd)
{
    i16 l_num;
    i16 l_ok;
    ptr l_mod;
    (l_ok = 1);
    (x_exists = 0);
    (l_mod = 0);
    if (x_ispacked) {
        {
            if (x_isall) {
                {
                    ({ i16 r23_ = x_firstobj(l_fd); l_ok = r23_; });
                }
            }
            else {
                {
                    ({ i16 r24_ = x_findobj(l_fd); l_ok = r24_; });
                    if ((i16)(l_ok == 0)) {
                        {
                            (x_badname = AD(x_modname));
                            (i16)x_strcpy(AD(x_argname), AD(x_modname));
                            (i16)x_strcat(AD(x_argname), AD(t_modules_1));
                            (i16)x_strcat(AD(x_argname), AD(x_objname));
                            x_errfind();
                        }
                    }
                }
            }
        }
    }
    ({ ptr r25_ = x_findmod(AD(x_modname)); l_mod = r25_; });
    while ((i16)(l_ok != 0)) {
        {
            if ((i16)(l_mod == 0)) {
                {
                    ({ ptr r26_ = x_newmod(); l_mod = r26_; });
                    if ((i16)(l_mod == 0)) {
                        {
                            x_errmem();
                            break;
                        }
                    }
                    (x_exists = 0);
                }
            }
            else {
                {
                    (x_exists = 1);
                }
            }
            if ((i16)(l_mod != 0)) {
                {
                    ((*(struct S_module *)A(l_mod)).m_infile = 1);
                    ((*(struct S_module *)A(l_mod)).m_flags = 0);
                    if ((i16)(x_exists == 0)) {
                        {
                            ((*(struct S_module *)A(l_mod)).m_num = x_nextnum);
                            ((*(struct S_module *)A(l_mod)).m_next = 0);
                            ((*(struct S_module *)A(l_mod)).m_prev = 0);
                        }
                    }
                    (i16)x_strcpy(AD((*(struct S_module *)A(l_mod)).m_date), AD(x_datestr));
                    if ((i16)(x_nused != 256)) {
                        {
                            (x_g_index = 0);
                            while ((i16)((u16)((*(u8 *)A(FAR(AD(x_objname), x_g_index)))) != 0)) {
                                {
                                    ((*(u8 *)A(FAR(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))), x_g_index))) = (*(u8 *)A(FAR(AD(x_objname), x_g_index))));
                                    ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(u8 *)A(FAR(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))), x_g_index))) = 0);
                            x_readobj(l_fd, (*(struct S_module *)A(l_mod)).m_num);
                            if ((i16)(x_prefixed != 0)) {
                                {
                                    ({ i16 r28_ = 1; i16 *l27_ = &(*(struct S_module *)A(l_mod)).m_flags; *l27_ = (i16)(*l27_ | r28_); });
                                }
                            }
                            (l_num = 0);
                            while ((i16)((u16)((*(u8 *)A(FAR(AD(x_modname), l_num)))) != 0)) {
                                {
                                    ((*(u8 *)A(FAR(AD((*(struct S_module *)A(l_mod)).m_name), l_num))) = (*(u8 *)A(FAR(AD(x_modname), l_num))));
                                    ({ i16 *v_ = &l_num; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(u8 *)A(FAR(AD((*(struct S_module *)A(l_mod)).m_name), l_num))) = 0);
                            (x_badname = AD(x_modname));
                            x_ask(AD(x_msgadd), 5);
                            if ((i16)(x_exists == 0)) {
                                {
                                    ({ i16 *v_ = &x_nmods; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    ({ i16 *v_ = &x_nused; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    ({ i16 *v_ = &x_nextnum; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    x_insmod(l_mod);
                                }
                            }
                            if ((i16)(x_isdup != 0)) {
                                {
                                    (x_isdup = 0);
                                    x_unshow(l_mod);
                                    x_unlinkm(l_mod);
                                }
                            }
                            if (x_isall) {
                                {
                                    x_showlist();
                                    ({ i16 r29_ = x_showerr(); l_ok = r29_; });
                                }
                            }
                        }
                    }
                }
            }
            else {
                if ((i16)(x_exists == 0)) {
                    {
                        x_errmax();
                        break;
                    }
                }
            }
            if ((i16)(x_isall == 0)) {
                {
                    (l_ok = 0);
                }
            }
            else {
                if ((i16)(l_ok != 0)) {
                    {
                        ({ i16 r30_ = x_nextobj(l_fd, (*(struct S_module *)A(l_mod)).m_num); l_ok = r30_; });
                        ({ ptr r31_ = x_findmod(AD(x_modname)); l_mod = r31_; });
                    }
                }
            }
        }
    }
    return 0;
}

i16 x_basename(ptr l_name)
{
    ptr l_start;
    i16 l_num;
    (l_start = l_name);
    while ((i16)((u16)((*(u8 *)A(l_name))) != 46)) {
        {
            ({ ptr *v_ = &l_name; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
        }
    }
    while ((i16)((i16)((u16)((*(u8 *)A(l_name))) != 47) && (i16)(l_name != l_start))) {
        {
            ({ ptr *v_ = &l_name; ptr o_ = (*v_); (*v_) = FAR((*v_), -1); o_; });
        }
    }
    (l_num = 0);
    if ((i16)((u16)((*(u8 *)A(l_name))) == 47)) {
        {
            ({ ptr *v_ = &l_name; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
        }
    }
    while ((i16)((u16)((*(u8 *)A(l_name))) != 46)) {
        {
            ({ u8 r32_ = (*(u8 *)A(({ ptr *v_ = &l_name; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; }))); (*(u8 *)A(FAR(AD(x_argname), l_num))) = r32_; });
            ({ i16 *v_ = &l_num; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    ((*(u8 *)A(FAR(AD(x_argname), l_num))) = 0);
    return 0;
}

i16 x_repmods(void)
{
    i16 l_fd;
    (x_ispacked = 0);
    ({ i16 r33_ = x_openfile(AD(x_objname), 0); l_fd = r33_; });
    if ((i16)(l_fd == (-1))) {
        {
            x_erropen(AD(x_objname));
        }
    }
    else {
        {
            ({ i16 r34_ = (i16)x_read(l_fd, AD(x_recbyte), 1); x_g_count2 = r34_; });
            if ((i16)(x_g_count2 != 1)) {
                {
                    x_errread(AD(x_objname));
                }
            }
            else {
                {
                    if ((i16)((i16)((u16)(x_recbyte) != 90) && (i16)((u16)(x_recbyte) != 92))) {
                        {
                            x_errobj(AD(x_objname));
                        }
                    }
                    else {
                        {
                            if ((i16)(x_isall && (i16)((u16)(x_recbyte) != 92))) {
                                {
                                    x_errpack();
                                }
                            }
                            else {
                                {
                                    if ((i16)((u16)(x_recbyte) == 92)) {
                                        {
                                            (x_ispacked = 1);
                                        }
                                    }
                                    x_repobjs(l_fd);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    x_close(l_fd);
    return 0;
}

i16 x_repobjs(i16 l_fd)
{
    i16 l_num;
    i16 l_ok;
    ptr l_mod;
    (x_exists = 1);
    (l_mod = 0);
    (l_ok = 1);
    if (x_ispacked) {
        {
            if (x_isall) {
                {
                    ({ i16 r35_ = x_firstobj(l_fd); l_ok = r35_; });
                }
            }
            else {
                {
                    ({ i16 r36_ = x_findobj(l_fd); l_ok = r36_; });
                    if ((i16)(l_ok == 0)) {
                        {
                            (x_badname = AD(x_modname));
                            (i16)x_strcpy(AD(x_argname), AD(x_modname));
                            (i16)x_strcat(AD(x_argname), AD(t_modules_2));
                            (i16)x_strcat(AD(x_argname), AD(x_objname));
                            x_errfind();
                        }
                    }
                }
            }
        }
    }
    ({ ptr r37_ = x_findmod(AD(x_modname)); l_mod = r37_; });
    while ((i16)(l_ok != 0)) {
        {
            if ((i16)(l_mod == 0)) {
                {
                    if ((i16)(x_isall == 0)) {
                        {
                            (x_badname = AD(x_modname));
                            x_errundef();
                        }
                    }
                }
            }
            else {
                {
                    ((*(struct S_module *)A(l_mod)).m_infile = 1);
                    ((*(struct S_module *)A(l_mod)).m_flags = 0);
                    (i16)x_strcpy(AD((*(struct S_module *)A(l_mod)).m_date), AD(x_datestr));
                    (x_g_index = 0);
                    while ((i16)((u16)((*(u8 *)A(FAR(AD(x_objname), x_g_index)))) != 0)) {
                        {
                            ((*(u8 *)A(FAR(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))), x_g_index))) = (*(u8 *)A(FAR(AD(x_objname), x_g_index))));
                            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    ((*(u8 *)A(FAR(AD((*(u8 (*)[50])A(FAR(AD(x_filetab), (i16)(((*(struct S_module *)A(l_mod)).m_num) * 50))))), x_g_index))) = 0);
                    x_readobj(l_fd, (*(struct S_module *)A(l_mod)).m_num);
                    if ((i16)(x_prefixed != 0)) {
                        {
                            ({ i16 r39_ = 1; i16 *l38_ = &(*(struct S_module *)A(l_mod)).m_flags; *l38_ = (i16)(*l38_ | r39_); });
                        }
                    }
                    (l_num = 0);
                    while ((i16)((u16)((*(u8 *)A(FAR(AD(x_modname), l_num)))) != 0)) {
                        {
                            ((*(u8 *)A(FAR(AD((*(struct S_module *)A(l_mod)).m_name), l_num))) = (*(u8 *)A(FAR(AD(x_modname), l_num))));
                            ({ i16 *v_ = &l_num; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    (x_badname = AD(x_modname));
                    x_ask(AD(x_msgrep), 5);
                    ((*(u8 *)A(FAR(AD((*(struct S_module *)A(l_mod)).m_name), l_num))) = 0);
                    if ((i16)(x_isdup != 0)) {
                        {
                            (x_isdup = 0);
                            x_unshow(l_mod);
                            x_unlinkm(l_mod);
                        }
                    }
                    else {
                        {
                            x_showmod(l_mod);
                        }
                    }
                    if (x_isall) {
                        {
                            x_showlist();
                            ({ i16 r40_ = x_showerr(); l_ok = r40_; });
                        }
                    }
                }
            }
            if ((i16)(x_isall == 0)) {
                {
                    (l_ok = 0);
                }
            }
            else {
                if ((i16)(l_ok != 0)) {
                    {
                        ({ i16 r41_ = x_nextobj(l_fd, (*(struct S_module *)A(l_mod)).m_num); l_ok = r41_; });
                        ({ ptr r42_ = x_findmod(AD(x_modname)); l_mod = r42_; });
                    }
                }
            }
        }
    }
    return 0;
}

void setup_modules(void)
{
}
