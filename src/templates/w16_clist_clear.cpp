// Family template: clear of the w16_clist list: each node frees its data through free_fn (when both non-null),
// is released by func_@A0@, then tail = head = 0. Roles TENTATIVE.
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
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(W16ClList* l) {
    W16ClNode* n = l->head;
    while (n) {
        W16ClNode* next = n->next;
        if (n->data && l->free_fn) l->free_fn(n->data);
        func_@A0@(n);
        n = next;
    }
    l->tail = 0;
    l->head = 0;
}
