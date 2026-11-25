// Family template: clear() of a red-black tree container (std::map/std::set style, MSL __tree): if the root is
// non-null: destroy the subtree recursively (out-of-line member @A0@: node {left, right, parent, value at +0xC},
// see 0x000FC2A0), then (inside the same branch) size = 0, root = 0 and the header link at +0xC points back at the header (+4).
// Interpretation TENTATIVE (layout read from the code); the container's real member names are unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W2_MSL_TREE_CLEAR
#define DEF_W2_MSL_TREE_CLEAR
struct UnkTreeNode;
struct UnkTreeHeader {
    UnkTreeNode* unk0;
    UnkTreeNode* unk4;
    UnkTreeHeader* unk8;
};
struct UnkTree {
    u32 unk0;
    UnkTreeHeader unk4;
};
#endif
extern "C" void func_@A0@(UnkTree* self, UnkTreeNode* node);
extern "C" void func_@SELF@(UnkTree* self) {
    if (self->unk4.unk0) {
        func_@A0@(self, self->unk4.unk0);
        self->unk0 = 0;
        self->unk4.unk0 = 0;
        self->unk4.unk8 = &self->unk4;
    }
}
