#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_002A34D0(void* p);
extern "C" void func_002ED050(void* a, void* b);
extern "C" void func_002A3540(void* a, int b);
extern "C" u8 D_00863720[];
class CO_002ED080_002EBCA0 { public: void* p; void* q; CO_002ED080_002EBCA0(void* x); ~CO_002ED080_002EBCA0(); };
struct S { char pad[0x30]; void* m; };
extern "C" void* func_002ECFA0(S* s, int a) {
    char* p;
    if (s->m) return s->m;
    if ((p = (char*)func_000D6BD0(0x64)) != 0) {
        func_002A34D0(p);
        *(void**)(p + 8) = D_00863720;
    }
    {
        CO_002ED080_002EBCA0 t(p);
        func_002ED050(&t, &s->m);
    }
    if (s->m) func_002A3540(s->m, a);
    return s->m;
}
