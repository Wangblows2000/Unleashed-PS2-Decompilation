// Family template (TENTATIVE): variant of w9_msg_fill_info_global: func_@A0@(info, 0); info->unk4 = 1;
// info->unk8 = (s32)func_@A2@()->unk20; info->unkC = func_@A1@(this + @N1@); return 1 (unk10 untouched).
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
struct W9Params20 {
    u8 unk0[0x20];
    f32 unk20;
};
extern "C" {
void func_@A0@(W9Info* info, s32 a);
u32 func_@A1@(void* p);
W9Params20* func_@A2@();
}
extern "C" s32 func_@SELF@(u8* self, W9Msg* msg) {
    func_@A0@(msg->unk10, 0);
    msg->unk10->unk4 = 1;
    msg->unk10->unk8 = (s32)func_@A2@()->unk20;
    msg->unk10->unkC = func_@A1@(self + @N1@);
    return 1;
}
