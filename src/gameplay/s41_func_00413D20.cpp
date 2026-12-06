#include "common.h"
struct S { char pad0[0x1A8]; f32 lo; f32 hi; char pad1[0xD8]; f32 x; f32 d; };
extern "C" void func_004141F0(void* s);
extern "C" void func_00413DB0(void* s, f32 f);
extern "C" void GimSonicPulley_SendExternalTakeOnVelocity(void* s);
extern "C" void func_00414660(void* s, int a);
extern "C" void func_00413D20(S* s) {
    s->x = s->x + s->d;
    if (s->x <= s->lo) {
        s->x = s->lo;
        func_004141F0(s);
    } else if (s->x >= s->hi) {
        s->x = s->hi;
        func_004141F0(s);
    }
    func_00413DB0(s, s->x);
    GimSonicPulley_SendExternalTakeOnVelocity(s);
    func_00414660(s, 2);
}
