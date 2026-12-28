void setup_command(void);
void setup_display(void);
void setup_library(void);
void setup_main(void);
void setup_modules(void);
void setup_symbols(void);
const unsigned short block_limit = 0;

void init_modules(void)
{
    setup_command();
    setup_display();
    setup_library();
    setup_main();
    setup_modules();
    setup_symbols();
}
