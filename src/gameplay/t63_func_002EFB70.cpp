#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_002A34D0(void* p);
extern "C" void func_002EFC20(void* a, void* b);
extern "C" void func_002A3540(void* a, int b);
extern "C" u8 D_0086D450[];
class CO_002EFC50_002EAAC0 { public: void* p; void* q; CO_002EFC50_002EAAC0(void* x); ~CO_002EFC50_002EAAC0(); };
struct S { char pad[0x100]; void* m; };
extern "C" void* func_002EFB70(S* s, int a) {
    char* p;
    if (s->m) return s->m;
    if ((p = (char*)func_000D6BD0(0xDC)) != 0) {
        func_002A34D0(p);
        *(void**)(p + 8) = D_0086D450;
    }
    {
        CO_002EFC50_002EAAC0 t(p);
        func_002EFC20(&t, &s->m);
    }
    if (s->m) func_002A3540(s->m, a);
    return s->m;
}
