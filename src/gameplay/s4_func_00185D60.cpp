#include "common.h"
struct A { char pad[0x37C]; void* o; char pad2[0x270]; f32 v; };
extern "C" void func_00178790(void*, int, int);
extern "C" void func_0016E210(A*, int);
extern "C" void func_00185D60(A* a, f32 v) {
    if (v != 0.0f) {
        func_00178790(a->o, 9, 1);
        func_0016E210(a, 0);
        a->v = v;
    }
}
