#include "common.h"
struct O_009128A0 {
    u8 pad0[0x594];
    void* p594;
    u8 pad598[0xAAC - 0x598];
    f32 fAAC;
    u8 padAB0[0xB84 - 0xAB0];
    f32 fB84;
    u8 padB88[0xB94 - 0xB88];
    s32 iB94;
    u8 padB98[0xBA8 - 0xB98];
    f32 fBA8;
    u8 padBAC[0xBB8 - 0xBAC];
    f32 fBB8;
};
extern "C" f32 D_00943E70[];
extern "C" void func_0039C9E0(void* p, s32 a, s32 b, s32 c);
extern "C" void func_009128A0(O_009128A0* self, u8 idx, s32 v, s32 b, s32 c) {
    if (self->p594) {
        func_0039C9E0(self->p594, idx, b, c);
    }
    self->iB94 = v;
    self->fB84 = D_00943E70[idx];
    self->fBB8 = 15.0f;
    self->fBA8 = 0.02f;
    self->fAAC = 1.0f;
}
