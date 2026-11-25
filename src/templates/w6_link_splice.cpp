// Family template: two-pointer node link step: (*self)->next = node->next; node->next->prev = *self.
// Layout {prev at +0, next at +4} inferred from the offsets only; names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct W6Link_@SELF@ {
    W6Link_@SELF@* prev;
    W6Link_@SELF@* next;
};
extern "C" void func_@SELF@(W6Link_@SELF@** self, W6Link_@SELF@* node) {
    (*self)->next = node->next;
    node->next->prev = *self;
}
