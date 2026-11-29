#include "common.h"
struct W19M { u32 d[8]; };
struct W19B { u32 d[4]; };
extern W19M D_008771D0;
extern W19B D_00886830;
extern W19M* D_00872C64;
extern s8 D_00872C54;
class V8 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual int v7(); };
extern V8* D_00872CAC;
extern "C" void func_000D2F60(W19M* m);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_000F60E0(void* a);
extern "C" void func_000D9510(int a);
extern "C" void func_000FCC00(void* a);
extern "C" void func_000D3120(W19M* m, int a);
extern "C" void func_000DED30();
struct O { char pad[4]; struct I* i; };
struct I { char pad[0x1C]; void*** pp; };
#define SINGLETON() \
    if (!D_00872C64) { \
        if (!D_00872C54) { \
            func_000D2F60(&D_008771D0); \
            func_00539F80(&D_008771D0, func_000D2F90, &D_00886830); \
            D_00872C54 = 1; \
        } \
        D_00872C64 = &D_008771D0; \
    }
extern "C" void func_00320A40(O* t) {
    I* s = t->i;
    void** p = *s->pp;
    if ((p ? *p : 0) != 0) func_000F60E0(p ? *p : 0);
    if (*s->pp) {
        func_000D9510(D_00872CAC->v7());
        func_000FCC00(*s->pp);
    }
    SINGLETON()
    func_000D3120(D_00872C64, 0xB);
    func_000DED30();
    SINGLETON()
    func_000D3120(D_00872C64, 0x11);
}
