// Family template: this->unkC = func_@A0@(this, src, D_@A1@, 0.0f); this->unk10 = (s32)(182.04443f *
// func_@A0@(this, src, D_@A2@, 3.0f)) (degrees to 16-bit angle units; the literal is 0x43360B60, one ulp below
// 65536/360). func_@A0@ looks like a named f32 parameter lookup with a default (D_ = name strings). TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" const char D_@A1@[];
extern "C" const char D_@A2@[];
struct W10PfObj {
    u8 unk0[0xC];
    f32 unkC;
    s32 unk10;
};
extern "C" f32 func_@A0@(W10PfObj* self, void* src, const char* name, f32 def);
extern "C" void func_@SELF@(W10PfObj* self, void* src) {
    self->unkC = func_@A0@(self, src, D_@A1@, 0.0f);
    self->unk10 = (s32)(182.04443359375f * func_@A0@(self, src, D_@A2@, 3.0f));
}
