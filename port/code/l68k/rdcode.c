// Made by port/translate.py from src/l68k/rdcode.c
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
extern i16 x_curfd;
extern i16 x_cmdfd;
extern ptr x_cmdfp;
extern i8 x_cmdfile[];
extern i8 x_linkopts[];
extern i8 x_lstname[];
extern i8 x_dbgname[];
extern i8 x_outname[];
extern i16 x_outfd;
extern i16 x_extres;
extern i8 x_ext1;
extern i8 x_ext2;
extern i8 x_ext3;
extern i8 x_asking;
extern i8 x_hascolon;
extern i8 x_skipofs;
extern i8 x_gotfirst;
extern i16 x_g_count4;
extern i16 x_outfmt;
extern i8 x_optmic;
extern i8 x_optext;
extern i8 x_optzax;
extern i16 x_optabbr;
extern i16 x_optsym;
extern i16 x_optlist;
extern i8 x_recsize;
extern i8 x_fillchar;
extern i16 x_segdigs;
extern i16 x_adrdigs;
extern i16 x_segbytes;
extern i16 x_outsdigs;
extern i16 x_outadigs;
extern i16 x_outsbyte;
extern i16 x_outabyte;
extern ptr x_fmtname;
extern ptr x_codeend;
extern ptr x_outbuf;
extern ptr x_outend;
extern ptr x_outptr;
extern ptr x_hexbuf;
extern ptr x_hexptr;
extern i16 x_hexcnt;
extern i8 x_hexfull;
extern i8 x_hexaddr[];
extern i8 x_hexseg[];
extern i8 x_newaddr[];
extern i8 x_newseg[];
extern i16 x_outerr;
extern ptr x_recptr;
extern ptr x_recblk[];
extern i16 x_recleft;
extern i16 x_recnum;
extern i16 x_cursec;
extern i16 x_prevsec;
extern i16 x_secchg;
extern i16 x_secnew;
extern i16 x_secfirst;
extern i16 x_nstarted;
extern i16 x_hasentry;
extern i16 x_atend;
extern i8 x_isfirst;
extern i8 x_ishead;
extern i16 x_codedone;
extern i8 x_filemark[];
extern i8 x_lstreloc;
extern i16 x_relfd;
extern i8 x_relname[];
extern i8 x_nocode;
extern i8 x_fromrec;
extern i16 x_noout;
extern i16 x_atorg;
extern i16 x_hexend;
extern i16 x_gapleft;
extern i16 x_notzero;
extern i8 x_savcode;
extern i16 x_tempfd[];
extern i32 x_temppos[];
extern ptr x_tempbuf[];
extern ptr x_tempptr[];
extern i8 x_codeloc[][10];
extern i16 x_firstout;
extern i16 x_lowsect;
extern i8 x_lastadr[];
extern i8 x_entryadr[];
extern i8 x_entryseg[];
extern i8 x_gapsize[];
extern i8 x_orgsize[];
extern i8 x_curadr[];
extern i8 x_recsum;
extern i8 x_hidigit;
extern i16 x_segcnt;
extern i32 x_ltemp3;
extern i8 x_mapmore;
extern i8 x_mapsect;
extern ptr x_savptr;
extern i16 x_savleft;
extern i16 x_savnum;
extern i16 x_mapopen;
extern i8 x_mapseg[];
extern i8 x_mapstart[];
extern i8 x_mapend[];
extern i8 x_mapsize[];
extern i8 x_recseg[];
extern i8 x_recadr[];
extern i8 x_wantadr[];
extern i16 x_memerr;
extern i16 x_srcread;
extern i16 x_rectype;
extern i8 x_posbyte[];
extern i32 x_lstadr;
extern i16 x_lstoff;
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
DATA i8 t_rdcode_1[] = {67, 97, 110, 39, 116, 32, 70, 105, 110, 100, 32, 65, 115, 115, 101, 109, 98, 108, 101, 114, 32, 76, 105, 115, 116, 105, 110, 103, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_rdcode_2[] = {69, 114, 114, 111, 114, 32, 76, 111, 99, 97, 116, 105, 110, 103, 32, 80, 111, 115, 105, 116, 105, 111, 110, 32, 105, 110, 32, 76, 105, 115, 116, 105, 110, 103, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_rdcode_3[] = {69, 114, 114, 111, 114, 32, 85, 112, 100, 97, 116, 105, 110, 103, 32, 76, 105, 115, 116, 105, 110, 103, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_rdcode_4[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 115, 116, 105, 110, 103, 32, 72, 97, 115, 32, 66, 101, 101, 110, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 0};
DATA i8 t_rdcode_5[] = {10, 10, 68, 101, 115, 99, 101, 110, 100, 105, 110, 103, 32, 65, 100, 100, 114, 101, 115, 115, 101, 115, 32, 68, 101, 116, 101, 99, 116, 101, 100, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 37, 115, 0};
DATA i8 t_rdcode_6[] = {10, 76, 105, 110, 107, 32, 84, 101, 114, 109, 105, 110, 97, 116, 101, 100, 10, 10, 0};
DATA i8 t_rdcode_7[] = {85, 110, 107, 110, 111, 119, 110, 32, 111, 98, 106, 101, 99, 116, 32, 99, 111, 100, 101, 32, 114, 101, 99, 111, 114, 100, 32, 116, 121, 112, 101, 32, 61, 32, 37, 100, 10, 0};
extern i8 x_msgnolst[37];
static const i8 first_msgnolst[37] = {67, 97, 110, 39, 116, 32, 70, 105, 110, 100, 32, 65, 115, 115, 101, 109, 98, 108, 101, 114, 32, 76, 105, 115, 116, 105, 110, 103, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_msgseek[43];
static const i8 first_msgseek[43] = {69, 114, 114, 111, 114, 32, 76, 111, 99, 97, 116, 105, 110, 103, 32, 80, 111, 115, 105, 116, 105, 111, 110, 32, 105, 110, 32, 76, 105, 115, 116, 105, 110, 103, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_msgupd[31];
static const i8 first_msgupd[31] = {69, 114, 114, 111, 114, 32, 85, 112, 100, 97, 116, 105, 110, 103, 32, 76, 105, 115, 116, 105, 110, 103, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_msgmoved[50];
static const i8 first_msgmoved[50] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 115, 116, 105, 110, 103, 32, 72, 97, 115, 32, 66, 101, 101, 110, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 0};

i16 x_rdcode(void)
{
    i8 l_value[20];
    i8 l_seg[10];
    i8 l_text[30];
    i8 l_name[34];
    i16 l_stop;
    i32 l_savpos;
    (x_wrerr = 0);
    (x_gapleft = 0);
    (x_atorg = 0);
    (x_noout = 0);
    (x_fromrec = 0);
    ({ i16 r1_ = (i16)((i16)(x_readbyte()) & 255); x_rectype = r1_; });
    switch (x_rectype) {
        {
            case 1:;
            (x_g_ptr = x_codebuf);
            (x_fromrec = 1);
            while ((i16)(x_g_ptr != x_codeend)) {
                {
                    x_outcode((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                }
            }
            (x_fromrec = 0);
            (x_codeend = x_codebuf);
            ({ i8 r2_ = x_readbyte(); x_g_byte = r2_; });
            while ((i16)((i16)(x_g_byte) != 0)) {
                {
                    ({ i8 r3_ = x_readbyte(); x_g_byte2 = r3_; });
                    ((*(i8 *)A(({ ptr *v_ = &x_codeend; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = x_g_byte2);
                    ({ i16 r5_ = 1; i8 *l4_ = &x_g_byte; *l4_ = (i8)((i16)((i16)(*l4_) - r5_)); });
                }
            }
            break;
            case 2:;
            x_relocate();
            break;
            case 3:;
            x_relextrn();
            break;
            case 4:;
            (x_g_ptr = x_codebuf);
            (x_fromrec = 1);
            while ((i16)(x_g_ptr != x_codeend)) {
                {
                    x_outcode((i8)((i16)((*(i8 *)A(x_g_ptr)))));
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            (x_fromrec = 0);
            (x_codeend = x_codebuf);
            (x_prevsec = x_cursec);
            (x_secchg = 1);
            ({ i16 r6_ = (i16)((i16)(x_readbyte()) & 255); x_cursect = r6_; });
            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
            (x_secnew = (i16)((*(i8 *)A(NEAR(x_relsect, 82)))));
            (x_cursec = (i16)((i16)((*(i8 *)A(NEAR(x_relsect, 84)))) & 255));
            if ((i16)(x_secnew == 1)) {
                {
                    ({ i16 *v_ = &x_nstarted; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                    for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_codeloc), (x_cursec) * 10)))), x_g_count3))) = (*(i8 *)A(NEAR(NEAR(x_relsect, 47), x_g_count3))));
                            ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectaddr), (x_cursec) * 10)))), x_g_count3))) = (*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_codeloc), (x_cursec) * 10)))), x_g_count3))));
                        }
                    }
                    ((*(i8 *)A(NEAR(x_relsect, 82))) = 0);
                    ((*(i8 *)A(NEAR(x_relsect, 83))) = 0);
                }
            }
            else {
                if ((i16)((i16)((*(i8 *)A(NEAR(x_relsect, 83)))) != 0)) {
                    {
                        for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_codeloc), (x_cursec) * 10)))), x_g_count3))) = (*(i8 *)A(NEAR(NEAR(x_relsect, 47), x_g_count3))));
                            }
                        }
                        ((*(i8 *)A(NEAR(x_relsect, 83))) = 0);
                    }
                }
                else {
                    {
                        for ((x_g_count3 = 0); (i16)(x_g_count3 != 10); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_codeloc), (x_cursec) * 10)))), x_g_count3))) = (*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectaddr), (x_cursec) * 10)))), x_g_count3))));
                            }
                        }
                    }
                }
            }
            (x_noout = 1);
            if ((i16)((i16)(x_isfirst) == 0)) {
                {
                    (x_nocode = 0);
                    (x_itemp = 0);
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r8_ = (*(i8 *)A(NEAR(NEAR(x_relsect, 72), x_g_count))); u16 *l7_ = &x_itemp; *l7_ = (u16)(*l7_ | (u16)(r8_)); });
                        }
                    }
                    x_outcode(0);
                }
            }
            else {
                {
                    if ((i16)((i16)(x_gotfirst) == 1)) {
                        {
                            x_outcode(0);
                        }
                    }
                    (x_isfirst = 0);
                }
            }
            (x_noout = 0);
            (x_nocode = (*(i8 *)A(NEAR(x_relsect, 33))));
            break;
            case 5:;
            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
            (x_atorg = 1);
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r9_ = (i8)((i16)((i16)(x_readbyte()) & 255)); (*(i8 *)A(NEAR(AD(x_curseg), x_g_count))) = r9_; });
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r10_ = (i8)((i16)((i16)(x_readbyte()) & 255)); (*(i8 *)A(NEAR(AD(x_curadr), x_g_count))) = r10_; });
                }
            }
            (x_carry = 0);
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_curseg), x_g_count)))) & 255)));
                    (x_itemp2 = (u16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_relsect, 57), x_g_count)))) & 255)));
                    (x_itemp = (u16)((u16)(x_itemp + x_itemp2) + x_carry));
                    ((*(i8 *)A(NEAR(AD(x_curseg), x_g_count))) = (i8)((u16)(x_itemp & 255)));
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
            for ((x_g_count = 0); (i16)(x_g_count != 2); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_curseg), x_g_count)))) & 255)));
                    (x_itemp2 = (u16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_relsect, 45), x_g_count)))) & 255)));
                    (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
                    ((*(i8 *)A(NEAR(AD(x_curseg), x_g_count))) = (i8)((u16)(x_itemp & 255)));
                    if ((i16)((u16)(x_itemp & 256) == 256)) {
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
            (x_carry = 0);
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_curadr), x_g_count)))) & 255)));
                    (x_itemp2 = (u16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_relsect, 47), x_g_count)))) & 255)));
                    (x_itemp = (u16)((u16)(x_itemp + x_itemp2) + x_carry));
                    ((*(i8 *)A(NEAR(AD(x_curadr), x_g_count))) = (i8)((u16)(x_itemp & 255)));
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
            for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_curadr), x_g_count)))) & 255)));
                    (x_itemp2 = (u16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_relsect, 35), x_g_count)))) & 255)));
                    (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
                    ((*(i8 *)A(NEAR(AD(x_curadr), x_g_count))) = (i8)((u16)(x_itemp & 255)));
                    if ((i16)((u16)(x_itemp & 256) == 256)) {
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
            ((*(i8 *)A(NEAR(x_relsect, 85))) = 0);
            (x_g_ptr = x_codebuf);
            (x_fromrec = 1);
            while ((i16)(x_g_ptr != x_codeend)) {
                {
                    x_outcode((i8)((i16)((*(i8 *)A(x_g_ptr)))));
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            (x_fromrec = 0);
            (x_codeend = x_codebuf);
            if ((i16)(x_outfmt == 1)) {
                {
                    ({ i16 r11_ = (x_borrow = 0); x_notzero = r11_; });
                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_curadr), x_g_count)))));
                            ({ i16 r13_ = 255; u16 *l12_ = &x_itemp; *l12_ = (u16)(*l12_ & 255); });
                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectaddr), (x_cursec) * 10)))), x_g_count)))));
                            ({ i16 r15_ = 255; u16 *l14_ = &x_itemp2; *l14_ = (u16)(*l14_ & 255); });
                            (x_itemp = (u16)((u16)(x_itemp - x_itemp2) - (u16)(x_borrow)));
                            ((*(i8 *)A(NEAR(AD(x_orgsize), x_g_count))) = (i8)((u16)(x_itemp & 255)));
                            ({ u16 r17_ = (u16)(x_itemp & 255); i16 *l16_ = &x_notzero; *l16_ = (i16)((u16)((u16)(*l16_) | r17_)); });
                            if ((i16)((u16)(x_itemp & 256) == 256)) {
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
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_orgsize), 9)))) & 128) != 0)) {
                        {
                            x_printf(AD(t_rdcode_5), (const u16[]){(u16)((u32)(NEAR(x_filename, (i16)(x_filenum * 50)))), (u16)((u32)(NEAR(x_filename, (i16)(x_filenum * 50))) >> 16), 0, 0});
                            x_printf(AD(t_rdcode_6), (const u16[]){0, 0});
                            (x_wrerr = 1);
                            (x_ineof = 4);
                        }
                    }
                    else {
                        {
                            while ((i16)(x_notzero != 0)) {
                                {
                                    x_outcode((i8)((i16)(x_fillchar)));
                                    (x_borrow = 1);
                                    (x_notzero = 0);
                                    for ((x_g_count = 0); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((i16)((i16)((*(i8 *)A(NEAR(AD(x_orgsize), x_g_count)))) & 255)));
                                            ({ i16 r19_ = x_borrow; u16 *l18_ = &x_itemp; *l18_ = (u16)(*l18_ - (u16)(r19_)); });
                                            ((*(i8 *)A(NEAR(AD(x_orgsize), x_g_count))) = (i8)((u16)(x_itemp & 255)));
                                            ({ u16 r21_ = (u16)(x_itemp & 255); i16 *l20_ = &x_notzero; *l20_ = (i16)((u16)((u16)(*l20_) | r21_)); });
                                            if ((i16)((u16)(x_itemp & 256) == 256)) {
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
                            (x_atorg = 0);
                        }
                    }
                }
            }
            else {
                if ((i16)((i16)((i16)((i16)((i16)((i16)(x_outfmt == 2) || (i16)(x_outfmt == 3)) || (i16)(x_outfmt == 7)) || (i16)(x_outfmt == 4)) || (i16)(x_outfmt == 5)) || (i16)(x_outfmt == 6))) {
                    {
                        if ((i16)(x_mapopen == 1)) {
                            {
                                x_putrec(4);
                                (x_borrow = 1);
                                for ((x_g_index4 = 0); (i16)(x_g_index4 != 10); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                    {
                                        (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_index4)))));
                                        ({ i16 r23_ = 255; u16 *l22_ = &x_itemp; *l22_ = (u16)(*l22_ & 255); });
                                        ({ i16 r25_ = x_borrow; u16 *l24_ = &x_itemp; *l24_ = (u16)(*l24_ - (u16)(r25_)); });
                                        ((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index4))) = (i8)(x_itemp));
                                        if ((i16)((u16)(x_itemp & 256) == 256)) {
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
                                for ((x_g_index4 = 0); (i16)(x_g_index4 != x_outabyte); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                    {
                                        x_putrec((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapsize), (i16)((i16)(x_outabyte - 1) - x_g_index4)))))));
                                    }
                                }
                                (x_mapopen = 0);
                                if ((i16)(x_memerr == 1)) {
                                    {
                                        goto L_done;
                                    }
                                }
                            }
                        }
                        x_putrec(2);
                        x_putrec((i8)(x_cursec));
                        if ((i16)((i16)((*(i8 *)A(NEAR(x_relsect, 87)))) == 0)) {
                            {
                                (x_g_char = (*(i8 *)A(NEAR(x_relsect, 0))));
                                if ((i16)((i16)((*(i8 *)A(NEAR(x_relsect, 33)))) == 1)) {
                                    {
                                        x_putrec(45);
                                    }
                                }
                                (x_g_index4 = 1);
                                while ((i16)((i16)(x_g_char) != 0)) {
                                    {
                                        x_putrec((i8)((i16)(x_g_char)));
                                        (x_g_char = (*(i8 *)A(NEAR(x_relsect, x_g_index4))));
                                        ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                    }
                                }
                                x_putrec(0);
                                if ((i16)(x_memerr == 1)) {
                                    {
                                        goto L_done;
                                    }
                                }
                                ((*(i8 *)A(NEAR(x_relsect, 87))) = 1);
                            }
                        }
                        else {
                            {
                                x_putrec(0);
                            }
                        }
                        (x_mapopen = 1);
                        x_putrec(3);
                        if ((i16)(x_outfmt == 3)) {
                            {
                                for ((x_g_index4 = 0); (i16)(x_g_index4 != x_outsbyte); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                    {
                                        x_putrec((i8)((i16)((*(i8 *)A(NEAR(AD(x_curseg), (i16)((i16)(x_outsbyte - 1) - x_g_index4)))))));
                                    }
                                }
                            }
                        }
                        for ((x_g_index4 = 0); (i16)(x_g_index4 != x_outabyte); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                x_putrec((i8)((i16)((*(i8 *)A(NEAR(AD(x_curadr), (i16)((i16)(x_outabyte - 1) - x_g_index4)))))));
                            }
                        }
                        if ((i16)(x_memerr == 1)) {
                            {
                                goto L_done;
                            }
                        }
                        for ((x_g_index4 = 0); (i16)(x_g_index4 != 2); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(NEAR(AD(x_hexseg), x_g_index4))) = (*(i8 *)A(NEAR(AD(x_curseg), x_g_index4))));
                            }
                        }
                        for ((x_g_index4 = 0); (i16)(x_g_index4 != 10); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_index4))) = (*(i8 *)A(NEAR(AD(x_curadr), x_g_index4))));
                            }
                        }
                        (x_hexend = 1);
                        x_outcode(0);
                        (x_atorg = 0);
                    }
                }
            }
            break;
            case 6:;
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r26_ = x_readbyte(); x_g_byte = r26_; });
                    ((*(i8 *)A(NEAR(AD(x_entryseg), x_g_index3))) = x_g_byte);
                }
            }
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r27_ = x_readbyte(); x_g_byte = r27_; });
                    ((*(i8 *)A(NEAR(AD(x_entryadr), x_g_index3))) = x_g_byte);
                }
            }
            ({ i8 r28_ = x_readbyte(); x_g_byte = r28_; });
            if ((i16)((i16)(x_g_byte) == 2)) {
                {
                    ({ u16 r29_ = (u16)(x_readbyte()); x_relno = r29_; });
                    ({ i16 r31_ = 255; u16 *l30_ = &x_relno; *l30_ = (u16)(*l30_ & 255); });
                    (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (u16)(x_relno * 89)));
                    (x_carry = 0);
                    for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_entryseg), x_g_index3)))));
                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_index3)))));
                            (x_itemp = (u16)((u16)((u16)(x_itemp & 255) + (u16)(x_itemp2 & 255)) + x_carry));
                            ((*(i8 *)A(NEAR(AD(x_entryseg), x_g_index3))) = (i8)(x_itemp));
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
                    for ((x_g_index3 = 0); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_entryadr), x_g_index3)))));
                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                            (x_itemp = (u16)((u16)((u16)(x_itemp & 255) + (u16)(x_itemp2 & 255)) + x_carry));
                            ((*(i8 *)A(NEAR(AD(x_entryadr), x_g_index3))) = (i8)(x_itemp));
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
            if ((i16)((i16)((i16)((i16)((i16)((i16)(x_outfmt == 2) || (i16)(x_outfmt == 3)) || (i16)(x_outfmt == 7)) || (i16)(x_outfmt == 4)) || (i16)(x_outfmt == 5)) || (i16)(x_outfmt == 6))) {
                {
                    (x_hasentry = 1);
                }
            }
            break;
            case 8:;
            ({ i8 r32_ = x_readbyte(); x_dirpage = r32_; });
            break;
            case 9:;
            if ((i16)((i16)((i16)(x_outfmt == 4) || (i16)(x_outfmt == 5)) || (i16)(x_outfmt == 6))) {
                {
                    (x_g_ptr = x_codebuf);
                    (x_fromrec = 1);
                    while ((i16)(x_g_ptr != x_codeend)) {
                        {
                            x_outcode((i8)((i16)((*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))))));
                        }
                    }
                    (x_fromrec = 0);
                    (x_codeend = x_codebuf);
                    (x_hexend = 1);
                    x_outcode(0);
                    ({ i8 r33_ = (x_ishead = 1); x_g_byte = r33_; });
                    while ((i16)((i16)(x_g_byte) != 0)) {
                        {
                            ({ i8 r34_ = x_readbyte(); x_g_byte = r34_; });
                            if ((i16)((i16)(x_g_byte) != 0)) {
                                {
                                    x_outcode((i8)((i16)(x_g_byte)));
                                }
                            }
                        }
                    }
                    (x_hexend = 1);
                    x_outcode(0);
                    (x_ishead = 0);
                }
            }
            else {
                {
                    (x_g_byte = 1);
                    while ((i16)((i16)(x_g_byte) != 0)) {
                        {
                            ({ i8 r35_ = x_readbyte(); x_g_byte = r35_; });
                        }
                    }
                }
            }
            break;
            case 10:;
            (x_g_count = 0);
            while ((i16)((i16)(({ i8 r36_ = x_readbyte(); x_g_byte = r36_; })) != 0)) {
                {
                    ((*(i8 *)A(NEAR(AD(x_relname), x_g_count))) = x_g_byte);
                    ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            ((*(i8 *)A(NEAR(AD(x_relname), x_g_count))) = 0);
            ({ i16 r37_ = x_openraw(AD(x_relname), 2); x_relfd = r37_; });
            if ((i16)(x_relfd == (-1))) {
                {
                    (x_g_index3 = 0);
                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgnolst), x_g_index3)))) != 0)) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgnolst), x_g_index3))));
                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    (x_g_index3 = 0);
                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    ((*(i8 *)A(x_lineptr)) = 0);
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            else {
                {
                    (x_lstreloc = 1);
                }
            }
            break;
            case 13:;
            for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r38_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_posbyte), x_g_count))) = r38_; });
                }
            }
            (x_lstadr = 0);
            for ((x_g_count = 3); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_posbyte), x_g_count)))));
                    ({ i16 r40_ = 255; u16 *l39_ = &x_itemp; *l39_ = (u16)(*l39_ & 255); });
                    ({ i16 r42_ = 8; i32 *l41_ = &x_lstadr; *l41_ = SHL_i32(*l41_, (u16)(r42_)); });
                    ({ u16 r44_ = x_itemp; i32 *l43_ = &x_lstadr; *l43_ = (i32)(*l43_ | (i32)(r44_)); });
                }
            }
            if ((i16)((i16)(x_lstreloc) != 0)) {
                {
                    ({ i32 r45_ = x_lseek(x_relfd, x_lstadr, 0); x_ltemp = r45_; });
                    if ((i16)(x_ltemp != x_lstadr)) {
                        {
                            (x_g_index3 = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3)))) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3))));
                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            (x_g_index3 = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(x_lineptr)) = 0);
                            x_lstline(x_linebuf);
                            (x_lineptr = x_linebuf);
                            x_close(x_relfd);
                            (x_lstreloc = 0);
                            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    else {
                        {
                            (x_g_index3 = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgmoved), x_g_index3)))) != 0)) {
                                {
                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ({ i16 r46_ = (i16)x_write(x_relfd, AD(x_msgmoved), (u16)(x_g_index3)); x_g_count = r46_; });
                            if ((i16)(x_g_count != x_g_index3)) {
                                {
                                    (x_g_index3 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3))));
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    (x_g_index3 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(x_lineptr)) = 0);
                                    x_lstline(x_linebuf);
                                    (x_lineptr = x_linebuf);
                                    x_close(x_relfd);
                                    (x_lstreloc = 0);
                                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                        }
                    }
                }
            }
            break;
            case 12:;
            for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r47_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_posbyte), x_g_count))) = r47_; });
                }
            }
            (x_lstadr = 0);
            for ((x_g_count = 3); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_posbyte), x_g_count)))));
                    ({ i16 r49_ = 255; u16 *l48_ = &x_itemp; *l48_ = (u16)(*l48_ & 255); });
                    ({ i16 r51_ = 8; i32 *l50_ = &x_lstadr; *l50_ = SHL_i32(*l50_, (u16)(r51_)); });
                    ({ u16 r53_ = x_itemp; i32 *l52_ = &x_lstadr; *l52_ = (i32)(*l52_ | (i32)(r53_)); });
                }
            }
            if ((i16)((i16)(x_lstreloc) != 0)) {
                {
                    ({ i32 r54_ = x_lseek(x_relfd, x_lstadr, 0); x_ltemp = r54_; });
                    if ((i16)(x_ltemp != x_lstadr)) {
                        {
                            (x_g_index3 = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3)))) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3))));
                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            (x_g_index3 = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(x_lineptr)) = 0);
                            x_lstline(x_linebuf);
                            (x_lineptr = x_linebuf);
                            x_close(x_relfd);
                            (x_lstreloc = 0);
                            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    else {
                        {
                            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
                            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_relsect, 34)))) & 2) != 0)) {
                                {
                                    (x_g_index3 = (i16)(x_segdigs - 1));
                                    ({ i16 r55_ = (i16)((x_carry = 0)); x_borrow = r55_; });
                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != x_segbytes); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_count3)))));
                                            ({ i16 r57_ = 255; u16 *l56_ = &x_itemp; *l56_ = (u16)(*l56_ & 255); });
                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 45), x_g_count3)))));
                                            ({ i16 r59_ = 255; u16 *l58_ = &x_itemp2; *l58_ = (u16)(*l58_ & 255); });
                                            ({ u16 r61_ = (u16)(x_itemp2 + x_carry); u16 *l60_ = &x_itemp; *l60_ = (u16)(*l60_ + r61_); });
                                            if ((i16)!((u16)(x_itemp & 256))) {
                                                {
                                                    (x_carry = 0);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_carry = 1);
                                                }
                                            }
                                            if ((i16)(x_outfmt == 1)) {
                                                {
                                                    (x_itemp3 = (u16)((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectaddr), (x_cursec) * 10)))), x_g_count3)))));
                                                }
                                            }
                                            else {
                                                {
                                                    (x_itemp3 = (u16)((*(i8 *)A(NEAR(AD(x_hexseg), x_g_count3)))));
                                                }
                                            }
                                            ({ i16 r63_ = 255; u16 *l62_ = &x_itemp3; *l62_ = (u16)(*l62_ & 255); });
                                            (x_itemp4 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 57), x_g_count3)))));
                                            ({ i16 r65_ = 255; u16 *l64_ = &x_itemp4; *l64_ = (u16)(*l64_ & 255); });
                                            (x_itemp3 = (u16)((u16)(x_itemp3 - x_itemp4) - (u16)(x_borrow)));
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
                                            ({ u16 r67_ = x_itemp3; u16 *l66_ = &x_itemp; *l66_ = (u16)(*l66_ + r67_); });
                                            (x_g_byte = (i8)(x_itemp));
                                            (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                            ({ i8 *l68_ = &(*(i8 *)A(NEAR(AD(l_value), ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })))); i8 r69_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l68_ = r69_; });
                                            ({ i8 *l70_ = &(*(i8 *)A(NEAR(AD(l_value), ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })))); i8 r71_ = x_hexchar((i8)((i16)(x_g_byte2))); *l70_ = r71_; });
                                        }
                                    }
                                    if ((i16)(x_segdigs != 0)) {
                                        {
                                            ((*(i8 *)A(NEAR(AD(l_value), x_segdigs))) = 58);
                                            (x_g_index3 = (i16)(x_segdigs + x_adrdigs));
                                        }
                                    }
                                    else {
                                        {
                                            (x_g_index3 = (i16)(x_adrdigs - 1));
                                        }
                                    }
                                    ({ i16 r72_ = (i16)((x_carry = 0)); x_borrow = r72_; });
                                    for ((x_g_count3 = 0); (i16)(x_g_count3 != x_addrlen); ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                        {
                                            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_count3)))));
                                            ({ i16 r74_ = 255; u16 *l73_ = &x_itemp; *l73_ = (u16)(*l73_ & 255); });
                                            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 35), x_g_count3)))));
                                            ({ i16 r76_ = 255; u16 *l75_ = &x_itemp2; *l75_ = (u16)(*l75_ & 255); });
                                            ({ u16 r78_ = (u16)(x_itemp2 + x_carry); u16 *l77_ = &x_itemp; *l77_ = (u16)(*l77_ + r78_); });
                                            if ((i16)!((u16)(x_itemp & 256))) {
                                                {
                                                    (x_carry = 0);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_carry = 1);
                                                }
                                            }
                                            if ((i16)(x_outfmt == 1)) {
                                                {
                                                    (x_itemp3 = (u16)((*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectaddr), (x_cursec) * 10)))), x_g_count3)))));
                                                }
                                            }
                                            else {
                                                {
                                                    (x_itemp3 = (u16)((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3)))));
                                                }
                                            }
                                            ({ i16 r80_ = 255; u16 *l79_ = &x_itemp3; *l79_ = (u16)(*l79_ & 255); });
                                            (x_itemp4 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 47), x_g_count3)))));
                                            ({ i16 r82_ = 255; u16 *l81_ = &x_itemp4; *l81_ = (u16)(*l81_ & 255); });
                                            (x_itemp3 = (u16)((u16)(x_itemp3 - x_itemp4) - (u16)(x_borrow)));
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
                                            ({ u16 r84_ = x_itemp3; u16 *l83_ = &x_itemp; *l83_ = (u16)(*l83_ + r84_); });
                                            (x_g_byte = (i8)(x_itemp));
                                            (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                            ({ i8 *l85_ = &(*(i8 *)A(NEAR(AD(l_value), ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })))); i8 r86_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l85_ = r86_; });
                                            ({ i8 *l87_ = &(*(i8 *)A(NEAR(AD(l_value), ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })))); i8 r88_ = x_hexchar((i8)((i16)(x_g_byte2))); *l87_ = r88_; });
                                        }
                                    }
                                    if ((i16)(x_segdigs == 0)) {
                                        {
                                            (x_g_index3 = x_adrdigs);
                                        }
                                    }
                                    else {
                                        {
                                            (x_g_index3 = (i16)((i16)(x_segdigs + x_adrdigs) + 1));
                                        }
                                    }
                                }
                            }
                            else {
                                {
                                    (x_g_index3 = 0);
                                    (x_g_count3 = (i16)(x_segbytes - 1));
                                    while ((i16)(x_g_count3 != (-1))) {
                                        {
                                            if ((i16)(x_outfmt == 1)) {
                                                {
                                                    (x_g_byte = (*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectaddr), (x_cursec) * 10)))), x_g_count3))));
                                                }
                                            }
                                            else {
                                                {
                                                    (x_g_byte = (*(i8 *)A(NEAR(AD(x_hexseg), x_g_count3))));
                                                }
                                            }
                                            (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                            ({ i8 *l89_ = &(*(i8 *)A(NEAR(AD(l_value), ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r90_ = x_hexchar((i8)((i16)(x_g_byte2))); *l89_ = r90_; });
                                            ({ i8 *l91_ = &(*(i8 *)A(NEAR(AD(l_value), ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r92_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l91_ = r92_; });
                                            ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                        }
                                    }
                                    if ((i16)(x_segdigs != 0)) {
                                        {
                                            ((*(i8 *)A(NEAR(AD(l_value), ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 58);
                                        }
                                    }
                                    (x_g_count3 = (i16)(x_addrlen - 1));
                                    while ((i16)(x_g_count3 != (-1))) {
                                        {
                                            if ((i16)(x_outfmt == 1)) {
                                                {
                                                    (x_g_byte = (*(i8 *)A(NEAR(AD((*(i8 (*)[10])A(NEAR(AD(x_sectaddr), (x_cursec) * 10)))), x_g_count3))));
                                                }
                                            }
                                            else {
                                                {
                                                    (x_g_byte = (*(i8 *)A(NEAR(AD(x_hexaddr), x_g_count3))));
                                                }
                                            }
                                            (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                            ({ i8 *l93_ = &(*(i8 *)A(NEAR(AD(l_value), ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r94_ = x_hexchar((i8)((i16)(x_g_byte2))); *l93_ = r94_; });
                                            ({ i8 *l95_ = &(*(i8 *)A(NEAR(AD(l_value), ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r96_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l95_ = r96_; });
                                            ({ i16 *v_ = &x_g_count3; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                                        }
                                    }
                                }
                            }
                            ({ i16 r97_ = (i16)x_write(x_relfd, AD(l_value), (u16)(x_g_index3)); x_g_count = r97_; });
                            if ((i16)(x_g_count != x_g_index3)) {
                                {
                                    (x_g_index3 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3))));
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    (x_g_index3 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(x_lineptr)) = 0);
                                    x_lstline(x_linebuf);
                                    (x_lineptr = x_linebuf);
                                    x_close(x_relfd);
                                    (x_lstreloc = 0);
                                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                        }
                    }
                }
            }
            break;
            case 11:;
            for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r98_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_posbyte), x_g_count))) = r98_; });
                }
            }
            ({ u16 r99_ = (u16)(x_readbyte()); x_itemp = r99_; });
            ({ i16 r101_ = 255; u16 *l100_ = &x_itemp; *l100_ = (u16)(*l100_ & 255); });
            (x_lstoff = (i16)(x_itemp));
            (x_lstadr = 0);
            for ((x_g_count = 3); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_posbyte), x_g_count)))));
                    ({ i16 r103_ = 255; u16 *l102_ = &x_itemp; *l102_ = (u16)(*l102_ & 255); });
                    ({ i16 r105_ = 8; i32 *l104_ = &x_lstadr; *l104_ = SHL_i32(*l104_, (u16)(r105_)); });
                    ({ u16 r107_ = x_itemp; i32 *l106_ = &x_lstadr; *l106_ = (i32)(*l106_ | (i32)(r107_)); });
                }
            }
            if ((i16)((i16)(x_lstreloc) != 0)) {
                {
                    ({ i32 r108_ = x_lseek(x_relfd, x_lstadr, 0); x_ltemp = r108_; });
                    if ((i16)(x_ltemp != x_lstadr)) {
                        {
                            (x_g_index3 = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3)))) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3))));
                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            (x_g_index3 = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(x_lineptr)) = 0);
                            x_lstline(x_linebuf);
                            (x_lineptr = x_linebuf);
                            x_close(x_relfd);
                            (x_lstreloc = 0);
                            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    else {
                        {
                            (x_g_byte = (*(i8 *)A(NEAR(AD(x_codelst), x_lstoff))));
                            (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                            ({ i8 r109_ = x_hexchar((i8)((i16)(x_g_byte2))); (*(i8 *)A(NEAR(AD(l_value), 0))) = r109_; });
                            ({ i8 r110_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); (*(i8 *)A(NEAR(AD(l_value), 1))) = r110_; });
                            ({ i16 r111_ = (i16)x_write(x_relfd, AD(l_value), 2); x_g_count = r111_; });
                            if ((i16)(x_g_count != 2)) {
                                {
                                    (x_g_index3 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3))));
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    (x_g_index3 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(x_lineptr)) = 0);
                                    x_lstline(x_linebuf);
                                    (x_lineptr = x_linebuf);
                                    x_close(x_relfd);
                                    (x_lstreloc = 0);
                                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                        }
                    }
                }
            }
            break;
            case 14:;
            for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r112_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_posbyte), x_g_count))) = r112_; });
                }
            }
            ({ u16 r113_ = (u16)(x_readbyte()); x_relno = r113_; });
            ({ i16 r115_ = 255; u16 *l114_ = &x_relno; *l114_ = (u16)(*l114_ & 255); });
            (x_lstadr = 0);
            for ((x_g_count = 3); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_posbyte), x_g_count)))));
                    ({ i16 r117_ = 255; u16 *l116_ = &x_itemp; *l116_ = (u16)(*l116_ & 255); });
                    ({ i16 r119_ = 8; i32 *l118_ = &x_lstadr; *l118_ = SHL_i32(*l118_, (u16)(r119_)); });
                    ({ u16 r121_ = x_itemp; i32 *l120_ = &x_lstadr; *l120_ = (i32)(*l120_ | (i32)(r121_)); });
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != x_segbytes); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r122_ = x_readbyte(); (*(i8 *)A(NEAR(AD(l_seg), x_g_count))) = r122_; });
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != x_addrlen); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r123_ = x_readbyte(); (*(i8 *)A(NEAR(AD(l_value), x_g_count))) = r123_; });
                }
            }
            if ((i16)((i16)(x_lstreloc) != 0)) {
                {
                    ({ i32 r124_ = x_lseek(x_relfd, x_lstadr, 0); x_ltemp = r124_; });
                    if ((i16)(x_ltemp != x_lstadr)) {
                        {
                            (x_g_index3 = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3)))) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3))));
                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            (x_g_index3 = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(x_lineptr)) = 0);
                            x_lstline(x_linebuf);
                            (x_lineptr = x_linebuf);
                            x_close(x_relfd);
                            (x_lstreloc = 0);
                            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    else {
                        {
                            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (u16)(x_relno * 89)));
                            (x_carry = 0);
                            for ((x_g_count = 0); (i16)(x_g_count != x_segbytes); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_count)))));
                                    ({ i16 r126_ = 255; u16 *l125_ = &x_itemp; *l125_ = (u16)(*l125_ & 255); });
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(l_seg), x_g_count)))));
                                    ({ i16 r128_ = 255; u16 *l127_ = &x_itemp2; *l127_ = (u16)(*l127_ & 255); });
                                    ({ u16 r130_ = (u16)(x_itemp2 + x_carry); u16 *l129_ = &x_itemp; *l129_ = (u16)(*l129_ + r130_); });
                                    if ((i16)!((u16)(x_itemp & 256))) {
                                        {
                                            (x_carry = 0);
                                        }
                                    }
                                    else {
                                        {
                                            (x_carry = 1);
                                        }
                                    }
                                    ((*(i8 *)A(NEAR(AD(l_seg), x_g_count))) = (i8)(x_itemp));
                                }
                            }
                            (x_carry = 0);
                            for ((x_g_count = 0); (i16)(x_g_count != x_addrlen); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_count)))));
                                    ({ i16 r132_ = 255; u16 *l131_ = &x_itemp; *l131_ = (u16)(*l131_ & 255); });
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(l_value), x_g_count)))));
                                    ({ i16 r134_ = 255; u16 *l133_ = &x_itemp2; *l133_ = (u16)(*l133_ & 255); });
                                    ({ u16 r136_ = (u16)(x_itemp2 + x_carry); u16 *l135_ = &x_itemp; *l135_ = (u16)(*l135_ + r136_); });
                                    if ((i16)!((u16)(x_itemp & 256))) {
                                        {
                                            (x_carry = 0);
                                        }
                                    }
                                    else {
                                        {
                                            (x_carry = 1);
                                        }
                                    }
                                    ((*(i8 *)A(NEAR(AD(l_value), x_g_count))) = (i8)(x_itemp));
                                }
                            }
                            (x_g_index = 0);
                            for ((x_g_count = 0); (i16)(x_g_count != x_segbytes); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_g_byte = (*(i8 *)A(NEAR(AD(l_seg), (i16)((i16)(x_segbytes - 1) - x_g_count)))));
                                    (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                    ({ i8 *l137_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r138_ = x_hexchar((i8)((i16)(x_g_byte2))); *l137_ = r138_; });
                                    ({ i8 *l139_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r140_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l139_ = r140_; });
                                }
                            }
                            if ((i16)(x_segbytes != 0)) {
                                {
                                    ((*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 58);
                                }
                            }
                            for ((x_g_count = 0); (i16)(x_g_count != x_addrlen); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_g_byte = (*(i8 *)A(NEAR(AD(l_value), (i16)((i16)(x_addrlen - 1) - x_g_count)))));
                                    (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                    if ((i16)(x_g_count == 2)) {
                                        {
                                            ((*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 32);
                                        }
                                    }
                                    ({ i8 *l141_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r142_ = x_hexchar((i8)((i16)(x_g_byte2))); *l141_ = r142_; });
                                    ({ i8 *l143_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r144_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l143_ = r144_; });
                                }
                            }
                            ({ i16 r145_ = (i16)x_write(x_relfd, AD(l_text), (u16)(x_g_index)); x_g_count = r145_; });
                            if ((i16)(x_g_count != x_g_index)) {
                                {
                                    (x_g_index3 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3))));
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    (x_g_index3 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(x_lineptr)) = 0);
                                    x_lstline(x_linebuf);
                                    (x_lineptr = x_linebuf);
                                    x_close(x_relfd);
                                    (x_lstreloc = 0);
                                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                        }
                    }
                }
            }
            break;
            case 17:;
            for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r146_ = x_readbyte(); (*(i8 *)A(NEAR(AD(x_posbyte), x_g_count))) = r146_; });
                }
            }
            ({ u16 r147_ = (u16)(x_readbyte()); x_relno = r147_; });
            ({ i16 r149_ = 255; u16 *l148_ = &x_relno; *l148_ = (u16)(*l148_ & 255); });
            (x_lstadr = 0);
            for ((x_g_count = 3); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_posbyte), x_g_count)))));
                    ({ i16 r151_ = 255; u16 *l150_ = &x_itemp; *l150_ = (u16)(*l150_ & 255); });
                    ({ i16 r153_ = 8; i32 *l152_ = &x_lstadr; *l152_ = SHL_i32(*l152_, (u16)(r153_)); });
                    ({ u16 r155_ = x_itemp; i32 *l154_ = &x_lstadr; *l154_ = (i32)(*l154_ | (i32)(r155_)); });
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != x_segbytes); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r156_ = x_readbyte(); (*(i8 *)A(NEAR(AD(l_seg), x_g_count))) = r156_; });
                }
            }
            for ((x_g_count = 0); (i16)(x_g_count != x_addrlen); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r157_ = x_readbyte(); (*(i8 *)A(NEAR(AD(l_value), x_g_count))) = r157_; });
                }
            }
            if ((i16)((i16)(x_lstreloc) != 0)) {
                {
                    ({ i32 r158_ = x_lseek(x_relfd, x_lstadr, 0); x_ltemp = r158_; });
                    if ((i16)(x_ltemp != x_lstadr)) {
                        {
                            (x_g_index3 = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3)))) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3))));
                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            (x_g_index3 = 0);
                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            ((*(i8 *)A(x_lineptr)) = 0);
                            x_lstline(x_linebuf);
                            (x_lineptr = x_linebuf);
                            x_close(x_relfd);
                            (x_lstreloc = 0);
                            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        }
                    }
                    else {
                        {
                            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (u16)(x_relno * 89)));
                            (x_carry = 0);
                            for ((x_g_count = 0); (i16)(x_g_count != x_segbytes); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_count)))));
                                    ({ i16 r160_ = 255; u16 *l159_ = &x_itemp; *l159_ = (u16)(*l159_ & 255); });
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(l_seg), x_g_count)))));
                                    ({ i16 r162_ = 255; u16 *l161_ = &x_itemp2; *l161_ = (u16)(*l161_ & 255); });
                                    ({ u16 r164_ = (u16)(x_itemp2 + x_carry); u16 *l163_ = &x_itemp; *l163_ = (u16)(*l163_ + r164_); });
                                    if ((i16)!((u16)(x_itemp & 256))) {
                                        {
                                            (x_carry = 0);
                                        }
                                    }
                                    else {
                                        {
                                            (x_carry = 1);
                                        }
                                    }
                                    ((*(i8 *)A(NEAR(AD(l_seg), x_g_count))) = (i8)(x_itemp));
                                }
                            }
                            (x_carry = 0);
                            for ((x_g_count = 0); (i16)(x_g_count != x_addrlen); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_count)))));
                                    ({ i16 r166_ = 255; u16 *l165_ = &x_itemp; *l165_ = (u16)(*l165_ & 255); });
                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(l_value), x_g_count)))));
                                    ({ i16 r168_ = 255; u16 *l167_ = &x_itemp2; *l167_ = (u16)(*l167_ & 255); });
                                    ({ u16 r170_ = (u16)(x_itemp2 + x_carry); u16 *l169_ = &x_itemp; *l169_ = (u16)(*l169_ + r170_); });
                                    if ((i16)!((u16)(x_itemp & 256))) {
                                        {
                                            (x_carry = 0);
                                        }
                                    }
                                    else {
                                        {
                                            (x_carry = 1);
                                        }
                                    }
                                    ((*(i8 *)A(NEAR(AD(l_value), x_g_count))) = (i8)(x_itemp));
                                }
                            }
                            (x_g_index = 0);
                            for ((x_g_count = 0); (i16)(x_g_count != x_segbytes); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_g_byte = (*(i8 *)A(NEAR(AD(l_seg), (i16)((i16)(x_segbytes - 1) - x_g_count)))));
                                    (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                    ({ i8 *l171_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r172_ = x_hexchar((i8)((i16)(x_g_byte2))); *l171_ = r172_; });
                                    ({ i8 *l173_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r174_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l173_ = r174_; });
                                }
                            }
                            if ((i16)(x_segbytes != 0)) {
                                {
                                    ((*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 58);
                                }
                            }
                            for ((x_g_count = 0); (i16)(x_g_count != x_addrlen); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (x_g_byte = (*(i8 *)A(NEAR(AD(l_value), (i16)((i16)(x_addrlen - 1) - x_g_count)))));
                                    (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                    switch (x_cputype) {
                                        {
                                            case 3:;
                                            case 10:;
                                            case 16:;
                                            case 19:;
                                            break;
                                        }
                                    }
                                    ({ i8 *l175_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r176_ = x_hexchar((i8)((i16)(x_g_byte2))); *l175_ = r176_; });
                                    ({ i8 *l177_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r178_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l177_ = r178_; });
                                }
                            }
                            ({ i16 r179_ = (i16)x_write(x_relfd, AD(l_text), (u16)(x_g_index)); x_g_count = r179_; });
                            if ((i16)(x_g_count != x_g_index)) {
                                {
                                    (x_g_index3 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3))));
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    (x_g_index3 = 0);
                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                        {
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                        }
                                    }
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                    ((*(i8 *)A(x_lineptr)) = 0);
                                    x_lstline(x_linebuf);
                                    (x_lineptr = x_linebuf);
                                    x_close(x_relfd);
                                    (x_lstreloc = 0);
                                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                }
                            }
                        }
                    }
                }
            }
            break;
            case 15:;
            ({ i32 r180_ = x_lseek(x_infd, 0, 1); l_savpos = r180_; });
            x_lseek(x_infd, (*(i32 *)A(NEAR(AD(x_allpos), (x_filenum) * 4))), 0);
            (l_stop = 0);
            while ((i16)(l_stop == 0)) {
                {
                    (i16)x_read(x_infd, AD(x_g_byte), 1);
                    switch ((i16)(x_g_byte)) {
                        {
                            case 7:;
                            switch (x_cputype) {
                                {
                                    case 7:;
                                    case 8:;
                                    case 9:;
                                    (x_srcread = 11);
                                    break;
                                    case 33:;
                                    case 24:;
                                    case 27:;
                                    case 2:;
                                    (x_srcread = 10);
                                    break;
                                    case 3:;
                                    case 10:;
                                    case 16:;
                                    case 19:;
                                    (x_srcread = 11);
                                    break;
                                    case 28:;
                                    (x_srcread = 13);
                                    break;
                                    default:;
                                    (x_srcread = 9);
                                    break;
                                }
                            }
                            (i16)x_read(x_infd, AD(x_g_byte2), 1);
                            x_lseek(x_infd, (i32)((i16)(x_srcread + (i16)(x_g_byte2))), 1);
                            break;
                            case 14:;
                            for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (i16)x_read(x_infd, AD(x_g_byte), 1);
                                    ((*(i8 *)A(NEAR(AD(x_posbyte), x_g_count))) = x_g_byte);
                                }
                            }
                            (i16)x_read(x_infd, AD(x_g_byte), 1);
                            (x_relno = (u16)(x_g_byte));
                            ({ i16 r182_ = 255; u16 *l181_ = &x_relno; *l181_ = (u16)(*l181_ & 255); });
                            (x_lstadr = 0);
                            for ((x_g_count = 3); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_posbyte), x_g_count)))));
                                    ({ i16 r184_ = 255; u16 *l183_ = &x_itemp; *l183_ = (u16)(*l183_ & 255); });
                                    ({ i16 r186_ = 8; i32 *l185_ = &x_lstadr; *l185_ = SHL_i32(*l185_, (u16)(r186_)); });
                                    ({ u16 r188_ = x_itemp; i32 *l187_ = &x_lstadr; *l187_ = (i32)(*l187_ | (i32)(r188_)); });
                                }
                            }
                            for ((x_g_count = 0); (i16)(x_g_count != x_segbytes); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (i16)x_read(x_infd, AD(x_g_byte), 1);
                                    ((*(i8 *)A(NEAR(AD(l_seg), x_g_count))) = x_g_byte);
                                }
                            }
                            for ((x_g_count = 0); (i16)(x_g_count != x_addrlen); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (i16)x_read(x_infd, AD(x_g_byte), 1);
                                    ((*(i8 *)A(NEAR(AD(l_value), x_g_count))) = x_g_byte);
                                }
                            }
                            if ((i16)((i16)(x_lstreloc) != 0)) {
                                {
                                    ({ i32 r189_ = x_lseek(x_relfd, x_lstadr, 0); x_ltemp = r189_; });
                                    if ((i16)(x_ltemp != x_lstadr)) {
                                        {
                                            (x_g_index3 = 0);
                                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3)))) != 0)) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3))));
                                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                }
                                            }
                                            (x_g_index3 = 0);
                                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                }
                                            }
                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                            ((*(i8 *)A(x_lineptr)) = 0);
                                            x_lstline(x_linebuf);
                                            (x_lineptr = x_linebuf);
                                            x_close(x_relfd);
                                            (x_lstreloc = 0);
                                            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                            (l_stop = 1);
                                        }
                                    }
                                    else {
                                        {
                                            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (u16)(x_relno * 89)));
                                            (x_carry = 0);
                                            for ((x_g_count = 0); (i16)(x_g_count != x_segbytes); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_count)))));
                                                    ({ i16 r191_ = 255; u16 *l190_ = &x_itemp; *l190_ = (u16)(*l190_ & 255); });
                                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(l_seg), x_g_count)))));
                                                    ({ i16 r193_ = 255; u16 *l192_ = &x_itemp2; *l192_ = (u16)(*l192_ & 255); });
                                                    ({ u16 r195_ = (u16)(x_itemp2 + x_carry); u16 *l194_ = &x_itemp; *l194_ = (u16)(*l194_ + r195_); });
                                                    if ((i16)!((u16)(x_itemp & 256))) {
                                                        {
                                                            (x_carry = 0);
                                                        }
                                                    }
                                                    else {
                                                        {
                                                            (x_carry = 1);
                                                        }
                                                    }
                                                    ((*(i8 *)A(NEAR(AD(l_seg), x_g_count))) = (i8)(x_itemp));
                                                }
                                            }
                                            (x_carry = 0);
                                            for ((x_g_count = 0); (i16)(x_g_count != x_addrlen); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_count)))));
                                                    ({ i16 r197_ = 255; u16 *l196_ = &x_itemp; *l196_ = (u16)(*l196_ & 255); });
                                                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(AD(l_value), x_g_count)))));
                                                    ({ i16 r199_ = 255; u16 *l198_ = &x_itemp2; *l198_ = (u16)(*l198_ & 255); });
                                                    ({ u16 r201_ = (u16)(x_itemp2 + x_carry); u16 *l200_ = &x_itemp; *l200_ = (u16)(*l200_ + r201_); });
                                                    if ((i16)!((u16)(x_itemp & 256))) {
                                                        {
                                                            (x_carry = 0);
                                                        }
                                                    }
                                                    else {
                                                        {
                                                            (x_carry = 1);
                                                        }
                                                    }
                                                    ((*(i8 *)A(NEAR(AD(l_value), x_g_count))) = (i8)(x_itemp));
                                                }
                                            }
                                            (x_g_index = 0);
                                            for ((x_g_count = 0); (i16)(x_g_count != x_segbytes); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    (x_g_byte = (*(i8 *)A(NEAR(AD(l_seg), (i16)((i16)(x_segbytes - 1) - x_g_count)))));
                                                    (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                                    ({ i8 *l202_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r203_ = x_hexchar((i8)((i16)(x_g_byte2))); *l202_ = r203_; });
                                                    ({ i8 *l204_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r205_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l204_ = r205_; });
                                                }
                                            }
                                            if ((i16)(x_segbytes != 0)) {
                                                {
                                                    ((*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 58);
                                                }
                                            }
                                            else {
                                                {
                                                    ((*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 32);
                                                }
                                            }
                                            for ((x_g_count = 0); (i16)(x_g_count != x_addrlen); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    (x_g_byte = (*(i8 *)A(NEAR(AD(l_value), (i16)((i16)(x_addrlen - 1) - x_g_count)))));
                                                    (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                                    ({ i8 *l206_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r207_ = x_hexchar((i8)((i16)(x_g_byte2))); *l206_ = r207_; });
                                                    ({ i8 *l208_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r209_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l208_ = r209_; });
                                                }
                                            }
                                            ({ i16 r210_ = (i16)x_write(x_relfd, AD(l_text), (u16)(x_g_index)); x_g_count = r210_; });
                                            if ((i16)(x_g_count != x_g_index)) {
                                                {
                                                    (x_g_index3 = 0);
                                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3)))) != 0)) {
                                                        {
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3))));
                                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                        }
                                                    }
                                                    (x_g_index3 = 0);
                                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                                        {
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                        }
                                                    }
                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                                    ((*(i8 *)A(x_lineptr)) = 0);
                                                    x_lstline(x_linebuf);
                                                    (x_lineptr = x_linebuf);
                                                    x_close(x_relfd);
                                                    (x_lstreloc = 0);
                                                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                    (l_stop = 1);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                            case 16:;
                            for ((x_g_count = 0); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    (i16)x_read(x_infd, AD(x_g_byte), 1);
                                    ((*(i8 *)A(NEAR(AD(x_posbyte), x_g_count))) = x_g_byte);
                                }
                            }
                            (i16)x_read(x_infd, AD(x_g_byte), 1);
                            (x_relno = (u16)(x_g_byte));
                            ({ i16 r212_ = 255; u16 *l211_ = &x_relno; *l211_ = (u16)(*l211_ & 255); });
                            (x_lstadr = 0);
                            for ((x_g_count = 3); (i16)(x_g_count != (-1)); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; })) {
                                {
                                    (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_posbyte), x_g_count)))));
                                    ({ i16 r214_ = 255; u16 *l213_ = &x_itemp; *l213_ = (u16)(*l213_ & 255); });
                                    ({ i16 r216_ = 8; i32 *l215_ = &x_lstadr; *l215_ = SHL_i32(*l215_, (u16)(r216_)); });
                                    ({ u16 r218_ = x_itemp; i32 *l217_ = &x_lstadr; *l217_ = (i32)(*l217_ | (i32)(r218_)); });
                                }
                            }
                            (i16)x_read(x_infd, AD(l_name), 32);
                            ({ i16 r219_ = x_lookup(AD(l_name)); x_g_index3 = r219_; });
                            if ((i16)(x_g_index3 != 0)) {
                                {
                                    x_relsym();
                                    if ((i16)((i16)(x_lstreloc) != 0)) {
                                        {
                                            ({ i32 r220_ = x_lseek(x_relfd, x_lstadr, 0); x_ltemp = r220_; });
                                            if ((i16)(x_ltemp != x_lstadr)) {
                                                {
                                                    (x_g_index3 = 0);
                                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3)))) != 0)) {
                                                        {
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgseek), x_g_index3))));
                                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                        }
                                                    }
                                                    (x_g_index3 = 0);
                                                    while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                                        {
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                                            ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                        }
                                                    }
                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                                    ((*(i8 *)A(x_lineptr)) = 0);
                                                    x_lstline(x_linebuf);
                                                    (x_lineptr = x_linebuf);
                                                    x_close(x_relfd);
                                                    (x_lstreloc = 0);
                                                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                    (l_stop = 1);
                                                }
                                            }
                                            else {
                                                {
                                                    (x_g_index = 0);
                                                    for ((x_g_count = 0); (i16)(x_g_count != x_segbytes); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                        {
                                                            (x_g_byte = (*(i8 *)A(NEAR(NEAR(NEAR(NEAR(x_cursym, 42), x_segbytes), -1), -(x_g_count)))));
                                                            (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                                            ({ i8 *l221_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r222_ = x_hexchar((i8)((i16)(x_g_byte2))); *l221_ = r222_; });
                                                            ({ i8 *l223_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r224_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l223_ = r224_; });
                                                        }
                                                    }
                                                    if ((i16)(x_segbytes != 0)) {
                                                        {
                                                            ((*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 58);
                                                        }
                                                    }
                                                    for ((x_g_count = 0); (i16)(x_g_count != x_addrlen); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                        {
                                                            (x_g_byte = (*(i8 *)A(NEAR(NEAR(NEAR(NEAR(x_cursym, 32), x_addrlen), -1), -(x_g_count)))));
                                                            (x_g_byte2 = (i8)((i16)(SHR_i16(x_g_byte, (u16)(4)) & 15)));
                                                            ({ i8 *l225_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r226_ = x_hexchar((i8)((i16)(x_g_byte2))); *l225_ = r226_; });
                                                            ({ i8 *l227_ = &(*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))); i8 r228_ = x_hexchar((i8)((i16)((i16)(x_g_byte) & 15))); *l227_ = r228_; });
                                                        }
                                                    }
                                                    while ((i16)(x_g_index < 8)) {
                                                        {
                                                            ((*(i8 *)A(NEAR(AD(l_text), ({ i16 *v_ = &x_g_index; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })))) = 32);
                                                        }
                                                    }
                                                    ({ i16 r229_ = (i16)x_write(x_relfd, AD(l_text), (u16)(x_g_index)); x_g_count = r229_; });
                                                    if ((i16)(x_g_count != x_g_index)) {
                                                        {
                                                            (x_g_index3 = 0);
                                                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3)))) != 0)) {
                                                                {
                                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgupd), x_g_index3))));
                                                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                                }
                                                            }
                                                            (x_g_index3 = 0);
                                                            while ((i16)((i16)((*(i8 *)A(NEAR(AD(x_relname), x_g_index3)))) != 0)) {
                                                                {
                                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_relname), x_g_index3))));
                                                                    ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                                }
                                                            }
                                                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                                                            ((*(i8 *)A(x_lineptr)) = 0);
                                                            x_lstline(x_linebuf);
                                                            (x_lineptr = x_linebuf);
                                                            x_close(x_relfd);
                                                            (x_lstreloc = 0);
                                                            ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                                                            (l_stop = 1);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                            default:;
                            (l_stop = 1);
                            break;
                        }
                    }
                }
            }
            x_lseek(x_infd, l_savpos, 0);
            break;
            case 126:;
            (x_g_ptr = x_codebuf);
            (x_fromrec = 1);
            while ((i16)(x_g_ptr != x_codeend)) {
                {
                    x_outcode((i8)((i16)((*(i8 *)A(x_g_ptr)))));
                    ({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; });
                }
            }
            (x_fromrec = 0);
            (x_codeend = x_codebuf);
            if ((i16)(x_outfmt == 1)) {
                {
                    (x_codedone = 1);
                    x_outcode(0);
                }
            }
            else {
                if ((i16)((i16)((i16)((i16)((i16)((i16)(x_outfmt == 2) || (i16)(x_outfmt == 3)) || (i16)(x_outfmt == 7)) || (i16)(x_outfmt == 4)) || (i16)(x_outfmt == 5)) || (i16)(x_outfmt == 6))) {
                    {
                        ({ i16 r230_ = (x_hexend = 1); x_atend = r230_; });
                        (x_nocode = 0);
                        x_outcode(0);
                        (x_atend = 0);
                        (x_codedone = 1);
                        if ((i16)(x_mapopen == 1)) {
                            {
                                x_putrec(4);
                                (x_borrow = 1);
                                for ((x_g_index4 = 0); (i16)(x_g_index4 != 10); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                    {
                                        (x_itemp = (u16)((*(i8 *)A(NEAR(AD(x_hexaddr), x_g_index4)))));
                                        ({ i16 r232_ = 255; u16 *l231_ = &x_itemp; *l231_ = (u16)(*l231_ & 255); });
                                        ({ i16 r234_ = x_borrow; u16 *l233_ = &x_itemp; *l233_ = (u16)(*l233_ - (u16)(r234_)); });
                                        ((*(i8 *)A(NEAR(AD(x_mapsize), x_g_index4))) = (i8)(x_itemp));
                                        if ((i16)((u16)(x_itemp & 256) == 256)) {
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
                                for ((x_g_index4 = 0); (i16)(x_g_index4 != x_outabyte); ({ i16 *v_ = &x_g_index4; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                    {
                                        x_putrec((i8)((i16)((*(i8 *)A(NEAR(AD(x_mapsize), (i16)((i16)(x_outabyte - 1) - x_g_index4)))))));
                                    }
                                }
                                (x_mapopen = 0);
                            }
                        }
                    }
                }
            }
            break;
            default:;
            x_printf(AD(t_rdcode_7), (const u16[]){(u16)((u32)(x_rectype)), 0, 0});
            goto L_bad;
            break;
            L_bad:;
            (x_wrerr = 1);
            goto L_done;
            break;
        }
    }
    L_done:;
    return x_wrerr;
    return 0;
}

void setup_rdcode(void)
{
    memcpy(&x_msgnolst, &first_msgnolst, sizeof first_msgnolst);
    memcpy(&x_msgseek, &first_msgseek, sizeof first_msgseek);
    memcpy(&x_msgupd, &first_msgupd, sizeof first_msgupd);
    memcpy(&x_msgmoved, &first_msgmoved, sizeof first_msgmoved);
}
