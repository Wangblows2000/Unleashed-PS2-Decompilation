// Family template: unlink-and-free of a w16_clist node n with predecessor prev: data freed through free_fn, tail
// fixed, prev->next or head relinked, node released by func_@A0@. Roles TENTATIVE.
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
extern "C" void func_@SELF@(W16ClList* l, W16ClNode* n, W16ClNode* prev) {
    if (n->data && l->free_fn) l->free_fn(n->data);
    if (n == l->tail) l->tail = prev;
    if (!prev) l->head = n->next;
    else prev->next = n->next;
    func_@A0@(n);
}
