#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_002A34D0(void* p);
extern "C" void func_002EFDE0(void* a, void* b);
extern "C" void func_002A3540(void* a, int b);
extern "C" u8 D_0086E0E0[];
class CO_002EFE10_002EAA10 { public: void* p; void* q; CO_002EFE10_002EAA10(void* x); ~CO_002EFE10_002EAA10(); };
struct S { char pad[0x110]; void* m; };
extern "C" void* func_002EFD30(S* s, int a) {
    char* p;
    if (s->m) return s->m;
    if ((p = (char*)func_000D6BD0(0xC4)) != 0) {
        func_002A34D0(p);
        *(void**)(p + 8) = D_0086E0E0;
    }
    {
        CO_002EFE10_002EAA10 t(p);
        func_002EFDE0(&t, &s->m);
    }
    if (s->m) func_002A3540(s->m, a);
    return s->m;
}
