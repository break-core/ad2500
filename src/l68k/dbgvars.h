/*
 * Globals of the symbol walk and the debug file.
 */

/* Symbol walk */
extern int cmpcol;  /* 9A2C, characters compared */
extern int isabove; /* 9A2E */
extern int isbelow; /* 9A30 */

/* Debug file */
#define DBGLEN 0x500

extern int dbgfd;    /* 99EE */
extern char *dbgbuf; /* 8C50 */
extern char *dbgend; /* 8C54 */
extern char *dbgptr; /* 8C58 */
extern long dbgpos;  /* A27E, where the size of a block goes */

/* Bytes 2D to 32 of the symbol being written */
extern char symb2d; /* 1A8D */
extern char symb2e; /* 1A8E */
extern char symb2f; /* 1A8F */
extern char symb30; /* 1A90 */
extern char symb31; /* 1A91 */
extern char symb32; /* 1A92 */
