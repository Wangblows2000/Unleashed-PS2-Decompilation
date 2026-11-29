#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_002A34D0(void* p);
extern "C" void func_002ECCD0(void* a, void* b);
extern "C" void func_002A3540(void* a, int b);
extern "C" u8 D_00863050[];
class CO_002ECD00_002EBE00 { public: void* p; void* q; CO_002ECD00_002EBE00(void* x); ~CO_002ECD00_002EBE00(); };
struct S { char pad[0x20]; void* m; };
extern "C" void* func_002ECC20(S* s, int a) {
    char* p;
    if (s->m) return s->m;
    if ((p = (char*)func_000D6BD0(0x14)) != 0) {
        func_002A34D0(p);
        *(void**)(p + 8) = D_00863050;
    }
    {
        CO_002ECD00_002EBE00 t(p);
        func_002ECCD0(&t, &s->m);
    }
    if (s->m) func_002A3540(s->m, a);
    return s->m;
}
