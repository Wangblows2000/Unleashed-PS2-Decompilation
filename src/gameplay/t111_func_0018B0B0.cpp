#include "common.h"
struct Self {
    char pad[0x114]; void* f114;
    char pad118[0x190 - 0x118]; char f190[0x10];
    char pad1A0[0x3B8 - 0x1A0]; s32 f3B8; char pad3BC[8]; s32 n3C4; f32* a3C8;
    char pad3CC[0x464 - 0x3CC]; u8 b464;
};
extern "C" {
extern f32 D_00872E4C;
s32 func_00167510(void* p, s32* id, f32* f, s32 n);
f32 func_00167660(s32 id);
f32 func_0018B3B0(f32 k, Self* s);
void func_00183F10(Self* s);
f32 func_001F93A0(void* v);
}
inline f32 getp(void* q, s32 n) {
    s32 id;
    f32 f;
    f32 k;
    if (func_00167510(q, &id, &f, n)) k = f * func_00167660(id);
    else k = D_00872E4C;
    return k;
}
extern "C" f32 func_0018B0B0(Self* self) {
    if (self->f3B8 == 0) {
        f32 a;
        f32 b;
        f32 lo;
        f32 len;
        f32 t;
        a = func_0018B3B0(getp(self->f114, 0x42), self);
        b = func_0018B3B0(getp(self->f114, 0x41), self);
        if (self->b464) func_00183F10(self);
        len = func_001F93A0(self->f190);
        lo = getp(self->f114, 0x45) - getp(self->f114, 0x46);
        f32 hi = getp(self->f114, 0x45) + getp(self->f114, 0x46);
        t = (len - lo) / (hi - lo);
        f32 c = (1.0f < t) ? 1.0f : t;
        f32 r = (0.0f > c) ? 0.0f : c;
        return a + r * (b - a);
    }
    f32* p = self->a3C8 + self->n3C4;
    return p[-1];
}
