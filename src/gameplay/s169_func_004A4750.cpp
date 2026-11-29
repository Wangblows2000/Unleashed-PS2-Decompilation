#include "common.h"
struct K { s32 a; f32 v; };
struct S { char pad[0x1C]; f32 f1C; char pad1[4]; s32 f24; char pad2[8]; K* p30; };
inline f32 cur(S* s) {
    if (s->f24 == -1) return -1.0f;
    return s->p30[s->f24].v;
}
extern "C" bool func_004A4750(S* s) {
    if (cur(s) < s->f1C) return true;
    return false;
}
