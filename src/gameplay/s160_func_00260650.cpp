#include "common.h"
extern "C" void func_00260650(f32* r, f32* a, f32* b) {
    f32 x = a[1]*b[2] - a[2]*b[1];
    f32 y = a[2]*b[0] - a[0]*b[2];
    f32 z = a[0]*b[1] - a[1]*b[0];
    r[0] = x; r[1] = y; r[2] = z; r[3] = 0;
}
