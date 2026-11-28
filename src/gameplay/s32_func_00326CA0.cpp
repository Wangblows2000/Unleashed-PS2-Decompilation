#include "common.h"
struct O32 { char pad[0x1A4]; f32 a; char pad2[0x201 - 0x1A8]; u8 cnt; char pad3[2]; f32 b; };
extern "C" void func_00327B20(void*, s32);
extern "C" void func_00326CA0(O32* self, f32 t) {
    func_00327B20(self, 2);
    f32 v = self->b - self->a * t;
    self->b = v;
    if (v < 0.0f) {
        self->b = 0.0f;
        self->cnt++;
    }
}
