// Family template (TENTATIVE): message handler returning 1: func_@A0@(this + 0xCD0, *msg->unk10) (result, a vector
// with vptr C_@A1@ at +0xC, discarded); unkD24 = msg->unk14; unkD88 = msg->unk18 (u8); unkD84 = 0;
// m = CC_@A2@(this + 0xAB0) (0x40-byte object, out-of-line constructor); func_@A4@(this, func_@A3@(m)) (vector temporary);
// func_@A6@(this, func_@A5@(m)) (16-byte temporary); func_@A7@(this, &D_@A8@) (state change). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A1@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A1@() {}
};
struct W9Tmp16 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};
struct CC_@A2@ {
    u32 unk0[16];
    CC_@A2@(void* src);
};
struct W9Msg {
    u8 unk0[0x10];
    C_@A1@* unk10;
    u32 unk14;
    u8 unk18;
};
extern "C" {
extern u8 D_@A8@[];
C_@A1@ func_@A0@(void* dst, const C_@A1@& v);
C_@A1@ func_@A3@(const CC_@A2@& m);
void func_@A4@(void* self, const C_@A1@& v);
W9Tmp16 func_@A5@(const CC_@A2@& m);
void func_@A6@(void* self, const W9Tmp16& v);
void func_@A7@(void* self, void* desc);
}
extern "C" s32 func_@SELF@(u8* self, W9Msg* msg) {
    func_@A0@(self + 0xCD0, *msg->unk10);
    *(u32*)(self + 0xD24) = msg->unk14;
    *(u32*)(self + 0xD88) = msg->unk18;
    *(u32*)(self + 0xD84) = 0;
    CC_@A2@ m(self + 0xAB0);
    func_@A4@(self, func_@A3@(m));
    func_@A6@(self, func_@A5@(m));
    func_@A7@(self, D_@A8@);
    return 1;
}
