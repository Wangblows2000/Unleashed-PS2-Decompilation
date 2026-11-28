// zero two arrays, set word to 1
// Names unknown.
#include "common.h"
struct O { u32 w0; u32 a[4]; u32 b[4]; };
extern "C" void func_00405B20(O* o) {
    o->w0 = 0;
    for (int i = 0; i < 4; i++) { o->a[i] = 0; o->b[i] = 0; }
    o->b[0] = 1;
}
