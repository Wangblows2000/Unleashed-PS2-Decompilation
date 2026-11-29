#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_002A34D0(void* p);
extern "C" void func_002EDA40(void* a, void* b);
extern "C" void func_002A3540(void* a, int b);
extern "C" u8 D_00864478[];
class CO_002EDA70_002EB880 { public: void* p; void* q; CO_002EDA70_002EB880(void* x); ~CO_002EDA70_002EB880(); };
struct S { char pad[0x60]; void* m; };
extern "C" void* func_002ED990(S* s, int a) {
    char* p;
    if (s->m) return s->m;
    if ((p = (char*)func_000D6BD0(0x54)) != 0) {
        func_002A34D0(p);
        *(void**)(p + 8) = D_00864478;
    }
    {
        CO_002EDA70_002EB880 t(p);
        func_002EDA40(&t, &s->m);
    }
    if (s->m) func_002A3540(s->m, a);
    return s->m;
}
