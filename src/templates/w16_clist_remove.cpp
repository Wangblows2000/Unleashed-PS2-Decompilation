// Family template: remove(key) of the w16_clist list: inline bool copy of w16_clist_find then func_@A0@(l, node, prev)
// (w16_clist_remove_node) when found. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16_CLIST_B
#define DEF_W16_CLIST_B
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
inline bool w16_clist_find_b(W16ClList* l, W16ClNode** out, W16ClNode** prevout, void* key) {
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
extern "C" void func_@A0@(W16ClList* l, W16ClNode* n, W16ClNode* prev);
extern "C" void func_@SELF@(W16ClList* l, void* key) {
    W16ClNode* n;
    W16ClNode* prev;
    if (w16_clist_find_b(l, &n, &prev, key)) func_@A0@(l, n, prev);
}
