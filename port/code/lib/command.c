// Made by port/translate.py from src/lib/command.c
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
struct S_command {
    ptr m_name;
    ptr m_func;
};
_Static_assert(sizeof(struct S_command) == 8, "layout");
struct S_helptext {
    ptr m_name;
    i16 m_num;
};
_Static_assert(sizeof(struct S_helptext) == 6, "layout");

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
extern u8 x_anykey[];
extern u8 x_asklib[];
extern u8 x_askmod[];
extern u8 x_asksave[];
extern u8 x_askobj[];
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
DATA u8 t_command_1[] = {97, 108, 108, 0};
DATA u8 t_command_2[] = {65, 76, 76, 0};
DATA u8 t_command_3[] = {72, 69, 76, 80, 0};
DATA u8 t_command_4[] = {97, 108, 108, 0};
DATA u8 t_command_5[] = {65, 76, 76, 0};
DATA u8 t_command_6[] = {97, 100, 100, 0};
DATA u8 t_command_7[] = {100, 101, 108, 0};
DATA u8 t_command_8[] = {110, 101, 119, 0};
DATA u8 t_command_9[] = {114, 101, 112, 0};
DATA u8 t_command_10[] = {115, 116, 97, 116, 0};
DATA u8 t_command_11[] = {113, 117, 105, 116, 0};
DATA u8 t_command_12[] = {101, 120, 105, 116, 0};
DATA u8 t_command_13[] = {104, 101, 108, 112, 0};
DATA u8 t_command_14[] = {116, 111, 112, 0};
DATA u8 t_command_15[] = {98, 111, 116, 0};
DATA u8 t_command_16[] = {97, 0};
DATA u8 t_command_17[] = {114, 0};
DATA u8 t_command_18[] = {115, 0};
DATA u8 t_command_19[] = {104, 0};
DATA u8 t_command_20[] = {110, 0};
DATA u8 t_command_21[] = {100, 0};
DATA u8 t_command_22[] = {113, 0};
DATA u8 t_command_23[] = {116, 0};
DATA u8 t_command_24[] = {98, 0};
DATA u8 t_command_25[] = {0};
DATA u8 t_command_26[] = {65, 68, 68, 0};
DATA u8 t_command_27[] = {66, 79, 84, 0};
DATA u8 t_command_28[] = {68, 69, 76, 0};
DATA u8 t_command_29[] = {69, 88, 73, 84, 0};
DATA u8 t_command_30[] = {72, 69, 76, 80, 0};
DATA u8 t_command_31[] = {78, 69, 87, 0};
DATA u8 t_command_32[] = {81, 85, 73, 84, 0};
DATA u8 t_command_33[] = {82, 69, 80, 0};
DATA u8 t_command_34[] = {83, 84, 65, 84, 0};
DATA u8 t_command_35[] = {84, 79, 80, 0};
DATA u8 t_command_36[] = {0};
extern struct S_command x_commands[20];
static const struct S_command first_commands[20] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}};
extern struct S_helptext x_helptabs[11];
static const struct S_helptext first_helptabs[11] = {{0, 0}, {0, 9}, {0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}, {0, 6}, {0, 7}, {0, 8}, {0, 0}};

i16 x_docmd(void)
{
    u8 l_name[9];
    ptr l_line;
    i16 l_num;
    i16 l_found;
    i16 l_len;
    (l_found = 0);
    (l_num = 0);
    (l_len = 0);
    (l_line = AD(x_cmdline));
    while ((i16)((i16)((i16)((i16)((u16)((*(u8 *)A(l_line))) != 32) && (i16)((u16)((*(u8 *)A(l_line))) != 9)) && (i16)((u16)((*(u8 *)A(l_line))) != 0)) && (i16)(l_len != 8))) {
        {
            ((*(u8 *)A(FAR(AD(l_name), l_len))) = (u8)(((u16)((u16)((*(u8 *)A(FAR(AD(x__ctype), (u16)((u16)((*(u8 *)A(l_line))) + 1))))) & 1) ? (u16)((u16)((*(u8 *)A(l_line))) + 32) : (u16)((*(u8 *)A(l_line))))));
            ({ ptr *v_ = &l_line; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
            ({ i16 *v_ = &l_len; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    ((*(u8 *)A(FAR(AD(l_name), l_len))) = 0);
    while ((i16)((i16)(l_found == 0) && (i16)(x_strlen((*(struct S_command *)A(FAR(AD(x_commands), (i16)((l_num) * 8)))).m_name) != 0))) {
        {
            ({ i16 r1_ = x_strcmp(AD(l_name), (*(struct S_command *)A(FAR(AD(x_commands), (i16)((l_num) * 8)))).m_name); l_len = r1_; });
            if ((i16)(l_len == 0)) {
                {
                    (l_found = 1);
                }
            }
            else {
                {
                    ({ i16 *v_ = &l_num; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
        }
    }
    if ((i16)(l_found != 0)) {
        {
            (x_cmdptr = l_line);
            (x_incmd = 1);
            ((i16 (*)(void))A((*(struct S_command *)A(FAR(AD(x_commands), (i16)((l_num) * 8)))).m_func))();
        }
    }
    else {
        {
            x_errcmd();
        }
    }
    return 0;
}

i16 x_cmdadd(void)
{
    i16 l_found;
    (x_isall = 0);
    if (x_libopen) {
        {
            while ((i16)((u16)((*(u8 *)A(x_cmdptr))) == 0)) {
                {
                    ((*(u8 *)A(x_cmdptr)) = 32);
                    ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
                    x_ask(AD(x_askmod), 1);
                }
            }
            if ((i16)((i16)((u16)((*(u8 *)A(x_cmdptr))) == 32) || (i16)((u16)((*(u8 *)A(x_cmdptr))) == 9))) {
                {
                    ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
                }
            }
            x_getname();
            if ((i16)((i16)(x_strcmp(AD(x_modname), AD(t_command_1)) == 0) || (i16)(x_strcmp(AD(x_modname), AD(t_command_2)) == 0))) {
                {
                    (x_isall = 1);
                }
            }
            ((*(u8 *)A(x_cmdptr)) = 32);
            ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
            x_ask(AD(x_askobj), 1);
            ({ i16 r2_ = x_openobj(); l_found = r2_; });
            if (l_found) {
                {
                    x_addmods();
                }
            }
        }
    }
    else {
        {
            x_errcmd();
        }
    }
    return 0;
}

i16 x_cmddel(void)
{
    ptr l_mod;
    if ((i16)((i16)(x_libopen != 0) && (i16)(x_nmods > 0))) {
        {
            if ((i16)((u16)((*(u8 *)A(x_cmdptr))) == 0)) {
                {
                    (i16)x_strcpy(AD(x_modname), AD((*(struct S_module *)A(x_curmod)).m_name));
                    (l_mod = x_curmod);
                    x_unshow(l_mod);
                }
            }
            else {
                {
                    if ((i16)((i16)((u16)((*(u8 *)A(x_cmdptr))) == 32) || (i16)((u16)((*(u8 *)A(x_cmdptr))) == 9))) {
                        {
                            ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
                        }
                    }
                    x_getname();
                    ({ ptr r3_ = x_findmod(AD(x_modname)); l_mod = r3_; });
                    if ((i16)(l_mod == 0)) {
                        {
                            (x_badname = AD(x_modname));
                            x_errundef();
                            goto L_done;
                        }
                    }
                    x_unshow(l_mod);
                }
            }
            x_unlinkm(l_mod);
        }
    }
    else {
        {
            x_errcmd();
        }
    }
    L_done:;
    ;
    return 0;
}

i16 x_cmdnew(void)
{
    i16 l_num;
    if ((i16)((i16)(x_libopen != 0) && (i16)(x_nmods != 0))) {
        {
            if ((i16)(x_corrupt == 0)) {
                {
                    x_savelib();
                    x_swaplibs();
                }
            }
            else {
                {
                    (x_corrupt = 0);
                    x_errcorr(AD(x_libname));
                    x_showerr();
                    x_ask(AD(x_anykey), 2);
                }
            }
            x_freemods();
            x_freesyms();
            (x_libopen = 0);
        }
    }
    (x_nmods = 0);
    (x_redraw = 1);
    (x_nused = 0);
    (x_nextnum = 0);
    (x_nglobals = 0);
    (x_nexterns = 0);
    (x_nsects = 0);
    (l_num = 0);
    while ((i16)((u16)((*(u8 *)A(x_cmdptr))) == 0)) {
        {
            ((*(u8 *)A(x_cmdptr)) = 32);
            ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
            x_ask(AD(x_asklib), 1);
        }
    }
    if ((i16)((i16)((u16)((*(u8 *)A(x_cmdptr))) == 32) || (i16)((u16)((*(u8 *)A(x_cmdptr))) == 9))) {
        {
            ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
        }
    }
    while ((i16)((u16)((*(u8 *)A(x_cmdptr))) != 0)) {
        {
            ((*(u8 *)A(FAR(AD(x_libname), l_num))) = (*(u8 *)A(x_cmdptr)));
            ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
            ({ i16 *v_ = &l_num; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    ((*(u8 *)A(FAR(AD(x_libname), l_num))) = 0);
    x_setext(AD(x_libname), 108, 105, 98);
    x_basename(AD(x_libname));
    (l_num = 0);
    while ((i16)((u16)((*(u8 *)A(FAR(AD(x_argname), l_num)))) != 0)) {
        {
            ((*(u8 *)A(FAR(AD(x_tmpname), l_num))) = (*(u8 *)A(FAR(AD(x_argname), l_num))));
            ({ i16 *v_ = &l_num; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    ((*(u8 *)A(FAR(AD(x_tmpname), l_num))) = 0);
    x_setext(AD(x_tmpname), 116, 109, 112);
    ({ i16 r4_ = x_access(AD(x_libname), 4); l_num = r4_; });
    if ((i16)(l_num < 0)) {
        {
            (x_isnew = 1);
        }
    }
    else {
        {
            x_loadlib();
        }
    }
    (x_libopen = 1);
    return 0;
}

i16 x_cmdstat(void)
{
    x_showstat();
    return 0;
}

i16 x_cmdhelp(void)
{
    i16 l_num;
    i16 l_found;
    u8 l_letter;
    if ((i16)((u16)((*(u8 *)A(x_cmdptr))) == 0)) {
        {
            (i16)x_strcpy(AD(x_argname), AD(t_command_3));
        }
    }
    else {
        {
            if ((i16)((i16)((u16)((*(u8 *)A(x_cmdptr))) == 32) || (i16)((u16)((*(u8 *)A(x_cmdptr))) == 9))) {
                {
                    ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
                }
            }
            (l_num = 0);
            while ((i16)((u16)((*(u8 *)A(x_cmdptr))) != 0)) {
                {
                    (l_letter = (*(u8 *)A(x_cmdptr)));
                    ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
                    ((*(u8 *)A(FAR(AD(x_argname), l_num))) = (u8)(((u16)((u16)((*(u8 *)A(FAR(AD(x__ctype), (u16)((u16)(l_letter) + 1))))) & 2) ? (u16)((u16)(l_letter) - 32) : (u16)(l_letter))));
                    ({ i16 *v_ = &l_num; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            ((*(u8 *)A(FAR(AD(x_argname), l_num))) = 0);
        }
    }
    (l_num = 0);
    (l_found = 0);
    while ((i16)(x_strlen((*(struct S_helptext *)A(FAR(AD(x_helptabs), (i16)((l_num) * 6)))).m_name) != 0)) {
        {
            ({ i16 r5_ = x_strcmp(AD(x_argname), (*(struct S_helptext *)A(FAR(AD(x_helptabs), (i16)((l_num) * 6)))).m_name); l_found = r5_; });
            if ((i16)(l_found == 0)) {
                {
                    (l_found = 1);
                    break;
                }
            }
            (l_found = 0);
            ({ i16 *v_ = &l_num; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    if ((i16)(l_found != 0)) {
        {
            x_showhelp((*(struct S_helptext *)A(FAR(AD(x_helptabs), (i16)((l_num) * 6)))).m_num);
        }
    }
    else {
        {
            x_errhelp();
        }
    }
    return 0;
}

i16 x_cmdquit(void)
{
    if ((i16)((i16)(x_libopen != 0) && (i16)(x_nmods != 0))) {
        {
            x_ask(AD(x_asksave), 1);
            if ((i16)((i16)((u16)((*(u8 *)A(x_cmdptr))) == 121) || (i16)((u16)((*(u8 *)A(x_cmdptr))) == 89))) {
                {
                    if ((i16)(x_corrupt == 0)) {
                        {
                            x_savelib();
                            x_swaplibs();
                        }
                    }
                    else {
                        {
                            x_errcorr(AD(x_libname));
                            x_showerr();
                            x_ask(AD(x_anykey), 2);
                        }
                    }
                }
            }
        }
    }
    (x_quitting = 1);
    return 0;
}

i16 x_cmdexit(void)
{
    if ((i16)((i16)(x_libopen != 0) && (i16)(x_nmods != 0))) {
        {
            if ((i16)(x_corrupt == 0)) {
                {
                    x_savelib();
                    x_swaplibs();
                }
            }
            else {
                {
                    x_errcorr(AD(x_libname));
                    x_showerr();
                    x_ask(AD(x_anykey), 2);
                }
            }
        }
    }
    (x_quitting = 1);
    return 0;
}

i16 x_cmdrep(void)
{
    i16 l_found;
    if ((i16)((i16)(x_libopen != 0) && (i16)(x_nmods > 0))) {
        {
            if ((i16)((u16)((*(u8 *)A(x_cmdptr))) == 0)) {
                {
                    (i16)x_strcpy(AD(x_modname), AD((*(struct S_module *)A(x_curmod)).m_name));
                }
            }
            else {
                {
                    if ((i16)((i16)((u16)((*(u8 *)A(x_cmdptr))) == 32) || (i16)((u16)((*(u8 *)A(x_cmdptr))) == 9))) {
                        {
                            ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
                        }
                    }
                    x_getname();
                }
            }
            if ((i16)((i16)(x_strcmp(AD(x_modname), AD(t_command_4)) == 0) || (i16)(x_strcmp(AD(x_modname), AD(t_command_5)) == 0))) {
                {
                    (x_isall = 1);
                }
            }
            ((*(u8 *)A(x_cmdptr)) = 32);
            ({ ptr *v_ = &x_cmdptr; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; });
            x_ask(AD(x_askobj), 1);
            ({ i16 r6_ = x_openobj(); l_found = r6_; });
            if (l_found) {
                {
                    x_repmods();
                }
            }
        }
    }
    else {
        {
            x_errcmd();
        }
    }
    return 0;
}

i16 x_cmdtop(void)
{
    i16 l_line;
    (l_line = 1);
    ({ ptr r7_ = (x_topmod = x_firstmod); x_botmod = r7_; });
    (x_curmod = x_topmod);
    while ((i16)((i16)(l_line != 16) && (i16)((*(struct S_module *)A(x_botmod)).m_next != 0))) {
        {
            (x_botmod = (*(struct S_module *)A(x_botmod)).m_next);
            ({ i16 *v_ = &l_line; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

i16 x_cmdbot(void)
{
    i16 l_line;
    (l_line = 1);
    (x_botmod = x_firstmod);
    while ((i16)((*(struct S_module *)A(x_botmod)).m_next != 0)) {
        {
            (x_botmod = (*(struct S_module *)A(x_botmod)).m_next);
        }
    }
    (x_curmod = x_botmod);
    (x_topmod = x_botmod);
    while ((i16)((i16)(l_line != 16) && (i16)((*(struct S_module *)A(x_topmod)).m_prev != 0))) {
        {
            (x_topmod = (*(struct S_module *)A(x_topmod)).m_prev);
            ({ i16 *v_ = &l_line; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

void setup_command(void)
{
    memcpy(&x_commands, &first_commands, sizeof first_commands);
    memcpy(&x_helptabs, &first_helptabs, sizeof first_helptabs);
    x_commands[0].m_name = AD(t_command_6);
    x_commands[0].m_func = FN(x_cmdadd);
    x_commands[1].m_name = AD(t_command_7);
    x_commands[1].m_func = FN(x_cmddel);
    x_commands[2].m_name = AD(t_command_8);
    x_commands[2].m_func = FN(x_cmdnew);
    x_commands[3].m_name = AD(t_command_9);
    x_commands[3].m_func = FN(x_cmdrep);
    x_commands[4].m_name = AD(t_command_10);
    x_commands[4].m_func = FN(x_cmdstat);
    x_commands[5].m_name = AD(t_command_11);
    x_commands[5].m_func = FN(x_cmdquit);
    x_commands[6].m_name = AD(t_command_12);
    x_commands[6].m_func = FN(x_cmdexit);
    x_commands[7].m_name = AD(t_command_13);
    x_commands[7].m_func = FN(x_cmdhelp);
    x_commands[8].m_name = AD(t_command_14);
    x_commands[8].m_func = FN(x_cmdtop);
    x_commands[9].m_name = AD(t_command_15);
    x_commands[9].m_func = FN(x_cmdbot);
    x_commands[10].m_name = AD(t_command_16);
    x_commands[10].m_func = FN(x_cmdadd);
    x_commands[11].m_name = AD(t_command_17);
    x_commands[11].m_func = FN(x_cmdrep);
    x_commands[12].m_name = AD(t_command_18);
    x_commands[12].m_func = FN(x_cmdstat);
    x_commands[13].m_name = AD(t_command_19);
    x_commands[13].m_func = FN(x_cmdhelp);
    x_commands[14].m_name = AD(t_command_20);
    x_commands[14].m_func = FN(x_cmdnew);
    x_commands[15].m_name = AD(t_command_21);
    x_commands[15].m_func = FN(x_cmddel);
    x_commands[16].m_name = AD(t_command_22);
    x_commands[16].m_func = FN(x_cmdquit);
    x_commands[17].m_name = AD(t_command_23);
    x_commands[17].m_func = FN(x_cmdtop);
    x_commands[18].m_name = AD(t_command_24);
    x_commands[18].m_func = FN(x_cmdbot);
    x_commands[19].m_name = AD(t_command_25);
    x_helptabs[0].m_name = AD(t_command_26);
    x_helptabs[1].m_name = AD(t_command_27);
    x_helptabs[2].m_name = AD(t_command_28);
    x_helptabs[3].m_name = AD(t_command_29);
    x_helptabs[4].m_name = AD(t_command_30);
    x_helptabs[5].m_name = AD(t_command_31);
    x_helptabs[6].m_name = AD(t_command_32);
    x_helptabs[7].m_name = AD(t_command_33);
    x_helptabs[8].m_name = AD(t_command_34);
    x_helptabs[9].m_name = AD(t_command_35);
    x_helptabs[10].m_name = AD(t_command_36);
}
