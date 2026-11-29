#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_002A34D0(void* p);
extern "C" void func_002EDDC0(void* a, void* b);
extern "C" void func_002A3540(void* a, int b);
extern "C" u8 D_00864F98[];
class CO_002EDDF0_002EB720 { public: void* p; void* q; CO_002EDDF0_002EB720(void* x); ~CO_002EDDF0_002EB720(); };
struct S { char pad[0x70]; void* m; };
extern "C" void* func_002EDD10(S* s, int a) {
    char* p;
    if (s->m) return s->m;
    if ((p = (char*)func_000D6BD0(0x48)) != 0) {
        func_002A34D0(p);
        *(void**)(p + 8) = D_00864F98;
    }
    {
        CO_002EDDF0_002EB720 t(p);
        func_002EDDC0(&t, &s->m);
    }
    if (s->m) func_002A3540(s->m, a);
    return s->m;
}
