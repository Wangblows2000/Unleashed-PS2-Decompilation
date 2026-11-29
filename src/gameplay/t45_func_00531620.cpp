#include "common.h"
struct S531620 { u32 flags; f32 x; f32 y; };
extern "C" int func_00518EE0(f32* out, u32 flags, f32 x, f32 y, f32 z);
extern "C" void func_00530E80(void* a, void* b, S531620* c, int d, f32 v);
extern "C" void func_00531620(void* a, void* b, S531620* c, f32 z) {
    if (c->flags & 0x10) {
        f32 v;
        if (func_00518EE0(&v, c->flags, c->x, c->y, z)) {
            func_00530E80(a, b, c, 0, v);
        }
    }
}
