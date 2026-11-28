#include "common.h"
struct O_B { u8 unk0[0x1c]; };
struct O : O_B {
    virtual void v0();
    virtual f32 v1();
    u8 unk20[0x1D0 - 0x20]; s32 unk1D0; u8 pad[0x1D8 - 0x1D4]; f32 unk1D8; f32 unk1DC;
};
extern "C" void func_0099A8C0(O*, f32);
extern "C" void func_0099A620(O* s) {
    f32 r = s->v1();
    s->unk1DC = s->unk1DC + 3.0f * r;
    if (s->unk1DC >= 1.0f) {
        s->unk1DC = 1.0f;
        s->unk1D0 = 1;
    }
    func_0099A8C0(s, s->unk1D8 * s->unk1DC);
}
