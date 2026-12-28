/*
 * Expression evaluator.
 *
 * expr parses with two stacks, one of operators and one of ten byte values,
 * low byte first. Comparisons give 0 or a value of all ones.
 *
 * Module at 0D58:0002 (linear 0D582) in the target.
 */

#include "globals.h"
#include "evalvars.h"
#include "exprvars.h"
#include "symptr.h"

extern clrval();
extern errascd();
extern errbase();
extern errbig();
extern errdiv();
extern errhex();
extern errres();
extern errseg();
extern errsyn();
extern errundef();
extern char letter();
extern int lookup();
extern int parenreg();
extern skipws();

extern int popop();
extern int isrbrace();
extern int iscolon();
extern int isbar();
extern int iscomma();
extern int isplus();
extern int isminus();
extern int isclose();
extern int isopen();
extern int islbrack();
extern int isrbrack();
extern int isperiod();
extern int isgt();
extern int islt();
extern int iscaret();
extern int isdelim1();
extern int isdelim2();
extern int isdelim3();
extern int isblank();
extern int notquote();
extern int applyop();
extern int isoper();
extern int iswordop();
extern int opopen();
extern int opadd();
extern int opsub();
extern int opmul();
extern int opdiv();
extern int oppow();
extern int opplus();
extern int opneg();
extern int opnot();
extern int opand();
extern int opor();
extern int opxor();
extern int opeq();
extern int opgt();
extern int oplt();
extern int opugt();
extern int opult();
extern int opshr();
extern int opshl();
extern int opmod();
extern int ophibyte();
extern int oplobyte();
extern int opupbyte();
extern int opclose();
extern int popval();
extern int iszero();
extern int getterm();
extern int getnum();
extern int getbin();
extern int getoct();
extern int gethex();
extern int getstr();
extern int getdec();
extern int getdec2();

/* Variables of this module, 4196 to 41DB */

/* Pointers into the values of opdiv */
char *divisor;
char *dividend;
char *quotient;

/* Places in the line */
char *tokend;
char *savepos;

/* Pointers of opmul */
char *multplr;
char *multcand;
char *product;

/* Pointers of oppow */
char *powbase;
char *powexp;
char *powsp;

/* Value to shift */
char *shiftp;

/* Result of the character tests */
int isdel;

/* Quotes in a row, and all of them */
int nquotes;
int quotes;

/* A value must come next */
int needval;

/* Operator taken from the stack and its precedence */
int topop;
int topprec;

/* Reached the end of opertab */
int opend;

/* Found an operator such as .AND. */
int isword;

/* Counters of opdiv and the shifts */
int divbytes;
int divbits;
int shifts;

/* Read an expression into value. Returns 1 after an error */
int expr()
{
    int ret;

    opsp = opstk + OPSTKLEN - 2;
    valsp = valstk;
    pushop(OPEND);
    pushop(OPEND);
    parens = 0;
    dblstar = 0;
    signchk = 0;
    flag328f = 0;
    flag32b7 = 0;
    firstseg = 1;
    nterms = 1;
    needval = 1;

next:
    opstart = 1;
    if (wsflag == 1) {
        skipws();
    }
    g_char = *lineptr;
    if ((g_char >= '0' && g_char <= '9') || (g_char >= 'A' && g_char <= 'Z') ||
        (g_char >= 'a' && g_char <= 'z')) {
        goto operand;
    }
    if (g_char == '_' || g_char == '$' || g_char == '\'' || g_char == '"') {
        goto operand;
    }
    if (g_char == '\n' || g_char == ',' || g_char == '\t' || g_char == ';') {
        goto finish;
    }
    if ((opt15d3 != 0 && opt15f9 == 2) || (opt15e9 != 0 && opt15f3 == 1)) {
        g_count = isgt(g_char);
        if (g_count == 1) {
            goto finish;
        }
    }
    g_count = isoper();
    if (g_count == 1) {
        goto symop;
    }
    savepos = lineptr;
    g_count = iswordop();
    if (g_count != 0) {
        goto wordop;
    }
    lineptr = savepos;
    if (flag1607 != 0) {
        if (*lineptr == '.') {
            goto finish;
        }
    }
    if (opt15d0 | opt15de | opt15e5) {
        g_count = isrbrack(g_char);
        if (g_count == 1) {
            goto finish;
        }
    }
    if (opt15d0 != 0) {
        g_count = iscolon(g_char);
        if (g_count == 1) {
            goto finish;
        }
        g_count = isrbrace(g_char);
        if (g_count == 1) {
            goto finish;
        }
    }
    if (opt15d5 | opt15d6 | opt15d7 | opt15df | opt15d8) {
        g_count = islbrack(g_char);
        if (g_count == 1) {
            goto finish;
        }
        g_count = isrbrack(g_char);
        if (g_count == 1) {
            goto finish;
        }
    }
    g_count = isblank(g_char);
    if (g_count == 0) {
        goto operand;
    }

/* End of the expression, so apply every operator left on the stack */
finish:
    topop = popop();
    topprec = popop();
    if (topop != OPEND) {
        ret = applyop(topop);
        if (ret == 1) {
            goto out;
        }
        goto finish;
    }
    if (valsp != valstk + 10) {
        errsyn();
        goto out;
    }
    if (parens != 0) {
        errsyn();
        goto out;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        value[g_count] = valstk[g_count];
    }
    if (value[9] & 0x80) {
        signchk = 1;
    } else {
        signchk = 0;
    }
    goto out;

/* Copy a string, number or symbol to tokbuf */
operand:
    tokstart = lineptr;
    tokp = tokbuf;
    if (g_char == '\'') {
        lineptr++;
        *tokp++ = g_char;
        opstart = 0;
    str1:
        g_char = *lineptr++;
        while (g_char != '\'' && g_char != '\n') {
            *tokp++ = g_char;
            g_char = *lineptr++;
        }
        if (g_char == '\n' && flag1604 == 0) {
            strbuf[0] = 0xFF;
            lineptr--;
            errsyn();
            goto out;
        }
        if (g_char == '\n' && flag1604 != 0) {
            lineptr--;
        }
        if (*lineptr == '\'') {
            lineptr++;
            *tokp++ = g_char;
            goto str1;
        }
        *tokp++ = '\'';
        *tokp++ = 0;
        goto gottok;
    }
    if (g_char == '"') {
        lineptr++;
        *tokp++ = g_char;
        opstart = 0;
    str2:
        g_char = *lineptr++;
        while (g_char != '"' && g_char != '\n') {
            *tokp++ = g_char;
            g_char = *lineptr++;
        }
        if (g_char == '\n') {
            lineptr--;
            errsyn();
            goto out;
        }
        if (*lineptr == '"') {
            lineptr++;
            *tokp++ = g_char;
            goto str2;
        }
        *tokp++ = '"';
        *tokp++ = 0;
        goto gottok;
    }
    goto addchar;

nextchar:
    g_char = *lineptr;
    if ((g_char >= '0' && g_char <= '9') || (g_char >= 'A' && g_char <= 'Z') ||
        (g_char >= 'a' && g_char <= 'z')) {
        goto addchar;
    }
    if (g_char == '_' || g_char == '$') {
        goto addchar;
    }
    if (g_char == '\n' || g_char == ',' || g_char == ' ' || g_char == '\t' || g_char == ';') {
        goto gottok;
    }
    if (flag1607 != 0 && g_char == '.') {
        goto gottok;
    }
    savepos = lineptr;
    g_count = iswordop();
    lineptr = savepos;
    if (g_count != 0) {
        goto gottok;
    }
    g_count = isoper();
    if (g_count != 0) {
        goto gottok;
    }
    g_count = iscomma(g_char);
    if (g_count != 0) {
        goto gottok;
    }
    if (opt15d3 != 0) {
        g_count = isgt(g_char);
        if (g_count != 0) {
            goto gottok;
        }
    }
    if (opt15d0 | opt15de | opt15df | opt15e5) {
        g_count = isrbrack(g_char);
        if (g_count != 0) {
            goto gottok;
        }
    }
    if (opt15d0 != 0) {
        g_count = iscolon(g_char);
        if (g_count != 0) {
            goto gottok;
        }
        g_count = isrbrace(g_char);
        if (g_count != 0) {
            goto gottok;
        }
    }
    if (opt15d5 | opt15d6 | opt15d7 | opt15d8) {
        g_count = islbrack(g_char);
        if (g_count != 0) {
            goto gottok;
        }
        g_count = isrbrack(g_char);
        if (g_count != 0) {
            goto gottok;
        }
    }
    if (opt15df != 0) {
        g_count = islbrack(g_char);
        if (g_count != 0) {
            goto gottok;
        }
        g_count = isrbrack(g_char);
        if (g_count != 0) {
            goto gottok;
        }
    }
    g_count = isblank(g_char);
    if (g_count != 0) {
        goto gottok;
    }

addchar:
    *tokp++ = g_char;
    lineptr++;
    opstart = 0;
    goto nextchar;

gottok:
    tokend = lineptr;
    *tokp = ' ';
    tokp[1] = '\n';
    lineptr = tokbuf;
    g_count = parenreg();
    lineptr = tokend;
    if (g_count == 1) {
        lineptr = tokstart;
        goto gotreg;
    }
    if (opt15d1 != 0) {
        if (flag32a9 == 1) {
            g_char = *lineptr;
            g_count = isclose(g_char);
            if (g_count == 1) {
                goto chkparen;
            }
        }
        g_char = *lineptr;
        g_count = isopen(g_char);
        if (g_count != 0) {
        chkparen:
            if (parens == 0) {
                goto lastterm;
            }
        }
    }
    g_count = getterm();
    if (g_count != 0) {
        goto out;
    }
    for (g_count = 0; g_count != 10; g_count++) {
        *valsp++ = value[g_count];
    }
    needval = 0;
    goto next;

/* A register in parentheses ends the expression in front of it */
gotreg:
    topop = popop();
    if (topop == OPEND) {
        pushop(topop);
        goto finish;
    }
    topprec = popop();
    lineptr--;
    if (opt15f9 == 1 && (opt15d2 == 1 || opt15d3 == 1 || opt15e1 == 1)) {
        g_char = *lineptr;
        g_count = isplus(g_char);
        if (g_count == 0) {
            errres();
            goto out;
        }
    }
    if (flag15cf == 1 || opt15d0 == 1 || opt15d1 == 1 || opt15ec == 1 ||
        (opt15f9 == 2 && (opt15d2 | opt15d3 | opt15e2 | opt15e3))) {
        g_char = *lineptr;
        g_count = isopen(g_char);
        if (g_count == 0) {
            errres();
            goto out;
        }
        parens--;
    }
    goto finish;

lastterm:
    if (opt15d1 == 1) {
        *tokp = ' ';
        g_count = getterm();
        if (g_count == 1) {
            goto out;
        }
        for (g_count = 0; g_count != 10; g_count++) {
            *valsp++ = value[g_count];
        }
        needval = 0;
        goto finish;
    }

symop:
    lineptr++;
    if (dblstar == 1) {
        lineptr++;
        dblstar = 0;
    }
    g_count = isclose(g_char);
    if (g_count == 1) {
        goto close;
    }
    g_count = isopen(g_char);
    if (g_count != 0) {
        opopen();
    } else {
    wordop:
        if (needval == 1) {
            goto unary;
        }
    }

/* Apply the operators on the stack that bind tighter, then push the new one */
reduce:
    topop = popop();
    topprec = popop();
    pushop(topprec);
    pushop(topop);
    if (topop == OPEND) {
        g_count = opertab[opidx].stkprec;
        pushop(g_count);
        pushop(opidx);
        needval = 1;
        goto next;
    }
    if (opertab[opidx].prec > topprec) {
        g_count = opertab[opidx].stkprec;
        pushop(g_count);
        pushop(opidx);
        needval = 1;
        goto next;
    }
    topop = popop();
    topprec = popop();
    ret = applyop(topop);
    if (ret == 1) {
        goto out;
    } else {
        goto reduce;
    }

/* An operator where a value is expected */
unary:
    g_count = isplus(g_char);
    if (g_count == 1) {
        g_count = opertab[OPUPLUS].stkprec;
        pushop(g_count);
        g_count = OPUPLUS;
        pushop(g_count);
        needval = 1;
        goto next;
    }
    g_count = isminus(g_char);
    if (g_count == 1) {
        g_count = opertab[OPUMINUS].stkprec;
        pushop(g_count);
        g_count = OPUMINUS;
        pushop(g_count);
        needval = 1;
        goto next;
    }
    g_count = iscaret(g_char);
    if (g_count == 1) {
        g_count = opertab[OPUNOT].stkprec;
        pushop(g_count);
        g_count = OPUNOT;
        pushop(g_count);
        needval = 1;
        goto next;
    }
    g_count = isgt(g_char);
    if (g_count == 1) {
        g_count = opertab[OPUHIGH].stkprec;
        pushop(g_count);
        g_count = OPUHIGH;
        pushop(g_count);
        needval = 1;
        goto next;
    }
    g_count = islt(g_char);
    if (g_count == 1) {
        g_count = opertab[OPULOW].stkprec;
        pushop(g_count);
        g_count = OPULOW;
        pushop(g_count);
        needval = 1;
        goto next;
    }
    if (opertab[opidx].num == NUMHIGH) {
        pushop(opertab[opidx].stkprec);
        pushop(opidx);
        needval = 1;
        goto next;
    }
    if (opertab[opidx].num == NUMLOW) {
        pushop(opertab[opidx].stkprec);
        pushop(opidx);
        needval = 1;
        goto next;
    }
    if (opertab[opidx].num == NUMNOT) {
        pushop(opertab[opidx].stkprec);
        pushop(opidx);
        needval = 1;
        goto next;
    }
    if (opertab[opidx].num == NUMUPPER) {
        pushop(opertab[opidx].stkprec);
        pushop(opidx);
        needval = 1;
        goto next;
    }
    errsyn();
    goto out;

close:
    if (parens == 0) {
        lineptr--;
        goto finish;
    }
closeop:
    topop = popop();
    topprec = popop();
    if (opertab[topop].num == NUMOPEN) {
        parens--;
        goto next;
    }
    ret = applyop(topop);
    if (ret == 1) {
        goto out;
    }
    goto closeop;

out:
    return ret;
}

/* Operator stack. Each entry is a precedence with an operator number on top */
pushop(n)
int n;
{
    *--opsp = n;
}

int popop()
{
    int n;

    n = *opsp++;
    return n;
}

/*
 * Tests for characters that end a value. Each returns 1 when c is that
 * character and is not inside quotes.
 */

int isrbrace(c)
char c;
{
    isdel = 0;
    if (c == '}') {
        isdel = notquote(c);
    }
    return isdel;
}

int iscolon(c)
char c;
{
    isdel = 0;
    if (c == ':') {
        isdel = notquote(c);
    }
    return isdel;
}

int isbar(c)
char c;
{
    isdel = 0;
    if (c == '|') {
        isdel = notquote(c);
    }
    return isdel;
}

int iscomma(c)
char c;
{
    isdel = 0;
    if (c == ',') {
        isdel = notquote(c);
    }
    return isdel;
}

int isplus(c)
char c;
{
    isdel = 0;
    if (c == '+') {
        isdel = notquote(c);
    }
    return isdel;
}

int isminus(c)
char c;
{
    isdel = 0;
    if (c == '-') {
        isdel = notquote(c);
    }
    return isdel;
}

int isclose(c)
char c;
{
    isdel = 0;
    if (c == ')' || c == ']') {
        isdel = notquote(c);
    }
    return isdel;
}

int isopen(c)
char c;
{
    isdel = 0;
    if (c == '(' || c == '[') {
        isdel = notquote(c);
    }
    return isdel;
}

int islbrack(c)
char c;
{
    isdel = 0;
    if (c == '[') {
        isdel = notquote(c);
    }
    return isdel;
}

int isrbrack(c)
char c;
{
    isdel = 0;
    if (c == ']') {
        isdel = notquote(c);
    }
    return isdel;
}

int isperiod(c)
char c;
{
    isdel = 0;
    if (c == '.') {
        isdel = notquote(c);
    }
    return isdel;
}

int isgt(c)
char c;
{
    isdel = 0;
    if (c == '>') {
        isdel = notquote(c);
    }
    return isdel;
}

int islt(c)
char c;
{
    isdel = 0;
    if (c == '<') {
        isdel = notquote(c);
    }
    return isdel;
}

int iscaret(c)
char c;
{
    isdel = 0;
    if (c == '^') {
        isdel = notquote(c);
    }
    return isdel;
}

int isdelim1(c)
char c;
{
    isdel = 0;
    if (c == ':') {
        isdel = notquote(c);
    }
    if (c == ')' || c == ']') {
        isdel = notquote(c);
    }
    if (c == '|') {
        isdel = notquote(c);
    }
    if (c == '+') {
        isdel = notquote(c);
    }
    if (c == '-') {
        isdel = notquote(c);
    }
    if (c == ',') {
        isdel = notquote(c);
    }
    if (c == ' ') {
        isdel = notquote(c);
    }
    if (c == '\t') {
        isdel = notquote(c);
    }
    if (c == ';') {
        isdel = notquote(c);
    }
    if (c == '\n') {
        isdel = notquote(c);
    }
    return isdel;
}

int isdelim2(c)
char c;
{
    isdel = 0;
    if (c == ')' || c == ']') {
        isdel = notquote(c);
    }
    if (c == '+') {
        isdel = notquote(c);
    }
    if (c == '-') {
        isdel = notquote(c);
    }
    if (c == ',') {
        isdel = notquote(c);
    }
    if (c == ' ') {
        isdel = notquote(c);
    }
    if (c == '\t') {
        isdel = notquote(c);
    }
    if (c == ';') {
        isdel = notquote(c);
    }
    if (c == '\n') {
        isdel = notquote(c);
    }
    return isdel;
}

int isdelim3(c)
char c;
{
    isdel = 0;
    if (c == ',') {
        isdel = notquote(c);
    }
    if (c == ' ') {
        isdel = notquote(c);
    }
    if (c == '\t') {
        isdel = notquote(c);
    }
    if (c == ';') {
        isdel = notquote(c);
    }
    if (c == '\n') {
        isdel = notquote(c);
    }
    return isdel;
}

int isblank(c)
char c;
{
    isdel = 0;
    if (c == ' ') {
        isdel = notquote(c);
    }
    if (c == '\t') {
        isdel = notquote(c);
    }
    if (c == ';') {
        isdel = notquote(c);
    }
    if (c == '\n') {
        isdel = notquote(c);
    }
    return isdel;
}

/* Returns 1 when the character c at the scan position is not inside quotes */
int notquote(c)
char c;
{
    g_ptr = lineptr;
    isdel = 1;
    if (*(g_ptr - 1) == c) {
        g_ptr = g_ptr - 1;
    }
    if (*g_ptr == c) {
        if (g_ptr[1] == '"' && *(g_ptr - 1) == '"') {
            goto count;
        }
        if (g_ptr[1] == '\'' && *(g_ptr - 1) == '\'') {
            goto count;
        } else {
            goto out;
        }
    }

/* Inside quotes when their number up to here is odd. Three in a row are one quoted quote */
count:
    nquotes = 0;
    quotes = 0;
    g_ptr2 = linepos;
    while (g_ptr2 != g_ptr) {
        if (*g_ptr2 == '"' || *g_ptr2 == '\'') {
            nquotes++;
            quotes++;
        } else {
            if (nquotes == 3) {
                quotes--;
            }
            nquotes = 0;
        }
        g_ptr2++;
    }
    if ((quotes & 1) == 1) {
        isdel = 0;
    }
out:
    return isdel;
}

/* Apply operator n */
int applyop(n)
int n;
{
    int ret;

    ret = (*opertab[n].fn)();
    flag32b7 = 1;
    return ret;
}

/* Look for an operator of one or two characters at the scan position */
int isoper()
{
    opfound = 0;
    for (g_count = 0; g_count != 8; g_count++) {
        opname[g_count] = ' ';
    }
    g_ptr = opname;
    *g_ptr = *lineptr;
    if (*lineptr == '*' && lineptr[1] == '*') {
        g_ptr[1] = '*';
        dblstar = 1;
    } else if (*lineptr == '<' && lineptr[1] == '<') {
        return 0;
    } else if (*lineptr == '>' && lineptr[1] == '>') {
        return 0;
    }
    opend = 0;
    opidx = 0;
    while (opfound == 0 && opend == 0) {
        if (opertab[opidx].name[0] == opname[0] && opertab[opidx].name[1] == opname[1]) {
            opfound = 1;
        }
        if (opfound == 0) {
            if (opertab[opidx].name[0] == 0) {
                opend = 1;
            }
            opidx++;
        }
    }
    if (opend == 0) {
        g_count = notquote(*lineptr);
        if (g_count == 0) {
            opfound = 0;
        }
        /* A star where a value is expected is the location counter */
        if (opstart != 0 && opertab[opidx].num == NUMMUL && (needval == 1 || valsp == valstk)) {
            opfound = 0;
        }
    }
    return opfound;
}

/* Look for an operator such as .AND. at the scan position */
int iswordop()
{
    opfound = 0;
    for (g_count = 0; g_count != 8; g_count++) {
        opname[g_count] = ' ';
    }
    g_ptr = opname;
    *g_ptr = *lineptr;
    isword = 0;
    if (*lineptr == '.' && lineptr[3] == '.') {
        *g_ptr++ = '.';
        lineptr++;
        *g_ptr++ = *lineptr++ & 0xDF;
        *g_ptr++ = *lineptr++ & 0xDF;
        *g_ptr = '.';
        lineptr++;
        isword = 1;
    } else if (*lineptr == '.' && lineptr[4] == '.') {
        *g_ptr++ = '.';
        lineptr++;
        *g_ptr++ = *lineptr++ & 0xDF;
        *g_ptr++ = *lineptr++ & 0xDF;
        *g_ptr++ = *lineptr++ & 0xDF;
        *g_ptr = '.';
        lineptr++;
        isword = 1;
    } else if (*lineptr == '.' && lineptr[5] == '.') {
        *g_ptr++ = '.';
        lineptr++;
        *g_ptr++ = *lineptr++ & 0xDF;
        *g_ptr++ = *lineptr++ & 0xDF;
        *g_ptr++ = *lineptr++ & 0xDF;
        *g_ptr++ = *lineptr++ & 0xDF;
        *g_ptr = '.';
        lineptr++;
        isword = 1;
    } else if (*lineptr == '<' && lineptr[1] == '<') {
        *g_ptr = *lineptr;
        lineptr++;
        g_ptr++;
        *g_ptr = *lineptr;
        lineptr++;
        g_ptr++;
        isword = 1;
    } else if (*lineptr == '>' && lineptr[1] == '>') {
        *g_ptr = *lineptr;
        lineptr++;
        g_ptr++;
        *g_ptr = *lineptr;
        lineptr++;
        g_ptr++;
        isword = 1;
    }
    if (isword == 1) {
        opend = 0;
        opidx = 0;
        while (opfound == 0 && opend == 0) {
            if (opertab[opidx].name[0] == opname[0] && opertab[opidx].name[1] == opname[1] &&
                opertab[opidx].name[2] == opname[2] && opertab[opidx].name[3] == opname[3] &&
                opertab[opidx].name[4] == opname[4] && opertab[opidx].name[5] == opname[5]) {
                opfound = 1;
            }
            if (opfound == 0) {
                if (opertab[opidx].name[0] == 0) {
                    opend = 1;
                }
                opidx++;
            }
        }
    }
    return opfound;
}

/* The operators. They take ten byte values from the stack and return 1 after an error */
int opopen()
{
    parens++;
    return 0;
}

int opadd()
{
    int ret;

    ret = popval();
    if (ret != 1) {
        g_ptr = valsp;
        ret = popval();
        if (ret != 1) {
            fcarry = 0;
            for (g_count = 0; g_count != 10; g_count++) {
                itemp = *valsp & 0xFF;
                itemp2 = *g_ptr & 0xFF;
                fbyte = itemp + itemp2 + fcarry;
                *valsp = fbyte & 0xFF;
                if (fbyte > 0xFF) {
                    fcarry = 1;
                } else {
                    fcarry = 0;
                }
                valsp++;
                g_ptr++;
            }
        }
    }
    return ret;
}

int opsub()
{
    int ret;

    ret = popval();
    if (ret != 1) {
        g_ptr = valsp;
        ret = popval();
        if (ret != 1) {
            borrow = 0;
            for (g_count = 0; g_count != 10; g_count++) {
                itemp = *valsp & 0xFF;
                itemp2 = *g_ptr & 0xFF;
                fbyte = itemp - itemp2 - borrow;
                *valsp = fbyte & 0xFF;
                if (fbyte > 0xFF) {
                    borrow = 1;
                } else {
                    borrow = 0;
                }
                valsp++;
                g_ptr++;
            }
        }
    }
    return ret;
}

int opmul()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    clrval();
    g_ptr = valsp;
    for (g_count = 0; g_count != 10; g_count++) {
        *g_ptr++ = 0;
    }
    ret = popval();
    if (ret != 1) {
        multcand = valsp;
        product = value;
        ret = popval();
        if (ret != 1) {
            multplr = valsp;
            for (g_count = 0; g_count != 10; g_count++) {
                work1 = *multplr;
                for (g_index = 0; g_index != 8; g_index++) {
                    if ((work1 & 1) == 1) {
                        fcarry = 0;
                        g_ptr2 = multcand;
                        symp = product;
                        for (g_index2 = 0; g_index2 != 20; g_index2++) {
                            itemp = *g_ptr2 & 0xFF;
                            itemp2 = *symp & 0xFF;
                            work2 = itemp + itemp2 + fcarry;
                            *symp = work2 & 0xFF;
                            if (work2 > 0xFF) {
                                fcarry = 1;
                            } else {
                                fcarry = 0;
                            }
                            g_ptr2++;
                            symp++;
                        }
                    }
                    g_ptr2 = multcand;
                    fcarry = 0;
                    for (g_index2 = 0; g_index2 != 20; g_index2++) {
                        work2 = *g_ptr2 & 0xFF;
                        work2 = work2 << 1 | fcarry;
                        *g_ptr2 = work2 & 0xFF;
                        if ((work2 & 0x100) == 0x100) {
                            fcarry = 1;
                        } else {
                            fcarry = 0;
                        }
                        g_ptr2++;
                    }
                    work1 = work1 >> 1 & 0x7F;
                }
                multplr++;
            }
            for (g_count = 0; g_count != 10; g_count++) {
                *valsp = *product;
                valsp++;
                product++;
            }
        }
    }
    return ret;
}

int opdiv()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    clrval();
    ret = popval();
    if (ret != 1) {
        divisor = valsp;
        ret = popval();
        if (ret != 1) {
            dividend = valsp;
            for (g_count = 0; g_count != 10; g_count++) {
                value[g_count] = *dividend;
                dividend++;
            }
            dividend = value;
            work2 = 0;
            g_ptr = divisor;
            for (g_count = 0; g_count != 10; g_count++) {
                itemp = *g_ptr;
                itemp &= 0xFF;
                work2 |= itemp;
                g_ptr++;
            }
            if (work2 == 0 && pass == 2) {
                errdiv();
                ret = 1;
            } else {
                g_ptr = dividend;
                fcarry = 0;
                for (g_count = 0; g_count != 11; g_count++) {
                    work2 = *g_ptr;
                    work2 &= 0xFF;
                    work2 = work2 << 1 | fcarry;
                    *g_ptr = work2;
                    if ((work2 & 0x100) == 0x100) {
                        fcarry = 1;
                    } else {
                        fcarry = 0;
                    }
                    g_ptr++;
                }
                quotient = value + 20;
                divbytes = 10;
                divbits = 8;
                do {
                    /* Subtract the divisor from the upper half when it fits */
                    g_ptr = divisor;
                    g_ptr2 = dividend;
                    borrow = 0;
                    for (g_index2 = 0; g_index2 != 10; g_index2++) {
                        itemp = g_ptr2[10];
                        itemp &= 0xFF;
                        itemp2 = *g_ptr;
                        itemp2 &= 0xFF;
                        work2 = itemp - itemp2 - borrow;
                        if (work2 > 0xFF) {
                            borrow = 1;
                        } else {
                            borrow = 0;
                        }
                        g_ptr++;
                        g_ptr2++;
                    }
                    if (work2 <= 0xFF) {
                        g_ptr = divisor;
                        g_ptr2 = dividend;
                        borrow = 0;
                        for (g_index2 = 0; g_index2 != 10; g_index2++) {
                            itemp = g_ptr2[10];
                            itemp &= 0xFF;
                            itemp2 = *g_ptr;
                            itemp2 &= 0xFF;
                            work2 = itemp - itemp2 - borrow;
                            g_ptr2[10] = work2;
                            if (work2 > 0xFF) {
                                borrow = 1;
                            } else {
                                borrow = 0;
                            }
                            g_ptr++;
                            g_ptr2++;
                        }
                        *quotient |= 1;
                    }
                    if ((divbits -= 1) == 0) {
                        divbits = 8;
                        divbytes--;
                    }
                    if (divbytes == 0) {
                        break;
                    } else {
                        g_ptr2 = dividend;
                        fcarry = 0;
                        for (g_index2 = 0; g_index2 != 20; g_index2++) {
                            work2 = *g_ptr2;
                            work2 &= 0xFF;
                            work2 = work2 << 1 | fcarry;
                            *g_ptr2 = work2;
                            if ((work2 & 0x100) == 0x100) {
                                fcarry = 1;
                            } else {
                                fcarry = 0;
                            }
                            g_ptr2++;
                        }
                        symp = quotient;
                        fcarry = 0;
                        for (g_index2 = 0; g_index2 != 10; g_index2++) {
                            work2 = *symp;
                            work2 &= 0xFF;
                            work2 = work2 << 1 | fcarry;
                            *symp = work2;
                            if ((work2 & 0x100) == 0x100) {
                                fcarry = 1;
                            } else {
                                fcarry = 0;
                            }
                            symp++;
                        }
                    }
                } while (divbytes != 0);
                for (g_count = 0; g_count != 10; g_count++) {
                    *valsp = *quotient;
                    valsp++;
                    quotient++;
                }
            }
        }
    }
    return ret;
}

int oppow()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    powsp = valsp;
    ret = popval();
    if (ret == 1) {
        goto out;
    }
    powexp = valsp;
    ret = popval();
    if (ret == 1) {
        goto out;
    }
    powbase = valsp;
    g_char = *powexp & 0xFF;
    if (g_char == 0) {
        *valsp++ = 1;
        for (g_count = 0; g_count != 9; g_count++) {
            *valsp++ = 0;
        }
    }
    if (g_char == 1) {
        valsp = powexp;
    }
    if (g_char != 0 && g_char != 1) {
        g_ptr = powbase;
        g_ptr2 = powexp;
        for (g_count = 0; g_count != 10; g_count++) {
            *g_ptr2 = *g_ptr;
            g_ptr2++;
            g_ptr++;
        }
        valsp = powsp;
        g_char -= 1;
        while (g_char != 0) {
            g_ptr = powbase;
            for (g_count = 0; g_count != 10; g_count++) {
                *valsp = *g_ptr;
                valsp++;
                g_ptr++;
            }
            opmul();
            g_char -= 1;
        }
        valsp = powbase;
        for (g_count = 0; g_count != 10; g_count++) {
            *valsp = *powexp;
            valsp++;
            powexp++;
        }
    }
out:
    return ret;
}

int opplus()
{
    return 0;
}

int opneg()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = popval();
    if (ret != 1) {
        g_ptr = valsp;
        for (g_count = 0; g_count != 10; g_count++) {
            *g_ptr = ~*g_ptr;
            g_ptr++;
        }
        borrow = 0x100;
        for (g_count = 0; g_count != 10; g_count++) {
            fbyte = *valsp & 0xFF;
            if (borrow > 0xFF) {
                fbyte++;
            }
            *valsp = fbyte & 0xFF;
            if (fbyte > 0xFF) {
                borrow = 0x100;
            } else {
                borrow = 0;
            }
            valsp++;
        }
    }
    return ret;
}

int opnot()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = popval();
    if (ret != 1) {
        for (g_count = 0; g_count != 10; g_count++) {
            *valsp = ~*valsp;
            valsp++;
        }
        flag328f = 1;
    }
    return ret;
}

int opand()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = popval();
    if (ret != 1) {
        g_ptr = valsp;
        ret = popval();
        if (ret != 1) {
            for (g_count = 0; g_count != 10; g_count++) {
                *valsp = (*valsp & *g_ptr) & 0xFF;
                valsp++;
                g_ptr++;
            }
        }
    }
    return ret;
}

int opor()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = popval();
    if (ret != 1) {
        g_ptr = valsp;
        ret = popval();
        if (ret != 1) {
            for (g_count = 0; g_count != 10; g_count++) {
                *valsp = (*valsp | *g_ptr) & 0xFF;
                valsp++;
                g_ptr++;
            }
        }
    }
    return ret;
}

int opxor()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = popval();
    if (ret != 1) {
        g_ptr = valsp;
        ret = popval();
        if (ret != 1) {
            for (g_count = 0; g_count != 10; g_count++) {
                *valsp = (*valsp ^ *g_ptr) & 0xFF;
                valsp++;
                g_ptr++;
            }
        }
    }
    return ret;
}

int opeq()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = opsub();
    if (ret != 1) {
        g_count = iszero();
        if (g_count == 1) {
            pushtrue();
        } else {
            pushfals();
        }
    }
    return ret;
}

int opgt()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = opsub();
    if (ret != 1) {
        g_ptr = valsp - 10;
        itemp = g_ptr[9];
        if (itemp & 0x80) {
            pushfals();
        } else {
            g_count = iszero();
            if (g_count == 1) {
                pushfals();
            } else {
                pushtrue();
            }
        }
    }
    return ret;
}

int oplt()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = opsub();
    if (ret != 1) {
        g_ptr = valsp - 10;
        itemp = g_ptr[9];
        if (!(itemp & 0x80)) {
            pushfals();
        } else {
            pushtrue();
        }
    }
    return ret;
}

int opugt()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = popval();
    if (ret != 1) {
        g_ptr = valsp;
        ret = popval();
        if (ret != 1) {
            borrow = 0;
            for (g_count = 0; g_count != 10; g_count++) {
                itemp = *valsp & 0xFF;
                itemp2 = *g_ptr & 0xFF;
                fbyte = itemp - itemp2 - borrow;
                *valsp = fbyte & 0xFF;
                if (fbyte > 0xFF) {
                    borrow = 1;
                } else {
                    borrow = 0;
                }
                valsp++;
                g_ptr++;
            }
            if (borrow == 1) {
                pushfals();
            } else {
                g_count = iszero();
                if (g_count == 1) {
                    pushfals();
                } else {
                    pushtrue();
                }
            }
        }
    }
    return ret;
}

int opult()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = popval();
    if (ret != 1) {
        g_ptr = valsp;
        ret = popval();
        if (ret != 1) {
            borrow = 0;
            for (g_count = 0; g_count != 10; g_count++) {
                itemp = *valsp & 0xFF;
                itemp2 = *g_ptr & 0xFF;
                fbyte = itemp - itemp2 - borrow;
                *valsp = fbyte & 0xFF;
                if (fbyte > 0xFF) {
                    borrow = 1;
                } else {
                    borrow = 0;
                }
                valsp++;
                g_ptr++;
            }
            if (borrow == 0) {
                pushfals();
            } else {
                g_count = iszero();
                if (g_count == 1) {
                    pushfals();
                } else {
                    pushtrue();
                }
            }
        }
    }
    return ret;
}

int opshr()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = popval();
    if (ret != 1) {
        shiftp = valsp;
        shifts = *valsp;
        ret = popval();
        if (ret != 1) {
            while (shifts != 0) {
                g_ptr = valsp;
                g_ptr = g_ptr + 10 - 1;
                fcarry = 0;
                for (g_count = 0; g_count != 10; g_count++) {
                    itemp = *g_ptr;
                    itemp &= 0xFF;
                    work2 = itemp >> 1 | fcarry;
                    *g_ptr = work2;
                    if ((itemp & 1) == 1) {
                        fcarry = 0x80;
                    } else {
                        fcarry = 0;
                    }
                    g_ptr--;
                }
                shifts--;
            }
            valsp = shiftp;
        }
    }
    return ret;
}

int opshl()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = popval();
    if (ret != 1) {
        shiftp = valsp;
        shifts = *valsp;
        ret = popval();
        if (ret != 1) {
            while (shifts != 0) {
                fcarry = 0;
                g_ptr = valsp;
                for (g_count = 0; g_count != 10; g_count++) {
                    itemp = *g_ptr;
                    itemp &= 0xFF;
                    work2 = itemp << 1 | fcarry;
                    *g_ptr = work2;
                    if ((work2 & 0x100) == 0x100) {
                        fcarry = 1;
                    } else {
                        fcarry = 0;
                    }
                    g_ptr++;
                }
                shifts--;
            }
            valsp = shiftp;
        }
    }
    return ret;
}

int opmod()
{
    int ret;

    if (isext[opnum] != 0) {
        erradd();
    }
    ret = opdiv();
    if (ret != 1) {
        ret = popval();
        if (ret != 1) {
            /* opdiv leaves the remainder in the upper half */
            g_ptr = value + 10;
            for (g_count = 0; g_count != 10; g_count++) {
                *valsp = *g_ptr & 0xFF;
                valsp++;
                g_ptr++;
            }
        }
    }
    return ret;
}

int ophibyte()
{
    int ret;

    ret = popval();
    if (ret != 1) {
        oplost1[opnum] = *valsp & 0xFF;
        *valsp = valsp[1];
        valsp++;
        if (opt15e5 == 1 && flag160d == 1) {
            *valsp = valsp[1];
            valsp++;
            for (g_count = 0; g_count != 8; g_count++) {
                *valsp++ = 0;
            }
        } else {
            for (g_count = 0; g_count != 9; g_count++) {
                *valsp++ = 0;
            }
        }
        ophigh[opnum] = 1;
    }
    return ret;
}

int oplobyte()
{
    int ret;

    ret = popval();
    if (ret != 1) {
        valsp++;
        if (opt15e5 == 1 && flag160d == 1) {
            valsp++;
            for (g_count = 0; g_count != 8; g_count++) {
                *valsp++ = 0;
            }
        } else {
            for (g_count = 0; g_count != 9; g_count++) {
                *valsp++ = 0;
            }
        }
        oplow[opnum] = 1;
    }
    return ret;
}

/* Third byte of a value. No operator in opertab uses it */
int opupbyte()
{
    int ret;

    ret = popval();
    if (ret != 1) {
        oplost1[opnum] = *valsp & 0xFF;
        valsp++;
        oplost2[opnum] = *valsp & 0xFF;
        valsp--;
        *valsp = valsp[2];
        valsp++;
        if (opt15e5 == 1 && flag160d == 1) {
            *valsp = valsp[3];
            valsp++;
            for (g_count = 0; g_count != 8; g_count++) {
                *valsp++ = 0;
            }
        } else {
            for (g_count = 0; g_count != 9; g_count++) {
                *valsp++ = 0;
            }
        }
        opupper[opnum] = 1;
    }
    return ret;
}

int opclose()
{
    return 1;
}

/* Go back one value. It fails on a full stack, where valsp reaches tokbuf */
int popval()
{
    int ret;

    ret = 0;
    if (valsp != tokbuf) {
        valsp -= 10;
    } else {
        ret = 1;
    }
    return ret;
}

/* Drop the top value and tell if it was 0. The callers then write the result over it */
int iszero()
{
    popval();
    work2 = 0;
    for (g_count = 0; g_count != 10; g_count++) {
        work2 |= *valsp & 0xFF;
        valsp++;
    }
    if (work2 == 0) {
        work2 = 1;
    } else {
        work2 = 0;
    }
    return work2;
}

pushtrue()
{
    popval();
    for (g_count = 0; g_count != 10; g_count++) {
        *valsp = 0xFF;
        valsp++;
    }
}

pushfals()
{
    popval();
    for (g_count = 0; g_count != 10; g_count++) {
        *valsp = 0;
        valsp++;
    }
}

/* Read the symbol, number or string in tokbuf into value */
int getterm()
{
    int ret;

    ret = 0;
    tryhex = 0;
    g_ptr = tokbuf;
    g_char = *g_ptr;
    if (opt15ec != 0 && g_char == '.' && g_ptr[1] == ' ') {
        g_char = '$';
        *g_ptr = '$';
    }
    if (g_char == '*') {
        *g_ptr = g_char = '$';
    }
    if (g_char == '\'' || g_char == '"') {
        goto number;
    }
    if (flag329f == 1 && (g_char == '%' || g_char == '@' || g_char == '$') && g_ptr[1] != ' ') {
        goto number;
    }
    if (opt15f9 == 2 && g_char == '%' && g_ptr[1] != ' ') {
        goto number;
    }
    if (opt15d1 == 1 && g_ptr[1] == '\'') {
        goto number;
    }
    g_count = 0;
copy:
    g_char = *g_ptr++;
    if (g_char != ' ') {
        symbuf[g_count] = g_char;
        g_count++;
        goto copy;
    }
    while (g_count <= SYMLEN + 1) {
        symbuf[g_count++] = 0;
    }
    symbuf[g_count++] = 0;
    if ((symbuf[0] == locchar && symbuf[1] != 0) || (*(g_ptr - 2) == locchar && symbuf[1] != 0)) {
        goto symbol;
    }
    g_char = tokbuf[0];
    if (g_char >= '0' && g_char <= '9') {
        goto number;
    }

symbol:
    if (flag1603 == 0 && (*(g_ptr - 2) & 0xDF) == 'H' && g_ptr - 2 != tokbuf &&
        tokbuf[0] != locchar) {
        /* Names like 0FACEH without the 0 are taken as hex numbers when all digits are valid */
        tryhex = 1;
        for (g_count = 0; g_count != 10; g_count++) {
            value[g_count] = 0;
        }
        ret = getnum();
        if (ret == 1) {
            goto out;
        }
        if (*numptr != ' ') {
            tryhex = 1;
        }
        if (tryhex == 0 && pass == 1) {
            goto count;
        }
        if (tryhex == 0 && pass == 2) {
            symfound = lookup(symbuf);
            if (symfound == 1) {
                errhex();
                ret = 1;
                goto out;
            }
            symfound = 1;
            undefd[opnum] = 0;
            goto count;
        }
        tryhex = 0;
    }
    symfound = lookup(symbuf);
    if (symfound != 0) {
        if (symb2d[opnum] != 0) {
            clrval();
            for (g_count = 0; g_count != 2; g_count++) {
                value[g_count] = cursym->seg[g_count];
            }
        } else if (!(cursym->f2d & 2)) {
            for (g_count = 0; g_count != 10; g_count++) {
                value[g_count] = cursym->val[g_count];
            }
        } else {
            for (g_count = 0; g_count != 10; g_count++) {
                value[g_count] = 0;
            }
        }
        if (firstseg == 1) {
            for (g_count = 0; g_count != 2; g_count++) {
                valseg[g_count] = cursym->seg[g_count];
            }
            firstseg += 1;
        } else {
            for (g_count = 0; g_count != 2; g_count++) {
                if (valseg[g_count] != cursym->seg[g_count]) {
                    errseg();
                    ret = 1;
                    goto out;
                }
            }
        }
    } else {
        if (pass == 2 || flag32b5 != 0) {
            goto number;
        }
        for (g_count = 0; g_count != 10; g_count++) {
            value[g_count] = 0;
        }
        for (g_count = 0; g_count != 2; g_count++) {
            valseg[g_count] = locseg[g_count];
        }
        firstseg += 1;
    }
    g_count = nterms++;
    if (symfound != 0) {
        /* Relative minus relative is absolute */
        if (g_count == 1) {
            if (cursym->f2d & 1) {
                symflag[opnum] = 1;
            }
        } else {
            if (cursym->f2d & 1) {
                symflag[opnum] ^= 1;
            }
        }
    }
    goto out;

number:
    for (g_count = 0; g_count != 10; g_count++) {
        value[g_count] = 0;
    }
    if (flag32b6 != 0 && flag32cd != 0) {
        flag32b6 = 0;
        ret = getnum();
        flag32b6 = 1;
    } else {
        ret = getnum();
    }
    if (*numptr != ' ' && *numptr != 0 && flag32b6 == 0) {
        errundef();
    }
    if (ret != 1) {
    count:
        g_count = nterms++;
    }
out:
    return ret;
}

/* Read the number or string in tokbuf. The last letter or the radix gives the base */
int getnum()
{
    int ret;

    numptr = tokbuf;
    if (flag32cd != 0) {
        symfound = 0;
    }
    g_char = *numptr;
    if (g_char == '\'' || g_char == '"') {
        ret = getstr();
        goto out;
    }
    if (opt15f9 == 2 && g_char == '%') {
        numptr++;
        ret = gethex();
        goto out;
    }
    if (flag329f == 1) {
        if (g_char == '%') {
            numptr++;
            ret = getbin();
            goto out;
        }
        if (g_char == '@') {
            numptr++;
            ret = getoct();
            goto out;
        }
        if (g_char == '$') {
            numptr++;
            ret = gethex();
            goto out;
        }
    }
    /* Numbers like H'12' */
    if (opt15d1 == 1 && numptr[1] == '\'') {
        g_char = *numptr & 0xDF;
        numptr += 2;
        if (g_char == 'B') {
            ret = getbin();
            goto out;
        }
        if (g_char == 'O' || g_char == 'Q') {
            ret = getoct();
            goto out;
        }
        if (g_char == 'D') {
            ret = getdec();
            goto out;
        }
        if (g_char == 'H') {
            ret = gethex();
            goto out;
        }
    }
    if (opt15d0 == 1 || opt15d5 == 1 || opt15d6 == 1 || opt15d7 == 1 || opt15d8 == 1 ||
        opt15d2 == 1 || opt15d3 == 1 || opt15e5 == 1 || opt15e6 == 1 || opt15e9 == 1) {
        /* A segment and an offset with a colon between them */
        while (g_char != ' ' && g_char != ':') {
            numptr++;
            g_char = *numptr;
        }
        if (g_char == ':') {
            symb32[opnum] = 1;
            if (radix == 0 && defradix == 0) {
                while (g_char != ' ') {
                    numptr++;
                    g_char = *numptr;
                }
                g_char = *(numptr - 1) & 0xDF;
                numptr = tokbuf;
                if (g_char == 'H') {
                    ret = gethex();
                } else if (g_char == 'B') {
                    ret = getbin();
                } else if (g_char == 'O' || g_char == 'Q') {
                    ret = getoct();
                } else {
                    ret = getdec();
                }
            } else {
                numptr = tokbuf;
                while (g_char != ' ') {
                    numptr++;
                    g_char = *numptr;
                }
                g_char = *(numptr - 1) & 0xDF;
                numptr = tokbuf;
                switch (g_char) {
                case 'B':
                    ret = getbin();
                    break;
                case 'O':
                case 'Q':
                    ret = getoct();
                    break;
                case 'D':
                    ret = getdec();
                    break;
                case 'H':
                    ret = gethex();
                    break;
                default:
                    if (radix == 16) {
                        ret = gethex();
                    } else if (radix == 10) {
                        ret = getdec();
                    } else if (radix == 2) {
                        ret = getbin();
                    } else if (radix == 8) {
                        ret = getoct();
                    } else {
                        errbase();
                        ret = 1;
                        goto out;
                    }
                }
            }
            if (opt15d2 == 1 || opt15e5 == 1 || opt15e6 == 1 || opt15e9 == 1) {
                g_char = 0;
                for (g_count = 1; g_count != 2; g_count++) {
                    g_char |= value[g_count];
                }
                if (g_char != 0) {
                    errbig();
                }
            }
            flag38a2[opnum] = 1;
            if (firstseg == 1) {
                for (g_count = 0; g_count != 2; g_count++) {
                    valseg[g_count] = value[g_count];
                }
            }
            firstseg += 1;
            clrval();
        } else {
            numptr = tokbuf;
        }
    }
    if (defradix == 0) {
        g_ptr = numptr;
        while (*numptr != ' ') {
            numptr++;
        }
        g_char = *(numptr - 1) & 0xDF;
        numptr = g_ptr;
        if (g_char == 'H') {
            ret = gethex();
            goto out;
        } else if (g_char == 'B') {
            ret = getbin();
            goto out;
        } else if (g_char == 'O' || g_char == 'Q') {
            ret = getoct();
            goto out;
        } else {
            ret = getdec();
            goto out;
        }
    }
    g_ptr = numptr;
    while (*numptr != ' ') {
        numptr++;
    }
    g_char = *(numptr - 1) & 0xDF;
    numptr = g_ptr;
    switch (defradix) {
    case 0:
        ret = getdec();
        goto out;
    case 16:
        ret = gethex();
        goto out;
    case 2:
        ret = getbin();
        goto out;
    case 8:
        ret = getoct();
        goto out;
    }
    switch (g_char) {
    case 'B':
        ret = getbin();
        goto out;
    case 'O':
    case 'Q':
        ret = getoct();
        goto out;
    case 'D':
        ret = getdec();
        goto out;
    case 'H':
        ret = gethex();
        goto out;
    }
    errbase();
    ret = 1;
out:
    return ret;
}

/* Readers for each base */
int getbin()
{
    int ret;
    int ndigits;

    ndigits = 0;
    ret = 0;
    g_char = *numptr;
    while (g_char != 'B' && g_char != 'b' && g_char != ' ' && g_char != ':') {
        ndigits++;
        fcarry = 0;
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = value[g_count];
            itemp = itemp << 1 | fcarry;
            value[g_count] = itemp & 0xFF;
            if ((itemp & 0x100) == 0x100) {
                fcarry = 1;
            } else {
                fcarry = 0;
            }
        }
        if (g_char == '0' || g_char == '1') {
            value[0] |= g_char - '0';
        } else {
            if (flag32b6 == 0 && flag32cd == 0) {
                errundef();
                ret = 1;
            }
            goto done;
        }
        numptr++;
        g_char = *numptr;
    }
    if (g_char != ' ') {
        numptr++;
    }
done:
    if (flag32b6 == 0 && ndigits == 0) {
        errundef();
        ret = 1;
    }
    return ret;
}

int getoct()
{
    int ret;
    int ndigits;

    ndigits = 0;
    ret = 0;
    g_char = *numptr;
    while (g_char != 'Q' && g_char != 'q' && g_char != 'O' && g_char != 'o' && g_char != ' ' &&
           g_char != ':') {
        ndigits++;
        fcarry = 0;
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = value[g_count] << 3 | fcarry;
            value[g_count] = itemp;
            fcarry = itemp >> 8 & 7;
        }
        if (g_char >= '0' && g_char <= '7') {
            value[0] |= g_char - '0';
        } else {
            if (flag32b6 == 0 && flag32cd == 0) {
                errundef();
                ret = 1;
            }
            goto done;
        }
        numptr++;
        g_char = *numptr;
    }
    if (g_char != ' ') {
        numptr++;
    }
done:
    if (flag32b6 == 0 && ndigits == 0) {
        errundef();
        ret = 1;
    }
    return ret;
}

int gethex()
{
    int ret;
    int ndigits;

    ndigits = 0;
    ret = 0;
    g_char = letter(*numptr);
    if (g_char == 'H' && !(numptr[1] == ' ' || numptr[1] == ':')) {
        goto digit;
    }
    while (g_char != 'H' && g_char != ' ' && g_char != ':' && g_char != '\n') {
    digit:
        ndigits++;
        fcarry = 0;
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = value[g_count] << 4 | fcarry;
            value[g_count] = itemp;
            fcarry = itemp >> 8 & 0x0F;
        }
        if (g_char < '0') {
            if (tryhex == 1) {
                goto done;
            } else {
                if (flag32b6 == 0 && flag32cd == 0) {
                    errundef();
                    ret = 1;
                }
                goto done;
            }
        }
        g_char -= '0';
        if (g_char > 9) {
            g_char -= 7;
            if (g_char < 10) {
                if (tryhex == 1) {
                    goto done;
                } else {
                    if (flag32b6 == 0 && flag32cd == 0) {
                        errundef();
                        ret = 1;
                    }
                    goto done;
                }
            }
        }
        if (g_char > 15) {
            if (tryhex == 1) {
                goto done;
            } else {
                if (flag32b6 == 0 && flag32cd == 0) {
                    errundef();
                    ret = 1;
                }
                goto done;
            }
        }
        value[0] = value[0] | g_char;
        numptr++;
        g_char = letter(*numptr);
    }
    if (g_char != ' ') {
        numptr++;
    }
    tryhex = 0;
done:
    if (tryhex == 0 && flag32b6 == 0 && ndigits == 0 && flag32cd == 0) {
        errundef();
        ret = 1;
    }
    return ret;
}

/* Read a quoted string into strbuf, which ends with FF, and into value */
int getstr()
{
    char c1;
    char c2;
    int i;
    int ret;

    ret = 0;
    if (flag3290 == 1) {
        /* Names of control characters */
        if ((*numptr == '\'' && numptr[3] == '\'') || (*numptr == '"' && numptr[3] == '"')) {
            c1 = letter(numptr[1]);
            c2 = letter(numptr[2]);
            if (c1 == 'S' && c2 == 'P') {
                strbuf[0] = ' ';
                strbuf[1] = 0xFF;
                numptr += 4;
                goto done;
            }
            if (c1 == 'H' && c2 == 'T') {
                strbuf[0] = '\t';
                strbuf[1] = 0xFF;
                numptr += 4;
                goto done;
            }
            if (c1 == 'L' && c2 == 'F') {
                strbuf[0] = '\n';
                strbuf[1] = 0xFF;
                numptr += 4;
                goto done;
            }
            if (c1 == 'C' && c2 == 'R') {
                strbuf[0] = '\r';
                strbuf[1] = 0xFF;
                numptr += 4;
                goto done;
            }
            if (c1 == 'N' && c2 == 'L') {
                strbuf[0] = 0;
                strbuf[1] = 0xFF;
                numptr += 4;
                goto done;
            }
        }
    }
    if (*numptr == '\'') {
        numptr++;
        i = 0;
        if (flag1604 != 0) {
            strbuf[i] = *numptr;
            numptr++;
            i++;
            switch (*numptr) {
            case ' ':
                if (numptr[1] == '\n' || numptr[1] == '\t' || numptr[1] == ' ' ||
                    numptr[1] == '*' || numptr[1] == ';') {
                    while (*numptr != 0) {
                        numptr++;
                    }
                    goto strend;
                }
                break;
            case '\n':
            case '\t':
            case '*':
            case ';':
                while (*numptr != 0) {
                    numptr++;
                }
                goto strend;
            }
        more:
            while (*numptr != 0 && *numptr != '\'') {
                strbuf[i] = *numptr;
                numptr++;
                i++;
            }
            if (*numptr == '\'') {
                if (numptr[1] == '\'') {
                    strbuf[i] = *numptr++;
                    numptr++;
                    i++;
                    goto more;
                }
                numptr++;
            }
        strend:
            strbuf[i] = 0xFF;
        } else {
            while (*numptr != 0) {
                strbuf[i] = *numptr;
                numptr++;
                i++;
            }
            if (strbuf[i - 1] != '\'') {
                errascd();
                ret = 1;
            }
            strbuf[i - 1] = 0xFF;
        }
    } else if (*numptr == '"') {
        numptr++;
        i = 0;
        while (*numptr != 0) {
            strbuf[i] = *numptr;
            numptr++;
            i++;
        }
        if (strbuf[i - 1] != '"') {
            errascd();
            ret = 1;
        }
        strbuf[i - 1] = 0xFF;
    }
done:
    if (highbit != 0) {
        for (g_index = 0; (strbuf[g_index] & 0xFF) != 0xFF; g_index++) {
            strbuf[g_index] |= 0x80;
        }
    }
    for (g_index = 0; (strbuf[g_index] & 0xFF) != 0xFF; g_index++) {
        strbuf[g_index] = (strbuf[g_index] & andmask) | ormask;
    }
    if (flag3282 == 1) {
        value[0] = strbuf[0];
    } else {
        /* The last character is the low byte */
        for (g_index = 0; (strbuf[g_index] & 0xFF) != 0xFF; g_index++) {
            ;
        }
        g_index--;
        i = 0;
        while (g_index != -1) {
            value[i] = strbuf[g_index];
            i++;
            g_index--;
        }
        while (i < 10) {
            value[i++] = 0;
        }
    }
    return ret;
}

int getdec()
{
    return getdec2();
}

int getdec2()
{
    int ret;
    int ndigits;

    ndigits = 0;
    ret = 0;
    g_char = *numptr;
    while (g_char != ' ' && g_char != 'D' && g_char != 'd' && g_char != ':' && g_char != '.') {
        ndigits++;
        /* Times ten as times two plus times eight */
        carryx2 = 0;
        carryx8 = 0;
        carrysum = 0;
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = value[g_count];
            itemp &= 0xFF;
            itemp = itemp << 1 | carryx2;
            if ((itemp & 0x100) == 0x100) {
                carryx2 = 1;
            } else {
                carryx2 = 0;
            }
            itemp &= 0xFF;
            itemp2 = itemp << 2 | carryx8;
            carryx8 = itemp2 >> 8;
            itemp2 &= 0xFF;
            fbyte = itemp + itemp2 + carrysum;
            value[g_count] = fbyte;
            carrysum = fbyte >> 8;
        }
        if (g_char < '0' || g_char > '9') {
            if (flag32b6 == 0 && flag32cd == 0) {
                errundef();
                ret = 1;
            }
            break;
        }
        fcarry = g_char - '0';
        for (g_count = 0; g_count != 10; g_count++) {
            itemp = value[g_count];
            itemp = (itemp & 0xFF) + fcarry;
            value[g_count] = itemp;
            if ((itemp & 0x100) == 0x100) {
                fcarry = 1;
            } else {
                fcarry = 0;
            }
        }
        numptr++;
        g_char = *numptr;
    }
    if (g_char == '.') {
        while (*numptr != ' ' && *numptr != ':') {
            numptr++;
        }
    } else if (g_char != ' ') {
        numptr++;
    }
done:
    if (flag32b6 == 0 && ndigits == 0 && flag32cd == 0) {
        errundef();
        ret = 1;
    }
    return ret;
}

erradd()
{
    if (lineerr == 0) {
        lineerr = 1;
        errmsg = "LINKER WILL ONLY 'ADD' TO AN EXTERNAL";
    }
}
