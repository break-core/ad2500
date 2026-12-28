// main.c
// Start of the assembler

#include "assembler.h"

int main(int argc, char **argv)
{
    read_options(argc, argv);
    assemble();
    // BUG: with modules this only knows about the part behind the last one
    return error_count != 0 ? 1 : 0;
}
