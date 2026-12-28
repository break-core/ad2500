/*
 * Start of the linker.
 *
 * Module at 00B5:000A (linear 00B5A) in the target.
 */

#include "globals.h"

extern exit();
extern link();

/* Printed when the program starts */
char banner[] = "\n2500 A.D. Linker  Copyright (C) 1985  -  Version 4.05a\n\n";

main(argc, argv, envp)
int argc;
char **argv;
char **envp;
{
    argcnt = argc;
    argvec = argv;
    envvec = envp;
    nblocks = 0;
    link();
    exit(exitcode);
}

/* Empty in this version. One place in the program calls it */
nullfn1()
{
}
