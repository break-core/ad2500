/* Only what the programs use. The runtime does the work */
struct _iobuf {
    int id;
};

extern struct _iobuf _iob[20];

#define FILE struct _iobuf
#define NULL 0L
#define EOF (-1)
#define stdin (&_iob[0])
#define stdout (&_iob[1])
#define stderr (&_iob[2])
#define getc(p) fgetc(p)
#define getchar() fgetc(stdin)
#define putc(c, p) fputc(c, p)
#define putchar(c) fputc(c, stdout)
#define fflush(p) flushfil(p)

extern FILE *fopen();
