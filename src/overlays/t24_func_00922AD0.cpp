#include "common.h"
struct O922AD0 {
    u8 pad0[0x994];
    s32 unk994;
    u8 pad998[0xA80 - 0x998];
    void* unkA80;
    u8 padA84[0xC88 - 0xA84];
    s32 unkC88;
    s32 unkC8C;
    u8 padC90[0x1730 - 0xC90];
    u8 unk1730[0x10];
};
extern "C" f32 func_00238420(void* p);
extern "C" f32 func_00238390(void* p);
extern "C" s32 func_00920030(O922AD0* self, s32 a, s32 b);
extern "C" s32 func_00920120(O922AD0* self, s32 a);
extern "C" s32 func_009270E0(void* q);
extern "C" s32 func_00927080(void* q);
extern "C" s32 func_00927040(void* q);
extern "C" void func_009270A0(void* q);
extern "C" s32 func_0091F6D0(O922AD0* self, s32 a);
extern "C" void func_00922C80(O922AD0* self);
inline s32 Try922AD0(O922AD0* self) {
    if (func_00927080(self->unk1730)) {
        if (func_0091F6D0(self, func_00927040(self->unk1730))) return 1;
        func_009270A0(self->unk1730);
    }
    return 0;
}
extern "C" void func_00922AD0(O922AD0* self) {
    if (!self->unkC8C) {
        bool done = false;
        s32 t = (s32)func_00238420(self->unkA80);
        if (func_00920030(self, 6, t) >= 0) {
            done = true;
        } else if (1.0f + (f32)t >= func_00238390(self->unkA80)) {
            if (self->unk994 == 5) {
                if (!func_009270E0(self->unk1730)) return;
            }
            if (!Try922AD0(self)) done = true;
        } else {
            if (self->unkC88 && !func_00920120(self, t)) {
                if (!Try922AD0(self)) done = true;
            }
        }
        if (done) {
            self->unkC8C = 1;
            if (self->unkC88 || self->unk994 != 9) func_00922C80(self);
        }
    }
}
