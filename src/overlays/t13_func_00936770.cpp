#include "common.h"
struct P936770 {
    u8 pad0[0x234];
    u8 state;
    u8 pad235[0x240 - 0x235];
    f32 timer;
    s32 pad244;
    s32 flag;
    void func_00936890(f32 dt);
    void func_009369F0(f32 dt);
    void func_00936D30(f32 dt);
};
extern "C" void func_009372F0(P936770* self, f32 dt);
extern "C" void func_00936770(P936770* self, f32 dt) {
    void (P936770::*tbl[3])(f32) = { &P936770::func_00936890, &P936770::func_009369F0, &P936770::func_00936D30 };
    (self->*tbl[self->state])(dt);
    if (self->timer > 0.0f) {
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->flag = 1;
        }
    }
    func_009372F0(self, dt);
}
