/*
 * Start of the librarian, its texts and its error messages.
 *
 * Module at 00AD:0001 (linear 00AD1) in the target.
 */

#include "globals.h"

#define LISTBUF 0xFF80 /* bytes of iobuf */
#define COPYBUF 0x41F4 /* bytes of iobuf2 */

extern char *getmem();
extern long time();

/* Prompts and notes */
char banner[] = "2500 A.D. Software Librarian (C) 1986  -  Version 4.01d\n\n";
char askcmd[] = "Enter Command : ";
char anykey[] = "Press Any Key To Continue : ";
char asklib[] = "Enter Name of New or Existing Library : ";
char askmod[] = "Enter Name of Module : ";
char msgsave[] = "Saving Library : ";
char asksave[] = "Do You Want To Save The Library (y/n) : ";
char askobj[] = "Enter Name of Object File : ";
char msgadd[] = "Adding Module : ";
char msgrep[] = "Replacing Module : ";

/* Help screens, one line each. An empty line ends a screen */
/* clang-format off */
char *hlpadd[] = {
    "ADD <module name>",
    "\n",
    "The  ADD command will add one  module from an object file",
    "or packed object file.   The command accepts  one operand,",
    "the module  name.  The command will always prompt for the",
    "object file  name.  Pre-existing modules are updated, and",
    "non-existent  modules  are added  to the library.   If no",
    "library has been  opened no modules will be added, and an",
    "error  message will be displayed.",
    "\n",
    "The ADD command also has an option to add all modules from",
    "a packed object file.  Once  ADD ALL has been executed the",
    "Librarian  will  prompt  the user for a packed object file",
    "name.",
    "",
};
char *hlpdel[] = {
    "DEL <module name>",
    "\n",
    "The  DEL command will delete a module from a library.  The",
    "module to be  deleted  can  be  specified  by name,  or by",
    "moving the highlighted bar to the module to be deleted and",
    "pressing return.  The  highlighted bar  can be moved up by",
    "typing 'j' or 'J', and down by typing 'k' or 'K'. An error",
    "will occur if a  named module to  delete does not exist or",
    "the library does not contain any modules.",
    "",
};
char *hlpexit[] = {
    "EXIT",
    "\n",
    "The  EXIT  command will save a library, if one is open and",
    "contains at  least  one module,  and  then  return  to the",
    "operating system. The command requires no operands.",
    "",
};
char *hlphelp[] = {
    "HELP <command name>",
    "\n",
    "The  HELP  command will accept one operand,  the name of a",
    "command,  and  a  help  screen  for  the  command  will be",
    "displayed.  If no operand  is  present this screen will be",
    "be displayed.  The Librarian will prompt for any character",
    "to be typed and  then returns to  command mode.  The valid",
    "command names are : ",
    "\n",
    "\n",
    "       ADD      DEL       HELP      QUIT      STAT        ",
    "       BOT      EXIT      NEW       REP       TOP         ",
    "",
};
char *hlpnew[] = {
    "NEW <library name>",
    "\n",
    "The  NEW  command  will accept  one operand, the name of a",
    "library.   The command will  open  an existing library  or",
    "create a new library.   If a library  is open and contains",
    "at least one module,  the library will be saved before the",
    "new library is opened or created.   If the library name is",
    "missing  from the  command  line the librarian will prompt",
    "for the name.",
    "",
};
char *hlpquit[] = {
    "QUIT",
    "\n",
    "The  QUIT  command will cause the librarian  to  return to",
    "the operating system.  If a library is open  and  contains",
    "at least one  module the librarian will prompt to save the",
    "library.  Typing a 'y' or 'Y' will cause the library to be",
    "saved,  any  other character will cause the  librarian  to",
    "return without saving the library.",
    "",
};
char *hlprep[] = {
    "REP <module name>",
    "\n",
    "The  REP  command will replace a module in a library.  The",
    "module  to be  replaced  can  be  specified  by name or by",
    "moving the  highlighted bar to  the  module to be replaced",
    "and pressing return.  The  highlighted bar can be moved up",
    "by typing  'j' or 'J',  and down by typing 'k' or 'K'.  An",
    "error  will  occur if a  named  module to replace does not",
    "exist or if the library does not contain any modules.",
    "\n",
    "The  REP command also has an option to replace all modules",
    "within a library.   To execute this command the user  must",
    "type  REP ALL or  rep all.  The Librarian will then prompt",
    "the user for a packed object file.",
    "",
};
char *hlpstat[] = {
    "STAT",
    "\n",
    "The  STAT  command displays the status of the librarian or",
    "an  open  library.  The  number of modules,  globals,  and",
    "externals are displayed.   For an open library the library",
    "name is displayed,  and if no library is open the message,",
    "'No Library Open' is displayed.",
    "",
};
char *hlptop[] = {
    "TOP",
    "\n",
    "The  TOP  command  will  move  the highlighted  bar to the",
    "start of the module list. No operands are required.",
    "",
};
char *hlpbot[] = {
    "BOT",
    "\n",
    "The BOT command  will  move the highlighted bar to the end",
    "of the module list. No operands are required.",
    "",
};
/* clang-format on */

/* Open the library named on the command line, then read commands until QUIT or EXIT */
main(argc, argv)
int argc;
char **argv;
{
    quitting = 0;
    iserror = 0;
    showarg = 0;
    isnew = 0;
    libopen = 0;
    nmods = 0;
    nexterns = 0;
    nglobals = 0;
    nsects = 0;
    firstmod = 0;
    redraw = 0;
    corrupt = 0;
    isdup = 0;
    memleft = 0;
    ltemp = LISTBUF;
    iobuf = getmem(ltemp);
    if (nomem == 1) {
        printf("Not Enough Memory\n");
        goto done;
    }
    memleft = 0;
    ltemp = COPYBUF;
    iobuf2 = getmem(ltemp);
    if (nomem == 1) {
        printf("Not Enough Memory\n");
        goto done;
    }
    fillchar = 0xFF;
    recsize = 0x10;
    nused = 0;
    nextnum = 0;
    opendisp();
    if (scrfail == 0) {
        if (argc == 2) {
            argv++;
            redraw = 1;
            strcpy(libname, *argv);
            setext(libname, 'l', 'i', 'b');
            g_index = 0;
            while (libname[g_index] != '.' && libname[g_index] != 0) {
                tmpname[g_index] = libname[g_index];
                g_index++;
            }
            tmpname[g_index] = 0;
            setext(tmpname, 't', 'm', 'p');
            g_index = access(libname, 4);
            if (g_index < 0) {
                isnew = 1;
            } else {
                loadlib();
            }
            libopen = 1;
        }
        if (argc > 1 && argc != 2) {
            errargs();
        }
        ltemp = time((long *)0);
        if (ltemp < 0) {
            datestr[0] = 0;
        } else {
            setdate(ltemp);
        }
        for (;;) {
            incmd = 0;
            if (quitting == 0) {
                showlist();
            }
            prompt(askcmd, 1);
            if (quitting != 0) {
                break;
            }
            docmd();
        }
    } else {
        printf("Could Not Initialize The Display\n");
    }
    closdisp();
done:
    printf("\n");
}

/*
 * Errors. The first one stays until prompt() has shown it.
 */

errline()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Input Line Too Long : ";
    }
}

errcmd()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Illegal Command : ";
    }
}

errread(name)
char *name;
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Read Error : ";
        showarg = 1;
        strcpy(argname, name);
    }
}

errwrite(name)
char *name;
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Write Error : ";
        showarg = 1;
        strcpy(argname, name);
    }
}

erropen(name)
char *name;
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Cannot Open File : ";
        showarg = 1;
        strcpy(argname, name);
    }
}

errfind()
{
    if (iserror == 0) {
        iserror = 1;
        showarg = 1;
        errmsg = "Cannot Find Module : ";
    }
}

errundef()
{
    if (iserror == 0) {
        iserror = 1;
        showarg = 1;
        errmsg = "Undefined Module : ";
    }
}

errmem()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Not Enough Memory : ";
    }
}

errfname()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Filename Too Long : ";
    }
}

errseek(name)
char *name;
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Seek Error : ";
        showarg = 1;
        strcpy(argname, name);
    }
}

errdel()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Cannot Delete Old Library : ";
        showarg = 1;
        strcpy(argname, libname);
    }
}

errnew()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Cannot Create New Library : ";
        showarg = 1;
        strcpy(argname, libname);
    }
}

errobj(name)
char *name;
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Incompatible Object Module : ";
        showarg = 1;
        strcpy(argname, name);
    }
}

errargs()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Too Many Command Line Arguments";
    }
}

errpack()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Must Be A Packed Object File : ";
    }
}

errmult()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Multiple Defined Global Symbol : ";
        showarg = 1;
    }
}

errmax()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Maximum Module Count Exceeded : ";
    }
}

erropt()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Illegal Linker Option Specified : ";
    }
}

errrec()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Illegal Record Size : ";
    }
}

errchar()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Illegal Character : ";
    }
}

errhelp()
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Cannot Find Help Text : ";
    }
}

errcorr(name)
char *name;
{
    if (iserror == 0) {
        iserror = 1;
        errmsg = "Cannot Save Corrupt Library : ";
        showarg = 1;
        strcpy(argname, name);
    }
}
