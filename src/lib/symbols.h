/*
 * Symbol table of the librarian, see symbols.c.
 */

#define SYMLEN 32    /* characters of a name that count */
#define SYMMOD 0x3B  /* number of its module in the record, low byte first */
#define SYMDATA 0x3D /* bytes of a symbol's record in a library */
#define NHASH 256    /* chains of the hash table */

struct symbol {
    char name[SYMDATA];  /* the record as the file has it, name first */
    struct symbol *next; /* 3D */
};
