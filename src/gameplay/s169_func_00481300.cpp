#include "common.h"
struct S { char pad[0x3C]; void* p3C; };
extern "C" void* func_000E3100();
extern "C" void func_00680470(void*);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* FadeAdaptor_Construct(void*);
extern "C" int func_00481300(S* s) {
    func_00680470(func_000E3100());
    if (s->p3C == 0) {
        void* q = func_000D6BD0(0x14);
        if (q) q = FadeAdaptor_Construct(q);
        s->p3C = q;
    }
    return 1;
}
