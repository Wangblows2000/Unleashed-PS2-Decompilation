// Family template (TENTATIVE): this->unkC/+0x10/+0x14/+0x18 = func_@A0@(this, arg, &D_@A1@..@A4@, +-1.0f): four
// evaluations against consecutive tables, scale 1, 1, -1, -1. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Curves {
    u8 unk0[0xC];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
};
extern "C" {
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern u8 D_@A4@[];
f32 func_@A0@(void* self, void* arg, void* tbl, f32 s);
}
extern "C" void func_@SELF@(W9Curves* self, void* arg) {
    self->unkC = func_@A0@(self, arg, D_@A1@, 1.0f);
    self->unk10 = func_@A0@(self, arg, D_@A2@, 1.0f);
    self->unk14 = func_@A0@(self, arg, D_@A3@, -1.0f);
    self->unk18 = func_@A0@(self, arg, D_@A4@, -1.0f);
}
