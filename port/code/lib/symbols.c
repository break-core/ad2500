// Made by port/translate.py from src/lib/symbols.c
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
extern ptr x_hashtab[256];

i16 x_hash(ptr l_name)
{
    i16 l_num;
    (l_num = (i16)((u16)((u16)((u16)((u16)((u16)((u16)((u16)((*(u8 *)A(l_name))) + (u16)((*(u8 *)A(FAR(l_name, 1))))) + (u16)((*(u8 *)A(FAR(l_name, 3))))) + (u16)((*(u8 *)A(FAR(l_name, 5))))) + (u16)((*(u8 *)A(FAR(l_name, 7))))) + (u16)((*(u8 *)A(FAR(l_name, 9))))) & 255)));
    return l_num;
    return 0;
}

ptr x_findsym(ptr l_name)
{
    i16 l_num;
    ptr l_sym;
    ({ i16 r1_ = x_hash(l_name); l_num = r1_; });
    (l_sym = (*(ptr *)A(FAR(AD(x_hashtab), (i16)((l_num) * 4)))));
    for (; ; ) {
        {
            if ((i16)(l_sym == 0)) {
                {
                    break;
                }
            }
            ({ i16 r2_ = x_strncmp(l_name, AD((*(struct S_symbol *)A(l_sym)).m_name), 32); x_g_index = r2_; });
            if ((i16)(x_g_index == 0)) {
                {
                    break;
                }
            }
            (l_sym = (*(struct S_symbol *)A(l_sym)).m_next);
        }
    }
    return l_sym;
    return 0;
}

ptr x_addsym(ptr l_data)
{
    i16 l_num;
    ptr l_new;
    ptr l_sym;
    ({ ptr r3_ = (ptr)x_malloc(65); l_new = r3_; });
    if ((i16)(l_new != 0)) {
        {
            ({ i16 r4_ = x_hash(l_data); l_num = r4_; });
            (l_sym = (*(ptr *)A(FAR(AD(x_hashtab), (i16)((l_num) * 4)))));
            ((*(struct S_symbol *)A(l_new)).m_next = 0);
            for ((x_g_index = 0); (i16)(x_g_index != 61); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ u8 r5_ = (*(u8 *)A(({ ptr *v_ = &l_data; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; }))); (*(u8 *)A(FAR(AD((*(struct S_symbol *)A(l_new)).m_name), x_g_index))) = r5_; });
                }
            }
            if ((i16)(l_sym == 0)) {
                {
                    ((*(ptr *)A(FAR(AD(x_hashtab), (i16)((l_num) * 4)))) = l_new);
                }
            }
            else {
                {
                    while ((i16)((*(struct S_symbol *)A(l_sym)).m_next != 0)) {
                        {
                            (l_sym = (*(struct S_symbol *)A(l_sym)).m_next);
                        }
                    }
                    ((*(struct S_symbol *)A(l_sym)).m_next = l_new);
                }
            }
        }
    }
    return l_new;
    return 0;
}

i16 x_delsym(ptr l_name)
{
    i16 l_num;
    ptr l_last;
    ptr l_sym;
    ({ i16 r6_ = x_hash(l_name); l_num = r6_; });
    ({ ptr r7_ = (l_sym = (*(ptr *)A(FAR(AD(x_hashtab), (i16)((l_num) * 4))))); l_last = r7_; });
    for (; ; ) {
        {
            if ((i16)(l_sym == 0)) {
                {
                    break;
                }
            }
            ({ i16 r8_ = x_strncmp(l_name, AD((*(struct S_symbol *)A(l_sym)).m_name), 32); x_g_index = r8_; });
            if ((i16)(x_g_index == 0)) {
                {
                    if ((i16)(l_sym == l_last)) {
                        {
                            ((*(ptr *)A(FAR(AD(x_hashtab), (i16)((l_num) * 4)))) = (*(struct S_symbol *)A(l_sym)).m_next);
                        }
                    }
                    else {
                        {
                            ((*(struct S_symbol *)A(l_last)).m_next = (*(struct S_symbol *)A(l_sym)).m_next);
                        }
                    }
                    x_free(l_sym);
                    break;
                }
            }
            (l_last = l_sym);
            (l_sym = (*(struct S_symbol *)A(l_sym)).m_next);
        }
    }
    return 0;
}

i16 x_freesyms(void)
{
    ptr l_sym;
    (x_g_index = 0);
    while ((i16)(x_g_index < 256)) {
        {
            (l_sym = (*(ptr *)A(FAR(AD(x_hashtab), (i16)((x_g_index) * 4)))));
            if ((i16)(l_sym != 0)) {
                {
                    x_freechn(l_sym);
                }
            }
            ((*(ptr *)A(FAR(AD(x_hashtab), (i16)((x_g_index) * 4)))) = 0);
            ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

i16 x_freechn(ptr l_sym)
{
    if ((i16)(l_sym != 0)) {
        {
            x_freechn((*(struct S_symbol *)A(l_sym)).m_next);
            x_free(l_sym);
        }
    }
    return 0;
}

i16 x_copysym(ptr l_from, ptr l_to)
{
    for ((x_g_index = 0); (i16)(x_g_index != 61); ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ u8 r9_ = (*(u8 *)A(({ ptr *v_ = &l_from; ptr o_ = (*v_); (*v_) = FAR((*v_), 1); o_; }))); (*(u8 *)A(FAR(l_to, x_g_index))) = r9_; });
        }
    }
    return 0;
}

void setup_symbols(void)
{
}
