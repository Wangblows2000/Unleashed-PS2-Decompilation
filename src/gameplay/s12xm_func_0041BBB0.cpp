#include "common.h"
struct S12Ent { s32 a, b, c; };
struct S12St { s32 k; s32 v; };
extern "C" void* D_008732D0;
extern "C" s8 D_00873664;
extern "C" S12Ent D_007F81F0;
extern "C" S12Ent* func_002F9540(void* p);
extern "C" void func_002FB290(void* p, s32 v, s32 a);
static inline S12Ent* s12_get(s32 k) {
    if (!D_00873664) {
        D_007F81F0.a = 0;
        D_007F81F0.b = 0;
        D_007F81F0.c = 0;
        D_00873664 = 1;
    }
    if (D_008732D0 == 0) return &D_007F81F0;
    S12Ent* t = func_002F9540(D_008732D0);
    if (t == 0) return &D_007F81F0;
    return &t[k];
}
extern "C" void func_0041BBB0(S12St* s, s32 k, s32 v, s32 flag) {
    s32 old = s->k;
    if (old != 0x1A && s->v != 0) {
        func_002FB290(D_008732D0, -s->v, s12_get(old)->a);
    }
    s32 x = s12_get(k)->a;
    if (flag) x = 0;
    if (k == 0xB) v = 0;
    func_002FB290(D_008732D0, v, x);
    s->k = k;
    s->v = v;
}
