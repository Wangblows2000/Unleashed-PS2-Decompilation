// Passes func_00420330 the table entry selected by a 16-bit index when func_00420280 accepts it, otherwise zero.
// Names unknown.
#include "common.h"
extern "C" int func_00420280(void* o, int a, int b);
extern "C" void func_00420330(void* o, int v);
struct O { u8 p[0x180]; int t[1]; };
extern "C" void func_00420080(O* o, int a) {
    func_00420330(o, func_00420280(o, 2, (u16)a) ? o->t[(u16)a] : 0);
}
