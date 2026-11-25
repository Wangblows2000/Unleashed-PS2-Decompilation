// Family template: node = func_@A0@(1, @N0@) (parameter lookup); the embedded object at +0x5A0 gets
// v2(func_@A1@(func_@A1@(node, 0), 1)->unk14); then func_@A2@(&this->unk4B0, &this->unk5A0, func_@A1@(node, 1)).
// Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_PARAM_NODE_APPLY
#define DEF_W10_PARAM_NODE_APPLY
struct W10PnNode {
    u8 unk0[0x14];
    u32 unk14;
};
struct W10PnSub {
    virtual void v0();
    virtual void v1();
    virtual void v2(u32 a);
};
struct W10PnObj {
    u8 unk0[0x4B0];
    u8 unk4B0[0xF0];
    W10PnSub unk5A0;
};
#endif
extern "C" W10PnNode* func_@A0@(s32 a, s32 b);
extern "C" W10PnNode* func_@A1@(W10PnNode* n, s32 i);
extern "C" void func_@A2@(void* a, W10PnSub* b, W10PnNode* n);
extern "C" void func_@SELF@(W10PnObj* self) {
    W10PnNode* node = func_@A0@(1, @N0@);
    self->unk5A0.v2(func_@A1@(func_@A1@(node, 0), 1)->unk14);
    func_@A2@(self->unk4B0, &self->unk5A0, func_@A1@(node, 1));
}
