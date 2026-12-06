#include "common.h"
struct E_0013FC20 { s32 a; s32 b; };
struct S_0013FC20 { char pad[0x2C]; s32 n; E_0013FC20* tab; char pad2[0x24]; E_0013FC20 arr[1]; };
extern "C" s32 func_0013FC20(S_0013FC20* s, E_0013FC20* p) {
    s32 idx = p - s->arr;
    E_0013FC20* t = s->tab;
    s32 n = s->n;
    s32 v = t[0].a;
    for (s32 i = 1; i < n; i++) {
        s32 c = t[i].b < idx;
        if (!c) {
            return v;
        }
        v = t[i].a;
    }
    return v;
}
