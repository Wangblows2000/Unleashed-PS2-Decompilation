// Family template: *a = *b for a struct of three floats declared as f32 v[3] (struct assignment). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19V3_@SELF@ { f32 v[3]; };
extern "C" void func_@SELF@(W19V3_@SELF@* a, const W19V3_@SELF@* b) {
    *a = *b;
}
