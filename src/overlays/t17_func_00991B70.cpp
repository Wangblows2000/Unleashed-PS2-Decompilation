#include "common.h"
struct E_00991B70 { u8 u0[4]; f32 t; u8 p[0x110 - 8]; };
struct T_00991B70 { u8 u0[0xC]; E_00991B70* arr; s32 n; s32 cnt; };
extern "C" E_00991B70* func_00991B70(T_00991B70* s, f32 time) {
    if (!(s->n < s->cnt)) return 0;
    if (s->arr[s->n].t < 0.0f) s->n++;
    if (s->arr[s->n].t <= time) return &s->arr[s->n++];
    return 0;
}
