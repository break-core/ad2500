extern char _ctype[];

#define _U 1
#define _L 2
#define isupper(c) (_ctype[(c) + 1] & _U)
#define islower(c) (_ctype[(c) + 1] & _L)
#define toupper(c) (islower(c) ? ((c) - ('a' - 'A')) : (c))
#define tolower(c) (isupper(c) ? ((c) + ('a' - 'A')) : (c))
