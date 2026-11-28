#include "common.h"
class V { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual V* v7(); };
extern "C" V* D_00872CAC;
extern "C" void func_000F60E0(int);
extern "C" void func_000D9510(V*);
extern "C" void func_000FCC00(int);
static inline int g(int* a) { return a ? *a : 0; }
extern "C" void func_00276620(char* self) {
    int* a = **(int***)(self + 0x30);
    if (g(a)) func_000F60E0(g(a));
    if (**(int**)(self + 0x30)) {
        func_000D9510(D_00872CAC->v7());
        func_000FCC00(**(int**)(self + 0x30));
    }
}
