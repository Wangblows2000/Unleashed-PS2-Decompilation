#include "common.h"
struct P3 { s32 a, b, c; };
extern "C" bool __ptmf_test(P3* p) {
    s32 a = p->a;
    s32 b = p->b;
    s32 c = p->c;
    s32 t = a | b;
    return (t | c) != 0;
}
/* __ptmf_test was func_0053A0B0 (address 0x0053A0B0); name from config/symbols.txt (MW runtime). */
