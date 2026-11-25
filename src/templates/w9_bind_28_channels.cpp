// Family template (TENTATIVE): ids[28] = {0..27} (local array initialised from .data); func_@A1@(this + 0x5A0, 28,
// n->unk14, 0); for each id: func_@A2@(this + 0x5A0, id, func_@A0@(func_@A0@(n, 2), id)->unk14,
// func_@A0@(func_@A0@(n, 2), id)->unk18). func_@A0@(x, i) is a child accessor. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Node {
    u8 unk0[0x14];
    u32 unk14;
    u32 unk18;
};
extern "C" {
W9Node* func_@A0@(W9Node* n, u32 i);
void func_@A1@(void* p, s32 n, u32 v, s32 a);
void func_@A2@(void* p, u32 id, u32 a, u32 b);
}
extern "C" void func_@SELF@(u8* self, W9Node* n) {
    u32 ids[28] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27};
    u32 i;
    u32 b;
    u32 id;
    func_@A1@(self + 0x5A0, 28, n->unk14, 0);
    for (i = 0; i < 28; i++) {
        id = ids[i];
        b = func_@A0@(func_@A0@(n, 2), id)->unk18;
        func_@A2@(self + 0x5A0, id, func_@A0@(func_@A0@(n, 2), id)->unk14, b);
    }
}
