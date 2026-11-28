// Family template: func_@A0@(p->unk10, 1); then p->unk10 fields: +4 = 1, +8 = @N0@, +0xC = 0, byte +0x10 = 0;
// returns 1 (state/command init on a record owned by the second argument). Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct S_@SELF@ { s32 unk0; s32 unk4; s32 unk8; s32 unkC; u8 unk10; };
struct P_@SELF@ { u8 unk0[0x10]; S_@SELF@* unk10; };
extern "C" void func_@A0@(S_@SELF@*, s32);
extern "C" s32 func_@SELF@(void* a, P_@SELF@* p) {
    func_@A0@(p->unk10, 1);
    p->unk10->unk4 = 1;
    p->unk10->unk8 = @N0@;
    p->unk10->unkC = 0;
    p->unk10->unk10 = 0;
    return 1;
}
