#include "common.h"
struct V4 { f32 x; f32 y; f32 z; s32 w; V4(f32 a, f32 b, f32 c) : x(a), y(b), z(c), w(0) {} };
struct R { u8 p[0x84]; f32 x; f32 y; f32 z; };
struct S { u8 p0[0x594]; void* u594; u8 p598[0xF10 - 0x598]; void* uF10; u8 pF14[0xF60 - 0xF14]; void* uF60; u8 pF64[0x11A8 - 0xF64]; f32 f11A8; };
extern "C" R* func_0039CD50(void*, void*);
extern "C" void func_00594A00(void*, V4*);
struct Arg_00989DA0 { s32 v; };
extern "C" s32 func_00989DA0(S* s, Arg_00989DA0 a, f32 v) {
    s->f11A8 = v;
    R* r = func_0039CD50(s->u594, s->uF10);
    V4 t(s->f11A8 * (1.25f * r->x), s->f11A8 * (1.25f * r->y), s->f11A8 * (5.0f * r->z));
    func_00594A00(s->uF60, &t);
    return 1;
}
