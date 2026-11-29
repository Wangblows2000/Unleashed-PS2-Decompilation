#include "common.h"
struct E8DDF70 {
    u8 state;
    u8 pad1[3];
    s32 count;
    u8 pad8[0x48];
    void func_008DC610(f32 dt);
    void func_008DC620(f32 dt);
    void func_008DC6C0(f32 dt);
};
struct O8DDF70 {
    u8 pad0[0x214];
    s32 unk214;
    u8 pad218[8];
    E8DDF70 elems[48];
};
extern "C" void func_008DDF70(O8DDF70* self, f32 dt) {
    for (int i = 0; i < 48; i++) {
        s32 flag = self->unk214;
        void (E8DDF70::*tbl[3])(f32) = { &E8DDF70::func_008DC610, &E8DDF70::func_008DC620, &E8DDF70::func_008DC6C0 };
        (self->elems[i].*tbl[self->elems[i].state])(dt);
        if (flag) {
            self->elems[i].count++;
        }
    }
}
