// Family template: clear() of a red-black tree container (variant of w2_msl_tree_clear with a shorter header):
// if the root (+4) is non-null: destroy the subtree recursively through the out-of-line member @A0@(self, root),
// then size (+0) = 0, root = 0 and the header link at +8 points back at the header (+4). Layout read from the
// code (TENTATIVE); 0x001F1AA0 calls the w16_tree_erase_pair_vec2_n16 instance 0x00194480.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16_TREE_CLEAR_H8
#define DEF_W16_TREE_CLEAR_H8
struct W16CNode;
struct W16CHeader {
    W16CNode* root;
    W16CHeader* link;
};
struct W16CTree {
    u32 size;
    W16CHeader header;
};
#endif
extern "C" void func_@A0@(W16CTree* self, W16CNode* node);
extern "C" void func_@SELF@(W16CTree* self) {
    if (self->header.root) {
        func_@A0@(self, self->header.root);
        self->size = 0;
        self->header.root = 0;
        self->header.link = &self->header;
    }
}
