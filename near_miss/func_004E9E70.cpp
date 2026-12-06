// near miss: 30/61, return-1 after call compare: b delay filled instead of nop
/*
 * func_004E9E70 -- SLUS_218.46, 0x004E9E70, 244 bytes. Names are placeholders.
 * Small state machine on the u16 at self+0x7B2 (states 0, 0xB6C, 0xB6F).
 */
#include "common.h"
struct Obj_004E9E70 {
    char pad0[0x534];
    s32* flag;
    char pad538[0x7B2 - 0x538];
    u16 state;
    u16 sub;
};
extern "C" void func_004E7600(Obj_004E9E70* self);
extern "C" s8 func_004E9F70(Obj_004E9E70* self);
extern "C" s8 func_004EAEC0(Obj_004E9E70* self);
extern "C" s32 func_004E9E70(Obj_004E9E70* self) {
    s32 go = 1;
    *self->flag = 1;
    switch (self->state) {
    case 0:
        func_004E7600(self);
        self->sub = 0;
        go = 0;
        self->state = 0xB6C;
    case 0xB6C:
        if ((s8)go != 0) {
            if (func_004E9F70(self) < 2) return 1;
            self->sub = 0;
            self->state = 0xB6F;
            go = 0;
        } else {
            return 1;
        }
    case 0xB6F:
        if ((s8)go != 0) {
            if (func_004EAEC0(self) < 2) return 1;
            *self->flag = 0;
            break;
        }
        return 1;
    default:
        break;
    }
    self->state = 0;
    return 3;
}
