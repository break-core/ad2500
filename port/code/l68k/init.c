void setup_debug(void);
void setup_extern(void);
void setup_extfield(void);
void setup_globals(void);
void setup_library(void);
void setup_main(void);
void setup_map(void);
void setup_output(void);
void setup_rdcode(void);
void setup_relfield(void);
void setup_reloc(void);
void setup_run(void);
void setup_symlist(void);
void setup_util(void);
void setup_dosio(void);
const unsigned short block_limit = 30;

void init_modules(void)
{
    setup_debug();
    setup_extern();
    setup_extfield();
    setup_globals();
    setup_library();
    setup_main();
    setup_map();
    setup_output();
    setup_rdcode();
    setup_relfield();
    setup_reloc();
    setup_run();
    setup_symlist();
    setup_util();
    setup_dosio();
}
