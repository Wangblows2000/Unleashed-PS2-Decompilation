#include "common.h"
struct T { char pad[0x19C]; int idx; char a[0x20]; char b[0x20]; };
struct N { char pad[0x14]; int f; };
struct E { void* p; int x, y, z; };
extern "C" E D_007F8DE0[];
extern "C" void* func_001F7D20(void*);
extern "C" N* func_000FDA10(void*, int);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_0042ADF0(T* t) {
    void* s = func_001F7D20(D_007F8DE0[t->idx].p);
    func_003D7B70(t->a, func_000FDA10(func_000FDA10(s, 0), 0)->f, 0);
    func_000DA540(t->b, t->a, func_000FDA10(s, 1));
}
