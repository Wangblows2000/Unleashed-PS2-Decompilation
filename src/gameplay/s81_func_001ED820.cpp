#include "common.h"
extern "C" void* D_00872CC0;
extern "C" char D_00872C34;
extern "C" char D_00874C40[];
extern "C" char D_008802A0[];
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void* p, void* f, void* d);
extern "C" void func_000E1750(void* g);
extern "C" void func_000E1C30(void* g);
struct E { int a, b, c; };
struct S { char pad[0x90]; E e[4]; int f0; };
static inline void* getG() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_008802A0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
extern "C" void func_001ED820(S* s) {
    int i = 0;
    do {
        s->e[i].a = 0;
        s->e[i].b = 0;
        s->e[i].c = 0;
        i++;
    } while (i < 4);
    func_000E1750(getG());
    func_000E1C30(getG());
    s->f0 = 0;
}
