/*
 * What the librarian needs of the Lattice Curses Library 1.03. We don't have
 * the original header, so this is written from the way the program uses it.
 */

#define ERR 0
#define TRUE 1
#define FALSE 0

typedef struct {
    int unused[4]; /* not used here */
    int _cury;     /* 08 */
    int _curx;     /* 0A */
    int _flags;    /* 0C, not used here */
    char _attrs;   /* 0E, attribute of new characters */
} WINDOW;

extern WINDOW *stdscr; /* 18DD */
extern char _echoit;   /* 18D2 */
extern char _normal;   /* 18C9, attribute of normal text */
extern char _standout; /* 18CA, attribute of highlighted text */

extern WINDOW *initscr();
extern WINDOW *newwin();

#define noecho() (_echoit = FALSE)
#define echo() (_echoit = TRUE)
#define clear() wclear(stdscr)
#define addstr(s) waddstr(stdscr, s)
#define refresh() wrefresh(stdscr)
#define getyx(w, y, x) y = (w)->_cury, x = (w)->_curx
#define mvwaddstr(w, y, x, s) (wmove(w, y, x) == ERR ? ERR : waddstr(w, s))
#define wstandout(w) ((w)->_attrs = _standout)
#define wstandend(w) ((w)->_attrs = _normal)
