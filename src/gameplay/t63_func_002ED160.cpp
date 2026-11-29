#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_002A34D0(void* p);
extern "C" void func_002ED210(void* a, void* b);
extern "C" void func_002A3540(void* a, int b);
extern "C" u8 D_00863DA8[];
class CO_002ED240_002EBBF0 { public: void* p; void* q; CO_002ED240_002EBBF0(void* x); ~CO_002ED240_002EBBF0(); };
struct S { char pad[0x38]; void* m; };
extern "C" void* func_002ED160(S* s, int a) {
    char* p;
    if (s->m) return s->m;
    if ((p = (char*)func_000D6BD0(0x40)) != 0) {
        func_002A34D0(p);
        *(void**)(p + 8) = D_00863DA8;
    }
    {
        CO_002ED240_002EBBF0 t(p);
        func_002ED210(&t, &s->m);
    }
    if (s->m) func_002A3540(s->m, a);
    return s->m;
}
