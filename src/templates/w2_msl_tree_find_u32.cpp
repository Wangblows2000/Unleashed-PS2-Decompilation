// Family template: find(const K& k) of a red-black tree map/set with a one-word unsigned key at node + 0xC
// (node {left, right, parent, key...}; header node at tree + 4, root = header's first link), returning the
// iterator through the hidden pointer: lower-bound walk (`if (!(n->key < k)) { result = n; n = n->left; } else
// n = n->right;`) then `result == header || k < result->key` -> end(). MSL __tree layout read from the code
// (TENTATIVE); see w2_msl_tree_clear for the same container family.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W2_MSL_TREE_FIND_U32
#define DEF_W2_MSL_TREE_FIND_U32
typedef u32 UnkTreeKey;
struct UnkFindNode {
    UnkFindNode* left;
    UnkFindNode* right;
    UnkFindNode* parent;
    UnkTreeKey key;
};
struct UnkFindTree {
    u32 unk0;
    UnkFindNode header;
};
struct UnkFindIter {
    UnkFindNode* node;
    UnkFindIter(UnkFindNode* n) : node(n) {}
};
#endif
extern "C" UnkFindIter func_@SELF@(UnkFindTree* self, const UnkTreeKey& k) {
    UnkFindNode* n = self->header.left;
    UnkFindNode* result = &self->header;
    while (n != 0) {
        if (!(n->key < k)) {
            result = n;
            n = n->left;
        } else {
            n = n->right;
        }
    }
    if (result == &self->header || k < result->key) return UnkFindIter(&self->header);
    return UnkFindIter(result);
}
