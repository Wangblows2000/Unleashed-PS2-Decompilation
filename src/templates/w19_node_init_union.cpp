// Family template: node initialiser: a = 0, b = 0, byte c = *flag, then a pointer to b stored over the same slot
// (union at +8, MSL tree-node-like); returns this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Node_@SELF@ {
    u32 a;
    u32 b;
    union {
        u8 c;
        u32* p;
    } u;
};
extern "C" W19Node_@SELF@* func_@SELF@(W19Node_@SELF@* s, u8* c) {
    s->a = 0;
    u32* r = &s->b;
    s->b = 0;
    s->u.c = *c;
    s->u.p = r;
    return s;
}
