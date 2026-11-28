// Family template: four f32 args stored to a[0..3]. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(f32* self, f32 a, f32 b, f32 c, f32 d) {
    self[0] = a;
    self[1] = b;
    self[2] = c;
    self[3] = d;
}
