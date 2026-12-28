struct XREG {
    int ax, bx, cx, dx, si, di;
};

union REGS {
    struct XREG x;
};

struct SREGS {
    int es, cs, ss, ds;
};
