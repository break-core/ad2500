/*
 * Object files, and the counts and file names of the modules.
 */

#define OBJFILE 0x5A  /* first byte of an object file */
#define PACKFILE 0x5C /* first byte of a packed object file */

extern int prefixed; /* 1A46, the symbol of the module has a character more than its name */
extern int ispacked; /* 1A4A, the file is a packed object file */
extern int exists;   /* 1A4C, the library has the module already */
extern int g_count2; /* 1A56 */
extern int g_index2; /* 1A58 */
extern int g_count;  /* 1A5A */

/* Counts by the number of the module */
extern int sectcnt[];  /* 1A62 */
extern int extcount[]; /* 1C62 */
extern int globcnt[];  /* 1E62 */

extern char recbyte;       /* 206A */
extern char *g_ptr;        /* 206E */
extern char symbuf[];      /* 21A6, a symbol from a file */
extern char objname[];     /* 245C, the object file */
extern char filetab[][50]; /* 24CB, file each module comes from */
extern long globpos[];     /* 56E3, place of its global symbols in the file */
