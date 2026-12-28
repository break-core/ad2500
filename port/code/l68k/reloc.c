// Made by port/translate.py from src/l68k/reloc.c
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
DATA i8 t_reloc_1[] = {79, 112, 101, 114, 97, 110, 100, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 50, 53, 54, 32, 66, 121, 116, 101, 32, 82, 97, 110, 103, 101, 32, 58, 32, 0};
DATA i8 t_reloc_2[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
DATA i8 t_reloc_3[] = {79, 112, 101, 114, 97, 110, 100, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 76, 111, 119, 32, 51, 50, 107, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_reloc_4[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
DATA i8 t_reloc_5[] = {79, 112, 101, 114, 97, 110, 100, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 72, 105, 103, 104, 32, 51, 50, 107, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_reloc_6[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
DATA i8 t_reloc_7[] = {79, 112, 101, 114, 97, 110, 100, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 76, 111, 119, 32, 54, 52, 107, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_reloc_8[] = {76, 111, 119, 32, 66, 121, 116, 101, 32, 111, 102, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 83, 101, 103, 109, 101, 110, 116, 32, 77, 117, 115, 116, 32, 61, 32, 48, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_reloc_9[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
DATA i8 t_reloc_10[] = {82, 101, 108, 97, 116, 105, 118, 101, 32, 79, 112, 101, 114, 97, 110, 100, 32, 84, 111, 111, 32, 70, 97, 114, 32, 65, 119, 97, 121, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_reloc_11[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
DATA i8 t_reloc_12[] = {79, 112, 101, 114, 97, 110, 100, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 80, 97, 103, 101, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_reloc_13[] = {67, 97, 108, 108, 47, 74, 117, 109, 112, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 66, 111, 117, 110, 100, 115, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_reloc_14[] = {74, 117, 109, 112, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 66, 111, 117, 110, 100, 115, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_reloc_15[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
DATA i8 t_reloc_16[] = {72, 105, 103, 104, 32, 66, 121, 116, 101, 32, 111, 102, 32, 74, 117, 109, 112, 32, 78, 111, 116, 32, 49, 70, 32, 72, 101, 120, 97, 100, 101, 99, 105, 109, 97, 108, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_reloc_17[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
DATA i8 t_reloc_18[] = {72, 105, 103, 104, 32, 66, 121, 116, 101, 32, 111, 102, 32, 74, 117, 109, 112, 32, 78, 111, 116, 32, 70, 70, 32, 72, 101, 120, 97, 100, 101, 99, 105, 109, 97, 108, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_reloc_19[] = {65, 100, 100, 114, 101, 115, 115, 97, 98, 108, 101, 32, 66, 105, 116, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 65, 98, 111, 118, 101, 32, 49, 50, 55, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
DATA i8 t_reloc_20[] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
DATA i8 t_reloc_21[] = {37, 100, 10, 0};
DATA i8 t_reloc_22[] = {85, 110, 107, 110, 111, 119, 110, 32, 82, 101, 108, 111, 99, 97, 116, 105, 111, 110, 32, 82, 101, 99, 111, 114, 100, 32, 84, 121, 112, 101, 32, 58, 32, 37, 100, 10, 0};
extern i8 x_msg256[43];
static const i8 first_msg256[43] = {79, 112, 101, 114, 97, 110, 100, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 50, 53, 54, 32, 66, 121, 116, 101, 32, 82, 97, 110, 103, 101, 32, 58, 32, 0};
extern i8 x_lin256[43];
static const i8 first_lin256[43] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_msglo32[44];
static const i8 first_msglo32[44] = {79, 112, 101, 114, 97, 110, 100, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 76, 111, 119, 32, 51, 50, 107, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_linlo32[44];
static const i8 first_linlo32[44] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_msghi32[45];
static const i8 first_msghi32[45] = {79, 112, 101, 114, 97, 110, 100, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 72, 105, 103, 104, 32, 51, 50, 107, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_linhi32[45];
static const i8 first_linhi32[45] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_msg64[44];
static const i8 first_msg64[44] = {79, 112, 101, 114, 97, 110, 100, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 76, 111, 119, 32, 54, 52, 107, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_lin64[44];
static const i8 first_lin64[44] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_msgseg[50];
static const i8 first_msgseg[50] = {76, 111, 119, 32, 66, 121, 116, 101, 32, 111, 102, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 83, 101, 103, 109, 101, 110, 116, 32, 77, 117, 115, 116, 32, 61, 32, 48, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_linseg[50];
static const i8 first_linseg[50] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_msgfar[41];
static const i8 first_msgfar[41] = {82, 101, 108, 97, 116, 105, 118, 101, 32, 79, 112, 101, 114, 97, 110, 100, 32, 84, 111, 111, 32, 70, 97, 114, 32, 65, 119, 97, 121, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_linfar[41];
static const i8 first_linfar[41] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_msgpage[41];
static const i8 first_msgpage[41] = {79, 112, 101, 114, 97, 110, 100, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 80, 97, 103, 101, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_linpage[41];
static const i8 first_linpage[41] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_msgcall[45];
static const i8 first_msgcall[45] = {67, 97, 108, 108, 47, 74, 117, 109, 112, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 66, 111, 117, 110, 100, 115, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_lincall[45];
static const i8 first_lincall[45] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_msgjump[40];
static const i8 first_msgjump[40] = {74, 117, 109, 112, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 79, 117, 116, 32, 111, 102, 32, 66, 111, 117, 110, 100, 115, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_linjump[40];
static const i8 first_linjump[40] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_msg1f[48];
static const i8 first_msg1f[48] = {72, 105, 103, 104, 32, 66, 121, 116, 101, 32, 111, 102, 32, 74, 117, 109, 112, 32, 78, 111, 116, 32, 49, 70, 32, 72, 101, 120, 97, 100, 101, 99, 105, 109, 97, 108, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_lin1f[48];
static const i8 first_lin1f[48] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_msgff[48];
static const i8 first_msgff[48] = {72, 105, 103, 104, 32, 66, 121, 116, 101, 32, 111, 102, 32, 74, 117, 109, 112, 32, 78, 111, 116, 32, 70, 70, 32, 72, 101, 120, 97, 100, 101, 99, 105, 109, 97, 108, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_linff[48];
static const i8 first_linff[48] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_msgbit[47];
static const i8 first_msgbit[47] = {65, 100, 100, 114, 101, 115, 115, 97, 98, 108, 101, 32, 66, 105, 116, 32, 82, 101, 108, 111, 99, 97, 116, 101, 100, 32, 65, 98, 111, 118, 101, 32, 49, 50, 55, 32, 105, 110, 32, 70, 105, 108, 101, 32, 58, 32, 0};
extern i8 x_linbit[47];
static const i8 first_linbit[47] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 76, 105, 110, 101, 32, 78, 117, 109, 98, 101, 114, 32, 58, 32, 0};
extern i8 x_fmtline[4];
static const i8 first_fmtline[4] = {37, 100, 10, 0};

i16 x_relocate(void)
{
    ({ i16 r1_ = (i16)((i16)(x_readbyte()) & 255); x_g_index3 = r1_; });
    ({ i16 r2_ = (i16)(x_readbyte()); x_codeoff = r2_; });
    ({ i16 r4_ = 255; i16 *l3_ = &x_codeoff; *l3_ = (i16)(*l3_ & r4_); });
    ({ u16 r5_ = (u16)(x_readbyte()); x_relno = r5_; });
    ({ i16 r7_ = 255; u16 *l6_ = &x_relno; *l6_ = (u16)(*l6_ & 255); });
    (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (u16)(x_relno * 89)));
    (x_codesect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
    switch (x_g_index3) {
        {
            case 26:;
            ({ u16 r8_ = (u16)(x_readbyte()); x_itemp = r8_; });
            ({ i16 r10_ = 255; u16 *l9_ = &x_itemp; *l9_ = (u16)(*l9_ & 255); });
            ({ u16 r11_ = (u16)(x_readbyte()); x_itemp2 = r11_; });
            ({ i16 r13_ = 255; u16 *l12_ = &x_itemp2; *l12_ = (u16)(*l12_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r15_ = 255; u16 *l14_ = &x_itemp; *l14_ = (u16)(*l14_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r17_ = 255; u16 *l16_ = &x_itemp2; *l16_ = (u16)(*l16_ & 255); });
            ({ u16 r19_ = x_itemp2; u16 *l18_ = &x_itemp; *l18_ = (u16)(*l18_ + r19_); });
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
            (x_itemp3 = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r21_ = 255; u16 *l20_ = &x_itemp3; *l20_ = (u16)(*l20_ & 255); });
            ({ u16 r23_ = x_carry; u16 *l22_ = &x_itemp3; *l22_ = (u16)(*l22_ + r23_); });
            if ((i16)((i16)(x_itemp3 != 0) || (i16)((u16)(x_itemp & 65408) != 0))) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgbit), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgbit), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_linbit), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_linbit), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 19:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r25_ = 255; u16 *l24_ = &x_itemp; *l24_ = (u16)(*l24_ & 255); });
            ({ i8 r27_ = (*(i8 *)A(NEAR(x_relsect, 59))); u16 *l26_ = &x_itemp; *l26_ = (u16)(*l26_ + (u16)(r27_)); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_itemp));
            break;
            case 20:;
            ({ u16 r28_ = (u16)(x_readbyte()); x_itemp = r28_; });
            ({ i16 r30_ = 255; u16 *l29_ = &x_itemp; *l29_ = (u16)(*l29_ & 255); });
            ({ i8 r32_ = (*(i8 *)A(NEAR(x_relsect, 59))); u16 *l31_ = &x_itemp; *l31_ = (u16)(*l31_ + (u16)(r32_)); });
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
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r34_ = 255; u16 *l33_ = &x_itemp2; *l33_ = (u16)(*l33_ & 255); });
            ({ u16 r36_ = (u16)((u16)((*(i8 *)A(NEAR(x_relsect, 60)))) + x_carry); u16 *l35_ = &x_itemp2; *l35_ = (u16)(*l35_ + r36_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp2));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp2));
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_itemp2));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_itemp2));
            break;
            case 21:;
            ({ u16 r37_ = (u16)(x_readbyte()); x_itemp = r37_; });
            ({ i16 r39_ = 255; u16 *l38_ = &x_itemp; *l38_ = (u16)(*l38_ & 255); });
            ({ u16 r40_ = (u16)(x_readbyte()); x_itemp2 = r40_; });
            ({ i16 r42_ = 255; u16 *l41_ = &x_itemp2; *l41_ = (u16)(*l41_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r44_ = 255; u16 *l43_ = &x_itemp; *l43_ = (u16)(*l43_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 69)))));
            ({ i16 r46_ = 255; u16 *l45_ = &x_itemp2; *l45_ = (u16)(*l45_ & 255); });
            ({ u16 r48_ = x_itemp2; u16 *l47_ = &x_itemp; *l47_ = (u16)(*l47_ + r48_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)((u16)(x_itemp & 127)));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)((u16)(x_itemp & 127)));
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r50_ = 255; u16 *l49_ = &x_itemp; *l49_ = (u16)(*l49_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r52_ = 255; u16 *l51_ = &x_itemp2; *l51_ = (u16)(*l51_ & 255); });
            ({ u16 r54_ = x_itemp2; u16 *l53_ = &x_itemp; *l53_ = (u16)(*l53_ + r54_); });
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
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r56_ = 255; u16 *l55_ = &x_itemp; *l55_ = (u16)(*l55_ & 255); });
            ({ u16 r58_ = x_carry; u16 *l57_ = &x_itemp; *l57_ = (u16)(*l57_ + r58_); });
            if ((i16)(x_itemp != 0)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msg256), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msg256), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_lin256), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_lin256), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 22:;
            ({ u16 r59_ = (u16)(x_readbyte()); x_itemp = r59_; });
            ({ i16 r61_ = 255; u16 *l60_ = &x_itemp; *l60_ = (u16)(*l60_ & 255); });
            ({ u16 r62_ = (u16)(x_readbyte()); x_itemp2 = r62_; });
            ({ i16 r64_ = 255; u16 *l63_ = &x_itemp2; *l63_ = (u16)(*l63_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r66_ = 255; u16 *l65_ = &x_itemp; *l65_ = (u16)(*l65_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 69)))));
            ({ i16 r68_ = 255; u16 *l67_ = &x_itemp2; *l67_ = (u16)(*l67_ & 255); });
            ({ u16 r70_ = x_itemp2; u16 *l69_ = &x_itemp; *l69_ = (u16)(*l69_ + r70_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)((u16)(x_itemp | 128)));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)((u16)(x_itemp | 128)));
            ({ i16 r72_ = 3; i16 *l71_ = &x_codeoff; *l71_ = (i16)(*l71_ + r72_); });
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r74_ = 255; u16 *l73_ = &x_itemp; *l73_ = (u16)(*l73_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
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
                    ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) - 1); o_; });
                }
            }
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 61)))));
            if ((i16)(x_itemp != 0)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msg64), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msg64), x_g_index3))));
                        }
                    }
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(NEAR(x_filename, (i16)(x_filenum * 50)), x_g_index3))));
                        }
                    }
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_lin64), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_lin64), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 23:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r80_ = 255; u16 *l79_ = &x_itemp; *l79_ = (u16)(*l79_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 69)))));
            ({ i16 r82_ = 255; u16 *l81_ = &x_itemp2; *l81_ = (u16)(*l81_ & 255); });
            ({ u16 r84_ = x_itemp2; u16 *l83_ = &x_itemp; *l83_ = (u16)(*l83_ + r84_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            ({ i16 r86_ = 3; i16 *l85_ = &x_codeoff; *l85_ = (i16)(*l85_ + r86_); });
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 3); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r88_ = 255; u16 *l87_ = &x_itemp; *l87_ = (u16)(*l87_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                    ({ i16 r90_ = 255; u16 *l89_ = &x_itemp2; *l89_ = (u16)(*l89_ & 255); });
                    ({ u16 r92_ = (u16)(x_itemp2 + x_carry); u16 *l91_ = &x_itemp; *l91_ = (u16)(*l91_ + r92_); });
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
            case 24:;
            ({ u16 r93_ = (u16)(x_readbyte()); x_itemp = r93_; });
            ({ i16 r95_ = 255; u16 *l94_ = &x_itemp; *l94_ = (u16)(*l94_ & 255); });
            ({ u16 r96_ = (u16)(x_readbyte()); x_itemp2 = r96_; });
            ({ i16 r98_ = 255; u16 *l97_ = &x_itemp2; *l97_ = (u16)(*l97_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r100_ = 255; u16 *l99_ = &x_itemp; *l99_ = (u16)(*l99_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 70)))));
            ({ i16 r102_ = 255; u16 *l101_ = &x_itemp2; *l101_ = (u16)(*l101_ & 255); });
            ({ u16 r104_ = (u16)(x_itemp2 + x_carry); u16 *l103_ = &x_itemp; *l103_ = (u16)(*l103_ + r104_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 69)))));
            if ((i16)(x_itemp != 0)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgseg), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgseg), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_linseg), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_linseg), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r106_ = 255; u16 *l105_ = &x_itemp; *l105_ = (u16)(*l105_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r108_ = 255; u16 *l107_ = &x_itemp2; *l107_ = (u16)(*l107_ & 255); });
            ({ u16 r110_ = x_itemp2; u16 *l109_ = &x_itemp; *l109_ = (u16)(*l109_ + r110_); });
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
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r112_ = 255; u16 *l111_ = &x_itemp; *l111_ = (u16)(*l111_ & 255); });
            ({ u16 r114_ = x_carry; u16 *l113_ = &x_itemp; *l113_ = (u16)(*l113_ + r114_); });
            if ((i16)(x_itemp != 0)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msg256), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msg256), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_lin256), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_lin256), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 25:;
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r116_ = 255; u16 *l115_ = &x_itemp; *l115_ = (u16)(*l115_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 69), x_g_index3)))));
                    ({ i16 r118_ = 255; u16 *l117_ = &x_itemp2; *l117_ = (u16)(*l117_ & 255); });
                    ({ u16 r120_ = (u16)(x_itemp2 + x_carry); u16 *l119_ = &x_itemp; *l119_ = (u16)(*l119_ + r120_); });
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
            ({ i16 r122_ = 3; i16 *l121_ = &x_codeoff; *l121_ = (i16)(*l121_ + r122_); });
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r124_ = 255; u16 *l123_ = &x_itemp; *l123_ = (u16)(*l123_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                    ({ i16 r126_ = 255; u16 *l125_ = &x_itemp2; *l125_ = (u16)(*l125_ & 255); });
                    ({ u16 r128_ = (u16)(x_itemp2 + x_carry); u16 *l127_ = &x_itemp; *l127_ = (u16)(*l127_ + r128_); });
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
            case 34:;
            ({ u16 r129_ = (u16)(x_readbyte()); x_itemp = r129_; });
            ({ i16 r131_ = 255; u16 *l130_ = &x_itemp; *l130_ = (u16)(*l130_ & 255); });
            ({ u16 r132_ = (u16)(x_readbyte()); x_itemp2 = r132_; });
            ({ i16 r134_ = 255; u16 *l133_ = &x_itemp2; *l133_ = (u16)(*l133_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 2)))));
            ({ i16 r136_ = 255; u16 *l135_ = &x_itemp; *l135_ = (u16)(*l135_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 69)))));
            ({ i16 r138_ = 255; u16 *l137_ = &x_itemp2; *l137_ = (u16)(*l137_ & 255); });
            ({ u16 r140_ = x_itemp2; u16 *l139_ = &x_itemp; *l139_ = (u16)(*l139_ + r140_); });
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 2))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 2)))) = (i8)(x_itemp));
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r142_ = 255; u16 *l141_ = &x_itemp; *l141_ = (u16)(*l141_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                    ({ i16 r144_ = 255; u16 *l143_ = &x_itemp2; *l143_ = (u16)(*l143_ & 255); });
                    ({ u16 r146_ = (u16)(x_itemp2 + x_carry); u16 *l145_ = &x_itemp; *l145_ = (u16)(*l145_ + r146_); });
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
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 61)))));
            if ((i16)(x_itemp != 0)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msg64), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msg64), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_lin64), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_lin64), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 28:;
            ({ u16 r147_ = (u16)(x_readbyte()); x_itemp = r147_; });
            ({ i16 r149_ = 255; u16 *l148_ = &x_itemp; *l148_ = (u16)(*l148_ & 255); });
            ({ u16 r150_ = (u16)(x_readbyte()); x_itemp2 = r150_; });
            ({ i16 r152_ = 255; u16 *l151_ = &x_itemp2; *l151_ = (u16)(*l151_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            ({ u16 r153_ = (u16)(x_readbyte()); x_itemp = r153_; });
            ({ i16 r155_ = 255; u16 *l154_ = &x_itemp; *l154_ = (u16)(*l154_ & 255); });
            ({ u16 r156_ = (u16)(x_readbyte()); x_itemp2 = r156_; });
            ({ i16 r158_ = 255; u16 *l157_ = &x_itemp2; *l157_ = (u16)(*l157_ & 255); });
            (x_instaddr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            (x_relsect = NEAR((*(ptr *)A(NEAR(AD(x_sectlist), (x_filenum) * 4))), (i16)(x_cursect * 89)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r160_ = 255; u16 *l159_ = &x_itemp; *l159_ = (u16)(*l159_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r162_ = 255; u16 *l161_ = &x_itemp2; *l161_ = (u16)(*l161_ & 255); });
            (x_reladdr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            (x_destaddr = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r164_ = 255; u16 *l163_ = &x_destaddr; *l163_ = (u16)(*l163_ & 255); });
            ({ u16 r166_ = (u16)(x_instaddr & 65280); u16 *l165_ = &x_destaddr; *l165_ = (u16)(*l165_ + r166_); });
            ({ u16 r168_ = x_reladdr; u16 *l167_ = &x_instaddr; *l167_ = (u16)(*l167_ + r168_); });
            ({ u16 r170_ = x_reladdr; u16 *l169_ = &x_destaddr; *l169_ = (u16)(*l169_ + r170_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_destaddr));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_destaddr));
            ({ u16 *v_ = &x_instaddr; u16 o_ = (*v_); (*v_) = (u16)((*v_) + 1); o_; });
            if ((i16)((u16)(x_instaddr & 255) == 0)) {
                {
                    ({ i16 r172_ = 256; u16 *l171_ = &x_destaddr; *l171_ = (u16)(*l171_ + 256); });
                }
            }
            if ((i16)((u16)(x_instaddr & 65280) != (u16)(x_destaddr & 65280))) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgpage), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgpage), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_linpage), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_linpage), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 27:;
            ({ u16 r173_ = (u16)(x_readbyte()); x_itemp = r173_; });
            ({ i16 r175_ = 255; u16 *l174_ = &x_itemp; *l174_ = (u16)(*l174_ & 255); });
            ({ u16 r176_ = (u16)(x_readbyte()); x_itemp2 = r176_; });
            ({ i16 r178_ = 255; u16 *l177_ = &x_itemp2; *l177_ = (u16)(*l177_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            ({ u16 r179_ = (u16)(x_readbyte()); x_itemp = r179_; });
            ({ i16 r181_ = 255; u16 *l180_ = &x_itemp; *l180_ = (u16)(*l180_ & 255); });
            ({ u16 r182_ = (u16)(x_readbyte()); x_itemp2 = r182_; });
            ({ i16 r184_ = 255; u16 *l183_ = &x_itemp2; *l183_ = (u16)(*l183_ & 255); });
            ({ u16 r185_ = (u16)(x_readbyte()); x_itemp3 = r185_; });
            ({ i16 r187_ = 255; u16 *l186_ = &x_itemp3; *l186_ = (u16)(*l186_ & 255); });
            ({ u16 r188_ = (u16)(x_readbyte()); x_itemp4 = r188_; });
            ({ i16 r190_ = 255; u16 *l189_ = &x_itemp4; *l189_ = (u16)(*l189_ & 255); });
            (x_itemp4 = (u16)(SHL_u16(x_itemp4, (u16)(8)) | x_itemp3));
            (x_instaddr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ i16 r192_ = 2; u16 *l191_ = &x_instaddr; *l191_ = (u16)(*l191_ + 2); });
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codesect, 59)))));
            ({ i16 r194_ = 255; u16 *l193_ = &x_itemp; *l193_ = (u16)(*l193_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_codesect, 60)))));
            ({ i16 r196_ = 255; u16 *l195_ = &x_itemp2; *l195_ = (u16)(*l195_ & 255); });
            (x_codeaddr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r198_ = 255; u16 *l197_ = &x_itemp; *l197_ = (u16)(*l197_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r200_ = 255; u16 *l199_ = &x_itemp2; *l199_ = (u16)(*l199_ & 255); });
            (x_reladdr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r202_ = 5; u16 *l201_ = &x_itemp; *l201_ = SHR_u16(*l201_, (u16)(r202_)); });
            ({ i16 r204_ = 7; u16 *l203_ = &x_itemp; *l203_ = (u16)(*l203_ & 7); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
            ({ i16 r206_ = 255; u16 *l205_ = &x_itemp2; *l205_ = (u16)(*l205_ & 255); });
            (x_destaddr = (u16)(SHL_u16(x_itemp, (u16)(8)) | x_itemp2));
            if ((i16)(x_cputype == 5)) {
                {
                    ({ u16 r208_ = (u16)(x_itemp4 & 63488); u16 *l207_ = &x_destaddr; *l207_ = (u16)(*l207_ | r208_); });
                }
            }
            else {
                {
                    ({ u16 r210_ = (u16)(x_instaddr & 63488); u16 *l209_ = &x_destaddr; *l209_ = (u16)(*l209_ + r210_); });
                }
            }
            ({ u16 r212_ = x_reladdr; u16 *l211_ = &x_destaddr; *l211_ = (u16)(*l211_ + r212_); });
            ({ u16 r214_ = x_codeaddr; u16 *l213_ = &x_instaddr; *l213_ = (u16)(*l213_ + r214_); });
            (x_itemp = (u16)(SHR_u16(x_destaddr, (u16)(3)) & 224));
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r216_ = 31; u16 *l215_ = &x_itemp2; *l215_ = (u16)(*l215_ & 31); });
            ({ u16 r218_ = x_itemp2; u16 *l217_ = &x_itemp; *l217_ = (u16)(*l217_ | r218_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_destaddr));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_destaddr));
            if ((i16)(x_cputype == 5)) {
                {
                    ({ i16 r220_ = (-4096); u16 *l219_ = &x_instaddr; *l219_ = (u16)(*l219_ & 61440); });
                    ({ i16 r222_ = (-4096); u16 *l221_ = &x_destaddr; *l221_ = (u16)(*l221_ & 61440); });
                }
            }
            else {
                {
                    ({ i16 r224_ = (-2048); u16 *l223_ = &x_instaddr; *l223_ = (u16)(*l223_ & 63488); });
                    ({ i16 r226_ = (-2048); u16 *l225_ = &x_destaddr; *l225_ = (u16)(*l225_ & 63488); });
                }
            }
            if ((i16)(x_instaddr != x_destaddr)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgcall), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgcall), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_lincall), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_lincall), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 33:;
            ({ u16 r227_ = (u16)(x_readbyte()); x_itemp = r227_; });
            ({ i16 r229_ = 255; u16 *l228_ = &x_itemp; *l228_ = (u16)(*l228_ & 255); });
            ({ u16 r230_ = (u16)(x_readbyte()); x_itemp2 = r230_; });
            ({ i16 r232_ = 255; u16 *l231_ = &x_itemp2; *l231_ = (u16)(*l231_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            ({ u16 r233_ = (u16)(x_readbyte()); x_itemp3 = r233_; });
            ({ i16 r235_ = 255; u16 *l234_ = &x_itemp3; *l234_ = (u16)(*l234_ & 255); });
            ({ u16 r236_ = (u16)(x_readbyte()); x_itemp4 = r236_; });
            ({ i16 r238_ = 255; u16 *l237_ = &x_itemp4; *l237_ = (u16)(*l237_ & 255); });
            (x_itemp4 = (u16)(SHL_u16(x_itemp4, (u16)(8)) | x_itemp3));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r240_ = 255; u16 *l239_ = &x_itemp; *l239_ = (u16)(*l239_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r242_ = 255; u16 *l241_ = &x_itemp2; *l241_ = (u16)(*l241_ & 255); });
            (x_reladdr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r244_ = 255; u16 *l243_ = &x_itemp; *l243_ = (u16)(*l243_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
            ({ i16 r246_ = 255; u16 *l245_ = &x_itemp2; *l245_ = (u16)(*l245_ & 255); });
            (x_destaddr = (u16)(SHL_u16(x_itemp, (u16)(8)) | x_itemp2));
            if ((i16)(x_cputype == 14)) {
                {
                    ({ u16 r248_ = (u16)(x_itemp4 & 65280); u16 *l247_ = &x_destaddr; *l247_ = (u16)(*l247_ | r248_); });
                }
            }
            ({ u16 r250_ = x_reladdr; u16 *l249_ = &x_destaddr; *l249_ = (u16)(*l249_ + r250_); });
            (x_itemp = (u16)(SHR_u16(x_destaddr, (u16)(8)) & 15));
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r252_ = 144; u16 *l251_ = &x_itemp2; *l251_ = (u16)(*l251_ & 144); });
            ({ u16 r254_ = x_itemp2; u16 *l253_ = &x_itemp; *l253_ = (u16)(*l253_ | r254_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_destaddr));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_destaddr));
            if ((i16)((u16)(x_destaddr & 24576) != 0)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgjump), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgjump), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_linjump), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_linjump), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 36:;
            ({ u16 r255_ = (u16)(x_readbyte()); x_itemp = r255_; });
            ({ i16 r257_ = 255; u16 *l256_ = &x_itemp; *l256_ = (u16)(*l256_ & 255); });
            ({ u16 r258_ = (u16)(x_readbyte()); x_itemp2 = r258_; });
            ({ i16 r260_ = 255; u16 *l259_ = &x_itemp2; *l259_ = (u16)(*l259_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            ({ u16 r261_ = (u16)(x_readbyte()); x_itemp = r261_; });
            ({ i16 r263_ = 255; u16 *l262_ = &x_itemp; *l262_ = (u16)(*l262_ & 255); });
            ({ u16 r264_ = (u16)(x_readbyte()); x_itemp2 = r264_; });
            ({ i16 r266_ = 255; u16 *l265_ = &x_itemp2; *l265_ = (u16)(*l265_ & 255); });
            (x_itemp2 = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ u16 r267_ = (u16)(x_readbyte()); x_itemp3 = r267_; });
            ({ i16 r269_ = 255; u16 *l268_ = &x_itemp3; *l268_ = (u16)(*l268_ & 255); });
            ({ u16 r270_ = (u16)(x_readbyte()); x_itemp4 = r270_; });
            ({ i16 r272_ = 255; u16 *l271_ = &x_itemp4; *l271_ = (u16)(*l271_ & 255); });
            (x_itemp4 = (u16)(SHL_u16(x_itemp4, (u16)(8)) | x_itemp3));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r274_ = 255; u16 *l273_ = &x_itemp; *l273_ = (u16)(*l273_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r276_ = 255; u16 *l275_ = &x_itemp2; *l275_ = (u16)(*l275_ & 255); });
            (x_reladdr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r278_ = 255; u16 *l277_ = &x_itemp; *l277_ = (u16)(*l277_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
            ({ i16 r280_ = 255; u16 *l279_ = &x_itemp2; *l279_ = (u16)(*l279_ & 255); });
            (x_destaddr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ u16 r282_ = x_reladdr; u16 *l281_ = &x_destaddr; *l281_ = (u16)(*l281_ + r282_); });
            ({ u16 r284_ = x_itemp4; u16 *l283_ = &x_reladdr; *l283_ = (u16)(*l283_ + r284_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)((u16)(x_destaddr & 255)));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)((u16)(x_destaddr & 255)));
            if ((i16)((u16)(x_reladdr & 65280) != 7936)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msg1f), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msg1f), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_lin1f), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_lin1f), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 37:;
            ({ u16 r285_ = (u16)(x_readbyte()); x_itemp = r285_; });
            ({ i16 r287_ = 255; u16 *l286_ = &x_itemp; *l286_ = (u16)(*l286_ & 255); });
            ({ u16 r288_ = (u16)(x_readbyte()); x_itemp2 = r288_; });
            ({ i16 r290_ = 255; u16 *l289_ = &x_itemp2; *l289_ = (u16)(*l289_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            ({ u16 r291_ = (u16)(x_readbyte()); x_itemp = r291_; });
            ({ i16 r293_ = 255; u16 *l292_ = &x_itemp; *l292_ = (u16)(*l292_ & 255); });
            ({ u16 r294_ = (u16)(x_readbyte()); x_itemp2 = r294_; });
            ({ i16 r296_ = 255; u16 *l295_ = &x_itemp2; *l295_ = (u16)(*l295_ & 255); });
            (x_itemp2 = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            ({ u16 r297_ = (u16)(x_readbyte()); x_itemp3 = r297_; });
            ({ i16 r299_ = 255; u16 *l298_ = &x_itemp3; *l298_ = (u16)(*l298_ & 255); });
            ({ u16 r300_ = (u16)(x_readbyte()); x_itemp4 = r300_; });
            ({ i16 r302_ = 255; u16 *l301_ = &x_itemp4; *l301_ = (u16)(*l301_ & 255); });
            (x_itemp4 = (u16)(SHL_u16(x_itemp4, (u16)(8)) | x_itemp3));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r304_ = 255; u16 *l303_ = &x_itemp; *l303_ = (u16)(*l303_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r306_ = 255; u16 *l305_ = &x_itemp2; *l305_ = (u16)(*l305_ & 255); });
            (x_reladdr = (u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r308_ = 255; u16 *l307_ = &x_itemp; *l307_ = (u16)(*l307_ & 255); });
            (x_destaddr = (u16)(x_itemp & 255));
            ({ u16 r310_ = x_reladdr; u16 *l309_ = &x_destaddr; *l309_ = (u16)(*l309_ + r310_); });
            ({ u16 r312_ = x_itemp4; u16 *l311_ = &x_reladdr; *l311_ = (u16)(*l311_ + r312_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)((u16)(x_destaddr & 255)));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)((u16)(x_destaddr & 255)));
            if ((i16)((u16)(x_reladdr & 65280) != 65280)) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msgff), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msgff), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_linff), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_linff), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 3:;
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r314_ = 255; u16 *l313_ = &x_itemp; *l313_ = (u16)(*l313_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r316_ = 255; u16 *l315_ = &x_itemp2; *l315_ = (u16)(*l315_ & 255); });
            ({ u16 r318_ = x_itemp2; u16 *l317_ = &x_itemp; *l317_ = (u16)(*l317_ + r318_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp));
            break;
            case 4:;
            ({ u16 r319_ = (u16)(x_readbyte()); x_itemp = r319_; });
            ({ i16 r321_ = 255; u16 *l320_ = &x_itemp; *l320_ = (u16)(*l320_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r323_ = 255; u16 *l322_ = &x_itemp2; *l322_ = (u16)(*l322_ & 255); });
            ({ u16 r325_ = x_itemp2; u16 *l324_ = &x_itemp; *l324_ = (u16)(*l324_ + r325_); });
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
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r327_ = 255; u16 *l326_ = &x_itemp2; *l326_ = (u16)(*l326_ & 255); });
            (x_itemp = (u16)((u16)((*(i8 *)A(NEAR(x_relsect, 60)))) + x_carry));
            ({ i16 r329_ = 255; u16 *l328_ = &x_itemp; *l328_ = (u16)(*l328_ & 255); });
            ({ u16 r331_ = x_itemp; u16 *l330_ = &x_itemp2; *l330_ = (u16)(*l330_ + r331_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp2));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp2));
            break;
            case 32:;
            ({ u16 r332_ = (u16)(x_readbyte()); x_itemp = r332_; });
            ({ i16 r334_ = 255; u16 *l333_ = &x_itemp; *l333_ = (u16)(*l333_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r336_ = 255; u16 *l335_ = &x_itemp2; *l335_ = (u16)(*l335_ & 255); });
            ({ u16 r338_ = x_itemp2; u16 *l337_ = &x_itemp; *l337_ = (u16)(*l337_ + r338_); });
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
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r340_ = 255; u16 *l339_ = &x_itemp2; *l339_ = (u16)(*l339_ & 255); });
            (x_itemp = (u16)((u16)((*(i8 *)A(NEAR(x_relsect, 60)))) + x_carry));
            ({ i16 r342_ = 255; u16 *l341_ = &x_itemp; *l341_ = (u16)(*l341_ & 255); });
            ({ u16 r344_ = x_itemp; u16 *l343_ = &x_itemp2; *l343_ = (u16)(*l343_ + r344_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp2));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp2));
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
            ({ i16 r346_ = 255; u16 *l345_ = &x_itemp3; *l345_ = (u16)(*l345_ & 255); });
            (x_itemp = (u16)((u16)((*(i8 *)A(NEAR(x_relsect, 61)))) + x_carry));
            ({ i16 r348_ = 255; u16 *l347_ = &x_itemp; *l347_ = (u16)(*l347_ & 255); });
            ({ u16 r350_ = x_itemp; u16 *l349_ = &x_itemp3; *l349_ = (u16)(*l349_ + r350_); });
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_itemp3));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_itemp3));
            break;
            case 30:;
            ({ u16 r351_ = (u16)(x_readbyte()); x_itemp = r351_; });
            ({ i16 r353_ = 255; u16 *l352_ = &x_itemp; *l352_ = (u16)(*l352_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r355_ = 255; u16 *l354_ = &x_itemp2; *l354_ = (u16)(*l354_ & 255); });
            ({ u16 r357_ = x_itemp2; u16 *l356_ = &x_itemp; *l356_ = (u16)(*l356_ + r357_); });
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
            ({ u16 r358_ = (u16)(x_readbyte()); x_itemp2 = r358_; });
            ({ i16 r360_ = 255; u16 *l359_ = &x_itemp2; *l359_ = (u16)(*l359_ & 255); });
            (x_itemp = (u16)((u16)((*(i8 *)A(NEAR(x_relsect, 60)))) + x_carry));
            ({ i16 r362_ = 255; u16 *l361_ = &x_itemp; *l361_ = (u16)(*l361_ & 255); });
            ({ u16 r364_ = x_itemp; u16 *l363_ = &x_itemp2; *l363_ = (u16)(*l363_ + r364_); });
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
            ({ i16 r366_ = 255; u16 *l365_ = &x_itemp3; *l365_ = (u16)(*l365_ & 255); });
            (x_itemp = (u16)((u16)((*(i8 *)A(NEAR(x_relsect, 69)))) + x_carry));
            ({ i16 r368_ = 255; u16 *l367_ = &x_itemp; *l367_ = (u16)(*l367_ & 255); });
            ({ u16 r370_ = x_itemp; u16 *l369_ = &x_itemp3; *l369_ = (u16)(*l369_ + r370_); });
            ((*(i8 *)A(NEAR(x_codebuf, x_codeoff))) = (i8)(x_itemp3));
            ((*(i8 *)A(NEAR(AD(x_codelst), x_codeoff))) = (i8)(x_itemp3));
            break;
            case 31:;
            ({ u16 r371_ = (u16)(x_readbyte()); x_itemp = r371_; });
            ({ i16 r373_ = 255; u16 *l372_ = &x_itemp; *l372_ = (u16)(*l372_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r375_ = 255; u16 *l374_ = &x_itemp2; *l374_ = (u16)(*l374_ & 255); });
            ({ u16 r377_ = x_itemp2; u16 *l376_ = &x_itemp; *l376_ = (u16)(*l376_ + r377_); });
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
            ({ u16 r378_ = (u16)(x_readbyte()); x_itemp2 = r378_; });
            ({ i16 r380_ = 255; u16 *l379_ = &x_itemp2; *l379_ = (u16)(*l379_ & 255); });
            (x_itemp = (u16)((u16)((*(i8 *)A(NEAR(x_relsect, 60)))) + x_carry));
            ({ i16 r382_ = 255; u16 *l381_ = &x_itemp; *l381_ = (u16)(*l381_ & 255); });
            ({ u16 r384_ = x_itemp; u16 *l383_ = &x_itemp2; *l383_ = (u16)(*l383_ + r384_); });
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
            ({ i16 r386_ = 255; u16 *l385_ = &x_itemp3; *l385_ = (u16)(*l385_ & 255); });
            (x_itemp = (u16)((u16)((*(i8 *)A(NEAR(x_relsect, 61)))) + x_carry));
            ({ i16 r388_ = 255; u16 *l387_ = &x_itemp; *l387_ = (u16)(*l387_ & 255); });
            ({ u16 r390_ = x_itemp; u16 *l389_ = &x_itemp3; *l389_ = (u16)(*l389_ + r390_); });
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
            ({ i16 r392_ = 255; u16 *l391_ = &x_itemp4; *l391_ = (u16)(*l391_ & 255); });
            (x_itemp = (u16)((u16)((*(i8 *)A(NEAR(x_relsect, 62)))) + x_carry));
            ({ i16 r394_ = 255; u16 *l393_ = &x_itemp; *l393_ = (u16)(*l393_ & 255); });
            ({ u16 r396_ = x_itemp; u16 *l395_ = &x_itemp4; *l395_ = (u16)(*l395_ + r396_); });
            ((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1))) = (i8)(x_itemp4));
            ((*(i8 *)A(NEAR(AD(x_codelst), (i16)(x_codeoff + 1)))) = (i8)(x_itemp4));
            break;
            case 8:;
            ({ u16 r397_ = (u16)(x_readbyte()); x_itemp = r397_; });
            ({ i16 r399_ = 255; u16 *l398_ = &x_itemp; *l398_ = (u16)(*l398_ & 255); });
            ({ u16 r400_ = (u16)(x_readbyte()); x_itemp2 = r400_; });
            ({ i16 r402_ = 255; u16 *l401_ = &x_itemp2; *l401_ = (u16)(*l401_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r404_ = 255; u16 *l403_ = &x_itemp; *l403_ = (u16)(*l403_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r406_ = 255; u16 *l405_ = &x_itemp2; *l405_ = (u16)(*l405_ & 255); });
            ({ u16 r408_ = x_itemp2; u16 *l407_ = &x_itemp; *l407_ = (u16)(*l407_ + r408_); });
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
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r410_ = 255; u16 *l409_ = &x_itemp; *l409_ = (u16)(*l409_ & 255); });
            ({ u16 r412_ = x_carry; u16 *l411_ = &x_itemp; *l411_ = (u16)(*l411_ + r412_); });
            if ((i16)((i16)(x_cputype != 15) && (i16)(x_itemp != 0))) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msg256), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msg256), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_lin256), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_lin256), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 11:;
            ({ u16 r413_ = (u16)(x_readbyte()); x_itemp = r413_; });
            ({ i16 r415_ = 255; u16 *l414_ = &x_itemp; *l414_ = (u16)(*l414_ & 255); });
            ({ u16 r416_ = (u16)(x_readbyte()); x_itemp2 = r416_; });
            ({ i16 r418_ = 255; u16 *l417_ = &x_itemp2; *l417_ = (u16)(*l417_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
            ({ i16 r420_ = 255; u16 *l419_ = &x_itemp; *l419_ = (u16)(*l419_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r422_ = 255; u16 *l421_ = &x_itemp2; *l421_ = (u16)(*l421_ & 255); });
            ({ u16 r424_ = x_itemp2; u16 *l423_ = &x_itemp; *l423_ = (u16)(*l423_ + r424_); });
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
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r426_ = 255; u16 *l425_ = &x_itemp; *l425_ = (u16)(*l425_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r428_ = 255; u16 *l427_ = &x_itemp2; *l427_ = (u16)(*l427_ & 255); });
            ({ u16 r430_ = (u16)(x_itemp2 + x_carry); u16 *l429_ = &x_itemp; *l429_ = (u16)(*l429_ + r430_); });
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
            for ((x_g_count = 2); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp3 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_count)))));
                    ({ i16 r432_ = 255; u16 *l431_ = &x_itemp3; *l431_ = (u16)(*l431_ & 255); });
                    ({ u16 r434_ = x_carry; u16 *l433_ = &x_itemp3; *l433_ = (u16)(*l433_ + r434_); });
                    ({ u16 r436_ = x_itemp3; u16 *l435_ = &x_itemp2; *l435_ = (u16)(*l435_ | r436_); });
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
            if ((i16)((i16)((u16)(x_itemp & 128) != 0) || (i16)(x_itemp2 != 0))) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msglo32), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msglo32), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_linlo32), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_linlo32), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 12:;
            ({ u16 r437_ = (u16)(x_readbyte()); x_itemp = r437_; });
            ({ i16 r439_ = 255; u16 *l438_ = &x_itemp; *l438_ = (u16)(*l438_ & 255); });
            ({ u16 r440_ = (u16)(x_readbyte()); x_itemp2 = r440_; });
            ({ i16 r442_ = 255; u16 *l441_ = &x_itemp2; *l441_ = (u16)(*l441_ & 255); });
            (x_recline = (i16)((u16)(SHL_u16(x_itemp2, (u16)(8)) | x_itemp)));
            (x_itemp = (u16)((*(i8 *)A(NEAR(NEAR(x_codebuf, x_codeoff), 1)))));
            ({ i16 r444_ = 255; u16 *l443_ = &x_itemp; *l443_ = (u16)(*l443_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_relsect, 59)))));
            ({ i16 r446_ = 255; u16 *l445_ = &x_itemp2; *l445_ = (u16)(*l445_ & 255); });
            ({ u16 r448_ = x_itemp2; u16 *l447_ = &x_itemp; *l447_ = (u16)(*l447_ + r448_); });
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
            (x_itemp = (u16)((*(i8 *)A(NEAR(x_relsect, 60)))));
            ({ i16 r450_ = 255; u16 *l449_ = &x_itemp; *l449_ = (u16)(*l449_ & 255); });
            (x_itemp2 = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
            ({ i16 r452_ = 255; u16 *l451_ = &x_itemp2; *l451_ = (u16)(*l451_ & 255); });
            ({ u16 r454_ = (u16)(x_itemp2 + x_carry); u16 *l453_ = &x_itemp; *l453_ = (u16)(*l453_ + r454_); });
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
            for ((x_g_count = 2); (i16)(x_g_count != 4); ({ i16 *v_ = &x_g_count; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp3 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_count)))));
                    ({ i16 r456_ = 255; u16 *l455_ = &x_itemp3; *l455_ = (u16)(*l455_ & 255); });
                    (x_itemp5 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 35), x_g_count)))));
                    ({ i16 r458_ = 255; u16 *l457_ = &x_itemp5; *l457_ = (u16)(*l457_ & 255); });
                    ({ u16 r460_ = (u16)(x_itemp5 + x_carry); u16 *l459_ = &x_itemp3; *l459_ = (u16)(*l459_ + r460_); });
                    ({ u16 r462_ = x_itemp3; u16 *l461_ = &x_itemp2; *l461_ = (u16)(*l461_ & r462_); });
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
            if ((i16)((i16)((u16)(x_itemp & 128) != 128) || (i16)(x_itemp2 != 255))) {
                {
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_msghi32), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_msghi32), x_g_index3))));
                        }
                    }
                    x_putfname(x_filenum);
                    ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = 10);
                    for ((x_g_index3 = 0); (i16)((i16)((*(i8 *)A(NEAR(AD(x_linhi32), x_g_index3)))) != 0); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                        {
                            ((*(i8 *)A(({ ptr *v_ = &x_lineptr; ptr o_ = (*v_); (*v_) = NEAR((*v_), 1); o_; }))) = (*(i8 *)A(NEAR(AD(x_linhi32), x_g_index3))));
                        }
                    }
                    x_sprintf(x_lineptr, AD(x_fmtline), (const u16[]){(u16)((u32)(x_recline)), 0, 0});
                    x_lstline(x_linebuf);
                    (x_lineptr = x_linebuf);
                    ({ i16 *v_ = &x_nerrors; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
                }
            }
            break;
            case 1:;
            (x_carry = 0);
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r464_ = 255; u16 *l463_ = &x_itemp; *l463_ = (u16)(*l463_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                    ({ i16 r466_ = 255; u16 *l465_ = &x_itemp2; *l465_ = (u16)(*l465_ & 255); });
                    ({ u16 r468_ = (u16)(x_itemp2 + x_carry); u16 *l467_ = &x_itemp; *l467_ = (u16)(*l467_ + r468_); });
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
            break;
            case 2:;
            (x_carry = 0);
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r470_ = 255; u16 *l469_ = &x_itemp; *l469_ = (u16)(*l469_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                    ({ i16 r472_ = 255; u16 *l471_ = &x_itemp2; *l471_ = (u16)(*l471_ & 255); });
                    ({ u16 r474_ = (u16)(x_itemp2 + x_carry); u16 *l473_ = &x_itemp; *l473_ = (u16)(*l473_ + r474_); });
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
            case 16:;
            (x_carry = 0);
            ({ i16 *v_ = &x_codeoff; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; });
            for ((x_g_index3 = 0); (i16)(x_g_index3 != 2); ({ i16 *v_ = &x_g_index3; i16 o_ = (*v_); (*v_) = (i16)((*v_) + 1); o_; })) {
                {
                    (x_itemp = (u16)((*(i8 *)A(NEAR(x_codebuf, x_codeoff)))));
                    ({ i16 r476_ = 255; u16 *l475_ = &x_itemp; *l475_ = (u16)(*l475_ & 255); });
                    (x_itemp2 = (u16)((*(i8 *)A(NEAR(NEAR(x_relsect, 59), x_g_index3)))));
                    ({ i16 r478_ = 255; u16 *l477_ = &x_itemp2; *l477_ = (u16)(*l477_ & 255); });
                    ({ u16 r480_ = (u16)(x_itemp2 + x_carry); u16 *l479_ = &x_itemp; *l479_ = (u16)(*l479_ + r480_); });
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
            case 6:;
            x_rel06();
            break;
            case 18:;
            x_rpcrel();
            break;
            case 7:;
            x_rel07();
            break;
            case 35:;
            x_rel23();
            break;
            case 5:;
            x_rel05();
            break;
            case 29:;
            x_rel1d();
            break;
            case 9:;
            x_rel09();
            break;
            case 10:;
            x_rlong();
            break;
            case 14:;
            x_rel0e();
            break;
            case 13:;
            x_rel0d();
            break;
            default:;
            x_printf(AD(t_reloc_22), (const u16[]){(u16)((u32)(x_g_index3)), 0, 0});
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

void setup_reloc(void)
{
    memcpy(&x_msg256, &first_msg256, sizeof first_msg256);
    memcpy(&x_lin256, &first_lin256, sizeof first_lin256);
    memcpy(&x_msglo32, &first_msglo32, sizeof first_msglo32);
    memcpy(&x_linlo32, &first_linlo32, sizeof first_linlo32);
    memcpy(&x_msghi32, &first_msghi32, sizeof first_msghi32);
    memcpy(&x_linhi32, &first_linhi32, sizeof first_linhi32);
    memcpy(&x_msg64, &first_msg64, sizeof first_msg64);
    memcpy(&x_lin64, &first_lin64, sizeof first_lin64);
    memcpy(&x_msgseg, &first_msgseg, sizeof first_msgseg);
    memcpy(&x_linseg, &first_linseg, sizeof first_linseg);
    memcpy(&x_msgfar, &first_msgfar, sizeof first_msgfar);
    memcpy(&x_linfar, &first_linfar, sizeof first_linfar);
    memcpy(&x_msgpage, &first_msgpage, sizeof first_msgpage);
    memcpy(&x_linpage, &first_linpage, sizeof first_linpage);
    memcpy(&x_msgcall, &first_msgcall, sizeof first_msgcall);
    memcpy(&x_lincall, &first_lincall, sizeof first_lincall);
    memcpy(&x_msgjump, &first_msgjump, sizeof first_msgjump);
    memcpy(&x_linjump, &first_linjump, sizeof first_linjump);
    memcpy(&x_msg1f, &first_msg1f, sizeof first_msg1f);
    memcpy(&x_lin1f, &first_lin1f, sizeof first_lin1f);
    memcpy(&x_msgff, &first_msgff, sizeof first_msgff);
    memcpy(&x_linff, &first_linff, sizeof first_linff);
    memcpy(&x_msgbit, &first_msgbit, sizeof first_msgbit);
    memcpy(&x_linbit, &first_linbit, sizeof first_linbit);
    memcpy(&x_fmtline, &first_fmtline, sizeof first_fmtline);
}
