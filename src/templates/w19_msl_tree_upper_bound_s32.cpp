// Family template: MSL red-black tree upper_bound on a signed 32-bit key (layout as in w19_msl_tree_lower_bound_s32);
// writes the found node (or the header) to *out. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Node_@SELF@ { W19Node_@SELF@* left; W19Node_@SELF@* right; s32 unk8; s32 key; };
struct W19Tree_@SELF@ { s32 unk0; W19Node_@SELF@ header; };
extern "C" void func_@SELF@(W19Node_@SELF@** out, W19Tree_@SELF@* t, s32* kp) {
    W19Node_@SELF@* x = t->header.left;
    W19Node_@SELF@* y = &t->header;
    while (x) {
        if (*kp < x->key) { y = x; x = x->left; }
        else x = x->right;
    }
    *out = y;
}
