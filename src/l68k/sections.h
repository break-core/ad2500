/*
 * Section entries. Each input file has a list of them, SECTSIZE bytes each,
 * starting with the name. The code reaches them through character pointers.
 *
 * Addresses and sizes are ten bytes, low byte first, and segments two bytes.
 * The names come from what setaddrs does with the fields. Those marked guess
 * have to be checked against the modules that fill them in.
 */
#define HASADDR 0x20 /* the user or the source gave the section an address */
#define NOCODE 0x21  /* only gives addresses, no code is written */
#define FLAGS 0x22   /* 2 keeps a separate address range (guess), 4 not known */
#define OFFSET 0x23  /* added to the address */
#define OFFSEG 0x2D  /* added to the segment */
#define ADDR 0x2F
#define ADDRSEG 0x39
#define LOAD 0x3B /* start of the section, added to fields that refer to it */
#define LOADSEG0 0x45
#define DONE 0x47 /* the address is final */
#define SIZE 0x48
#define UNUSED 0x52   /* no code was put into it yet */
#define NEWSTART 0x53 /* its part in this file has its own start */
#define SECTNUM 0x54  /* number of the output section */
#define SECT55 0x55
#define SECT56 0x56
#define INMAP 0x57 /* the map records have its name */
#define SECTSIZE 0x59

/* Output sections */
#define MAXSECT 256
