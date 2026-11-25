// Family template (TENTATIVE): byte A17 = on; if byte A17: func_@A0@(this, vector(0, D_@A3@->unk40->unk2C, 0)) else
// func_@A1@(this); then func_@A4@(this). Vector class: vptr C_@A2@ at +0xC. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A2@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A2@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_@A2@() {}
};
struct W9G40 {
    u8 unk0[0x2C];
    f32 unk2C;
};
struct W9G {
    u8 unk0[0x40];
    W9G40* unk40;
};
extern "C" {
extern W9G* D_@A3@;
void func_@A0@(void* self, const C_@A2@& v);
void func_@A1@(void* self);
void func_@A4@(void* self);
}
extern "C" void func_@SELF@(u8* self, u8 on) {
    self[0xA17] = on;
    if (self[0xA17]) {
        func_@A0@(self, C_@A2@(0.0f, D_@A3@->unk40->unk2C, 0.0f));
    } else {
        func_@A1@(self);
    }
    func_@A4@(self);
}
