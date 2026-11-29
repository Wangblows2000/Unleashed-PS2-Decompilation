#include "common.h"
struct Pair8F9B00 {
    u32 first;
    void* second;
    Pair8F9B00(const u32& k, void* const& v) : first(k), second(v) {}
};
struct Node8F9B00 {
    Node8F9B00* left;
    Node8F9B00* right;
    u32 pc;
    Pair8F9B00 value;
};
struct Tree8F9B00 {
    u32 size;
    Node8F9B00* root;
};
extern "C" Node8F9B00* func_008F4250(Tree8F9B00* t, Node8F9B00* parent, bool comp, bool leftmost, const Pair8F9B00& v);
extern "C" Pair8F9B00* func_008F9B00(Tree8F9B00* t, const u32& k) {
    Node8F9B00* y = 0;
    Node8F9B00* parent = (Node8F9B00*)&t->root;
    Node8F9B00* x = t->root;
    bool left = true;
    bool leftmost = true;
    while (x) {
        parent = x;
        if (k < x->value.first) {
            left = true;
            x = x->left;
        } else {
            y = x;
            left = false;
            x = x->right;
            leftmost = false;
        }
    }
    if (y == 0 || y->value.first < k)
        return &func_008F4250(t, parent, left, leftmost, Pair8F9B00(k, 0))->value;
    return &y->value;
}
