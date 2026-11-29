#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_002A34D0(void* p);
extern "C" void func_002ED880(void* a, void* b);
extern "C" void func_002A3540(void* a, int b);
extern "C" u8 D_00865D60[];
class CO_002ED8B0_002EB930 { public: void* p; void* q; CO_002ED8B0_002EB930(void* x); ~CO_002ED8B0_002EB930(); };
struct S { char pad[0x58]; void* m; };
extern "C" void* func_002ED7D0(S* s, int a) {
    char* p;
    if (s->m) return s->m;
    if ((p = (char*)func_000D6BD0(0x1C)) != 0) {
        func_002A34D0(p);
        *(void**)(p + 8) = D_00865D60;
    }
    {
        CO_002ED8B0_002EB930 t(p);
        func_002ED880(&t, &s->m);
    }
    if (s->m) func_002A3540(s->m, a);
    return s->m;
}
