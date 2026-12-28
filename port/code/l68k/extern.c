// Made by port/translate.py from src/l68k/extern.c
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
DATA i8 t_extern_1[] = {85, 110, 114, 101, 115, 111, 108, 118, 101, 100, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 82, 101, 102, 101, 114, 101, 110, 99, 101, 32, 58, 32, 0};
DATA i8 t_extern_2[] = {10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 73, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_extern_3[] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 76, 97, 114, 103, 101, 114, 32, 84, 104, 97, 110, 32, 56, 32, 66, 105, 116, 115, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_4[] = {32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 58, 32, 0};
DATA i8 t_extern_5[] = {82, 101, 108, 97, 116, 105, 118, 101, 32, 67, 97, 108, 108, 47, 74, 117, 109, 112, 32, 84, 111, 32, 97, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 73, 110, 32, 97, 32, 68, 105, 102, 102, 101, 114, 101, 110, 116, 32, 83, 101, 103, 109, 101, 110, 116, 10, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_6[] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_7[] = {82, 101, 108, 97, 116, 105, 118, 101, 32, 82, 101, 102, 101, 114, 101, 110, 99, 101, 32, 84, 111, 32, 97, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 84, 111, 111, 32, 70, 97, 114, 32, 65, 119, 97, 121, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_8[] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 80, 97, 103, 101, 32, 48, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_9[] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 68, 105, 114, 101, 99, 116, 32, 80, 97, 103, 101, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_10[] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 76, 111, 119, 32, 51, 50, 107, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_11[] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 72, 105, 103, 104, 32, 51, 50, 107, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_12[] = {76, 111, 119, 32, 56, 32, 66, 105, 116, 115, 32, 111, 102, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 83, 101, 103, 109, 101, 110, 116, 32, 78, 111, 116, 32, 61, 32, 48, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_13[] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 76, 111, 119, 32, 54, 52, 107, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_14[] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 67, 97, 108, 108, 47, 74, 117, 109, 112, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 66, 111, 117, 110, 100, 115, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 32, 32, 58, 32, 0};
DATA i8 t_extern_15[] = {32, 32, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_16[] = {32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 32, 32, 58, 32, 0};
DATA i8 t_extern_17[] = {32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 58, 32, 0};
DATA i8 t_extern_18[] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 74, 117, 109, 112, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 66, 111, 117, 110, 100, 115, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 32, 32, 58, 32, 0};
DATA i8 t_extern_19[] = {72, 105, 103, 104, 32, 66, 121, 116, 101, 32, 111, 102, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 74, 117, 109, 112, 32, 77, 117, 115, 116, 32, 66, 101, 32, 49, 70, 32, 72, 101, 120, 97, 100, 101, 99, 105, 109, 97, 108, 46, 32, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 32, 32, 58, 32, 0};
DATA i8 t_extern_20[] = {72, 105, 103, 104, 32, 66, 121, 116, 101, 32, 111, 102, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 74, 117, 109, 112, 32, 77, 117, 115, 116, 32, 66, 101, 32, 70, 70, 32, 72, 101, 120, 97, 100, 101, 99, 105, 109, 97, 108, 46, 32, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 32, 32, 58, 32, 0};
DATA i8 t_extern_21[] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 65, 100, 100, 114, 101, 115, 115, 97, 98, 108, 101, 32, 66, 105, 116, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 65, 98, 111, 118, 101, 32, 49, 50, 55, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
DATA i8 t_extern_22[] = {37, 100, 10, 0};
DATA i8 t_extern_23[] = {85, 110, 107, 110, 111, 119, 110, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 82, 101, 99, 111, 114, 100, 32, 84, 121, 112, 101, 32, 58, 32, 37, 100, 10, 0};
extern i8 x_xunres[33];
static const i8 first_xunres[33] = {85, 110, 114, 101, 115, 111, 108, 118, 101, 100, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 82, 101, 102, 101, 114, 101, 110, 99, 101, 32, 58, 32, 0};
extern i8 x_xunfile[34];
static const i8 first_xunfile[34] = {10, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 73, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_xmsg8[69];
static const i8 first_xmsg8[69] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 76, 97, 114, 103, 101, 114, 32, 84, 104, 97, 110, 32, 56, 32, 66, 105, 116, 115, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_xname[29];
static const i8 first_xname[29] = {32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 58, 32, 0};
extern i8 x_xmsgseg2[85];
static const i8 first_xmsgseg2[85] = {82, 101, 108, 97, 116, 105, 118, 101, 32, 67, 97, 108, 108, 47, 74, 117, 109, 112, 32, 84, 111, 32, 97, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 73, 110, 32, 97, 32, 68, 105, 102, 102, 101, 114, 101, 110, 116, 32, 83, 101, 103, 109, 101, 110, 116, 10, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_xextfile[21];
static const i8 first_xextfile[21] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_xmsgfar[80];
static const i8 first_xmsgfar[80] = {82, 101, 108, 97, 116, 105, 118, 101, 32, 82, 101, 102, 101, 114, 101, 110, 99, 101, 32, 84, 111, 32, 97, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 84, 111, 111, 32, 70, 97, 114, 32, 65, 119, 97, 121, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_xmsgpg0[74];
static const i8 first_xmsgpg0[74] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 80, 97, 103, 101, 32, 48, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_xmsgdir[79];
static const i8 first_xmsgdir[79] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 68, 105, 114, 101, 99, 116, 32, 80, 97, 103, 101, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_xmsglo[75];
static const i8 first_xmsglo[75] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 76, 111, 119, 32, 51, 50, 107, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_xmsghi[76];
static const i8 first_xmsghi[76] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 72, 105, 103, 104, 32, 51, 50, 107, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_xmsgseg[79];
static const i8 first_xmsgseg[79] = {76, 111, 119, 32, 56, 32, 66, 105, 116, 115, 32, 111, 102, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 83, 101, 103, 109, 101, 110, 116, 32, 78, 111, 116, 32, 61, 32, 48, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_xmsg64[75];
static const i8 first_xmsg64[75] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 68, 97, 116, 97, 32, 86, 97, 108, 117, 101, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 76, 111, 119, 32, 54, 52, 107, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_xmsgcall[75];
static const i8 first_xmsgcall[75] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 67, 97, 108, 108, 47, 74, 117, 109, 112, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 66, 111, 117, 110, 100, 115, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 32, 32, 58, 32, 0};
extern i8 x_xinfile[31];
static const i8 first_xinfile[31] = {32, 32, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_xsymname[31];
static const i8 first_xsymname[31] = {32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 78, 97, 109, 101, 32, 32, 32, 32, 32, 32, 32, 58, 32, 0};
extern i8 x_xline[31];
static const i8 first_xline[31] = {32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 58, 32, 0};
extern i8 x_xmsgjump[70];
static const i8 first_xmsgjump[70] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 74, 117, 109, 112, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 66, 111, 117, 110, 100, 115, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 32, 32, 58, 32, 0};
extern i8 x_xmsg1f[83];
static const i8 first_xmsg1f[83] = {72, 105, 103, 104, 32, 66, 121, 116, 101, 32, 111, 102, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 74, 117, 109, 112, 32, 77, 117, 115, 116, 32, 66, 101, 32, 49, 70, 32, 72, 101, 120, 97, 100, 101, 99, 105, 109, 97, 108, 46, 32, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 32, 32, 58, 32, 0};
extern i8 x_xmsgff[83];
static const i8 first_xmsgff[83] = {72, 105, 103, 104, 32, 66, 121, 116, 101, 32, 111, 102, 32, 69, 120, 116, 101, 114, 110, 97, 108, 32, 74, 117, 109, 112, 32, 77, 117, 115, 116, 32, 66, 101, 32, 70, 70, 32, 72, 101, 120, 97, 100, 101, 99, 105, 109, 97, 108, 46, 32, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 32, 32, 58, 32, 0};
extern i8 x_xmsgbit[75];
static const i8 first_xmsgbit[75] = {69, 120, 116, 101, 114, 110, 97, 108, 32, 65, 100, 100, 114, 101, 115, 115, 97, 98, 108, 101, 32, 66, 105, 116, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 65, 98, 111, 118, 101, 32, 49, 50, 55, 46, 10, 32, 32, 32, 71, 108, 111, 98, 97, 108, 32, 83, 121, 109, 98, 111, 108, 32, 70, 105, 108, 101, 110, 97, 109, 101, 32, 58, 32, 0};
extern i8 x_fmtxline[4];
static const i8 first_fmtxline[4] = {37, 100, 10, 0};

i16 x_relextrn(void)
{
    ({ u16 r1_ = (u16)(x_readbyte()); x_itemp = r1_; });
    ({ i16 r3_ = 255; u16 *l2_ = &x_itemp; *l2_ = (u16)(*l2_ & 255); });
    ({ u16 r4_ = (u16)(x_readbyte()); x_itemp2 = r4_; });
    ({ i16 r6_ = 255; u16 *l5_ = &x_itemp2; *l5_ = (u16)(*l5_ & 255); });
    ({ u16 r8_ = SHL_u16(x_itemp2, (u16)(8)); u16 *l7_ = &x_itemp; *l7_ = (u16)(*l7_ | r8_); });
    (x_extp = NEAR(x_extlist, (u16)(x_itemp * 59)));
    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 32) != 0)) {
        {
            (x_cursym = x_extp);
        }
    }
    else {
        if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) != 0)) {
            {
                (x_cursym = AD(x_nosym));
            }
        }
        else {
            {
                (x_g_ptr = x_extp);
                for ((x_g_index3 = 0); (i16)(x_g_index3 != 59); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                    {
                        ({ i8 r9_ = (*(i8 *)A(({ ptr *v_ = &x_g_ptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))); (*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3))) = r9_; });
                    }
                }
                ((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3))) = 0);
                ({ i16 r10_ = x_lookup(AD(x_cmdline)); x_g_index3 = r10_; });
                if ((i16)(x_g_index3 == 1)) {
                    {
                        x_relsym();
                        for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(NEAR(NEAR(x_extp, 42), x_g_index3))) = (*(i8 *)A(NEAR(NEAR(x_cursym, 42), x_g_index3))));
                            }
                        }
                        for ((x_g_index3 = 0); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(NEAR(NEAR(x_extp, 32), x_g_index3))) = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))));
                            }
                        }
                        ((*(i8 *)A(NEAR(x_extp, 58))) = (*(i8 *)A(NEAR(x_cursym, 58))));
                        ((*(i8 *)A(NEAR(x_extp, 48))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) | 32)));
                        ((*(i8 *)A(NEAR(x_extp, 45))) = (*(i8 *)A(NEAR(x_cursym, 45))));
                    }
                }
                else {
                    {
                        for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xunres), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xunres), x_g_index3))));
                            }
                        }
                        for ((x_g_index3 = 0); (i16)((i16)(x_g_index3 != 32) && (i16)((i16)((*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3)))) != 0)); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_cmdline), x_g_index3))));
                            }
                        }
                        for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xunfile), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                            {
                                ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xunfile), x_g_index3))));
                            }
                        }
                        x_putfname(x_filenum);
                        ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                        ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                        ((*(i8 *)A(x_lineptr)) = 0);
                        x_lstline(x_linebuf);
                        (x_lineptr = x_linebuf);
                        ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                        ((*(i8 *)A(NEAR(x_extp, 48))) = (i8)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) | 128)));
                        (x_cursym = AD(x_nosym));
                    }
                }
            }
        }
    }
    ({ i16 r11_ = (i16)(x_readbyte()); x_codeoff = r11_; });
    ({ i16 r13_ = 255; i16 *l12_ = &x_codeoff; *l12_ = (i16)(*l12_ & r13_); });
    ({ i16 r14_ = (i16)((i16)(x_readbyte()) & 255); x_g_index3 = r14_; });
    (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (u16)(x_relno * 89)));
    switch (x_g_index3) {
        {
            case 24:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r16_ = 255; u16 *l15_ = &x_itemp; *l15_ = (u16)(*l15_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r18_ = 255; u16 *l17_ = &x_itemp2; *l17_ = (u16)(*l17_ & 255); });
            ({ u16 r20_ = x_itemp2; u16 *l19_ = &x_itemp; *l19_ = (u16)(*l19_ + r20_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            (x_g_byte = 0);
            for ((x_g_index3 = 1); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    ({ i8 r22_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l21_ = &x_g_byte; *l21_ = (i8)((i16)((i16)(*l21_) | (i16)(r22_))); });
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
                {
                    if ((i16)((i16)((u16)(x_itemp & 65408) != 0) || (i16)((i16)(x_g_byte) != 0))) {
                        {
                            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgbit), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgbit), x_g_index3))));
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
            break;
            case 18:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r24_ = 255; u16 *l23_ = &x_itemp; *l23_ = (u16)(*l23_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r26_ = 255; u16 *l25_ = &x_itemp2; *l25_ = (u16)(*l25_ & 255); });
            ({ u16 r28_ = x_itemp2; u16 *l27_ = &x_itemp; *l27_ = (u16)(*l27_ + r28_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_itemp));
            (x_g_byte = 0);
            (x_g_byte2 = (-1));
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), -1)))) & 128) == 0)) {
                {
                    for ((x_g_index3 = 1); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r30_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l29_ = &x_g_byte; *l29_ = (i8)((i16)((i16)(*l29_) | (i16)(r30_))); });
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_index3 = 1); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r32_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l31_ = &x_g_byte2; *l31_ = (i8)((i16)((i16)(*l31_) & (i16)(r32_))); });
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
                {
                    if ((i16)((i16)((i16)((u16)(x_itemp & 65280) != 0) || (i16)((i16)(x_g_byte) != 0)) || (i16)((i16)((i16)(x_g_byte2) & 255) != 255))) {
                        {
                            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsg8), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsg8), x_g_index3))));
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
            break;
            case 19:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r34_ = 255; u16 *l33_ = &x_itemp; *l33_ = (u16)(*l33_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 42)))));
            ({ i16 r36_ = 255; u16 *l35_ = &x_itemp2; *l35_ = (u16)(*l35_ & 255); });
            ({ u16 r38_ = x_itemp2; u16 *l37_ = &x_itemp; *l37_ = (u16)(*l37_ + r38_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)((u16)(x_itemp & 127)));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)((u16)(x_itemp & 127)));
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r40_ = 255; u16 *l39_ = &x_itemp; *l39_ = (u16)(*l39_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r42_ = 255; u16 *l41_ = &x_itemp2; *l41_ = (u16)(*l41_ & 255); });
            ({ u16 r44_ = x_itemp2; u16 *l43_ = &x_itemp; *l43_ = (u16)(*l43_ + r44_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            (x_g_byte = 0);
            (x_g_byte2 = (-1));
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), -1)))) & 128) == 0)) {
                {
                    for ((x_g_index3 = 1); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r46_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l45_ = &x_g_byte; *l45_ = (i8)((i16)((i16)(*l45_) | (i16)(r46_))); });
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_index3 = 1); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r48_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l47_ = &x_g_byte2; *l47_ = (i8)((i16)((i16)(*l47_) & (i16)(r48_))); });
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
                {
                    if ((i16)((i16)((i16)((u16)(x_itemp & 65280) != 0) || (i16)((i16)(x_g_byte) != 0)) || (i16)((i16)((i16)(x_g_byte2) & 255) != 255))) {
                        {
                            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgpg0), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgpg0), x_g_index3))));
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
            break;
            case 20:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r50_ = 255; u16 *l49_ = &x_itemp; *l49_ = (u16)(*l49_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 42)))));
            ({ i16 r52_ = 255; u16 *l51_ = &x_itemp2; *l51_ = (u16)(*l51_ & 255); });
            ({ u16 r54_ = x_itemp2; u16 *l53_ = &x_itemp; *l53_ = (u16)(*l53_ + r54_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)((u16)(x_itemp | 128)));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)((u16)(x_itemp | 128)));
            ({ i16 r56_ = 3; i16 *l55_ = &x_codeoff; *l55_ = (i16)(*l55_ + r56_); });
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r58_ = 255; u16 *l57_ = &x_itemp; *l57_ = (u16)(*l57_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
                    ({ i16 r60_ = 255; u16 *l59_ = &x_itemp2; *l59_ = (u16)(*l59_ & 255); });
                    ({ u16 r62_ = (u16)(x_itemp2 + x_carry); u16 *l61_ = &x_itemp; *l61_ = (u16)(*l61_ + r62_); });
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
            (x_itemp2 = 0);
            for ((x_g_count = 2); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp3 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_count)))));
                    ({ i16 r64_ = 255; u16 *l63_ = &x_itemp3; *l63_ = (u16)(*l63_ & 255); });
                    ({ u16 r66_ = x_carry; u16 *l65_ = &x_itemp3; *l65_ = (u16)(*l65_ + r66_); });
                    ({ u16 r68_ = x_itemp3; u16 *l67_ = &x_itemp2; *l67_ = (u16)(*l67_ | r68_); });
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
            if ((i16)((i16)(x_cputype == 16) && (i16)(x_itemp2 != 0))) {
                {
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
                        {
                            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsg64), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsg64), x_g_index3))));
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
            break;
            case 37:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 2)))));
            ({ i16 r70_ = 255; u16 *l69_ = &x_itemp; *l69_ = (u16)(*l69_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 42)))));
            ({ i16 r72_ = 255; u16 *l71_ = &x_itemp2; *l71_ = (u16)(*l71_ & 255); });
            ({ u16 r74_ = x_itemp2; u16 *l73_ = &x_itemp; *l73_ = (u16)(*l73_ + r74_); });
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 2))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 2)))) = (i8)(x_itemp));
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), x_g_index3)))));
                    ({ i16 r76_ = 255; u16 *l75_ = &x_itemp; *l75_ = (u16)(*l75_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
                    ({ i16 r78_ = 255; u16 *l77_ = &x_itemp2; *l77_ = (u16)(*l77_ & 255); });
                    ({ u16 r80_ = (u16)(x_itemp2 + x_carry); u16 *l79_ = &x_itemp; *l79_ = (u16)(*l79_ + r80_); });
                    ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), x_g_index3))) = (i8)(x_itemp));
                    ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + x_g_index3)))) = (i8)(x_itemp));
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
            (x_itemp2 = 0);
            for ((x_g_count = 2); (i16)(x_g_count != 10); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp3 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_count)))));
                    ({ i16 r82_ = 255; u16 *l81_ = &x_itemp3; *l81_ = (u16)(*l81_ & 255); });
                    ({ u16 r84_ = x_carry; u16 *l83_ = &x_itemp3; *l83_ = (u16)(*l83_ + r84_); });
                    ({ u16 r86_ = x_itemp3; u16 *l85_ = &x_itemp2; *l85_ = (u16)(*l85_ | r86_); });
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
            break;
            case 21:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r88_ = 255; u16 *l87_ = &x_itemp; *l87_ = (u16)(*l87_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 42)))));
            ({ i16 r90_ = 255; u16 *l89_ = &x_itemp2; *l89_ = (u16)(*l89_ & 255); });
            ({ u16 r92_ = x_itemp2; u16 *l91_ = &x_itemp; *l91_ = (u16)(*l91_ + r92_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            ({ i16 r94_ = 3; i16 *l93_ = &x_codeoff; *l93_ = (i16)(*l93_ + r94_); });
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 3); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r96_ = 255; u16 *l95_ = &x_itemp; *l95_ = (u16)(*l95_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
                    ({ i16 r98_ = 255; u16 *l97_ = &x_itemp2; *l97_ = (u16)(*l97_ & 255); });
                    ({ u16 r100_ = (u16)(x_itemp2 + x_carry); u16 *l99_ = &x_itemp; *l99_ = (u16)(*l99_ + r100_); });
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
            break;
            case 22:;
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r102_ = 255; u16 *l101_ = &x_itemp; *l101_ = (u16)(*l101_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 43)))));
            ({ i16 r104_ = 255; u16 *l103_ = &x_itemp2; *l103_ = (u16)(*l103_ & 255); });
            ({ u16 r106_ = x_itemp2; u16 *l105_ = &x_itemp; *l105_ = (u16)(*l105_ + r106_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 42)))));
            if ((i16)((i16)(x_itemp != 0) && (i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0))) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgseg), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgseg), x_g_index3))));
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
            ({ i16 r108_ = 3; i16 *l107_ = &x_codeoff; *l107_ = (i16)(*l107_ + r108_); });
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r110_ = 255; u16 *l109_ = &x_itemp; *l109_ = (u16)(*l109_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r112_ = 255; u16 *l111_ = &x_itemp2; *l111_ = (u16)(*l111_ & 255); });
            ({ u16 r114_ = x_itemp2; u16 *l113_ = &x_itemp; *l113_ = (u16)(*l113_ + r114_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            (x_g_byte = 0);
            (x_g_byte2 = (-1));
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), -1)))) & 128) == 0)) {
                {
                    for ((x_g_index3 = 1); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r116_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l115_ = &x_g_byte; *l115_ = (i8)((i16)((i16)(*l115_) | (i16)(r116_))); });
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_index3 = 1); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r118_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l117_ = &x_g_byte2; *l117_ = (i8)((i16)((i16)(*l117_) & (i16)(r118_))); });
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
                {
                    if ((i16)((i16)((i16)((u16)(x_itemp & 65280) != 0) || (i16)((i16)(x_g_byte) != 0)) || (i16)((i16)((i16)(x_g_byte2) & 255) != 255))) {
                        {
                            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgpg0), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgpg0), x_g_index3))));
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
            break;
            case 23:;
            (x_carry = 0);
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r120_ = 255; u16 *l119_ = &x_itemp; *l119_ = (u16)(*l119_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), x_g_index3)))));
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
                    ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                }
            }
            ({ i16 r126_ = 3; i16 *l125_ = &x_codeoff; *l125_ = (i16)(*l125_ + r126_); });
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r128_ = 255; u16 *l127_ = &x_itemp; *l127_ = (u16)(*l127_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3)))));
                    ({ i16 r130_ = 255; u16 *l129_ = &x_itemp2; *l129_ = (u16)(*l129_ & 255); });
                    ({ u16 r132_ = (u16)(x_itemp2 + x_carry); u16 *l131_ = &x_itemp; *l131_ = (u16)(*l131_ + r132_); });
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
            break;
            case 25:;
            ({ u16 r133_ = (u16)(x_readbyte()); x_itemp = r133_; });
            ({ i16 r135_ = 255; u16 *l134_ = &x_itemp; *l134_ = (u16)(*l134_ & 255); });
            ({ u16 r136_ = (u16)(x_readbyte()); x_itemp2 = r136_; });
            ({ i16 r138_ = 255; u16 *l137_ = &x_itemp2; *l137_ = (u16)(*l137_ & 255); });
            (x_instaddr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ i16 r140_ = 2; u16 *l139_ = &x_instaddr; *l139_ = (u16)(*l139_ + 2); });
            ({ u16 r141_ = (u16)(x_readbyte()); x_itemp3 = r141_; });
            ({ i16 r143_ = 255; u16 *l142_ = &x_itemp3; *l142_ = (u16)(*l142_ & 255); });
            ({ u16 r144_ = (u16)(x_readbyte()); x_itemp4 = r144_; });
            ({ i16 r146_ = 255; u16 *l145_ = &x_itemp4; *l145_ = (u16)(*l145_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp4, (u16)(8)) | x_itemp3)));
            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r148_ = 255; u16 *l147_ = &x_itemp; *l147_ = (u16)(*l147_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r150_ = 255; u16 *l149_ = &x_itemp2; *l149_ = (u16)(*l149_ & 255); });
            (x_reladdr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r152_ = 5; u16 *l151_ = &x_itemp; *l151_ = SHR_u16(*l151_, (u16)(r152_)); });
            ({ i16 r154_ = 7; u16 *l153_ = &x_itemp; *l153_ = (u16)(*l153_ & 7); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
            ({ i16 r156_ = 255; u16 *l155_ = &x_itemp2; *l155_ = (u16)(*l155_ & 255); });
            (x_destaddr = (u16)(SHL_u16(x_itemp, (u16)(8)) | x_itemp2));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r158_ = 255; u16 *l157_ = &x_itemp; *l157_ = (u16)(*l157_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 33)))));
            ({ i16 r160_ = 255; u16 *l159_ = &x_itemp2; *l159_ = (u16)(*l159_ & 255); });
            (x_itemp2 = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ u16 r162_ = x_itemp2; u16 *l161_ = &x_destaddr; *l161_ = (u16)(*l161_ + r162_); });
            ({ u16 r164_ = x_reladdr; u16 *l163_ = &x_instaddr; *l163_ = (u16)(*l163_ + r164_); });
            (x_itemp = (u16)(SHR_u16(x_destaddr, (u16)(3)) & 224));
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r166_ = 31; u16 *l165_ = &x_itemp2; *l165_ = (u16)(*l165_ & 31); });
            ({ u16 r168_ = x_itemp2; u16 *l167_ = &x_itemp; *l167_ = (u16)(*l167_ | r168_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_destaddr));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_destaddr));
            if ((i16)(x_cputype == 5)) {
                {
                    ({ i16 r170_ = (-4096); u16 *l169_ = &x_instaddr; *l169_ = (u16)(*l169_ & 61440); });
                    ({ i16 r172_ = (-4096); u16 *l171_ = &x_destaddr; *l171_ = (u16)(*l171_ & 61440); });
                }
            }
            else {
                {
                    ({ i16 r174_ = (-2048); u16 *l173_ = &x_instaddr; *l173_ = (u16)(*l173_ & 63488); });
                    ({ i16 r176_ = (-2048); u16 *l175_ = &x_destaddr; *l175_ = (u16)(*l175_ & 63488); });
                }
            }
            if ((i16)(x_instaddr != x_destaddr)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgcall), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgcall), x_g_index3))));
                        }
                    }
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 58)))));
                    x_putfname((i16)(x_itemp));
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xinfile), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xinfile), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xsymname), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xsymname), x_g_index3))));
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_index3)))) != 0) && (i16)(x_g_index3 != 32)); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_index3))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xline), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xline), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtxline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 36:;
            ({ u16 r177_ = (u16)(x_readbyte()); x_itemp = r177_; });
            ({ i16 r179_ = 255; u16 *l178_ = &x_itemp; *l178_ = (u16)(*l178_ & 255); });
            ({ u16 r180_ = (u16)(x_readbyte()); x_itemp2 = r180_; });
            ({ i16 r182_ = 255; u16 *l181_ = &x_itemp2; *l181_ = (u16)(*l181_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r184_ = 255; u16 *l183_ = &x_itemp; *l183_ = (u16)(*l183_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r186_ = 255; u16 *l185_ = &x_itemp2; *l185_ = (u16)(*l185_ & 255); });
            (x_reladdr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r188_ = 255; u16 *l187_ = &x_itemp; *l187_ = (u16)(*l187_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
            ({ i16 r190_ = 15; u16 *l189_ = &x_itemp2; *l189_ = (u16)(*l189_ & 15); });
            (x_destaddr = (u16)(SHL_u16(x_itemp, (u16)(8)) | x_itemp2));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r192_ = 255; u16 *l191_ = &x_itemp; *l191_ = (u16)(*l191_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 33)))));
            ({ i16 r194_ = 255; u16 *l193_ = &x_itemp2; *l193_ = (u16)(*l193_ & 255); });
            (x_itemp2 = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ u16 r196_ = x_itemp2; u16 *l195_ = &x_destaddr; *l195_ = (u16)(*l195_ + r196_); });
            (x_itemp = (u16)(SHR_u16(x_destaddr, (u16)(8)) & 15));
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r198_ = 144; u16 *l197_ = &x_itemp2; *l197_ = (u16)(*l197_ & 144); });
            ({ u16 r200_ = x_itemp2; u16 *l199_ = &x_itemp; *l199_ = (u16)(*l199_ | r200_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_destaddr));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_destaddr));
            if ((i16)((u16)(x_destaddr & 24576) != 0)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgjump), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgjump), x_g_index3))));
                        }
                    }
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 58)))));
                    x_putfname((i16)(x_itemp));
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xinfile), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xinfile), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xsymname), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xsymname), x_g_index3))));
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_index3)))) != 0) && (i16)(x_g_index3 != 32)); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_index3))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xline), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xline), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtxline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 40:;
            ({ u16 r201_ = (u16)(x_readbyte()); x_itemp = r201_; });
            ({ i16 r203_ = 255; u16 *l202_ = &x_itemp; *l202_ = (u16)(*l202_ & 255); });
            ({ u16 r204_ = (u16)(x_readbyte()); x_itemp2 = r204_; });
            ({ i16 r206_ = 255; u16 *l205_ = &x_itemp2; *l205_ = (u16)(*l205_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r208_ = 255; u16 *l207_ = &x_itemp; *l207_ = (u16)(*l207_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r210_ = 255; u16 *l209_ = &x_itemp2; *l209_ = (u16)(*l209_ & 255); });
            (x_reladdr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r212_ = 255; u16 *l211_ = &x_itemp; *l211_ = (u16)(*l211_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
            ({ i16 r214_ = 15; u16 *l213_ = &x_itemp2; *l213_ = (u16)(*l213_ & 15); });
            (x_destaddr = (u16)(SHL_u16(x_itemp, (u16)(8)) | x_itemp2));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r216_ = 255; u16 *l215_ = &x_itemp; *l215_ = (u16)(*l215_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 33)))));
            ({ i16 r218_ = 255; u16 *l217_ = &x_itemp2; *l217_ = (u16)(*l217_ & 255); });
            (x_itemp2 = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ u16 r220_ = x_itemp2; u16 *l219_ = &x_destaddr; *l219_ = (u16)(*l219_ + r220_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_destaddr));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_destaddr));
            if ((i16)((u16)(x_destaddr & 65280) != 7936)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsg1f), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsg1f), x_g_index3))));
                        }
                    }
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 58)))));
                    x_putfname((i16)(x_itemp));
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xinfile), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xinfile), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xsymname), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xsymname), x_g_index3))));
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_index3)))) != 0) && (i16)(x_g_index3 != 32)); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_index3))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xline), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xline), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtxline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 41:;
            ({ u16 r221_ = (u16)(x_readbyte()); x_itemp = r221_; });
            ({ i16 r223_ = 255; u16 *l222_ = &x_itemp; *l222_ = (u16)(*l222_ & 255); });
            ({ u16 r224_ = (u16)(x_readbyte()); x_itemp2 = r224_; });
            ({ i16 r226_ = 255; u16 *l225_ = &x_itemp2; *l225_ = (u16)(*l225_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r228_ = 255; u16 *l227_ = &x_itemp; *l227_ = (u16)(*l227_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r230_ = 255; u16 *l229_ = &x_itemp2; *l229_ = (u16)(*l229_ & 255); });
            (x_reladdr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r232_ = 255; u16 *l231_ = &x_itemp; *l231_ = (u16)(*l231_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
            ({ i16 r234_ = 15; u16 *l233_ = &x_itemp2; *l233_ = (u16)(*l233_ & 15); });
            (x_destaddr = (u16)(SHL_u16(x_itemp, (u16)(8)) | x_itemp2));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r236_ = 255; u16 *l235_ = &x_itemp; *l235_ = (u16)(*l235_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 33)))));
            ({ i16 r238_ = 255; u16 *l237_ = &x_itemp2; *l237_ = (u16)(*l237_ & 255); });
            (x_itemp2 = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ u16 r240_ = x_itemp2; u16 *l239_ = &x_destaddr; *l239_ = (u16)(*l239_ + r240_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)((u16)(x_destaddr & 255)));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)((u16)(x_destaddr & 255)));
            if ((i16)((u16)(x_destaddr & 65280) != 65280)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgff), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgff), x_g_index3))));
                        }
                    }
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 58)))));
                    x_putfname((i16)(x_itemp));
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xinfile), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xinfile), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xsymname), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xsymname), x_g_index3))));
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((i16)((*(i8 *)A(NEAR(x_cursym, x_g_index3)))) != 0) && (i16)(x_g_index3 != 32)); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(x_cursym, x_g_index3))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xline), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xline), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtxline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 3:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r242_ = 255; u16 *l241_ = &x_itemp; *l241_ = (u16)(*l241_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r244_ = 255; u16 *l243_ = &x_itemp2; *l243_ = (u16)(*l243_ & 255); });
            if ((i16)((u16)(x_itemp & 128) != 0)) {
                {
                    (x_isneg = 1);
                }
            }
            else {
                {
                    (x_isneg = 0);
                }
            }
            ({ u16 r246_ = x_itemp2; u16 *l245_ = &x_itemp; *l245_ = (u16)(*l245_ + r246_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            if ((i16)((i16)(x_isneg) != 0)) {
                {
                    ({ i16 r248_ = 255; u16 *l247_ = &x_itemp; *l247_ = (u16)(*l247_ & 255); });
                }
            }
            (x_g_byte = 0);
            (x_g_byte2 = (-1));
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), -1)))) & 128) == 0)) {
                {
                    for ((x_g_index3 = 1); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r250_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l249_ = &x_g_byte; *l249_ = (i8)((i16)((i16)(*l249_) | (i16)(r250_))); });
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_index3 = 1); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r252_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l251_ = &x_g_byte2; *l251_ = (i8)((i16)((i16)(*l251_) & (i16)(r252_))); });
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
                {
                    if ((i16)((i16)((i16)((u16)(x_itemp & 65280) != 0) || (i16)((i16)(x_g_byte) != 0)) || (i16)((i16)((i16)(x_g_byte2) & 255) != 255))) {
                        {
                            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsg8), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsg8), x_g_index3))));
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
            break;
            case 26:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r254_ = 255; u16 *l253_ = &x_itemp; *l253_ = (u16)(*l253_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r256_ = 255; u16 *l255_ = &x_itemp2; *l255_ = (u16)(*l255_ & 255); });
            ({ u16 r258_ = x_itemp2; u16 *l257_ = &x_itemp; *l257_ = (u16)(*l257_ + r258_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            break;
            case 27:;
            ({ u16 r259_ = (u16)(x_readbyte()); x_itemp = r259_; });
            ({ i16 r261_ = 255; u16 *l260_ = &x_itemp; *l260_ = (u16)(*l260_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r263_ = 255; u16 *l262_ = &x_itemp2; *l262_ = (u16)(*l262_ & 255); });
            ({ u16 r265_ = x_itemp2; u16 *l264_ = &x_itemp; *l264_ = (u16)(*l264_ + r265_); });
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
            ({ i16 r267_ = 255; u16 *l266_ = &x_itemp; *l266_ = (u16)(*l266_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 33)))));
            ({ i16 r269_ = 255; u16 *l268_ = &x_itemp2; *l268_ = (u16)(*l268_ & 255); });
            ({ u16 r271_ = (u16)(x_itemp2 + x_carry); u16 *l270_ = &x_itemp; *l270_ = (u16)(*l270_ + r271_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            break;
            case 31:;
            ({ u16 r272_ = (u16)(x_readbyte()); x_itemp = r272_; });
            ({ i16 r274_ = 255; u16 *l273_ = &x_itemp; *l273_ = (u16)(*l273_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r276_ = 255; u16 *l275_ = &x_itemp2; *l275_ = (u16)(*l275_ & 255); });
            ({ u16 r278_ = x_itemp2; u16 *l277_ = &x_itemp; *l277_ = (u16)(*l277_ + r278_); });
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
            ({ i16 r280_ = 255; u16 *l279_ = &x_itemp; *l279_ = (u16)(*l279_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 33)))));
            ({ i16 r282_ = 255; u16 *l281_ = &x_itemp2; *l281_ = (u16)(*l281_ & 255); });
            ({ u16 r284_ = (u16)(x_itemp2 + x_carry); u16 *l283_ = &x_itemp; *l283_ = (u16)(*l283_ + r284_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            if ((i16)((u16)(x_itemp2 & 256) == 256)) {
                {
                    (x_carry = 1);
                }
            }
            else {
                {
                    (x_carry = 0);
                }
            }
            (x_itemp3 = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
            ({ i16 r286_ = 255; u16 *l285_ = &x_itemp3; *l285_ = (u16)(*l285_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 34)))));
            ({ i16 r288_ = 255; u16 *l287_ = &x_itemp2; *l287_ = (u16)(*l287_ & 255); });
            ({ u16 r290_ = (u16)(x_itemp2 + x_carry); u16 *l289_ = &x_itemp3; *l289_ = (u16)(*l289_ + r290_); });
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_itemp3));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_itemp));
            break;
            case 29:;
            ({ u16 r291_ = (u16)(x_readbyte()); x_itemp = r291_; });
            ({ i16 r293_ = 255; u16 *l292_ = &x_itemp; *l292_ = (u16)(*l292_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r295_ = 255; u16 *l294_ = &x_itemp2; *l294_ = (u16)(*l294_ & 255); });
            ({ u16 r297_ = x_itemp2; u16 *l296_ = &x_itemp; *l296_ = (u16)(*l296_ + r297_); });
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
            ({ u16 r298_ = (u16)(x_readbyte()); x_itemp2 = r298_; });
            ({ i16 r300_ = 255; u16 *l299_ = &x_itemp2; *l299_ = (u16)(*l299_ & 255); });
            (x_itemp3 = (u16)((*(i8 *)A(NEAR(x_cursym, 33)))));
            ({ i16 r302_ = 255; u16 *l301_ = &x_itemp3; *l301_ = (u16)(*l301_ & 255); });
            ({ u16 r304_ = (u16)(x_itemp3 + x_carry); u16 *l303_ = &x_itemp2; *l303_ = (u16)(*l303_ + r304_); });
            if ((i16)((u16)(x_itemp2 & 256) == 256)) {
                {
                    (x_carry = 1);
                }
            }
            else {
                {
                    (x_carry = 0);
                }
            }
            (x_itemp3 = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r306_ = 255; u16 *l305_ = &x_itemp3; *l305_ = (u16)(*l305_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 42)))));
            ({ i16 r308_ = 255; u16 *l307_ = &x_itemp2; *l307_ = (u16)(*l307_ & 255); });
            ({ u16 r310_ = (u16)(x_itemp2 + x_carry); u16 *l309_ = &x_itemp3; *l309_ = (u16)(*l309_ + r310_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp3));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp3));
            break;
            case 30:;
            ({ u16 r311_ = (u16)(x_readbyte()); x_itemp = r311_; });
            ({ i16 r313_ = 255; u16 *l312_ = &x_itemp; *l312_ = (u16)(*l312_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r315_ = 255; u16 *l314_ = &x_itemp2; *l314_ = (u16)(*l314_ & 255); });
            ({ u16 r317_ = x_itemp2; u16 *l316_ = &x_itemp; *l316_ = (u16)(*l316_ + r317_); });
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
            ({ u16 r318_ = (u16)(x_readbyte()); x_itemp2 = r318_; });
            ({ i16 r320_ = 255; u16 *l319_ = &x_itemp2; *l319_ = (u16)(*l319_ & 255); });
            (x_itemp3 = (u16)((*(i8 *)A(NEAR(x_cursym, 33)))));
            ({ i16 r322_ = 255; u16 *l321_ = &x_itemp3; *l321_ = (u16)(*l321_ & 255); });
            ({ u16 r324_ = (u16)(x_itemp3 + x_carry); u16 *l323_ = &x_itemp2; *l323_ = (u16)(*l323_ + r324_); });
            if ((i16)((u16)(x_itemp2 & 256) == 256)) {
                {
                    (x_carry = 1);
                }
            }
            else {
                {
                    (x_carry = 0);
                }
            }
            (x_itemp3 = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r326_ = 255; u16 *l325_ = &x_itemp3; *l325_ = (u16)(*l325_ & 255); });
            (x_itemp4 = (u16)((*(i8 *)A(NEAR(x_cursym, 34)))));
            ({ i16 r328_ = 255; u16 *l327_ = &x_itemp4; *l327_ = (u16)(*l327_ & 255); });
            ({ u16 r330_ = (u16)(x_itemp4 + x_carry); u16 *l329_ = &x_itemp3; *l329_ = (u16)(*l329_ + r330_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp3));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp3));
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
            (x_itemp4 = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
            ({ i16 r332_ = 255; u16 *l331_ = &x_itemp4; *l331_ = (u16)(*l331_ & 255); });
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 35)))));
            ({ i16 r334_ = 255; u16 *l333_ = &x_itemp; *l333_ = (u16)(*l333_ & 255); });
            ({ u16 r336_ = (u16)(x_itemp + x_carry); u16 *l335_ = &x_itemp4; *l335_ = (u16)(*l335_ + r336_); });
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_itemp4));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_itemp4));
            break;
            case 14:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r338_ = 255; u16 *l337_ = &x_itemp; *l337_ = (u16)(*l337_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r340_ = 255; u16 *l339_ = &x_itemp2; *l339_ = (u16)(*l339_ & 255); });
            ({ u16 r342_ = x_itemp2; u16 *l341_ = &x_itemp; *l341_ = (u16)(*l341_ + r342_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            (x_g_byte = 0);
            (x_g_byte2 = (-1));
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), -1)))) & 128) == 0)) {
                {
                    for ((x_g_index3 = 1); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r344_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l343_ = &x_g_byte; *l343_ = (i8)((i16)((i16)(*l343_) | (i16)(r344_))); });
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_index3 = 1); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r346_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l345_ = &x_g_byte2; *l345_ = (i8)((i16)((i16)(*l345_) & (i16)(r346_))); });
                        }
                    }
                }
            }
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
                {
                    if ((i16)((i16)((i16)((u16)(x_itemp & 65280) != 0) || (i16)((i16)(x_g_byte) != 0)) || (i16)((i16)((i16)(x_g_byte2) & 255) != 255))) {
                        {
                            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsg8), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsg8), x_g_index3))));
                                }
                            }
                            (x_itemp = (u16)((*(i8 *)A(NEAR(x_cursym, 58)))));
                            x_putfname((i16)(x_itemp));
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xname), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                {
                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsg8), x_g_index3))));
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
            break;
            case 7:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r348_ = 255; u16 *l347_ = &x_itemp; *l347_ = (u16)(*l347_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_cursym, 32)))));
            ({ i16 r350_ = 255; u16 *l349_ = &x_itemp2; *l349_ = (u16)(*l349_ & 255); });
            ({ u16 r352_ = x_itemp2; u16 *l351_ = &x_itemp; *l351_ = (u16)(*l351_ + r352_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            (x_itemp3 = (u16)((*(i8 *)A(NEAR(x_cursym, 33)))));
            ({ i16 r354_ = 255; u16 *l353_ = &x_itemp3; *l353_ = (u16)(*l353_ & 255); });
            if ((i16)((u16)(x_itemp & 256) != 0)) {
                {
                    ({ u16 *v_ = &x_itemp3; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
                }
            }
            (x_g_byte = 0);
            (x_g_byte2 = (-1));
            if ((i16)((i16)((i16)((*(i8 *)A(NEAR(NEAR(x_cursym, 42), -1)))) & 128) == 0)) {
                {
                    for ((x_g_index3 = 2); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r356_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l355_ = &x_g_byte; *l355_ = (i8)((i16)((i16)(*l355_) | (i16)(r356_))); });
                        }
                    }
                }
            }
            else {
                {
                    for ((x_g_index3 = 2); (i16)(x_g_index3 != 10); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ({ i8 r358_ = (*(i8 *)A(NEAR(NEAR(x_cursym, 32), x_g_index3))); i8 *l357_ = &x_g_byte2; *l357_ = (i8)((i16)((i16)(*l357_) & (i16)(r358_))); });
                        }
                    }
                }
            }
            if ((i16)(x_cputype != 15)) {
                {
                    if ((i16)((i16)((i16)((*(i8 *)A(NEAR(x_extp, 48)))) & 128) == 0)) {
                        {
                            (x_itemp2 = (u16)(x_dirpage));
                            ({ i16 r360_ = 255; u16 *l359_ = &x_itemp2; *l359_ = (u16)(*l359_ & 255); });
                            ({ u16 r362_ = x_itemp2; u16 *l361_ = &x_itemp3; *l361_ = (u16)(*l361_ - r362_); });
                            if ((i16)((i16)((i16)(x_itemp3 != 0) || (i16)((i16)(x_g_byte) != 0)) || (i16)((i16)((i16)(x_g_byte2) & 255) != 255))) {
                                {
                                    if ((i16)(x_cputype == 15)) {
                                        {
                                            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgdir), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgdir), x_g_index3))));
                                                }
                                            }
                                        }
                                    }
                                    else {
                                        {
                                            for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_xmsgpg0), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                                                {
                                                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_xmsgpg0), x_g_index3))));
                                                }
                                            }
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
                }
            }
            break;
            case 10:;
            x_ext0a();
            break;
            case 11:;
            x_ext0b();
            break;
            case 1:;
            x_ext01();
            break;
            case 2:;
            x_ext02();
            break;
            case 15:;
            x_ext0f();
            break;
            case 4:;
            x_ext04();
            break;
            case 6:;
            x_ext06();
            break;
            case 38:;
            x_ext26();
            break;
            case 5:;
            x_ext05();
            break;
            case 17:;
            x_ext11();
            break;
            case 28:;
            x_ext1c();
            break;
            case 8:;
            x_ext08();
            break;
            case 9:;
            x_ext09();
            break;
            case 13:;
            x_ext0d();
            break;
            case 34:;
            x_ext22();
            break;
            case 32:;
            x_ext20();
            break;
            case 33:;
            x_ext21();
            break;
            case 35:;
            x_ext23();
            break;
            case 12:;
            x_ext0c();
            break;
            case 39:;
            x_ext27();
            break;
            default:;
            x_printf(AD(t_extern_23), (const u16[]){(u16)((u32)(x_g_index3)), 0, 0});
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

void setup_extern(void)
{
    memcpy(&x_xunres, &first_xunres, sizeof first_xunres);
    memcpy(&x_xunfile, &first_xunfile, sizeof first_xunfile);
    memcpy(&x_xmsg8, &first_xmsg8, sizeof first_xmsg8);
    memcpy(&x_xname, &first_xname, sizeof first_xname);
    memcpy(&x_xmsgseg2, &first_xmsgseg2, sizeof first_xmsgseg2);
    memcpy(&x_xextfile, &first_xextfile, sizeof first_xextfile);
    memcpy(&x_xmsgfar, &first_xmsgfar, sizeof first_xmsgfar);
    memcpy(&x_xmsgpg0, &first_xmsgpg0, sizeof first_xmsgpg0);
    memcpy(&x_xmsgdir, &first_xmsgdir, sizeof first_xmsgdir);
    memcpy(&x_xmsglo, &first_xmsglo, sizeof first_xmsglo);
    memcpy(&x_xmsghi, &first_xmsghi, sizeof first_xmsghi);
    memcpy(&x_xmsgseg, &first_xmsgseg, sizeof first_xmsgseg);
    memcpy(&x_xmsg64, &first_xmsg64, sizeof first_xmsg64);
    memcpy(&x_xmsgcall, &first_xmsgcall, sizeof first_xmsgcall);
    memcpy(&x_xinfile, &first_xinfile, sizeof first_xinfile);
    memcpy(&x_xsymname, &first_xsymname, sizeof first_xsymname);
    memcpy(&x_xline, &first_xline, sizeof first_xline);
    memcpy(&x_xmsgjump, &first_xmsgjump, sizeof first_xmsgjump);
    memcpy(&x_xmsg1f, &first_xmsg1f, sizeof first_xmsg1f);
    memcpy(&x_xmsgff, &first_xmsgff, sizeof first_xmsgff);
    memcpy(&x_xmsgbit, &first_xmsgbit, sizeof first_xmsgbit);
    memcpy(&x_fmtxline, &first_fmtxline, sizeof first_fmtxline);
}
