#include "common.h"
struct S {
    s32 n0;
    f32 f4;
    char pad8[4];
    f32 fC;
    f32 f10;
    char pad14[8];
    f32 f1C;
    f32 f20;
    f32 f24;
};
extern "C" void func_0039B730(S*);
extern "C" f32 func_0039B390(S* s, f32 t) {
    if (s->n0 == -1) return s->f4;
    func_0039B730(s);
    f32 a = s->fC;
    f32 b = s->f10;
    f32 u = s->f24 * (t - s->f4);
    if ((*(u16*)((char*)s + 2) & 0xC000) == 0x4000) {
        f32 c = s->f1C;
        f32 d = s->f20;
        return a + u * ((b - a - c - d) + u * (d + c * u));
    }
    return a * (1.0f - u) + b * u;
}
