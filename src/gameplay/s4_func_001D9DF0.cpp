#include "common.h"
struct A { char pad[0xE0C]; u8 f; char pad2[7]; f32 t; };
extern "C" void func_001D9E40(A*);
extern "C" int func_001D9DF0(A* a) {
    if (a->f) {
        if (a->t <= 0.0f) { func_001D9E40(a); return 1; }
        return 0;
    }
    return 1;
}
