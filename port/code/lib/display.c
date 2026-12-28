// Made by port/translate.py from src/lib/display.c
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
struct S_anon1 {
    i16 m_unused[4];
    i16 m__cury;
    i16 m__curx;
    i16 m__flags;
    u8 m__attrs;
};
_Static_assert(sizeof(struct S_anon1) == 15, "layout");
struct S_tm {
    i16 m_tm_sec;
    i16 m_tm_min;
    i16 m_tm_hour;
    i16 m_tm_mday;
    i16 m_tm_mon;
    i16 m_tm_year;
};
_Static_assert(sizeof(struct S_tm) == 12, "layout");
union S_anon2 {
    u8 m_c;
    i16 m_i;
    i32 m_l;
};
_Static_assert(sizeof(union S_anon2) == 4, "layout");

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
extern u8 x_banner[];
extern u8 x_anykey[];
extern ptr x_hlpadd[];
extern ptr x_hlpdel[];
extern ptr x_hlpexit[];
extern ptr x_hlphelp[];
extern ptr x_hlpnew[];
extern ptr x_hlpquit[];
extern ptr x_hlprep[];
extern ptr x_hlpstat[];
extern ptr x_hlptop[];
extern ptr x_hlpbot[];
extern i16 x_sectcnt[];
extern i16 x_extcount[];
extern i16 x_globcnt[];
extern i16 x_listrow;
extern i16 x_listcol;
extern u8 x_g_byte;
extern ptr x_memptr;
extern union S_anon2 x_dbgval;
extern ptr x_mainwin;
extern ptr x_cmdwin;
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
DATA u8 t_display_1[] = {32, 32, 32, 32, 77, 111, 100, 117, 108, 101, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 0};
DATA u8 t_display_2[] = {32, 32, 101, 120, 116, 32, 32, 32, 32, 32, 32, 103, 108, 98, 32, 32, 32, 32, 32, 32, 115, 101, 99, 32, 32, 32, 32, 32, 32, 32, 32, 32, 100, 97, 116, 101, 0};
DATA u8 t_display_3[] = {37, 115, 0};
DATA u8 t_display_4[] = {32, 37, 120, 10, 0};
DATA u8 t_display_5[] = {32, 37, 120, 10, 0};
DATA u8 t_display_6[] = {32, 37, 108, 120, 10, 0};
DATA u8 t_display_7[] = {10, 0};
DATA u8 t_display_8[] = {9, 9, 9, 76, 105, 98, 114, 97, 114, 121, 32, 78, 97, 109, 101, 32, 58, 32, 37, 115, 10, 0};
DATA u8 t_display_9[] = {9, 9, 9, 78, 111, 32, 76, 105, 98, 114, 97, 114, 121, 32, 79, 112, 101, 110, 10, 0};
DATA u8 t_display_10[] = {10, 10, 0};
DATA u8 t_display_11[] = {9, 9, 9, 78, 117, 109, 98, 101, 114, 32, 111, 102, 32, 69, 120, 116, 101, 114, 110, 97, 108, 115, 32, 58, 32, 37, 52, 100, 10, 0};
DATA u8 t_display_12[] = {9, 9, 9, 78, 117, 109, 98, 101, 114, 32, 111, 102, 32, 71, 108, 111, 98, 97, 108, 115, 32, 32, 32, 58, 32, 37, 52, 100, 10, 0};
DATA u8 t_display_13[] = {9, 9, 9, 78, 117, 109, 98, 101, 114, 32, 111, 102, 32, 77, 111, 100, 117, 108, 101, 115, 32, 32, 32, 58, 32, 37, 52, 100, 10, 0};
DATA u8 t_display_14[] = {76, 105, 98, 114, 97, 114, 121, 32, 67, 117, 114, 114, 101, 110, 116, 108, 121, 32, 79, 112, 101, 110, 32, 58, 32, 0};
DATA u8 t_display_15[] = {78, 111, 32, 77, 111, 100, 117, 108, 101, 115, 0};
DATA u8 t_display_16[] = {78, 111, 32, 76, 105, 98, 114, 97, 114, 121, 32, 67, 117, 114, 114, 101, 110, 116, 108, 121, 32, 79, 112, 101, 110, 0};
DATA u8 t_display_17[] = {37, 45, 51, 50, 115, 0};
DATA u8 t_display_18[] = {32, 32, 32, 37, 54, 100, 0};
DATA u8 t_display_19[] = {32, 32, 32, 37, 54, 100, 0};
DATA u8 t_display_20[] = {32, 32, 32, 37, 54, 100, 32, 32, 32, 0};

i16 x_opendisp(void)
{
    (x_mainwin = 0);
    (x_cmdwin = 0);
    x_savetty();
    (ptr)x_initscr();
    (x__echoit = 0);
    ({ ptr r3_ = (ptr)x_newwin(18, 80, 3, 0); x_mainwin = r3_; });
    if ((i16)(x_mainwin == 0)) {
        {
            (x_scrfail = 1);
            return 0;
        }
    }
    ({ ptr r4_ = (ptr)x_newwin(2, 80, 22, 0); x_cmdwin = r4_; });
    if ((i16)(x_cmdwin == 0)) {
        {
            (x_scrfail = 1);
            return 0;
        }
    }
    x_clrlist();
    x_heading();
    return 0;
}

i16 x_heading(void)
{
    x_wclear(x_stdscr);
    x_waddstr(x_stdscr, AD(x_banner));
    x_waddstr(x_stdscr, AD(t_display_1));
    x_waddstr(x_stdscr, AD(t_display_2));
    x_wrefresh(x_stdscr);
    return 0;
}

i16 x_closdisp(void)
{
    x_resetty();
    x_endwin();
    return 0;
}

i16 x_showlist(void)
{
    x_drawlist();
    (x_redraw = 0);
    return 0;
}

i16 x_prompt(ptr l_text, i16 l_mode)
{
    if ((i16)(x_quitting == 0)) {
        {
            x_wmove(x_cmdwin, 0, 0);
            x_wrefresh(x_cmdwin);
            x_wclrtobo(x_cmdwin);
            x_wrefresh(x_cmdwin);
            x_waddstr(x_cmdwin, l_text);
            if ((i16)(x_iserror != 0)) {
                {
                    x_wmove(x_cmdwin, 1, 0);
                    x_wrefresh(x_cmdwin);
                    x_waddstr(x_cmdwin, x_errmsg);
                    if ((i16)(x_showarg != 0)) {
                        {
                            x_waddstr(x_cmdwin, AD(x_argname));
                        }
                    }
                    else {
                        {
                            x_waddstr(x_cmdwin, AD(x_cmdline));
                        }
                    }
                    x_wrefresh(x_cmdwin);
                    if ((i16)(x_quitting == 0)) {
                        {
                            x_wmove(x_cmdwin, 0, 16);
                        }
                    }
                    (x_iserror = 0);
                    (x_showarg = 0);
                }
            }
            x_wrefresh(x_cmdwin);
            if ((i16)(l_mode == 1)) {
                {
                    x_readline(AD(x_cmdline));
                }
            }
            else {
                {
                    ({ u8 r5_ = (u8)(x_wgetch(x_cmdwin)); x_g_byte = r5_; });
                }
            }
        }
    }
    else {
        {
            x_wclear(x_cmdwin);
        }
    }
    x_wrefresh(x_cmdwin);
    return 0;
}

i16 x_readline(ptr l_line)
{
    u8 l_c;
    i16 l_len;
    (l_len = 0);
    (l_c = 0);
    ((*(u8 *)A(FAR(l_line, 0))) = 0);
    while ((i16)((u16)((*(u8 *)A(FAR(l_line, 0)))) == 0)) {
        {
            while ((i16)((i16)((u16)(l_c) != 10) && (i16)(l_len < 80))) {
                {
                    ({ u8 r6_ = (u8)((i16)(x_wgetch(x_cmdwin) & 127)); l_c = r6_; });
                    if ((i16)((u16)(l_c) != 10)) {
                        {
                            if ((i16)(l_len == 0)) {
                                {
                                    if ((i16)((i16)((i16)((i16)((u16)(l_c) != 106) && (i16)((u16)(l_c) != 74)) && (i16)((u16)(l_c) != 107)) && (i16)((u16)(l_c) != 75))) {
                                        {
                                            (x__echoit = 1);
                                            x_waddch(x_cmdwin, (i16)((u16)(l_c)));
                                            (x__echoit = 0);
                                            x_wrefresh(x_cmdwin);
                                        }
                                    }
                                    else {
                                        {
                                            if ((i16)(x_incmd != 0)) {
                                                {
                                                    goto L_show;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            else {
                                {
                                    L_show:;
                                    (x__echoit = 1);
                                    x_waddch(x_cmdwin, (i16)((u16)(l_c)));
                                    (x__echoit = 0);
                                    x_wrefresh(x_cmdwin);
                                }
                            }
                        }
                    }
                    if ((i16)((u16)(l_c) == 8)) {
                        {
                            if ((i16)(l_len == 0)) {
                                {
                                    x_curright();
                                }
                            }
                            else {
                                {
                                    x_waddch(x_cmdwin, 32);
                                    x_curleft();
                                    x_wrefresh(x_cmdwin);
                                    ({ i16 *v_ = &l_len; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                }
                            }
                        }
                    }
                    else {
                        {
                            ((*(u8 *)A(FAR(l_line, l_len))) = l_c);
                            ({ i16 *v_ = &l_len; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    if ((i16)((i16)((i16)(x_nmods > 1) && (i16)(l_len == 1)) && (i16)(x_incmd == 0))) {
                        {
                            if ((i16)((i16)((u16)(l_c) == 107) || (i16)((u16)(l_c) == 75))) {
                                {
                                    x_barup();
                                    ({ i16 *v_ = &l_len; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                }
                            }
                            else {
                                {
                                    if ((i16)((i16)((u16)(l_c) == 106) || (i16)((u16)(l_c) == 74))) {
                                        {
                                            x_bardown();
                                            ({ i16 *v_ = &l_len; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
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
    if ((i16)((i16)((u16)(l_c) != 10) && (i16)(l_len == 80))) {
        {
            x_errline();
        }
    }
    (x__echoit = 0);
    ({ i16 *v_ = &l_len; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
    ((*(u8 *)A(FAR(l_line, l_len))) = 0);
    return 0;
}

i16 x_curleft(void)
{
    i16 l_x;
    i16 l_y;
    ((l_y = (*(struct S_anon1 *)A(x_cmdwin)).m__cury), (l_x = (*(struct S_anon1 *)A(x_cmdwin)).m__curx));
    x_wmove(x_cmdwin, l_y, (i16)(l_x - 1));
    x_wrefresh(x_cmdwin);
    return 0;
}

i16 x_curright(void)
{
    i16 l_x;
    i16 l_y;
    ((l_y = (*(struct S_anon1 *)A(x_cmdwin)).m__cury), (l_x = (*(struct S_anon1 *)A(x_cmdwin)).m__curx));
    x_wmove(x_cmdwin, l_y, (i16)(l_x + 1));
    x_wrefresh(x_cmdwin);
    return 0;
}

i16 x_showval(ptr l_text, i16 l_type)
{
    x_wmove(x_cmdwin, 0, 0);
    x_wrefresh(x_cmdwin);
    x_wclear(x_cmdwin);
    x_wrefresh(x_cmdwin);
    x_wprintw(x_cmdwin, AD(t_display_3), (const u16[]){(u16)((u32)(l_text)), (u16)((u32)(l_text) >> 16), 0, 0});
    switch (l_type) {
        {
            case 0:;
            x_wprintw(x_cmdwin, AD(t_display_4), (const u16[]){(u16)((u32)((u16)(x_dbgval.m_c))), 0, 0});
            break;
            case 1:;
            x_wprintw(x_cmdwin, AD(t_display_5), (const u16[]){(u16)((u32)(x_dbgval.m_i)), 0, 0});
            break;
            case 2:;
            x_wprintw(x_cmdwin, AD(t_display_6), (const u16[]){(u16)((u32)(x_dbgval.m_l)), (u16)((u32)(x_dbgval.m_l) >> 16), 0, 0});
            break;
            default:;
            x_waddstr(x_cmdwin, AD(t_display_7));
            break;
        }
    }
    x_waddch(x_cmdwin, 32);
    x_waddstr(x_cmdwin, AD(x_anykey));
    x_wrefresh(x_cmdwin);
    ({ u8 r7_ = (u8)(x_wgetch(x_cmdwin)); x_g_byte = r7_; });
    return 0;
}

i16 x_showhelp(i16 l_num)
{
    i16 l_i;
    i16 l_y;
    i16 l_x;
    (l_i = 0);
    x_wclear(x_mainwin);
    x_wrefresh(x_mainwin);
    switch (l_num) {
        {
            case 0:;
            (l_y = 2);
            (l_x = 12);
            while ((i16)(x_strlen((*(ptr *)A(FAR(AD(x_hlpadd), (i16)((l_i) * 4))))) != 0)) {
                {
                    ((i16)(x_wmove(x_mainwin, l_y, l_x) == 0) ? 0 : x_waddstr(x_mainwin, (*(ptr *)A(FAR(AD(x_hlpadd), (i16)((l_i) * 4))))));
                    ({ i16 *v_ = &l_y; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 1:;
            (l_y = 4);
            (l_x = 12);
            while ((i16)(x_strlen((*(ptr *)A(FAR(AD(x_hlpdel), (i16)((l_i) * 4))))) != 0)) {
                {
                    ((i16)(x_wmove(x_mainwin, l_y, l_x) == 0) ? 0 : x_waddstr(x_mainwin, (*(ptr *)A(FAR(AD(x_hlpdel), (i16)((l_i) * 4))))));
                    ({ i16 *v_ = &l_y; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 2:;
            (l_y = 6);
            (l_x = 12);
            while ((i16)(x_strlen((*(ptr *)A(FAR(AD(x_hlpexit), (i16)((l_i) * 4))))) != 0)) {
                {
                    ((i16)(x_wmove(x_mainwin, l_y, l_x) == 0) ? 0 : x_waddstr(x_mainwin, (*(ptr *)A(FAR(AD(x_hlpexit), (i16)((l_i) * 4))))));
                    ({ i16 *v_ = &l_y; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 3:;
            (l_y = 3);
            (l_x = 12);
            while ((i16)(x_strlen((*(ptr *)A(FAR(AD(x_hlphelp), (i16)((l_i) * 4))))) != 0)) {
                {
                    ((i16)(x_wmove(x_mainwin, l_y, l_x) == 0) ? 0 : x_waddstr(x_mainwin, (*(ptr *)A(FAR(AD(x_hlphelp), (i16)((l_i) * 4))))));
                    ({ i16 *v_ = &l_y; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 4:;
            (l_y = 4);
            (l_x = 12);
            while ((i16)(x_strlen((*(ptr *)A(FAR(AD(x_hlpnew), (i16)((l_i) * 4))))) != 0)) {
                {
                    ((i16)(x_wmove(x_mainwin, l_y, l_x) == 0) ? 0 : x_waddstr(x_mainwin, (*(ptr *)A(FAR(AD(x_hlpnew), (i16)((l_i) * 4))))));
                    ({ i16 *v_ = &l_y; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 5:;
            (l_y = 5);
            (l_x = 12);
            while ((i16)(x_strlen((*(ptr *)A(FAR(AD(x_hlpquit), (i16)((l_i) * 4))))) != 0)) {
                {
                    ((i16)(x_wmove(x_mainwin, l_y, l_x) == 0) ? 0 : x_waddstr(x_mainwin, (*(ptr *)A(FAR(AD(x_hlpquit), (i16)((l_i) * 4))))));
                    ({ i16 *v_ = &l_y; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 6:;
            (l_y = 2);
            (l_x = 12);
            while ((i16)(x_strlen((*(ptr *)A(FAR(AD(x_hlprep), (i16)((l_i) * 4))))) != 0)) {
                {
                    ((i16)(x_wmove(x_mainwin, l_y, l_x) == 0) ? 0 : x_waddstr(x_mainwin, (*(ptr *)A(FAR(AD(x_hlprep), (i16)((l_i) * 4))))));
                    ({ i16 *v_ = &l_y; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 7:;
            (l_y = 5);
            (l_x = 12);
            while ((i16)(x_strlen((*(ptr *)A(FAR(AD(x_hlpstat), (i16)((l_i) * 4))))) != 0)) {
                {
                    ((i16)(x_wmove(x_mainwin, l_y, l_x) == 0) ? 0 : x_waddstr(x_mainwin, (*(ptr *)A(FAR(AD(x_hlpstat), (i16)((l_i) * 4))))));
                    ({ i16 *v_ = &l_y; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 8:;
            (l_y = 6);
            (l_x = 12);
            while ((i16)(x_strlen((*(ptr *)A(FAR(AD(x_hlptop), (i16)((l_i) * 4))))) != 0)) {
                {
                    ((i16)(x_wmove(x_mainwin, l_y, l_x) == 0) ? 0 : x_waddstr(x_mainwin, (*(ptr *)A(FAR(AD(x_hlptop), (i16)((l_i) * 4))))));
                    ({ i16 *v_ = &l_y; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            default:;
            (l_y = 6);
            (l_x = 12);
            while ((i16)(x_strlen((*(ptr *)A(FAR(AD(x_hlpbot), (i16)((l_i) * 4))))) != 0)) {
                {
                    ((i16)(x_wmove(x_mainwin, l_y, l_x) == 0) ? 0 : x_waddstr(x_mainwin, (*(ptr *)A(FAR(AD(x_hlpbot), (i16)((l_i) * 4))))));
                    ({ i16 *v_ = &l_y; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
        }
    }
    x_box(x_mainwin, 42, 42);
    x_wrefresh(x_mainwin);
    x_prompt(AD(x_anykey), 2);
    (x_redraw = 1);
    return 0;
}

i16 x_showstat(void)
{
    x_wclear(x_mainwin);
    x_wrefresh(x_mainwin);
    x_wmove(x_mainwin, 5, 1);
    if (x_libopen) {
        {
            x_wprintw(x_mainwin, AD(t_display_8), (const u16[]){(u16)((u32)(AD(x_libname))), (u16)((u32)(AD(x_libname)) >> 16), 0, 0});
        }
    }
    else {
        {
            x_wprintw(x_mainwin, AD(t_display_9), (const u16[]){0, 0});
        }
    }
    x_wprintw(x_mainwin, AD(t_display_10), (const u16[]){0, 0});
    x_wprintw(x_mainwin, AD(t_display_11), (const u16[]){(u16)((u32)(x_nexterns)), 0, 0});
    x_wprintw(x_mainwin, AD(t_display_12), (const u16[]){(u16)((u32)(x_nglobals)), 0, 0});
    x_wprintw(x_mainwin, AD(t_display_13), (const u16[]){(u16)((u32)(x_nmods)), 0, 0});
    x_box(x_mainwin, 42, 42);
    x_wrefresh(x_mainwin);
    x_prompt(AD(x_anykey), 2);
    x_wrefresh(x_mainwin);
    (x_redraw = 1);
    return 0;
}

i16 x_clrlist(void)
{
    (x_topmod = 0);
    (x_botmod = 0);
    (x_curmod = 0);
    return 0;
}

i16 x_drawlist(void)
{
    i16 l_num;
    i16 l_count;
    ptr l_mod;
    (l_num = 0);
    if (x_redraw) {
        {
            x_wclear(x_mainwin);
            x_wrefresh(x_mainwin);
        }
    }
    if ((i16)(x_topmod == 0)) {
        {
            if ((i16)(x_libopen != 0)) {
                {
                    x_wmove(x_mainwin, 8, 22);
                    x_wrefresh(x_mainwin);
                    x_waddstr(x_mainwin, AD(t_display_14));
                    x_waddstr(x_mainwin, AD(x_libname));
                    x_wmove(x_mainwin, 9, 22);
                    x_wrefresh(x_mainwin);
                    x_waddstr(x_mainwin, AD(t_display_15));
                }
            }
            else {
                {
                    x_wmove(x_mainwin, 8, 27);
                    x_wrefresh(x_mainwin);
                    x_waddstr(x_mainwin, AD(t_display_16));
                }
            }
            x_wrefresh(x_mainwin);
        }
    }
    else {
        {
            (l_count = 0);
            x_wmove(x_mainwin, 1, 4);
            x_wrefresh(x_mainwin);
            ((x_listrow = (*(struct S_anon1 *)A(x_mainwin)).m__cury), (x_listcol = (*(struct S_anon1 *)A(x_mainwin)).m__curx));
            (l_mod = x_topmod);
            do {
                {
                    x_wmove(x_mainwin, x_listrow, x_listcol);
                    x_wrefresh(x_mainwin);
                    if ((i16)(l_count != 0)) {
                        {
                            (l_mod = (*(struct S_module *)A(l_mod)).m_next);
                        }
                    }
                    if ((i16)(l_mod == x_curmod)) {
                        {
                            ((*(struct S_anon1 *)A(x_mainwin)).m__attrs = x__standou);
                        }
                    }
                    x_wprintw(x_mainwin, AD(t_display_17), (const u16[]){(u16)((u32)(AD((*(struct S_module *)A(l_mod)).m_name))), (u16)((u32)(AD((*(struct S_module *)A(l_mod)).m_name)) >> 16), 0, 0});
                    (l_num = (*(struct S_module *)A(l_mod)).m_num);
                    x_wprintw(x_mainwin, AD(t_display_18), (const u16[]){(u16)((u32)((*(i16 *)A(FAR(AD(x_extcount), (i16)((l_num) * 2)))))), 0, 0});
                    x_wprintw(x_mainwin, AD(t_display_19), (const u16[]){(u16)((u32)((*(i16 *)A(FAR(AD(x_globcnt), (i16)((l_num) * 2)))))), 0, 0});
                    x_wprintw(x_mainwin, AD(t_display_20), (const u16[]){(u16)((u32)((*(i16 *)A(FAR(AD(x_sectcnt), (i16)((l_num) * 2)))))), 0, 0});
                    for ((l_num = 0); (i16)(l_num <= 7); ({ i16 *v_ = &l_num; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            if ((i16)(l_num == 2)) {
                                {
                                    x_waddch(x_mainwin, 47);
                                    x_waddch(x_mainwin, (i16)((u16)((*(u8 *)A(FAR(AD((*(struct S_module *)A(l_mod)).m_date), l_num))))));
                                }
                            }
                            else {
                                {
                                    if ((i16)(l_num == 3)) {
                                        {
                                            x_waddch(x_mainwin, (i16)((u16)((*(u8 *)A(FAR(AD((*(struct S_module *)A(l_mod)).m_date), l_num))))));
                                            x_waddch(x_mainwin, 47);
                                        }
                                    }
                                    else {
                                        {
                                            x_waddch(x_mainwin, (i16)((u16)((*(u8 *)A(FAR(AD((*(struct S_module *)A(l_mod)).m_date), l_num))))));
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if ((i16)(l_mod == x_curmod)) {
                        {
                            ((*(struct S_anon1 *)A(x_mainwin)).m__attrs = x__normal);
                        }
                    }
                    ({ i16 *v_ = &l_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    if ((i16)((i16)(l_count != 16) && (i16)(l_mod == x_botmod))) {
                        {
                            if ((i16)((*(struct S_module *)A(l_mod)).m_next != 0)) {
                                {
                                    (x_botmod = (*(struct S_module *)A(l_mod)).m_next);
                                }
                            }
                        }
                    }
                    ({ i16 *v_ = &x_listrow; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            } while ((i16)((i16)(x_botmod != l_mod) && (i16)(l_count < 16)));
            if ((i16)(x_botmod != l_mod)) {
                {
                    (x_botmod = l_mod);
                }
            }
        }
    }
    if ((i16)(l_count < 16)) {
        {
            x_wclrtobo(x_mainwin);
        }
    }
    x_box(x_mainwin, 42, 42);
    x_wrefresh(x_mainwin);
    return 0;
}

i16 x_barup(void)
{
    i16 l_moved;
    (l_moved = 0);
    if ((i16)(x_curmod == x_topmod)) {
        {
            if ((i16)(x_topmod != x_firstmod)) {
                {
                    (x_curmod = (*(struct S_module *)A(x_curmod)).m_prev);
                    (x_topmod = x_curmod);
                    (l_moved = 1);
                }
            }
        }
    }
    else {
        {
            (x_curmod = (*(struct S_module *)A(x_curmod)).m_prev);
        }
    }
    if ((i16)((i16)(x_nmods > 16) && (i16)(l_moved != 0))) {
        {
            (x_botmod = (*(struct S_module *)A(x_botmod)).m_prev);
        }
    }
    x_drawlist();
    return 0;
}

i16 x_bardown(void)
{
    i16 l_moved;
    (l_moved = 0);
    if ((i16)(x_curmod == x_botmod)) {
        {
            if ((i16)((*(struct S_module *)A(x_botmod)).m_next != 0)) {
                {
                    (x_curmod = (*(struct S_module *)A(x_curmod)).m_next);
                    (x_botmod = x_curmod);
                    (l_moved = 1);
                }
            }
        }
    }
    else {
        {
            (x_curmod = (*(struct S_module *)A(x_curmod)).m_next);
        }
    }
    if ((i16)((i16)(x_nmods > 16) && (i16)(l_moved != 0))) {
        {
            (x_topmod = (*(struct S_module *)A(x_topmod)).m_next);
        }
    }
    x_drawlist();
    return 0;
}

i16 x_unshow(ptr l_mod)
{
    if ((i16)(l_mod == x_topmod)) {
        {
            if ((i16)((*(struct S_module *)A(x_topmod)).m_next == 0)) {
                {
                    (x_topmod = (*(struct S_module *)A(x_topmod)).m_prev);
                }
            }
            else {
                {
                    (x_topmod = (*(struct S_module *)A(x_topmod)).m_next);
                }
            }
        }
    }
    if ((i16)(l_mod == x_curmod)) {
        {
            if ((i16)((*(struct S_module *)A(x_curmod)).m_next == 0)) {
                {
                    (x_curmod = (*(struct S_module *)A(x_curmod)).m_prev);
                }
            }
            else {
                {
                    (x_curmod = (*(struct S_module *)A(x_curmod)).m_next);
                }
            }
        }
    }
    if ((i16)(l_mod == x_botmod)) {
        {
            if ((i16)((*(struct S_module *)A(x_botmod)).m_next == 0)) {
                {
                    (x_botmod = (*(struct S_module *)A(x_botmod)).m_prev);
                }
            }
            else {
                {
                    (x_botmod = (*(struct S_module *)A(x_botmod)).m_next);
                }
            }
        }
    }
    return 0;
}

i16 x_showmod(ptr l_new)
{
    i16 l_i;
    i16 l_shown;
    i16 l_pos;
    ptr l_mod;
    (l_pos = (-1000));
    (l_shown = 0);
    (l_mod = x_firstmod);
    while ((i16)(l_new != l_mod)) {
        {
            if ((i16)(l_mod == x_topmod)) {
                {
                    (l_shown = 1);
                    (l_pos = 0);
                }
            }
            else {
                {
                    if ((i16)(l_mod == x_botmod)) {
                        {
                            (l_shown = 0);
                        }
                    }
                }
            }
            ({ i16 *v_ = &l_pos; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (l_mod = (*(struct S_module *)A(l_mod)).m_next);
        }
    }
    if ((i16)(l_shown == 0)) {
        {
            if ((i16)(x_nmods > 16)) {
                {
                    if ((i16)(l_pos > 0)) {
                        {
                            ({ i16 r9_ = 16; i16 *l8_ = &l_pos; *l8_ = (i16)(*l8_ - r9_); });
                            for ((l_i = 0); (i16)(l_i <= l_pos); ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_topmod = (*(struct S_module *)A(x_topmod)).m_next);
                                }
                            }
                        }
                    }
                    else {
                        {
                            (x_topmod = l_new);
                        }
                    }
                }
            }
            else {
                {
                    if ((i16)(l_pos <= 0)) {
                        {
                            (x_topmod = l_new);
                        }
                    }
                }
            }
            (x_botmod = l_new);
        }
    }
    (x_curmod = l_new);
    return 0;
}

i16 x_ask(ptr l_text, i16 l_mode)
{
    if ((i16)(x_quitting == 0)) {
        {
            if ((i16)((i16)(l_mode == 1) || (i16)(l_mode == 2))) {
                {
                    x_wmove(x_cmdwin, 0, 0);
                    x_wrefresh(x_cmdwin);
                    if ((i16)(l_mode == 1)) {
                        {
                            x_wclrtobo(x_cmdwin);
                        }
                    }
                    else {
                        {
                            x_wclrtoeo(x_cmdwin);
                        }
                    }
                    x_wrefresh(x_cmdwin);
                    x_waddstr(x_cmdwin, l_text);
                    x_wrefresh(x_cmdwin);
                    if ((i16)(l_mode == 1)) {
                        {
                            x_readline(x_cmdptr);
                        }
                    }
                    else {
                        {
                            ({ u8 r10_ = (u8)(x_wgetch(x_cmdwin)); x_g_byte = r10_; });
                        }
                    }
                }
            }
            else {
                {
                    x_wmove(x_cmdwin, 1, 0);
                    x_wclrtoeo(x_cmdwin);
                    x_wrefresh(x_cmdwin);
                    x_waddstr(x_cmdwin, l_text);
                    x_waddstr(x_cmdwin, x_badname);
                    x_wrefresh(x_cmdwin);
                }
            }
        }
    }
    return 0;
}

i16 x_showerr(void)
{
    if ((i16)(x_iserror != 0)) {
        {
            ((i16)(x_wmove(x_cmdwin, 1, 0) == 0) ? 0 : x_waddstr(x_cmdwin, x_errmsg));
            x_wclrtoeo(x_cmdwin);
            if ((i16)(x_showarg != 0)) {
                {
                    x_waddstr(x_cmdwin, AD(x_argname));
                }
            }
            x_wrefresh(x_cmdwin);
            (x_iserror = 0);
            (x_showarg = 0);
        }
    }
    return 1;
    return 0;
}

i16 x_setdate(i32 l_now)
{
    i16 l_num;
    ptr l_date;
    ({ ptr r11_ = (ptr)x_localtim(AD(l_now)); l_date = r11_; });
    (l_num = (i16)((*(struct S_tm *)A(l_date)).m_tm_mon + 1));
    ({ i16 r12_ = x_tobcd(l_num); l_num = r12_; });
    ((*(u8 *)A(FAR(AD(x_datestr), 0))) = (u8)((i16)(SHR_i16((i16)(l_num & 240), (u16)(4)) + 48)));
    ((*(u8 *)A(FAR(AD(x_datestr), 1))) = (u8)((i16)((i16)(l_num & 15) + 48)));
    (l_num = (*(struct S_tm *)A(l_date)).m_tm_mday);
    ({ i16 r13_ = x_tobcd(l_num); l_num = r13_; });
    ((*(u8 *)A(FAR(AD(x_datestr), 2))) = (u8)((i16)(SHR_i16((i16)(l_num & 240), (u16)(4)) + 48)));
    ((*(u8 *)A(FAR(AD(x_datestr), 3))) = (u8)((i16)((i16)(l_num & 15) + 48)));
    (l_num = (*(struct S_tm *)A(l_date)).m_tm_year);
    ({ i16 r14_ = x_tobcd(l_num); l_num = r14_; });
    ((*(u8 *)A(FAR(AD(x_datestr), 4))) = 49);
    ((*(u8 *)A(FAR(AD(x_datestr), 5))) = 57);
    ((*(u8 *)A(FAR(AD(x_datestr), 6))) = (u8)((i16)(SHR_i16((i16)(l_num & 240), (u16)(4)) + 48)));
    ((*(u8 *)A(FAR(AD(x_datestr), 7))) = (u8)((i16)((i16)(l_num & 15) + 48)));
    ((*(u8 *)A(FAR(AD(x_datestr), 8))) = 0);
    return 0;
}

i16 x_tobcd(i16 l_num)
{
    i16 l_left;
    i16 l_bcd;
    (l_left = l_num);
    (l_bcd = 0);
    while ((i16)(l_left != 0)) {
        {
            ({ i16 *v_ = &l_bcd; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            if ((i16)((i16)(l_bcd & 15) == 10)) {
                {
                    (l_bcd = (i16)((i16)(l_bcd - 10) + 16));
                    if ((i16)((i16)(l_bcd & 240) == 160)) {
                        {
                            (l_bcd = (i16)((i16)(l_bcd - 160) + 256));
                            if ((i16)((i16)(l_bcd & 3840) == 2560)) {
                                {
                                    (l_bcd = (i16)((i16)(l_bcd - 2560) + 4096));
                                }
                            }
                        }
                    }
                }
            }
            ({ i16 *v_ = &l_left; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    return l_bcd;
    return 0;
}

i16 x_newfile(ptr l_name, i16 l_mode)
{
    i16 l_fd;
    (l_mode = 0);
    ({ i16 r15_ = x_creat(l_name, (i16)(l_mode | (-32768))); l_fd = r15_; });
    return l_fd;
    return 0;
}

i16 x_openfile(ptr l_name, i16 l_mode)
{
    i16 l_fd;
    ({ i16 r16_ = x_open(l_name, (i16)(l_mode | (-32768))); l_fd = r16_; });
    return l_fd;
    return 0;
}

i16 x_swaplibs(void)
{
    i16 l_res;
    if ((i16)(x_isnew == 0)) {
        {
            ({ i16 r17_ = x_remove(AD(x_libname)); l_res = r17_; });
            if ((i16)(l_res < 0)) {
                {
                    x_errdel();
                }
            }
        }
    }
    ({ i16 r18_ = x_rename(AD(x_tmpname), AD(x_libname)); l_res = r18_; });
    if ((i16)(l_res < 0)) {
        {
            x_errnew();
        }
    }
    return 0;
}

i16 x_setext(ptr l_name, u8 l_a, u8 l_b, u8 l_c)
{
    i16 l_res;
    i16 l_i;
    (l_res = 0);
    (l_i = 0);
    while ((i16)((i16)((u16)((*(u8 *)A(FAR(l_name, l_i)))) != 10) && (i16)((u16)((*(u8 *)A(FAR(l_name, l_i)))) != 0))) {
        {
            ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    while ((i16)((i16)((i16)((u16)((*(u8 *)A(FAR(l_name, l_i)))) != 46) && (i16)((u16)((*(u8 *)A(FAR(l_name, l_i)))) != 47)) && (i16)(l_i != 0))) {
        {
            ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    if ((i16)((u16)((*(u8 *)A(FAR(l_name, l_i)))) != 46)) {
        {
            while ((i16)((i16)((u16)((*(u8 *)A(FAR(l_name, l_i)))) != 10) && (i16)((u16)((*(u8 *)A(FAR(l_name, l_i)))) != 0))) {
                {
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            ((*(u8 *)A(FAR(l_name, l_i))) = 46);
            ((*(u8 *)A(FAR(l_name, (i16)(l_i + 1)))) = l_a);
            ((*(u8 *)A(FAR(l_name, (i16)(l_i + 2)))) = l_b);
            ((*(u8 *)A(FAR(l_name, (i16)(l_i + 3)))) = l_c);
            ((*(u8 *)A(FAR(l_name, (i16)(l_i + 4)))) = 0);
        }
    }
    else {
        {
            while ((i16)((i16)((u16)((*(u8 *)A(FAR(l_name, l_i)))) != 10) && (i16)((u16)((*(u8 *)A(FAR(l_name, l_i)))) != 0))) {
                {
                    ({ i16 *v_ = &l_i; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            ((*(u8 *)A(FAR(l_name, l_i))) = 0);
        }
    }
    return l_res;
    return 0;
}

ptr x_getmem(i16 l_size)
{
    ptr l_ptr;
    u16 l_len;
    (x_nomem = 0);
    (l_len = (u16)(l_size));
    (l_len = (u16)((u16)(l_len | 3) + 1));
    if ((i16)(x_memleft >= (u16)(l_len + 4))) {
        {
            (l_ptr = x_memptr);
            (x_memptr = FAR(FAR(x_memptr, l_len), 4));
            ({ u16 r20_ = (u16)(l_len + 4); u16 *l19_ = &x_memleft; *l19_ = (u16)(*l19_ - r20_); });
        }
    }
    else {
        {
            ({ ptr r21_ = (ptr)x_malloc(65408); x_memptr = r21_; });
            (l_ptr = x_memptr);
            if ((i16)(l_ptr == 0)) {
                {
                    (x_nomem = 1);
                }
            }
            (x_memptr = FAR(FAR(x_memptr, l_len), 4));
            (x_memleft = (u16)(65408 - (u16)(l_len + 4)));
        }
    }
    return l_ptr;
    return 0;
}

void setup_display(void)
{
}
