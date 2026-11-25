// Family template (TENTATIVE): n = func_@A1@(func_@A0@()); func_@A3@(this + @N0@, func_@A2@(func_@A2@(n, 0), 0)->unk14,
// 0); func_@A4@(this + @N1@, this + @N0@, func_@A2@(n, 1)). func_@A2@(x, i) looks like a child/element accessor.
// Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Node {
    u8 unk0[0x14];
    u32 unk14;
};
extern "C" {
void* func_@A0@();
W9Node* func_@A1@(void* a);
W9Node* func_@A2@(W9Node* n, s32 i);
void func_@A3@(void* dst, u32 v, s32 a);
void func_@A4@(void* dst, void* src, W9Node* n);
}
extern "C" void func_@SELF@(u8* self) {
    W9Node* n = func_@A1@(func_@A0@());
    func_@A3@(self + @N0@, func_@A2@(func_@A2@(n, 0), 0)->unk14, 0);
    func_@A4@(self + @N1@, self + @N0@, func_@A2@(n, 1));
}
