#include "common.h"
struct E_00125290 { u8 a; u8 b; u8 c; int d; };
struct V_00125290 { char pad[0x64]; E_00125290* data; u32 n; u32 cap; };
extern "C" E_00125290* func_0013EAE0(void*, u32, u32);
extern "C" void func_00125290(V_00125290* v) {
    u32 n = v->n;
    u32 cap = v->cap;
    if (cap <= n) {
        u32 nc = n * 2;
        nc = nc ? nc : 4;
        v->data = func_0013EAE0(v->data, cap * 8, nc * 8);
        v->cap = nc;
    }
    E_00125290* p = &v->data[v->n++];
    if (p) {
        p->a = 0;
        p->b = 0;
        p->c = 0;
        p->d = -1;
    }
}
