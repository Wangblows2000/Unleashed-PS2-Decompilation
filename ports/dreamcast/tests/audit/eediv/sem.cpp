/* EE division semantics probe for the mwret eediv pass (tests/audit/eediv/run.py). Compiled with sh-elf-g++ and the
 * patched plugin like a decomp unit; its GIMPLE (-fdump-tree-gimple) is converted to host C by gimple2c.py and run
 * against the EE reference model and the mips2c prelude (host_main.c). Disassembly checks use the same object. */
extern "C" float sqrtf(float);
extern "C" float sem_div(float a, float b) { return a / b; }
extern "C" float sem_rsq(float a, float x) { return a / sqrtf(x); }
extern "C" float sem_sqrt(float x) { return sqrtf(x); }
extern "C" float sem_cdiv(float a) { return a / 4.0f; }                 /* constant normal divisor: untouched */
extern "C" float sem_czero(float a) { return a / 0.0f; }                /* constant zero divisor: folds to +-Fmax */
extern "C" float sem_assign(float a, float b) { a /= b; return a; }     /* compound assignment */
extern "C" float sem_nest(float a, float b, float c) { return a / (b / c); }
extern "C" float sem_side(int *n, float b) { return (float)(++*n) / b; }   /* operand evaluated once */
extern "C" float sem_inv(int i) { return 1.0f / (float)i; }              /* the 0xD9040 shape */
extern "C" double sem_ddiv(double a, double b) { return a / b; }        /* double (MW soft-float): untouched */
