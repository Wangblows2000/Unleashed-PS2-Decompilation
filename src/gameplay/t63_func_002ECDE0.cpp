#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_002A34D0(void* p);
extern "C" void func_002ECE90(void* a, void* b);
extern "C" void func_002A3540(void* a, int b);
extern "C" u8 D_00862F88[];
class CO_002ECEC0_002EBD50 { public: void* p; void* q; CO_002ECEC0_002EBD50(void* x); ~CO_002ECEC0_002EBD50(); };
struct S { char pad[0x28]; void* m; };
extern "C" void* func_002ECDE0(S* s, int a) {
    char* p;
    if (s->m) return s->m;
    if ((p = (char*)func_000D6BD0(0x14)) != 0) {
        func_002A34D0(p);
        *(void**)(p + 8) = D_00862F88;
    }
    {
        CO_002ECEC0_002EBD50 t(p);
        func_002ECE90(&t, &s->m);
    }
    if (s->m) func_002A3540(s->m, a);
    return s->m;
}
