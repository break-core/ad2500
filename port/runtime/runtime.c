// Stands in for DOS and the Lattice C library
// Only needs kernel32, so there's nothing to install next to the programs

#include "lattice.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "console.h"

#define NFILES 20
#define BLOCK 0x10000
#define TEXTBUF 0x1000
#define RAW 0x8000
#define DOS_EOF 0x1A

struct file {
    HANDLE handle;
    int open;
    int raw;
};

DATA u16 x__iob[20];
DATA u8 x__ctype[257];
u8 low_memory[0x10000];

static struct file files[NFILES];
static u8 outbuf[TEXTBUF];
static int outsize;
static HANDLE printer = INVALID_HANDLE_VALUE;

// GCC calls these two on its own
void *memcpy(void *to, const void *from, size_t size)
{
    u8 *t = to;
    const u8 *f = from;
    while (size-- != 0) {
        *t++ = *f++;
    }
    return to;
}

void *memset(void *to, int value, size_t size)
{
    volatile u8 *t = to;
    while (size-- != 0) {
        *t++ = (u8)value;
    }
    return to;
}

static char *str(ptr p)
{
    return A(p);
}

// Files

static struct file *getfile(i16 fd)
{
    if (fd < 0 || fd >= NFILES || files[fd].open == 0) {
        return 0;
    }
    return &files[fd];
}

i16 x_open(ptr name, i16 mode)
{
    DWORD access = GENERIC_READ;
    DWORD how = OPEN_EXISTING;
    int fd;

    for (fd = 5; fd < NFILES && files[fd].open != 0; fd++) {
    }
    if (fd == NFILES) {
        return -1;
    }
    if ((mode & 3) == 1) {
        access = GENERIC_WRITE;
    }
    if ((mode & 3) == 2) {
        access = GENERIC_READ | GENERIC_WRITE;
    }
    // Creating a file opens it for both on DOS, even if the mode says read only
    if (mode & 0x200) {
        access = GENERIC_READ | GENERIC_WRITE;
        how = CREATE_ALWAYS;
    } else if (mode & 0x100) {
        access = GENERIC_READ | GENERIC_WRITE;
        how = OPEN_ALWAYS;
    }
    HANDLE h = CreateFileA(str(name), access, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, how,
                           FILE_ATTRIBUTE_NORMAL, 0);
    if (h == INVALID_HANDLE_VALUE) {
        return -1;
    }
    files[fd].handle = h;
    files[fd].raw = (mode & RAW) != 0;
    files[fd].open = 1;
    return (i16)fd;
}

i16 x_creat(ptr name, i16 mode)
{
    return x_open(name, (i16)((mode & RAW) | 0x301));
}

i16 x_close(i16 fd)
{
    struct file *f = getfile(fd);
    if (f == 0) {
        return -1;
    }
    CloseHandle(f->handle);
    f->open = 0;
    return 0;
}

i32 x_lseek(i16 fd, i32 offset, i16 origin)
{
    struct file *f = getfile(fd);
    if (f == 0) {
        return -1;
    }
    return (i32)SetFilePointer(f->handle, offset, 0, (DWORD)origin);
}

// Text files lose every CR, and Ctrl Z ends them
u16 x_read(i16 fd, ptr buf, u16 size)
{
    struct file *f = getfile(fd);
    u8 *p = A(buf);
    DWORD got = 0;

    if (f == 0) {
        return 0xFFFF;
    }
    for (;;) {
        if (!ReadFile(f->handle, p, size, &got, 0)) {
            return GetLastError() == ERROR_BROKEN_PIPE ? 0 : 0xFFFF;
        }
        if (f->raw) {
            return (u16)got;
        }
        DWORD kept = 0;
        for (DWORD i = 0; i < got; i++) {
            if (p[i] == DOS_EOF) {
                SetFilePointer(f->handle, (LONG)(i - got), 0, FILE_CURRENT);
                return (u16)kept;
            }
            if (p[i] != '\r') {
                p[kept++] = p[i];
            }
        }
        if (kept != 0 || got == 0) {
            return (u16)kept;
        }
    }
}

static void put(HANDLE h, const u8 *data, DWORD size)
{
    while (size != 0) {
        DWORD done = 0;
        if (!WriteFile(h, data, size, &done, 0) || done == 0) {
            return;
        }
        data += done;
        size -= done;
    }
}

// Writes LF as CR LF, unless the CR is already there
static void puttext(HANDLE h, const u8 *data, DWORD size)
{
    u8 out[256];
    DWORD n = 0;
    u8 last = 0;

    for (DWORD i = 0; i < size; i++) {
        if (data[i] == '\n' && last != '\r') {
            out[n++] = '\r';
        }
        last = data[i];
        out[n++] = last;
        if (n >= sizeof out - 2) {
            put(h, out, n);
            n = 0;
        }
    }
    put(h, out, n);
}

u16 x_write(i16 fd, ptr buf, u16 size)
{
    struct file *f = getfile(fd);
    DWORD done = 0;

    if (f == 0) {
        return 0xFFFF;
    }
    if (!f->raw) {
        puttext(f->handle, A(buf), size);
        return size;
    }
    // On DOS, writing nothing cuts the file off here
    if (size == 0) {
        SetEndOfFile(f->handle);
        return 0;
    }
    if (!WriteFile(f->handle, A(buf), size, &done, 0)) {
        return 0xFFFF;
    }
    return (u16)done;
}

i16 x_unlink(ptr name)
{
    return DeleteFileA(str(name)) ? 0 : -1;
}

i16 x_remove(ptr name)
{
    return x_unlink(name);
}

i16 x_rename(ptr from, ptr to)
{
    return MoveFileA(str(from), str(to)) ? 0 : -1;
}

i16 x_access(ptr name, i16 mode)
{
    DWORD a = GetFileAttributesA(str(name));
    if (a == INVALID_FILE_ATTRIBUTES) {
        return -1;
    }
    if ((mode & 2) != 0 && (a & FILE_ATTRIBUTE_READONLY) != 0) {
        return -1;
    }
    return 0;
}

// Console output, the standard files are the first three

static void flushout(void)
{
    puttext(GetStdHandle(STD_OUTPUT_HANDLE), outbuf, (DWORD)outsize);
    outsize = 0;
}

static void outchar(u8 c)
{
    outbuf[outsize++] = c;
    if (outsize == TEXTBUF || c == '\n') {
        flushout();
    }
}

i16 x_fputc(i16 c, ptr file)
{
    outchar((u8)c);
    return (u8)c;
}

i16 x_flushfil(ptr file)
{
    flushout();
    return 0;
}

static i16 readkey(void)
{
    u8 c;
    DWORD got = 0;

    flushout();
    if (!ReadFile(GetStdHandle(STD_INPUT_HANDLE), &c, 1, &got, 0) || got == 0) {
        return -1;
    }
    return c;
}

i16 x_fgetc(ptr file)
{
    i16 c;

    do {
        c = readkey();
    } while (c == '\r');
    // They never check for the end of a file here, the originals hang and overwrite their memory
    if (c == -1 || c == DOS_EOF) {
        x_exit(1);
    }
    return c;
}

// The rest of stdio is only for the VMS version and reports that are switched off
ptr x_fopen(ptr name, ptr mode)
{
    return 0;
}

i16 x_fclose(ptr file)
{
    return -1;
}

i16 x_fread(ptr buf, i16 size, i16 count, ptr file)
{
    return 0;
}

i16 x_fseek(ptr file, i32 offset, i16 origin)
{
    return -1;
}

// Text output

typedef void (*sink)(void *where, u8 c);

struct number {
    char text[12];
    int size;
};

static void digits(struct number *n, u32 value, u32 base)
{
    char back[12];
    int i = 0;
    do {
        back[i++] = "0123456789abcdef"[value % base];
        value /= base;
    } while (value != 0);
    while (i != 0) {
        n->text[n->size++] = back[--i];
    }
}

static int format(sink out, void *where, ptr fmt, const u16 *words)
{
    const char *f = A(fmt);
    int total = 0;

    for (; *f != 0; f++) {
        if (*f != '%') {
            out(where, (u8)*f);
            total++;
            continue;
        }
        f++;
        int left = 0;
        char pad = ' ';
        int width = 0;
        int most = -1;
        int wide = 0;
        if (*f == '-') {
            left = 1;
            f++;
        }
        if (*f == '0') {
            pad = '0';
            f++;
        }
        while (*f >= '0' && *f <= '9') {
            width = width * 10 + *f++ - '0';
        }
        if (*f == '.') {
            most = 0;
            f++;
            while (*f >= '0' && *f <= '9') {
                most = most * 10 + *f++ - '0';
            }
        }
        if (*f == 'l') {
            wide = 1;
            f++;
        }
        struct number n = {.size = 0};
        const char *text = n.text;
        int size;
        if (*f == 's') {
            text = A(LONGAT(words, 0));
            words += 2;
            for (size = 0; text[size] != 0 && size != most; size++) {
            }
        } else if (*f == 'c') {
            n.text[0] = (char)*words++;
            size = 1;
        } else if (*f == 'd' || *f == 'u' || *f == 'x') {
            u32 v = wide ? LONGAT(words, 0) : words[0];
            words += 1 + wide;
            if (*f == 'd') {
                i32 s = wide ? (i32)v : (i16)v;
                if (s < 0) {
                    n.text[n.size++] = '-';
                    s = (i32)(0 - (u32)s);
                }
                v = (u32)s;
            }
            digits(&n, v, *f == 'x' ? 16 : 10);
            size = n.size;
        } else {
            n.text[0] = *f;
            size = 1;
        }
        int fill = width > size ? width - size : 0;
        total += size + fill;
        if (!left && pad == '0' && *text == '-') {
            out(where, (u8)*text++);
            size--;
        }
        for (int i = 0; !left && i < fill; i++) {
            out(where, (u8)pad);
        }
        for (int i = 0; i < size; i++) {
            out(where, (u8)text[i]);
        }
        for (int i = 0; left && i < fill; i++) {
            out(where, ' ');
        }
    }
    return total;
}

static void tostdout(void *where, u8 c)
{
    outchar(c);
}

static void tomemory(void *where, u8 c)
{
    *(*(u8 **)where)++ = c;
}

i16 x_printf(ptr fmt, const u16 *words)
{
    return (i16)format(tostdout, 0, fmt, words);
}

i16 x_sprintf(ptr out, ptr fmt, const u16 *words)
{
    u8 *p = A(out);
    int n = format(tomemory, &p, fmt, words);
    *p = 0;
    return (i16)n;
}

i16 x_fprintf(ptr file, ptr fmt, const u16 *words)
{
    return -1;
}

struct winout {
    ptr win;
};

static void towindow(void *where, u8 c)
{
    x_waddch(((struct winout *)where)->win, c);
}

i16 x_wprintw(ptr win, ptr fmt, const u16 *words)
{
    struct winout w = {win};
    format(towindow, &w, fmt, words);
    return 1;
}

struct scaled {
    u64 value;
    int power;
};

static void shiftup(struct scaled *n)
{
    while ((n->value >> 63) == 0) {
        n->value <<= 1;
        n->power--;
    }
}

static u64 tenth(u64 value)
{
    u32 rest = 0;
    for (int i = 0; i < 64; i++) {
        rest = rest << 1 | (u32)(value >> 63);
        value <<= 1;
        if (rest >= 10) {
            rest -= 10;
            value |= 1;
        }
    }
    return value;
}

// Turns text into the bits of a double, the same way Lattice C does
// It never rounds, so the last bit can be lower than what you get today (0.1 for example)
static u64 todouble(const char *p)
{
    struct scaled n = {0, 0x43E};
    u64 sign = 0;
    int point = 0;
    int tens = 0;
    int exponent = 0;

    while (*p == '0') {
        p++;
    }
    if (*p == '-') {
        sign = 1;
        p++;
    }
    for (;; p++) {
        if (*p >= '0' && *p <= '9') {
            tens -= point;
            if (n.value >> 60 != 0) {
                tens++;
            } else {
                n.value = (n.value << 3) + (n.value << 1) + (u32)(*p - '0');
            }
        } else if (*p == '.' && point == 0) {
            point = 1;
        } else {
            break;
        }
    }
    if (*p == 'e' || *p == 'E') {
        int down = p[1] == '-';
        p++;
        if (*p == '+' || *p == '-') {
            p++;
        }
        for (; *p >= '0' && *p <= '9'; p++) {
            exponent = exponent * 10 + (*p - '0');
            while (exponent >= 0xFFF) {
                exponent >>= 1;
            }
        }
        tens += down ? -exponent : exponent;
    }
    if (n.value == 0) {
        return sign << 63;
    }
    shiftup(&n);
    for (; tens > 0; tens--) {
        n.value >>= 4;
        n.power += 4;
        n.value = (n.value << 3) + (n.value << 1);
        shiftup(&n);
    }
    for (; tens < 0; tens++) {
        n.value = tenth(n.value);
        shiftup(&n);
    }
    if (n.power < 0) {
        return sign << 63;
    }
    if (n.power > 0x7FF) {
        return sign << 63 | (u64)0x7FF << 52;
    }
    return sign << 63 | (u64)n.power << 52 | (n.value << 1 >> 12);
}

// Makes a float out of the bits of a double, this one does round
static u32 tofloat(u64 bits)
{
    u32 sign = (u32)(bits >> 63) << 31;
    int power = (int)(bits >> 52 & 0x7FF) - 0x3FF + 0x7F;
    u32 value = (u32)(bits >> 21) | 0x80000000u;

    if ((bits << 1 >> 49) == 0) {
        return 0;
    }
    value = (value >> 8) + (value >> 7 & 1);
    if (value >> 24 != 0) {
        value >>= 1;
        power++;
    }
    if (power <= 0) {
        return 0;
    }
    if (power >= 0xFF) {
        return sign | 0x7F800000;
    }
    return sign | (u32)power << 23 | (value & 0x7FFFFF);
}

// Only reads one %f or %lf, that's all the assembler asks for
// It never checks if there was a number, and on DOS it then gets the last one again
i16 x_sscanf(ptr text, ptr fmt, const u16 *words)
{
    const char *p = A(text);
    ptr out = LONGAT(words, 0);
    static u64 bits;

    while (*p == ' ' || (*p >= '\t' && *p <= '\r')) {
        p++;
    }
    const char *digit = p;
    digit += *digit == '-';
    digit += *digit == '.';
    int found = *digit >= '0' && *digit <= '9';
    if (found) {
        bits = todouble(p);
    }
    if (str(fmt)[1] == 'l') {
        *(u64 *)A(out) = bits;
    } else {
        *(u32 *)A(out) = tofloat(bits);
    }
    return (i16)found;
}

// Memory
// Every block gets its own 64 KB, so a pointer can wrap around inside it like a segment

// DOS runs out of memory long before the programs fill their table of blocks
// We never do, so stop before the last entry, otherwise it writes past the end
extern const u16 block_limit;
static u16 blocks_used;

// The librarian frees a damaged module but keeps it in its list
// So freed blocks have to stay readable, and freeing one twice shouldn't do anything
static ptr freed[0x10000];
static u8 is_freed[0x10000];
static u32 freed_count;

ptr x_malloc(u16 size)
{
    if (block_limit != 0 && blocks_used + 1 >= block_limit) {
        return 0;
    }
    blocks_used++;
    if (freed_count != 0) {
        ptr block = freed[--freed_count];
        is_freed[block >> 16] = 0;
        memset(A(block), 0, BLOCK);
        return block;
    }
    void *p = VirtualAlloc(0, BLOCK, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    return (ptr)(UINT_PTR)p;
}

ptr x_calloc(u16 count, u16 size)
{
    return x_malloc((u16)(count * size));
}

i16 x_free(ptr block)
{
    if (block != 0 && !is_freed[block >> 16]) {
        blocks_used--;
        is_freed[block >> 16] = 1;
        freed[freed_count++] = block;
    }
    return 0;
}

// Strings

ptr x_strcpy(ptr to, ptr from)
{
    char *t = A(to);
    const char *f = A(from);
    while ((*t++ = *f++) != 0) {
    }
    return to;
}

ptr x_strcat(ptr to, ptr from)
{
    char *t = A(to);
    const char *f = A(from);
    while (*t != 0) {
        t++;
    }
    while ((*t++ = *f++) != 0) {
    }
    return to;
}

ptr x_strncpy(ptr to, ptr from, i16 size)
{
    char *t = A(to);
    const char *f = A(from);
    for (; size > 0; size--) {
        *t++ = *f;
        if (*f != 0) {
            f++;
        }
    }
    return to;
}

i16 x_strncmp(ptr a, ptr b, i16 size)
{
    const u8 *p = A(a);
    const u8 *q = A(b);
    for (; size > 0; size--, p++, q++) {
        if (*p != *q) {
            return *p < *q ? -1 : 1;
        }
        if (*p == 0) {
            break;
        }
    }
    return 0;
}

i16 x_strcmp(ptr a, ptr b)
{
    return x_strncmp(a, b, 0x7FFF);
}

i16 x_strlen(ptr text)
{
    const char *p = A(text);
    int n = 0;
    while (p[n] != 0) {
        n++;
    }
    return (i16)n;
}

// Keyboard, printer and clock

void x_segread(ptr segs)
{
}

static HANDLE console_input(void)
{
    HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    return GetConsoleMode(h, &mode) ? h : INVALID_HANDLE_VALUE;
}

// Keys only count when there's a real console, so a pipe can't stop a build on accident
i16 x_kbhit(void)
{
    HANDLE h = console_input();
    INPUT_RECORD r;
    DWORD n;

    if (h == INVALID_HANDLE_VALUE) {
        return 0;
    }
    while (PeekConsoleInputA(h, &r, 1, &n) && n != 0) {
        if (r.EventType == KEY_EVENT && r.Event.KeyEvent.bKeyDown &&
            r.Event.KeyEvent.uChar.AsciiChar != 0) {
            return 1;
        }
        ReadConsoleInputA(h, &r, 1, &n);
    }
    return 0;
}

i16 x_getch(void)
{
    HANDLE h = console_input();
    INPUT_RECORD r;
    DWORD n;

    if (h == INVALID_HANDLE_VALUE) {
        return readkey();
    }
    flushout();
    while (ReadConsoleInputA(h, &r, 1, &n) && n != 0) {
        if (r.EventType == KEY_EVENT && r.Event.KeyEvent.bKeyDown &&
            r.Event.KeyEvent.uChar.AsciiChar != 0) {
            return (u8)r.Event.KeyEvent.uChar.AsciiChar;
        }
    }
    return -1;
}

static void printchar(u8 c)
{
    if (printer == INVALID_HANDLE_VALUE) {
        printer = CreateFileA("PRN", GENERIC_WRITE, 0, 0, OPEN_EXISTING, 0, 0);
    }
    if (printer != INVALID_HANDLE_VALUE) {
        put(printer, &c, 1);
    }
}

// The three DOS calls the programs make themselves
i16 x_intdosx(ptr in, ptr out, ptr segs)
{
    const u16 *r = A(in);
    u16 *o = A(out);
    SYSTEMTIME t;

    GetLocalTime(&t);
    switch (r[0] >> 8) {
    case 0x05:
        printchar((u8)r[3]);
        break;
    case 0x2A:
        o[0] = (u16)(0x2A00 | t.wDayOfWeek);
        o[2] = t.wYear;
        o[3] = (u16)(t.wMonth << 8 | t.wDay);
        break;
    case 0x2C:
        o[2] = (u16)(t.wHour << 8 | t.wMinute);
        o[3] = (u16)(t.wSecond << 8 | t.wMilliseconds / 10);
        break;
    }
    return 0;
}

// The librarian only turns this back into a date, so local time will do
i32 x_time(ptr out)
{
    SYSTEMTIME t;

    GetLocalTime(&t);
    u32 days = 0;
    u16 year = t.wYear;
    static const u16 before[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    for (u16 y = 1970; y < year; y++) {
        days += 365 + (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
    }
    days += before[t.wMonth - 1] + t.wDay - 1u;
    if (t.wMonth > 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) {
        days++;
    }
    u32 v = days * 86400u + t.wHour * 3600u + t.wMinute * 60u + t.wSecond;
    if (out != 0) {
        *(u32 *)A(out) = v;
    }
    return (i32)v;
}

ptr x_localtim(ptr time)
{
    DATA static i16 tm[9];
    static const u8 lengths[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    u32 v = *(u32 *)A(time);
    u32 days = v / 86400u;
    u32 left = v % 86400u;
    int year = 1970;
    int month = 0;

    for (;;) {
        u32 size = 365 + (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
        if (days < size) {
            break;
        }
        days -= size;
        year++;
    }
    for (;; month++) {
        u32 size = lengths[month];
        if (month == 1 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) {
            size++;
        }
        if (days < size) {
            break;
        }
        days -= size;
    }
    tm[0] = (i16)(left % 60);
    tm[1] = (i16)(left / 60 % 60);
    tm[2] = (i16)(left / 3600);
    tm[3] = (i16)(days + 1);
    tm[4] = (i16)month;
    tm[5] = (i16)(year - 1900);
    return AD(tm);
}

ptr x_getenv(ptr name)
{
    DATA static char value[2048];
    DWORD n = GetEnvironmentVariableA(str(name), value, sizeof value);
    return n == 0 || n >= sizeof value ? 0 : AD(value);
}

// Start and end

void x_exit(i16 code)
{
    flushout();
    closecon();
    ExitProcess((u8)code);
}

void divide_error(void)
{
    static const char text[] = "Divide by zero\n";
    flushout();
    puttext(GetStdHandle(STD_ERROR_HANDLE), (const u8 *)text, sizeof text - 1);
    ExitProcess(255);
}

extern void init_modules(void);
extern void run_main(i16 argc, ptr argv);

#define MAXARGS 64

static void start(void)
{
    DATA static char line[2048];
    DATA static ptr argv[MAXARGS + 1];
    const char *from = GetCommandLineA();
    char *to = line;
    char *end = line + sizeof line - 1;
    int argc = 0;

    for (int i = 0; i < 128; i++) {
        x__ctype[i + 1] = (u8)((i >= 'A' && i <= 'Z') | (i >= 'a' && i <= 'z') << 1);
    }
    while (argc != MAXARGS) {
        while (*from == ' ' || *from == '\t') {
            from++;
        }
        if (*from == 0) {
            break;
        }
        argv[argc++] = AD(*to);
        int quoted = 0;
        while (*from != 0 && (quoted || (*from != ' ' && *from != '\t')) && to != end) {
            if (*from == '"') {
                quoted = !quoted;
            } else {
                *to++ = *from;
            }
            from++;
        }
        if (to == end) {
            break;
        }
        *to++ = 0;
    }
    init_modules();
    run_main((i16)argc, AD(argv));
    x_exit(0);
}

// Locals have to stay inside one 64 KB block too, so move the stack to the top of one
void entry(void)
{
    volatile u8 *gap = __builtin_alloca(((UINT_PTR)__builtin_frame_address(0) & 0xFFFF) + 64);
    gap[0] = 0;
    start();
}
