// Family template: b->0x10 = 0; b->0xC = a->head; if (a->head) a->head->0x10 = b; a->head = b. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Ln { s32 pad[3]; W19Ln* next; W19Ln* prev; };
extern "C" void func_@SELF@(W19Ln** a, W19Ln* b) {
    b->prev = 0;
    b->next = *a;
    if (*a) (*a)->prev = b;
    *a = b;
}
