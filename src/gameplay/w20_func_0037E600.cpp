// branch on flag, set state words
// Names unknown.
#include "common.h"
struct O { u8 p0[0xA10]; int a10; u8 p1[0xDC]; int af0; u8 p2[0x1C]; int b10; };
extern "C" int func_002F8A20(O* o, int a, int b, f32 f);
extern "C" void func_002F8AA0(O* o, int a);
extern "C" int func_0037E600(O* o, int a) {
    if (a) {
        int r = func_002F8A20(o, 1, 0, 1.0f);
        if (r < 4) { o->a10 = 1; o->af0 = 0; } else o->a10 = 0;
        o->b10 = r;
    } else {
        func_002F8AA0(o, 0);
        o->a10 = 0;
        o->b10 = 4;
    }
    return 1;
}
