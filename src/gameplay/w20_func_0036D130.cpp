// When the state word in gp equals 6, sets the word at +0xA018 to 1 and passes the word at +0xA038 to func_003B07E0 on the func_001ED970 instance.
// Names unknown.
#include "common.h"
extern "C" int D_0087099C;
extern "C" void* D_00872F48;
extern "C" void* func_001ED970(void* p);
extern "C" void func_003B07E0(void* a, int b);
struct O { u8 p[0xA018]; int w18; u8 q[0xA038 - 0xA01C]; int w38; };
extern "C" void func_0036D130(O* o) {
    int s = o->w38;
    if (D_0087099C == 6) {
        o->w18 = 1;
        func_003B07E0(func_001ED970(D_00872F48), s);
    }
}
