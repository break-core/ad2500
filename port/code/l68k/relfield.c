// Made by port/translate.py from src/l68k/relfield.c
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
DATA i8 t_relfield_1[] = {37, 100, 10, 0};
extern i8 x_fmtdec[4];
static const i8 first_fmtdec[4] = {37, 100, 10, 0};

i16 x_rel06(void)
{
    ({ u16 r1_ = (u16)((i16)x_readbyte()); x_itemp = r1_; });
    ({ i16 r3_ = 255; u16 *l2_ = &x_itemp; *l2_ = (u16)(*l2_ & 255); });
    ({ u16 r4_ = (u16)((i16)x_readbyte()); x_itemp2 = r4_; });
    ({ i16 r6_ = 255; u16 *l5_ = &x_itemp2; *l5_ = (u16)(*l5_ & 255); });
    (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r7_ = (i8)((i16)x_readbyte()); (*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = r7_; });
        }
    }
    (x_carry = (u16)(x_codeoff));
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r9_ = 255; u16 *l8_ = &x_itemp; *l8_ = (u16)(*l8_ & 255); });
            ({ u16 r11_ = x_carry; u16 *l10_ = &x_itemp; *l10_ = (u16)(*l10_ + r11_); });
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
    ({ i8 r12_ = (i8)((i16)x_readbyte()); (*(i8 *)A(NEAR(AD(x_adjust), 0))) = r12_; });
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_adjust), 0)))) & 128) == 0)) {
        {
            ({ i8 r14_ = ({ i8 r13_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = 0); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r13_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r14_; });
        }
    }
    else {
        {
            ({ i8 r16_ = ({ i8 r15_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = (-1)); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r15_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r16_; });
        }
    }
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r18_ = 255; u16 *l17_ = &x_itemp; *l17_ = (u16)(*l17_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_adjust), x_g_index3)))));
            ({ i16 r20_ = 255; u16 *l19_ = &x_itemp2; *l19_ = (u16)(*l19_ & 255); });
            ({ u16 r22_ = (u16)(x_itemp2 + x_carry); u16 *l21_ = &x_itemp; *l21_ = (u16)(*l21_ + r22_); });
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r24_ = 255; u16 *l23_ = &x_itemp; *l23_ = (u16)(*l23_ & 255); });
            if ((i16)(x_g_index3 == 1)) {
                {
                    if ((i16)((u16)(x_itemp & 128) == 0)) {
                        {
                            ({ i8 r25_ = ((*(i8 *)A(NEAR(AD(x_field), 2))) = 0); (*(i8 *)A(NEAR(AD(x_field), 3))) = r25_; });
                        }
                    }
                    else {
                        {
                            ({ i8 r26_ = ((*(i8 *)A(NEAR(AD(x_field), 2))) = (-1)); (*(i8 *)A(NEAR(AD(x_field), 3))) = r26_; });
                        }
                    }
                }
            }
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r28_ = 255; u16 *l27_ = &x_itemp2; *l27_ = (u16)(*l27_ & 255); });
            ({ u16 r30_ = (u16)(x_itemp2 + x_carry); u16 *l29_ = &x_itemp; *l29_ = (u16)(*l29_ + r30_); });
            ((*(i8 *)A(NEAR(AD(x_field), x_g_index3))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    for ((x_g_index3 = 2); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r32_ = 255; u16 *l31_ = &x_itemp; *l31_ = (u16)(*l31_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_field), x_g_index3)))));
            ({ i16 r34_ = 255; u16 *l33_ = &x_itemp2; *l33_ = (u16)(*l33_ & 255); });
            ({ u16 r36_ = (u16)(x_itemp2 + x_carry); u16 *l35_ = &x_itemp; *l35_ = (u16)(*l35_ + r36_); });
            ((*(i8 *)A(NEAR(AD(x_field), x_g_index3))) = (i8)(x_itemp));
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
    ({ i16 r38_ = 2; i16 *l37_ = &x_codeoff; *l37_ = (i16)(*l37_ - r38_); });
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r40_ = 255; u16 *l39_ = &x_itemp; *l39_ = (u16)(*l39_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_field), x_g_index3)))));
            ({ i16 r42_ = 255; u16 *l41_ = &x_itemp2; *l41_ = (u16)(*l41_ & 255); });
            ({ u16 r44_ = (u16)(x_itemp2 + x_carry); u16 *l43_ = &x_itemp; *l43_ = (u16)(*l43_ + r44_); });
            ((*(i8 *)A(NEAR(AD(x_field), x_g_index3))) = (i8)(x_itemp));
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
    (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r46_ = 255; u16 *l45_ = &x_itemp; *l45_ = (u16)(*l45_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r48_ = 255; u16 *l47_ = &x_itemp2; *l47_ = (u16)(*l47_ & 255); });
            ({ u16 r50_ = (u16)(x_itemp2 + x_carry); u16 *l49_ = &x_itemp; *l49_ = (u16)(*l49_ + r50_); });
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
    (x_borrow = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_field), x_g_index3)))));
            ({ i16 r52_ = 255; u16 *l51_ = &x_itemp; *l51_ = (u16)(*l51_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r54_ = 255; u16 *l53_ = &x_itemp2; *l53_ = (u16)(*l53_ & 255); });
            (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
            ((*(i8 *)A(NEAR(AD(x_field), x_g_index3))) = (i8)(x_itemp));
            if ((i16)(x_itemp > 255)) {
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
    ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (*(i8 *)A(NEAR(AD(x_field), 0))));
    ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (*(i8 *)A(NEAR(AD(x_field), 0))));
    ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (*(i8 *)A(NEAR(AD(x_field), 1))));
    ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (*(i8 *)A(NEAR(AD(x_field), 1))));
    if ((i16)(x_cputype == 3)) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_field), 1)))) & 128) == 0)) {
                {
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_field), 2)))) | (i16)((*(i8 *)A(NEAR(AD(x_field), 3))))) == 0)) {
                        {
                            goto L_done;
                        }
                    }
                }
            }
            else {
                {
                    if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_field), 2)))) & (i16)((*(i8 *)A(NEAR(AD(x_field), 3))))) & 255) == 255)) {
                        {
                            goto L_done;
                        }
                    }
                }
            }
            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgfar), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgfar), x_g_index3))));
                }
            }
            x_putfname(x_filenum);
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_linfar), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_linfar), x_g_index3))));
                }
            }
            x_sprintf(x_lineptr, AD(x_fmtdec), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
            x_lstline(x_linebuf);
            (x_lineptr = x_linebuf);
            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    L_done:;
    ;
    return 0;
}

i16 x_rpcrel(void)
{
    ({ u16 r55_ = (u16)((i16)x_readbyte()); x_itemp = r55_; });
    ({ i16 r57_ = 255; u16 *l56_ = &x_itemp; *l56_ = (u16)(*l56_ & 255); });
    ({ u16 r58_ = (u16)((i16)x_readbyte()); x_itemp2 = r58_; });
    ({ i16 r60_ = 255; u16 *l59_ = &x_itemp2; *l59_ = (u16)(*l59_ & 255); });
    (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r61_ = (i8)((i16)x_readbyte()); (*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = r61_; });
        }
    }
    (x_carry = (u16)(x_codeoff));
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r63_ = 255; u16 *l62_ = &x_itemp; *l62_ = (u16)(*l62_ & 255); });
            ({ u16 r65_ = x_carry; u16 *l64_ = &x_itemp; *l64_ = (u16)(*l64_ + r65_); });
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
    ({ i8 r66_ = (i8)((i16)x_readbyte()); (*(i8 *)A(NEAR(AD(x_adjust), 0))) = r66_; });
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_adjust), 0)))) & 128) == 0)) {
        {
            ({ i8 r68_ = ({ i8 r67_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = 0); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r67_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r68_; });
        }
    }
    else {
        {
            ({ i8 r70_ = ({ i8 r69_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = (-1)); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r69_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r70_; });
        }
    }
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r72_ = 255; u16 *l71_ = &x_itemp; *l71_ = (u16)(*l71_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_adjust), x_g_index3)))));
            ({ i16 r74_ = 255; u16 *l73_ = &x_itemp2; *l73_ = (u16)(*l73_ & 255); });
            ({ u16 r76_ = (u16)(x_itemp2 + x_carry); u16 *l75_ = &x_itemp; *l75_ = (u16)(*l75_ + r76_); });
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
    ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r78_ = 255; u16 *l77_ = &x_itemp; *l77_ = (u16)(*l77_ & 255); });
            if ((i16)(x_g_index3 == 1)) {
                {
                    if ((i16)((u16)(x_itemp & 128) == 0)) {
                        {
                            ({ i8 r79_ = ((*(i8 *)A(NEAR(AD(x_field), 2))) = 0); (*(i8 *)A(NEAR(AD(x_field), 3))) = r79_; });
                        }
                    }
                    else {
                        {
                            ({ i8 r80_ = ((*(i8 *)A(NEAR(AD(x_field), 2))) = (-1)); (*(i8 *)A(NEAR(AD(x_field), 3))) = r80_; });
                        }
                    }
                }
            }
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r82_ = 255; u16 *l81_ = &x_itemp2; *l81_ = (u16)(*l81_ & 255); });
            ({ u16 r84_ = (u16)(x_itemp2 + x_carry); u16 *l83_ = &x_itemp; *l83_ = (u16)(*l83_ + r84_); });
            ((*(i8 *)A(NEAR(AD(x_field), x_g_index3))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    for ((x_g_index3 = 2); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r86_ = 255; u16 *l85_ = &x_itemp; *l85_ = (u16)(*l85_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_field), x_g_index3)))));
            ({ i16 r88_ = 255; u16 *l87_ = &x_itemp2; *l87_ = (u16)(*l87_ & 255); });
            ({ u16 r90_ = (u16)(x_itemp2 + x_carry); u16 *l89_ = &x_itemp; *l89_ = (u16)(*l89_ + r90_); });
            ((*(i8 *)A(NEAR(AD(x_field), x_g_index3))) = (i8)(x_itemp));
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
    ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r92_ = 255; u16 *l91_ = &x_itemp; *l91_ = (u16)(*l91_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_field), x_g_index3)))));
            ({ i16 r94_ = 255; u16 *l93_ = &x_itemp2; *l93_ = (u16)(*l93_ & 255); });
            ({ u16 r96_ = (u16)(x_itemp2 + x_carry); u16 *l95_ = &x_itemp; *l95_ = (u16)(*l95_ + r96_); });
            ((*(i8 *)A(NEAR(AD(x_field), x_g_index3))) = (i8)(x_itemp));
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
    (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r98_ = 255; u16 *l97_ = &x_itemp; *l97_ = (u16)(*l97_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r100_ = 255; u16 *l99_ = &x_itemp2; *l99_ = (u16)(*l99_ & 255); });
            ({ u16 r102_ = (u16)(x_itemp2 + x_carry); u16 *l101_ = &x_itemp; *l101_ = (u16)(*l101_ + r102_); });
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
    (x_borrow = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_field), x_g_index3)))));
            ({ i16 r104_ = 255; u16 *l103_ = &x_itemp; *l103_ = (u16)(*l103_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r106_ = 255; u16 *l105_ = &x_itemp2; *l105_ = (u16)(*l105_ & 255); });
            (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
            ((*(i8 *)A(NEAR(AD(x_field), x_g_index3))) = (i8)(x_itemp));
            if ((i16)(x_itemp > 255)) {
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
    ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (*(i8 *)A(NEAR(AD(x_field), 1))));
    ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (*(i8 *)A(NEAR(AD(x_field), 1))));
    ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (*(i8 *)A(NEAR(AD(x_field), 0))));
    ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (*(i8 *)A(NEAR(AD(x_field), 0))));
    if ((i16)(x_cputype == 3)) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_field), 1)))) & 128) == 0)) {
                {
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_field), 2)))) | (i16)((*(i8 *)A(NEAR(AD(x_field), 3))))) == 0)) {
                        {
                            goto L_done;
                        }
                    }
                }
            }
            else {
                {
                    if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_field), 2)))) & (i16)((*(i8 *)A(NEAR(AD(x_field), 3))))) & 255) == 255)) {
                        {
                            goto L_done;
                        }
                    }
                }
            }
            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgfar), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgfar), x_g_index3))));
                }
            }
            x_putfname(x_filenum);
            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_linfar), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_linfar), x_g_index3))));
                }
            }
            x_sprintf(x_lineptr, AD(x_fmtdec), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
            x_lstline(x_linebuf);
            (x_lineptr = x_linebuf);
            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    L_done:;
    ;
    return 0;
}

i16 x_rel07(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r108_ = 255; u16 *l107_ = &x_itemp; *l107_ = (u16)(*l107_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r110_ = 255; u16 *l109_ = &x_itemp2; *l109_ = (u16)(*l109_ & 255); });
            ({ u16 r112_ = (u16)(x_itemp2 + x_carry); u16 *l111_ = &x_itemp; *l111_ = (u16)(*l111_ + r112_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r114_ = 255; u16 *l113_ = &x_itemp; *l113_ = (u16)(*l113_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_index3)))));
            ({ i16 r116_ = 255; u16 *l115_ = &x_itemp2; *l115_ = (u16)(*l115_ & 255); });
            ({ u16 r118_ = (u16)(x_itemp2 + x_carry); u16 *l117_ = &x_itemp; *l117_ = (u16)(*l117_ + r118_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

i16 x_rel23(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r120_ = 255; u16 *l119_ = &x_itemp; *l119_ = (u16)(*l119_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r122_ = 255; u16 *l121_ = &x_itemp2; *l121_ = (u16)(*l121_ & 255); });
            ({ u16 r124_ = (u16)(x_itemp2 + x_carry); u16 *l123_ = &x_itemp; *l123_ = (u16)(*l123_ + r124_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r126_ = 255; u16 *l125_ = &x_itemp; *l125_ = (u16)(*l125_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_index3)))));
            ({ i16 r128_ = 255; u16 *l127_ = &x_itemp2; *l127_ = (u16)(*l127_ & 255); });
            ({ u16 r130_ = (u16)(x_itemp2 + x_carry); u16 *l129_ = &x_itemp; *l129_ = (u16)(*l129_ + r130_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

i16 x_rel05(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r132_ = 255; u16 *l131_ = &x_itemp; *l131_ = (u16)(*l131_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_index3)))));
            ({ i16 r134_ = 255; u16 *l133_ = &x_itemp2; *l133_ = (u16)(*l133_ & 255); });
            ({ u16 r136_ = (u16)(x_itemp2 + x_carry); u16 *l135_ = &x_itemp; *l135_ = (u16)(*l135_ + r136_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

i16 x_rel1d(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 3); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r138_ = 255; u16 *l137_ = &x_itemp; *l137_ = (u16)(*l137_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r140_ = 255; u16 *l139_ = &x_itemp2; *l139_ = (u16)(*l139_ & 255); });
            ({ u16 r142_ = (u16)(x_itemp2 + x_carry); u16 *l141_ = &x_itemp; *l141_ = (u16)(*l141_ + r142_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

i16 x_rel09(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r144_ = 255; u16 *l143_ = &x_itemp; *l143_ = (u16)(*l143_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r146_ = 255; u16 *l145_ = &x_itemp2; *l145_ = (u16)(*l145_ & 255); });
            ({ u16 r148_ = (u16)(x_itemp2 + x_carry); u16 *l147_ = &x_itemp; *l147_ = (u16)(*l147_ + r148_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    return 0;
}

i16 x_rlong(void)
{
    (x_carry = 0);
    ({ i16 r150_ = 3; i16 *l149_ = &x_codeoff; *l149_ = (i16)(*l149_ + r150_); });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r152_ = 255; u16 *l151_ = &x_itemp; *l151_ = (u16)(*l151_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r154_ = 255; u16 *l153_ = &x_itemp2; *l153_ = (u16)(*l153_ & 255); });
            ({ u16 r156_ = (u16)(x_itemp2 + x_carry); u16 *l155_ = &x_itemp; *l155_ = (u16)(*l155_ + r156_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    return 0;
}

i16 x_rel0e(void)
{
    (x_carry = 0);
    ({ i16 r158_ = 3; i16 *l157_ = &x_codeoff; *l157_ = (i16)(*l157_ + r158_); });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r160_ = 255; u16 *l159_ = &x_itemp; *l159_ = (u16)(*l159_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r162_ = 255; u16 *l161_ = &x_itemp2; *l161_ = (u16)(*l161_ & 255); });
            ({ u16 r164_ = (u16)(x_itemp2 + x_carry); u16 *l163_ = &x_itemp; *l163_ = (u16)(*l163_ + r164_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    return 0;
}

i16 x_rel0d(void)
{
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r165_ = (i8)((i16)x_readbyte()); (*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = r165_; });
        }
    }
    (x_carry = (u16)(x_codeoff));
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r167_ = 255; u16 *l166_ = &x_itemp; *l166_ = (u16)(*l166_ & 255); });
            ({ u16 r169_ = x_carry; u16 *l168_ = &x_itemp; *l168_ = (u16)(*l168_ + r169_); });
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
    ({ i8 r170_ = (i8)((i16)x_readbyte()); (*(i8 *)A(NEAR(AD(x_adjust), 0))) = r170_; });
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_adjust), 0)))) & 128) == 0)) {
        {
            ({ i8 r172_ = ({ i8 r171_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = 0); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r171_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r172_; });
        }
    }
    else {
        {
            ({ i8 r174_ = ({ i8 r173_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = (-1)); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r173_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r174_; });
        }
    }
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r176_ = 255; u16 *l175_ = &x_itemp; *l175_ = (u16)(*l175_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_adjust), x_g_index3)))));
            ({ i16 r178_ = 255; u16 *l177_ = &x_itemp2; *l177_ = (u16)(*l177_ & 255); });
            ({ u16 r180_ = (u16)(x_itemp2 + x_carry); u16 *l179_ = &x_itemp; *l179_ = (u16)(*l179_ + r180_); });
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
    ({ i16 r182_ = 3; i16 *l181_ = &x_codeoff; *l181_ = (i16)(*l181_ + r182_); });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r184_ = 255; u16 *l183_ = &x_itemp; *l183_ = (u16)(*l183_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r186_ = 255; u16 *l185_ = &x_itemp2; *l185_ = (u16)(*l185_ & 255); });
            ({ u16 r188_ = (u16)(x_itemp2 + x_carry); u16 *l187_ = &x_itemp; *l187_ = (u16)(*l187_ + r188_); });
            ((*(i8 *)A(NEAR(AD(x_field), x_g_index3))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    (x_carry = 0);
    ({ i16 r190_ = 4; i16 *l189_ = &x_codeoff; *l189_ = (i16)(*l189_ + r190_); });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r192_ = 255; u16 *l191_ = &x_itemp; *l191_ = (u16)(*l191_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_field), x_g_index3)))));
            ({ i16 r194_ = 255; u16 *l193_ = &x_itemp2; *l193_ = (u16)(*l193_ & 255); });
            ({ u16 r196_ = (u16)(x_itemp2 + x_carry); u16 *l195_ = &x_itemp; *l195_ = (u16)(*l195_ + r196_); });
            ((*(i8 *)A(NEAR(AD(x_field), x_g_index3))) = (i8)(x_itemp));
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
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
            ({ i16 r198_ = 255; u16 *l197_ = &x_itemp; *l197_ = (u16)(*l197_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r200_ = 255; u16 *l199_ = &x_itemp2; *l199_ = (u16)(*l199_ & 255); });
            ({ u16 r202_ = (u16)(x_itemp2 + x_carry); u16 *l201_ = &x_itemp; *l201_ = (u16)(*l201_ + r202_); });
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
    (x_borrow = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_field), x_g_index3)))));
            ({ i16 r204_ = 255; u16 *l203_ = &x_itemp; *l203_ = (u16)(*l203_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r206_ = 255; u16 *l205_ = &x_itemp2; *l205_ = (u16)(*l205_ & 255); });
            (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
            ((*(i8 *)A(NEAR(AD(x_field), x_g_index3))) = (i8)(x_itemp));
            if ((i16)(x_itemp > 255)) {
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
    ({ i16 r208_ = 4; i16 *l207_ = &x_codeoff; *l207_ = (i16)(*l207_ + r208_); });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (*(i8 *)A(NEAR(AD(x_field), x_g_index3))));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (*(i8 *)A(NEAR(AD(x_field), x_g_index3))));
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    return 0;
}

void setup_relfield(void)
{
    memcpy(&x_fmtdec, &first_fmtdec, sizeof first_fmtdec);
}
