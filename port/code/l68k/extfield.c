// Made by port/translate.py from src/l68k/extfield.c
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

i16 x_ext0a(void)
{
    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
    ({ i16 r2_ = 255; u16 *l1_ = &x_itemp; *l1_ = (u16)(*l1_ & 255); });
    (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
    ({ i16 r4_ = 255; u16 *l3_ = &x_itemp2; *l3_ = (u16)(*l3_ & 255); });
    ({ u16 r6_ = x_itemp2; u16 *l5_ = &x_itemp; *l5_ = (u16)(*l5_ + r6_); });
    ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_itemp));
    ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_itemp));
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
    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
    ({ i16 r8_ = 255; u16 *l7_ = &x_itemp; *l7_ = (u16)(*l7_ & 255); });
    (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 33)))));
    ({ i16 r10_ = 255; u16 *l9_ = &x_itemp2; *l9_ = (u16)(*l9_ & 255); });
    ({ u16 r12_ = (u16)(x_itemp2 + x_carry); u16 *l11_ = &x_itemp; *l11_ = (u16)(*l11_ + r12_); });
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
    (x_itemp2 = 0);
    for ((x_g_count = 2); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp3 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_count)))));
            ({ i16 r14_ = 255; u16 *l13_ = &x_itemp3; *l13_ = (u16)(*l13_ & 255); });
            ({ u16 r16_ = x_carry; u16 *l15_ = &x_itemp3; *l15_ = (u16)(*l15_ + r16_); });
            ({ u16 r18_ = x_itemp3; u16 *l17_ = &x_itemp2; *l17_ = (u16)(*l17_ | r18_); });
            if ((i16)((u16)(x_itemp3 & 256) == 256)) {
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
    if ((i16)((i16)((u16)(x_itemp & 128) == 128) || (i16)(x_itemp2 != 0))) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsglo), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsglo), x_g_index3))));
                        }
                    }
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 58)))));
                    x_putfname((i16)(x_itemp));
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xname), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xname), x_g_index3))));
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_index3)))) != 0) && (i16)(x_g_index3 != 32)); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_index3))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(x_lineptr)) = 0);
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ((*(i8 *)A(NEAR(x_extp, 48))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) | 128)));
                }
            }
        }
    }
    return 0;
}

i16 x_ext0b(void)
{
    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
    ({ i16 r20_ = 255; u16 *l19_ = &x_itemp; *l19_ = (u16)(*l19_ & 255); });
    (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
    ({ i16 r22_ = 255; u16 *l21_ = &x_itemp2; *l21_ = (u16)(*l21_ & 255); });
    ({ u16 r24_ = x_itemp2; u16 *l23_ = &x_itemp; *l23_ = (u16)(*l23_ + r24_); });
    ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_itemp));
    ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_itemp));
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
    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
    ({ i16 r26_ = 255; u16 *l25_ = &x_itemp; *l25_ = (u16)(*l25_ & 255); });
    (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 33)))));
    ({ i16 r28_ = 255; u16 *l27_ = &x_itemp2; *l27_ = (u16)(*l27_ & 255); });
    ({ u16 r30_ = (u16)(x_itemp2 + x_carry); u16 *l29_ = &x_itemp; *l29_ = (u16)(*l29_ + r30_); });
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
    (x_itemp2 = 255);
    for ((x_g_count = 2); (i16)(x_g_count != x_addrlen); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp3 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_count)))));
            ({ i16 r32_ = 255; u16 *l31_ = &x_itemp3; *l31_ = (u16)(*l31_ & 255); });
            ({ u16 r34_ = x_carry; u16 *l33_ = &x_itemp3; *l33_ = (u16)(*l33_ + r34_); });
            ({ u16 r36_ = x_itemp3; u16 *l35_ = &x_itemp2; *l35_ = (u16)(*l35_ & r36_); });
            if ((i16)((u16)(x_itemp3 & 256) == 256)) {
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
    if ((i16)((i16)((u16)(x_itemp & 128) == 0) || (i16)(x_itemp2 != 255))) {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsghi), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsghi), x_g_index3))));
                        }
                    }
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 58)))));
                    x_putfname((i16)(x_itemp));
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xname), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xname), x_g_index3))));
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_index3)))) != 0) && (i16)(x_g_index3 != 32)); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_index3))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(x_lineptr)) = 0);
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ((*(i8 *)A(NEAR(x_extp, 48))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) | 128)));
                }
            }
        }
    }
    return 0;
}

i16 x_ext01(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r38_ = 255; u16 *l37_ = &x_itemp; *l37_ = (u16)(*l37_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r40_ = 255; u16 *l39_ = &x_itemp2; *l39_ = (u16)(*l39_ & 255); });
            ({ u16 r42_ = (u16)(x_itemp2 + x_carry); u16 *l41_ = &x_itemp; *l41_ = (u16)(*l41_ + r42_); });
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

i16 x_ext02(void)
{
    (x_carry = 0);
    ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r44_ = 255; u16 *l43_ = &x_itemp; *l43_ = (u16)(*l43_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r46_ = 255; u16 *l45_ = &x_itemp2; *l45_ = (u16)(*l45_ & 255); });
            ({ u16 r48_ = (u16)(x_itemp2 + x_carry); u16 *l47_ = &x_itemp; *l47_ = (u16)(*l47_ + r48_); });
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

i16 x_ext0f(void)
{
    (x_carry = 0);
    ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r50_ = 255; u16 *l49_ = &x_itemp; *l49_ = (u16)(*l49_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r52_ = 255; u16 *l51_ = &x_itemp2; *l51_ = (u16)(*l51_ & 255); });
            ({ u16 r54_ = (u16)(x_itemp2 + x_carry); u16 *l53_ = &x_itemp; *l53_ = (u16)(*l53_ + r54_); });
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

i16 x_ext04(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r56_ = 255; u16 *l55_ = &x_itemp; *l55_ = (u16)(*l55_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), x_g_index3)))));
            ({ i16 r58_ = 255; u16 *l57_ = &x_itemp2; *l57_ = (u16)(*l57_ & 255); });
            ({ u16 r60_ = (u16)(x_itemp2 + x_carry); u16 *l59_ = &x_itemp; *l59_ = (u16)(*l59_ + r60_); });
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

i16 x_ext06(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r62_ = 255; u16 *l61_ = &x_itemp; *l61_ = (u16)(*l61_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r64_ = 255; u16 *l63_ = &x_itemp2; *l63_ = (u16)(*l63_ & 255); });
            ({ u16 r66_ = (u16)(x_itemp2 + x_carry); u16 *l65_ = &x_itemp; *l65_ = (u16)(*l65_ + r66_); });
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
            ({ i16 r68_ = 255; u16 *l67_ = &x_itemp; *l67_ = (u16)(*l67_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), x_g_index3)))));
            ({ i16 r70_ = 255; u16 *l69_ = &x_itemp2; *l69_ = (u16)(*l69_ & 255); });
            ({ u16 r72_ = (u16)(x_itemp2 + x_carry); u16 *l71_ = &x_itemp; *l71_ = (u16)(*l71_ + r72_); });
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

i16 x_ext26(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r74_ = 255; u16 *l73_ = &x_itemp; *l73_ = (u16)(*l73_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r76_ = 255; u16 *l75_ = &x_itemp2; *l75_ = (u16)(*l75_ & 255); });
            ({ u16 r78_ = (u16)(x_itemp2 + x_carry); u16 *l77_ = &x_itemp; *l77_ = (u16)(*l77_ + r78_); });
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
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r80_ = 255; u16 *l79_ = &x_itemp; *l79_ = (u16)(*l79_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), x_g_index3)))));
            ({ i16 r82_ = 255; u16 *l81_ = &x_itemp2; *l81_ = (u16)(*l81_ & 255); });
            ({ u16 r84_ = (u16)(x_itemp2 + x_carry); u16 *l83_ = &x_itemp; *l83_ = (u16)(*l83_ + r84_); });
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

i16 x_ext05(void)
{
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r85_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = r85_; });
            ({ i16 r87_ = 255; i8 *l86_ = &(*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))); *l86_ = (i8)((i16)((i16)(*l86_) & r87_)); });
        }
    }
    (x_carry = (u16)(x_codeoff));
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r89_ = 255; u16 *l88_ = &x_itemp; *l88_ = (u16)(*l88_ & 255); });
            ({ u16 r91_ = x_carry; u16 *l90_ = &x_itemp; *l90_ = (u16)(*l90_ + r91_); });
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
    ({ i8 r92_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_adjust), 0))) = r92_; });
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 1) == 0)) {
        {
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))));
                }
            }
        }
    }
    else {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_adjust), 0)))) & 128) == 0)) {
                {
                    ({ i8 r94_ = ({ i8 r93_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = 0); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r93_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r94_; });
                }
            }
            else {
                {
                    ({ i8 r96_ = ({ i8 r95_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = (-1)); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r95_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r96_; });
                }
            }
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r98_ = 255; u16 *l97_ = &x_itemp; *l97_ = (u16)(*l97_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_adjust), x_g_index3)))));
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
            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                    ({ i16 r104_ = 255; u16 *l103_ = &x_itemp; *l103_ = (u16)(*l103_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r106_ = 255; u16 *l105_ = &x_itemp2; *l105_ = (u16)(*l105_ & 255); });
                    ({ u16 r108_ = (u16)(x_itemp2 + x_carry); u16 *l107_ = &x_itemp; *l107_ = (u16)(*l107_ + r108_); });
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
                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
                    ({ i16 r110_ = 255; u16 *l109_ = &x_itemp; *l109_ = (u16)(*l109_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r112_ = 255; u16 *l111_ = &x_itemp2; *l111_ = (u16)(*l111_ & 255); });
                    (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
                    ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
        }
    }
    (x_carry = 0);
    for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), x_g_count)))));
            ({ i16 r114_ = 255; u16 *l113_ = &x_itemp; *l113_ = (u16)(*l113_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_count)))));
            ({ i16 r116_ = 255; u16 *l115_ = &x_itemp2; *l115_ = (u16)(*l115_ & 255); });
            (x_itemp = (u16)((u16)(x_itemp + x_itemp2) + x_carry));
            if ((i16)((u16)(x_itemp & 256) != 0)) {
                {
                    (x_carry = 1);
                }
            }
            else {
                {
                    (x_carry = 0);
                }
            }
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_count))) = (i8)(x_itemp));
        }
    }
    ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (*(i8 *)A(NEAR(AD(x_fieldpc), 0))));
    ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (*(i8 *)A(NEAR(AD(x_fieldpc), 0))));
    ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (*(i8 *)A(NEAR(AD(x_fieldpc), 1))));
    ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (*(i8 *)A(NEAR(AD(x_fieldpc), 1))));
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
        {
            if ((i16)((i16)((i16)((i16)(x_cputype == 7) || (i16)(x_cputype == 8)) || (i16)(x_cputype == 9)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_curseg), 0)))) != (i16)((*(i8 *)A(NEAR(x_cursym, 42))))) || (i16)((i16)((*(i8 *)A(NEAR(AD(x_curseg), 1)))) != (i16)((*(i8 *)A(NEAR(x_cursym, 43)))))))) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgseg2), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgseg2), x_g_index3))));
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_index3)))) != 0) && (i16)(x_g_index3 != 32)); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_index3))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xextfile), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xextfile), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(x_lineptr)) = 0);
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            if ((i16)(x_cputype == 3)) {
                {
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_fieldpc), 1)))) & 128) == 0)) {
                        {
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_fieldpc), 2)))) | (i16)((*(i8 *)A(NEAR(AD(x_fieldpc), 3))))) == 0)) {
                                {
                                    goto L_done;
                                }
                            }
                        }
                    }
                    else {
                        {
                            if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_fieldpc), 2)))) & (i16)((*(i8 *)A(NEAR(AD(x_fieldpc), 3))))) & 255) == 255)) {
                                {
                                    goto L_done;
                                }
                            }
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgfar), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgfar), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xname), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xname), x_g_index3))));
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_index3)))) != 0) && (i16)(x_g_index3 != 32)); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_index3))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(x_lineptr)) = 0);
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ((*(i8 *)A(NEAR(x_extp, 48))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) | 128)));
                }
            }
        }
    }
    L_done:;
    ;
    return 0;
}

i16 x_ext11(void)
{
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r117_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = r117_; });
            ({ i16 r119_ = 255; i8 *l118_ = &(*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))); *l118_ = (i8)((i16)((i16)(*l118_) & r119_)); });
        }
    }
    (x_carry = (u16)(x_codeoff));
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r121_ = 255; u16 *l120_ = &x_itemp; *l120_ = (u16)(*l120_ & 255); });
            ({ u16 r123_ = x_carry; u16 *l122_ = &x_itemp; *l122_ = (u16)(*l122_ + r123_); });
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
    ({ i8 r124_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_adjust), 0))) = r124_; });
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 1) == 0)) {
        {
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))));
                }
            }
        }
    }
    else {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_adjust), 0)))) & 128) == 0)) {
                {
                    ({ i8 r126_ = ({ i8 r125_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = 0); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r125_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r126_; });
                }
            }
            else {
                {
                    ({ i8 r128_ = ({ i8 r127_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = (-1)); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r127_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r128_; });
                }
            }
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r130_ = 255; u16 *l129_ = &x_itemp; *l129_ = (u16)(*l129_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_adjust), x_g_index3)))));
                    ({ i16 r132_ = 255; u16 *l131_ = &x_itemp2; *l131_ = (u16)(*l131_ & 255); });
                    (x_itemp = (u16)((u16)(x_itemp + x_itemp2) + x_carry));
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
            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                    ({ i16 r134_ = 255; u16 *l133_ = &x_itemp; *l133_ = (u16)(*l133_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r136_ = 255; u16 *l135_ = &x_itemp2; *l135_ = (u16)(*l135_ & 255); });
                    ({ u16 r138_ = (u16)(x_itemp2 + x_carry); u16 *l137_ = &x_itemp; *l137_ = (u16)(*l137_ + r138_); });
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
                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
                    ({ i16 r140_ = 255; u16 *l139_ = &x_itemp; *l139_ = (u16)(*l139_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r142_ = 255; u16 *l141_ = &x_itemp2; *l141_ = (u16)(*l141_ & 255); });
                    (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
                    ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
        }
    }
    (x_carry = 0);
    (x_g_index3 = 0);
    for ((x_g_count = 1); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), x_g_count)))));
            ({ i16 r144_ = 255; u16 *l143_ = &x_itemp; *l143_ = (u16)(*l143_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r146_ = 255; u16 *l145_ = &x_itemp2; *l145_ = (u16)(*l145_ & 255); });
            (x_itemp = (u16)((u16)(x_itemp + x_itemp2) + x_carry));
            if ((i16)((u16)(x_itemp & 256) != 0)) {
                {
                    (x_carry = 1);
                }
            }
            else {
                {
                    (x_carry = 0);
                }
            }
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (*(i8 *)A(NEAR(AD(x_fieldpc), 1))));
    ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (*(i8 *)A(NEAR(AD(x_fieldpc), 1))));
    ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (*(i8 *)A(NEAR(AD(x_fieldpc), 0))));
    ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (*(i8 *)A(NEAR(AD(x_fieldpc), 0))));
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
        {
            if ((i16)((i16)((i16)((i16)(x_cputype == 7) || (i16)(x_cputype == 8)) || (i16)(x_cputype == 9)) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_relsect, 69)))) != (i16)((*(i8 *)A(NEAR(x_cursym, 42))))) || (i16)((i16)((*(i8 *)A(NEAR(x_relsect, 70)))) != (i16)((*(i8 *)A(NEAR(x_cursym, 43)))))))) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgseg2), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgseg2), x_g_index3))));
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_index3)))) != 0) && (i16)(x_g_index3 != 32)); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_index3))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xextfile), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xextfile), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(x_lineptr)) = 0);
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            if ((i16)(x_cputype == 3)) {
                {
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_fieldpc), 1)))) & 128) == 0)) {
                        {
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_fieldpc), 2)))) | (i16)((*(i8 *)A(NEAR(AD(x_fieldpc), 3))))) == 0)) {
                                {
                                    goto L_done;
                                }
                            }
                        }
                    }
                    else {
                        {
                            if ((i16)((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_fieldpc), 2)))) & (i16)((*(i8 *)A(NEAR(AD(x_fieldpc), 3))))) & 255) == 255)) {
                                {
                                    goto L_done;
                                }
                            }
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgfar), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgfar), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xname), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xname), x_g_index3))));
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_index3)))) != 0) && (i16)(x_g_index3 != 32)); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_index3))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(x_lineptr)) = 0);
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    ((*(i8 *)A(NEAR(x_extp, 48))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) | 128)));
                }
            }
        }
    }
    L_done:;
    ;
    return 0;
}

i16 x_ext1c(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 3); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r148_ = 255; u16 *l147_ = &x_itemp; *l147_ = (u16)(*l147_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r150_ = 255; u16 *l149_ = &x_itemp2; *l149_ = (u16)(*l149_ & 255); });
            ({ u16 r152_ = (u16)(x_itemp2 + x_carry); u16 *l151_ = &x_itemp; *l151_ = (u16)(*l151_ + r152_); });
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

i16 x_ext08(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r154_ = 255; u16 *l153_ = &x_itemp; *l153_ = (u16)(*l153_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r156_ = 255; u16 *l155_ = &x_itemp2; *l155_ = (u16)(*l155_ & 255); });
            ({ u16 r158_ = (u16)(x_itemp2 + x_carry); u16 *l157_ = &x_itemp; *l157_ = (u16)(*l157_ + r158_); });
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

i16 x_ext09(void)
{
    (x_carry = 0);
    ({ i16 r160_ = 3; i16 *l159_ = &x_codeoff; *l159_ = (i16)(*l159_ + r160_); });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r162_ = 255; u16 *l161_ = &x_itemp; *l161_ = (u16)(*l161_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r164_ = 255; u16 *l163_ = &x_itemp2; *l163_ = (u16)(*l163_ & 255); });
            ({ u16 r166_ = (u16)(x_itemp2 + x_carry); u16 *l165_ = &x_itemp; *l165_ = (u16)(*l165_ + r166_); });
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

i16 x_ext0d(void)
{
    (x_carry = 0);
    ({ i16 r168_ = 3; i16 *l167_ = &x_codeoff; *l167_ = (i16)(*l167_ + r168_); });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r170_ = 255; u16 *l169_ = &x_itemp; *l169_ = (u16)(*l169_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r172_ = 255; u16 *l171_ = &x_itemp2; *l171_ = (u16)(*l171_ & 255); });
            ({ u16 r174_ = (u16)(x_itemp2 + x_carry); u16 *l173_ = &x_itemp; *l173_ = (u16)(*l173_ + r174_); });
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

i16 x_ext22(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r176_ = 255; u16 *l175_ = &x_itemp; *l175_ = (u16)(*l175_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r178_ = 255; u16 *l177_ = &x_itemp2; *l177_ = (u16)(*l177_ & 255); });
            ({ u16 r180_ = (u16)(x_itemp2 + x_carry); u16 *l179_ = &x_itemp; *l179_ = (u16)(*l179_ + r180_); });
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

i16 x_ext20(void)
{
    (x_carry = 0);
    ({ i16 r182_ = 7; i16 *l181_ = &x_codeoff; *l181_ = (i16)(*l181_ + r182_); });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 8); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r184_ = 255; u16 *l183_ = &x_itemp; *l183_ = (u16)(*l183_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r186_ = 255; u16 *l185_ = &x_itemp2; *l185_ = (u16)(*l185_ & 255); });
            ({ u16 r188_ = (u16)(x_itemp2 + x_carry); u16 *l187_ = &x_itemp; *l187_ = (u16)(*l187_ + r188_); });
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

i16 x_ext21(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 8); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r190_ = 255; u16 *l189_ = &x_itemp; *l189_ = (u16)(*l189_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r192_ = 255; u16 *l191_ = &x_itemp2; *l191_ = (u16)(*l191_ & 255); });
            ({ u16 r194_ = (u16)(x_itemp2 + x_carry); u16 *l193_ = &x_itemp; *l193_ = (u16)(*l193_ + r194_); });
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

i16 x_ext23(void)
{
    (x_carry = 0);
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r196_ = 255; u16 *l195_ = &x_itemp; *l195_ = (u16)(*l195_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
            ({ i16 r198_ = 255; u16 *l197_ = &x_itemp2; *l197_ = (u16)(*l197_ & 255); });
            ({ u16 r200_ = (u16)(x_itemp2 + x_carry); u16 *l199_ = &x_itemp; *l199_ = (u16)(*l199_ + r200_); });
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

i16 x_ext0c(void)
{
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r201_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = r201_; });
        }
    }
    (x_carry = (u16)(x_codeoff));
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r203_ = 255; u16 *l202_ = &x_itemp; *l202_ = (u16)(*l202_ & 255); });
            ({ u16 r205_ = x_carry; u16 *l204_ = &x_itemp; *l204_ = (u16)(*l204_ + r205_); });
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
    ({ i8 r206_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_adjust), 0))) = r206_; });
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 1) == 0)) {
        {
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))));
                }
            }
            ({ i16 r208_ = 3; i16 *l207_ = &x_codeoff; *l207_ = (i16)(*l207_ + r208_); });
        }
    }
    else {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_adjust), 0)))) & 128) == 0)) {
                {
                    ({ i8 r210_ = ({ i8 r209_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = 0); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r209_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r210_; });
                }
            }
            else {
                {
                    ({ i8 r212_ = ({ i8 r211_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = (-1)); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r211_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r212_; });
                }
            }
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r214_ = 255; u16 *l213_ = &x_itemp; *l213_ = (u16)(*l213_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_adjust), x_g_index3)))));
                    ({ i16 r216_ = 255; u16 *l215_ = &x_itemp2; *l215_ = (u16)(*l215_ & 255); });
                    ({ u16 r218_ = (u16)(x_itemp2 + x_carry); u16 *l217_ = &x_itemp; *l217_ = (u16)(*l217_ + r218_); });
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
            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                    ({ i16 r220_ = 255; u16 *l219_ = &x_itemp; *l219_ = (u16)(*l219_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r222_ = 255; u16 *l221_ = &x_itemp2; *l221_ = (u16)(*l221_ & 255); });
                    ({ u16 r224_ = (u16)(x_itemp2 + x_carry); u16 *l223_ = &x_itemp; *l223_ = (u16)(*l223_ + r224_); });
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
                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
                    ({ i16 r226_ = 255; u16 *l225_ = &x_itemp; *l225_ = (u16)(*l225_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r228_ = 255; u16 *l227_ = &x_itemp2; *l227_ = (u16)(*l227_ & 255); });
                    (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
                    ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
        }
    }
    (x_carry = 0);
    (x_g_index3 = 0);
    for ((x_g_count = 3); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), x_g_count)))));
            ({ i16 r230_ = 255; u16 *l229_ = &x_itemp; *l229_ = (u16)(*l229_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r232_ = 255; u16 *l231_ = &x_itemp2; *l231_ = (u16)(*l231_ & 255); });
            (x_itemp = (u16)((u16)(x_itemp + x_itemp2) + x_carry));
            if ((i16)((u16)(x_itemp & 256) != 0)) {
                {
                    (x_carry = 1);
                }
            }
            else {
                {
                    (x_carry = 0);
                }
            }
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    ({ i16 r234_ = 3; i16 *l233_ = &x_codeoff; *l233_ = (i16)(*l233_ + r234_); });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))));
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    return 0;
}

i16 x_ext27(void)
{
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ({ i8 r235_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = r235_; });
        }
    }
    (x_carry = (u16)(x_codeoff));
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r237_ = 255; u16 *l236_ = &x_itemp; *l236_ = (u16)(*l236_ & 255); });
            ({ u16 r239_ = x_carry; u16 *l238_ = &x_itemp; *l238_ = (u16)(*l238_ + r239_); });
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
    ({ i8 r240_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_adjust), 0))) = r240_; });
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, 45)))) & 1) == 0)) {
        {
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))));
                }
            }
            ({ i16 r242_ = 3; i16 *l241_ = &x_codeoff; *l241_ = (i16)(*l241_ + r242_); });
        }
    }
    else {
        {
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_adjust), 0)))) & 128) == 0)) {
                {
                    ({ i8 r244_ = ({ i8 r243_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = 0); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r243_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r244_; });
                }
            }
            else {
                {
                    ({ i8 r246_ = ({ i8 r245_ = ((*(i8 *)A(NEAR(AD(x_adjust), 1))) = (-1)); (*(i8 *)A(NEAR(AD(x_adjust), 2))) = r245_; }); (*(i8 *)A(NEAR(AD(x_adjust), 3))) = r246_; });
                }
            }
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r248_ = 255; u16 *l247_ = &x_itemp; *l247_ = (u16)(*l247_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_adjust), x_g_index3)))));
                    ({ i16 r250_ = 255; u16 *l249_ = &x_itemp2; *l249_ = (u16)(*l249_ & 255); });
                    ({ u16 r252_ = (u16)(x_itemp2 + x_carry); u16 *l251_ = &x_itemp; *l251_ = (u16)(*l251_ + r252_); });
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
            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                    ({ i16 r254_ = 255; u16 *l253_ = &x_itemp; *l253_ = (u16)(*l253_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r256_ = 255; u16 *l255_ = &x_itemp2; *l255_ = (u16)(*l255_ & 255); });
                    ({ u16 r258_ = (u16)(x_itemp2 + x_carry); u16 *l257_ = &x_itemp; *l257_ = (u16)(*l257_ + r258_); });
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
                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
                    ({ i16 r260_ = 255; u16 *l259_ = &x_itemp; *l259_ = (u16)(*l259_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
                    ({ i16 r262_ = 255; u16 *l261_ = &x_itemp2; *l261_ = (u16)(*l261_ & 255); });
                    (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
                    ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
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
        }
    }
    (x_carry = 0);
    (x_g_index3 = 0);
    for ((x_g_count = 3); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
        {
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), x_g_count)))));
            ({ i16 r264_ = 255; u16 *l263_ = &x_itemp; *l263_ = (u16)(*l263_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3)))));
            ({ i16 r266_ = 255; u16 *l265_ = &x_itemp2; *l265_ = (u16)(*l265_ & 255); });
            (x_itemp = (u16)((u16)(x_itemp + x_itemp2) + x_carry));
            if ((i16)((u16)(x_itemp & 256) != 0)) {
                {
                    (x_carry = 1);
                }
            }
            else {
                {
                    (x_carry = 0);
                }
            }
            ((*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))) = (i8)(x_itemp));
            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
        }
    }
    ({ i16 r268_ = 3; i16 *l267_ = &x_codeoff; *l267_ = (i16)(*l267_ + r268_); });
    for ((x_g_index3 = 0); (i16)(x_g_index3 != 4); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
        {
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (*(i8 *)A(NEAR(AD(x_fieldpc), x_g_index3))));
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
        }
    }
    return 0;
}

void setup_extfield(void)
{
}
