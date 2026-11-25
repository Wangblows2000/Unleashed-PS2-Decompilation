#include "common.h"
struct V4 { f32 x; f32 y; f32 z; s32 w; };
struct T { u8 p0[0xAD0]; f32 unkAD0; f32 unkAD4; f32 unkAD8; u8 p1[0xB64 - 0xADC]; s32 unkB64; };
extern "C" s32 func_00989D50(T* s, const V4* p) {
    V4 v = *p;
    s->unkAD0 = v.x;
    s->unkAD4 = v.y;
    s->unkAD8 = v.z;
    s->unkB64 = v.w;
    return 1;
}
