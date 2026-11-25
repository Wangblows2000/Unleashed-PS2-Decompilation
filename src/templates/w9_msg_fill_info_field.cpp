// Family template (TENTATIVE): message handler filling an info block at msg->unk10: func_@A0@(info, 0);
// info->unk4 = 0; info->unk8 = (s32)this->unk@N0@; info->unkC = func_@A1@(this + @N1@); info->unk10 (u8) = 0;
// return 1. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Info {
    u32 unk0;
    u32 unk4;
    s32 unk8;
    u32 unkC;
    u8 unk10;
};
struct W9Msg {
    u8 unk0[0x10];
    W9Info* unk10;
};
extern "C" {
void func_@A0@(W9Info* info, s32 a);
u32 func_@A1@(void* p);
}
extern "C" s32 func_@SELF@(u8* self, W9Msg* msg) {
    func_@A0@(msg->unk10, 0);
    msg->unk10->unk4 = 0;
    msg->unk10->unk8 = (s32)*(f32*)(self + @N0@);
    msg->unk10->unkC = func_@A1@(self + @N1@);
    msg->unk10->unk10 = 0;
    return 1;
}
