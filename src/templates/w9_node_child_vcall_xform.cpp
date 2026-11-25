// Family template (TENTATIVE): as w9_node_child_xform but with the node passed in: the member object at this+@N0@
// gets virtual slot 2 (vtable +0x10) called with func_@A0@(func_@A0@(n, 0), 0)->unk14; then
// func_@A1@(this + @N1@, this + @N0@, func_@A0@(n, 1)). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Node {
    u8 unk0[0x14];
    u32 unk14;
};
struct W9VSlot2 {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2(u32 v);
};
extern "C" {
W9Node* func_@A0@(W9Node* n, s32 i);
void func_@A1@(void* dst, void* src, W9Node* n);
}
extern "C" void func_@SELF@(u8* self, W9Node* n) {
    ((W9VSlot2*)(self + @N0@))->unk_v2(func_@A0@(func_@A0@(n, 0), 0)->unk14);
    func_@A1@(self + @N1@, self + @N0@, func_@A0@(n, 1));
}
