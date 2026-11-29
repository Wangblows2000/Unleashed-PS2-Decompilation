#include "common.h"
struct O9370D0 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x660 - 0x4D0];
    s32 unk660;
    s32 unk664;
    s32 unk668;
    s32 unk66C;
    u8 pad670[0x6D4 - 0x670];
    u32 unk6D4;
    f32 unk6D8;
};
extern "C" f32 D_00946A80[];
extern "C" const f32 D_00946AA0[];
extern "C" void func_00937E40(O9370D0* self);
extern "C" void func_00937380(O9370D0* self);
extern "C" void func_00279180(O9370D0* self);
extern "C" void func_00937620(O9370D0* self);
extern "C" void func_00937730(O9370D0* self);
extern "C" void func_002784C0(O9370D0* self);
extern "C" void func_0023B040(O9370D0* self, s32 a, void* p);
extern "C" void func_009370D0(O9370D0* self) {
    if (self->unk664 == 0) {
        func_00937E40(self);
        func_00937380(self);
        func_00279180(self);
        func_00937620(self);
        func_00937730(self);
        func_002784C0(self);
        if (self->unk66C >= 0) {
            func_0023B040(self, self->unk66C, self->unk4D0);
            return;
        }
        if ((f32)self->unk6D4 >= D_00946A80[0]) {
            if (self->unk668) {
                self->unk6D8 = 0.3f;
                self->unk660 = (s32)D_00946AA0[0];
            }
            self->unk668 = 0;
        }
    }
}
