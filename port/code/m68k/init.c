void setup_direct(void);
void setup_ea(void);
void setup_expr(void);
void setup_globals(void);
void setup_instr(void);
void setup_line(void);
void setup_macro(void);
void setup_main(void);
void setup_operand(void);
void setup_optables(void);
void setup_output(void);
void setup_reloc(void);
void setup_run(void);
void setup_util(void);
void setup_values(void);
void setup_dosio(void);
const unsigned short block_limit = 30;

void init_modules(void)
{
    setup_direct();
    setup_ea();
    setup_expr();
    setup_globals();
    setup_instr();
    setup_line();
    setup_macro();
    setup_main();
    setup_operand();
    setup_optables();
    setup_output();
    setup_reloc();
    setup_run();
    setup_util();
    setup_values();
    setup_dosio();
}
