#include "common.h"
struct M8DD6C0 { f32 m[16]; };
struct P8DD6C0 {
    u8 pad0[0xC0];
    u8 unkC0[0x200 - 0xC0];
    u8 state;
    u8 pad201[0x20C - 0x201];
    f32 timer;
    f32 angle;
    s32 flag;
    void func_008DD820(f32 dt);
    void func_008DD990(f32 dt);
    void func_008DDC10(f32 dt);
};
extern "C" void func_001FA2C0(M8DD6C0* m, s32 a);
extern "C" void Matrix4_Multiply_InPlace(void* dst, M8DD6C0* m);
extern "C" void func_008DDF70(P8DD6C0* self, f32 dt);
extern "C" void func_008DD6C0(P8DD6C0* self, f32 dt) {
    void (P8DD6C0::*tbl[3])(f32) = { &P8DD6C0::func_008DD820, &P8DD6C0::func_008DD990, &P8DD6C0::func_008DDC10 };
    (self->*tbl[self->state])(dt);
    if (self->timer > 0.0f) {
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->flag = 1;
        }
    }
    if (self->flag) {
        M8DD6C0 m;
        func_001FA2C0(&m, (s32)(182.04445f * self->angle));
        Matrix4_Multiply_InPlace(self->unkC0, &m);
    }
    func_008DDF70(self, dt);
}
