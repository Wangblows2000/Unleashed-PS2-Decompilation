// Same as func_0036D130 but returns 0.
// Names unknown.
#include "common.h"
extern "C" int D_0087099C;
extern "C" void* D_00872F48;
extern "C" void* func_001ED970(void* p);
extern "C" int func_003B07E0(void* a, int b);
struct O { u8 p[0xA018]; int w18; u8 q[0xA038 - 0xA01C]; int w38; };
extern "C" int func_0036EF90(O* o) {
    int s = o->w38;
    if (D_0087099C == 6) {
        o->w18 = 1;
        func_003B07E0(func_001ED970(D_00872F48), s);
    }
    return 0;
}
