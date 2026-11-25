// Family template (TENTATIVE): as w9_msg_fill_info_field, but info->unk8 = (s32)func_@A2@()->unk30 (f32 of a global
// parameter block). Names UNKNOWN.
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
struct W9Params30 {
    u8 unk0[0x30];
    f32 unk30;
};
extern "C" {
void func_@A0@(W9Info* info, s32 a);
u32 func_@A1@(void* p);
W9Params30* func_@A2@();
}
extern "C" s32 func_@SELF@(u8* self, W9Msg* msg) {
    func_@A0@(msg->unk10, 0);
    msg->unk10->unk4 = 0;
    msg->unk10->unk8 = (s32)func_@A2@()->unk30;
    msg->unk10->unkC = func_@A1@(self + @N1@);
    msg->unk10->unk10 = 0;
    return 1;
}
