// Family template: copy the three-float rows of a 4x4 float matrix (offsets 0,4,8,16,20,24,32,36,40,48,52,56). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(f32* o, f32* a) {
    o[0] = a[0]; o[1] = a[1]; o[2] = a[2];
    o[4] = a[4]; o[5] = a[5]; o[6] = a[6];
    o[8] = a[8]; o[9] = a[9]; o[10] = a[10];
    o[12] = a[12]; o[13] = a[13]; o[14] = a[14];
}
