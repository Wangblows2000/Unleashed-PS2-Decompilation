// Family template: doubly linked insert of b before a. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Link { W19Link* a; W19Link* b; };
extern "C" void func_@SELF@(W19Link* a, W19Link* b) {
    b->a = a;
    b->b = a->b;
    a->b->a = b;
    a->b = b;
}
