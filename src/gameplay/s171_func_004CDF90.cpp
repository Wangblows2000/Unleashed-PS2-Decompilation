#include "common.h"
struct T4CDF90 { char pad[4]; u16 f; };
struct S4CDF90 { char pad[0x1A4]; T4CDF90* p; };
extern "C" void func_004CDF90(S4CDF90* s) {
    T4CDF90* p = s->p;
    if (p) {
        p->f |= 1;
        s->p = 0;
    }
}
