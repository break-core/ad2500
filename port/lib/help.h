// help.h
// The help screens, see help.c

struct help {
    const char *name;
    int row; // Of the first line
    const char *lines[17];
};

extern const struct help help_screens[10];
