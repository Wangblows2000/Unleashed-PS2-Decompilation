// call, flag branch call and store
// Names unknown.
#include "common.h"
struct O { u8 p[0xB34]; int w; };
extern "C" void func_001F8120(O* o);
extern "C" void func_0023B0D0(O* o, int a);
extern "C" void func_004A65E0(O* o, int f) {
    func_001F8120(o);
    if (f) { func_0023B0D0(o, 1); o->w = 1; }
    else { func_0023B0D0(o, 0); o->w = 0; }
}
