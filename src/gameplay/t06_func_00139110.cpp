#include "common.h"
struct X;
extern "C" void* func_0013EAE0(void* p, u32 oldsz, u32 newsz);
extern "C" void* func_0011C850(u32 n);
struct O;
extern "C" void func_001366E0(X* x, void* a, O* o, s32 b, s32 c);
struct O {
    char pad[0xD4];
    X** data; u32 size; u32 cap;
    s32 fE0; s32 fE4;
};
extern "C" X* func_00139110(O* o, void* a) {
    X* x = (X*)func_0011C850(0xE8);
    if (x) func_001366E0(x, a, o, o->fE0, o->fE4);
    u32 n = o->size;
    u32 c = o->cap;
    if (c <= n) {
        u32 nc = n * 2;
        nc = nc ? nc : 4;
        o->data = (X**)func_0013EAE0(o->data, c * sizeof(X*), nc * sizeof(X*));
        o->cap = nc;
    }
    X** p = &o->data[o->size++];
    if (p) *p = x;
    return x;
}
