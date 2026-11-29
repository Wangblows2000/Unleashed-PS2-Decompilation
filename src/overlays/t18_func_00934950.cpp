#include "common.h"
struct E934950 {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x624 - 6];
    s32 unk624;
    u8 pad628[0x664 - 0x628];
    s32 unk664;
};
struct O934950 {
    u8 pad0[0xA94];
    s32 unkA94;
    s32 unkA98;
    u8 padA9C[0xAD0 - 0xA9C];
    E934950* unkAD0[2];
    E934950* unkAD8[2];
};
extern "C" O934950* func_00164070(void* self);
extern "C" void func_00934950(void* self, u8 which) {
    O934950* o = func_00164070(self);
    if (which == 0) {
        for (u32 i = 0; i < 2; i++) {
            E934950* e = o->unkAD0[i];
            if (e && e->unk664) {
                e->unk4 |= 1;
                o->unkAD0[i] = 0;
            }
        }
        o->unkA94 = 0;
    } else if (which == 1) {
        for (u32 i = 0; i < 2; i++) {
            E934950* e = o->unkAD8[i];
            if (e && e->unk624) {
                e->unk4 |= 1;
                o->unkAD8[i] = 0;
            }
        }
        o->unkA98 = 0;
    }
}
