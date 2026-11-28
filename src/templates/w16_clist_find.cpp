// Family template: find in a C singly linked list {head, tail, free_fn, cmp} of nodes {next, key, data}:
// key null -> 0; walks with *out = node, returns 1 at the first cmp(node->key, key) == 0 (storing the previous node
// through prevout when non-null), else 0. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16_CLIST
#define DEF_W16_CLIST
struct W16ClNode {
    W16ClNode* next;
    void* key;
    void* data;
};
struct W16ClList {
    W16ClNode* head;
    W16ClNode* tail;
    void (*free_fn)(void* data);
    s32 (*cmp)(void* a, void* b);
};
inline s32 w16_clist_find(W16ClList* l, W16ClNode** out, W16ClNode** prevout, void* key) {
    if (!key) return 0;
    W16ClNode* prev = 0;
    W16ClNode* n = l->head;
    *out = n;
    if (n) {
        do {
            if (l->cmp(n->key, key) == 0) {
                if (prevout) *prevout = prev;
                return 1;
            }
            prev = *out;
            n = prev->next;
            *out = n;
        } while (n);
    }
    return 0;
}
#endif
extern "C" s32 func_@SELF@(W16ClList* l, W16ClNode** out, W16ClNode** prevout, void* key) {
    return w16_clist_find(l, out, prevout, key);
}
