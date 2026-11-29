#include "common.h"
struct E9372F0 {
    u8 state;
    u8 pad1[3];
    s32 cnt;
    u8 pad8[0x90 - 8];
    void func_009355E0(f32 dt);
    void func_009355F0(f32 dt);
    void func_00935690(f32 dt);
};
struct P9372F0 {
    u8 pad0[0x248];
    s32 flag;
    u8 pad24C[0x250 - 0x24C];
    E9372F0 e[32];
};
extern "C" void func_009372F0(P9372F0* self, f32 dt) {
    for (int i = 0; i < 32; i++) {
        s32 f = self->flag;
        void (E9372F0::*tbl[3])(f32) = { &E9372F0::func_009355E0, &E9372F0::func_009355F0, &E9372F0::func_00935690 };
        (self->e[i].*tbl[self->e[i].state])(dt);
        if (f) self->e[i].cnt++;
    }
}
