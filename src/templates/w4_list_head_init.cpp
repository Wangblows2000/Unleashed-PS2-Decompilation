// Family template: constructor-like init of a list head at this: count (this+0) = 0, and both links of
// the sentinel node at this+4 point to the sentinel; returns this. Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W4ListNode {
    W4ListNode* next;
    W4ListNode* prev;
};
struct W4ListHead {
    s32 count;
    W4ListNode node;
};
extern "C" W4ListHead* func_@SELF@(W4ListHead* self) {
    self->count = 0;
    self->node.prev = &self->node;
    self->node.next = &self->node;
    return self;
}
