#include "common.h"
struct M40 {
    f32 m[16];
};
extern "C" {
extern f32 D_00872E4C;
s32 func_00167510(void* a, void** pa, f32* pb, s32 flag);
f32 func_00167660(void* a);
f32 func_0018B640(void* self);
M40 func_001FA450(f32 x, f32 y, f32 z);
void func_00214770(void* a, const M40& m);
}
inline f32 Mx(f32 a, f32 b) { return (a > b) ? a : b; }
inline f32 Mn(f32 a, f32 b) { return (a < b) ? a : b; }
extern "C" void func_00183CF0(u8* self, f32 dt) {
    void* pa;
    f32 fb;
    f32 rate;
    if (func_00167510(*(void**)(self + 0x114), &pa, &fb, 0x4E) != 0) {
        rate = fb * func_00167660(pa);
    } else {
        rate = D_00872E4C;
    }
    f32 cur = *(f32*)(self + 0x4F8);
    f32 diff = func_0018B640(self) - cur;
    f32 step = dt * (diff * rate);
    if (step > 0.0f) {
        f32 d = func_0018B640(self) - *(f32*)(self + 0x4F8);
        f32 z = 0.0f;
        step = Mn(step, Mx(z, d));
    } else {
        f32 n = -cur;
        f32 z = 0.0f;
        step = Mx(step, Mn(z, n));
    }
    *(f32*)(self + 0x4F8) = *(f32*)(self + 0x4F8) + step;
    void* t = *(void**)(self + 0x4FC);
    f32 tg = func_0018B640(self);
    func_00214770(t, func_001FA450(0.0f, *(f32*)(self + 0x4F8) - tg, 0.0f));
}
