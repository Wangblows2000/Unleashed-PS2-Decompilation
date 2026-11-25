// Family template: w10_param_node_apply0 followed by the words at +@N2@ and +@N3@ = &this->sub. Original description: variant of
// w10_param_node_apply: node = func_@A0@(1, @N0@); the embedded object at +@N1@ gets
// v2(func_@A1@(func_@A1@(node, 0), 0)->unk14); then func_@A2@(&this->unk4B0, &this->sub, func_@A1@(node, 1)).
// Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_PARAM_NODE_APPLY0
#define DEF_W10_PARAM_NODE_APPLY0
struct W10PnNode {
    u8 unk0[0x14];
    u32 unk14;
};
struct W10PnSub {
    virtual void v0();
    virtual void v1();
    virtual void v2(u32 a);
};
#endif
struct W10Pn0Obj_@SELF@ {
#if @N1@ > 0x4B0
    u8 unk0[0x4B0];
    u8 unk4B0[@N1@ - 0x4B0];
    W10PnSub sub;
#else
    u8 unk0[@N1@];
    W10PnSub sub;
    u8 pad[0x4B0 - @N1@ - 4];
    u8 unk4B0[4];
#endif
};
extern "C" W10PnNode* func_@A0@(s32 a, s32 b);
extern "C" W10PnNode* func_@A1@(W10PnNode* n, s32 i);
extern "C" void func_@A2@(void* a, W10PnSub* b, W10PnNode* n);
extern "C" void func_@SELF@(W10Pn0Obj_@SELF@* self) {
    W10PnNode* node = func_@A0@(1, @N0@);
    self->sub.v2(func_@A1@(func_@A1@(node, 0), 0)->unk14);
    func_@A2@(self->unk4B0, &self->sub, func_@A1@(node, 1));
    W10PnSub* p = &self->sub;
    *(W10PnSub**)((u8*)self + @N2@) = p;
    *(W10PnSub**)((u8*)self + @N3@) = p;
}
