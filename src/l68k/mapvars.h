/*
 * Globals of the load map. The map of a file with records is made from the
 * records that putrec keeps in memory.
 */

/* Marks between the parts of the map records */
#define RECFILE 1    /* file name, up to a 0 */
#define RECSECT 2    /* section number and name, up to a 0 */
#define RECSTART 3   /* address of the first byte */
#define RECEND 4     /* address of the last byte */
#define RECDONE 0x7F /* end of all records */

#define MAPWIDTH 78 /* stars in a line of the map */

extern char mapmore; /* 1A77, there are sections with higher numbers */
extern char mapsect; /* 1A71, number of the section being shown */

/* Place in the records where the current file starts */
extern char *savptr; /* 8C40 */
extern int savleft;  /* 9A24 */
extern int savnum;   /* 9A28 */

extern int mapopen; /* 9A2A, a section still needs its RECEND */

/* Addresses, low byte first */
extern char lastadr[];  /* 2079, last byte of a section */
extern char mapseg[];   /* 209B, segment being shown, 2 bytes */
extern char mapstart[]; /* 209D, address being shown, 10 bytes */
extern char mapend[];   /* 20A7, its last byte */
extern char mapsize[];  /* 20B1 */
extern char recseg[];   /* 20BB, segment of the next record */
extern char recadr[];   /* 20BD, its address */
extern char wantadr[];  /* 20C7, address that would follow the last one */
