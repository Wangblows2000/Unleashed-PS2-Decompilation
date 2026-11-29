#include "common.h"
struct O { char pad[0xDFC]; f32 v; };
extern "C" f32 func_001D9470(O* o);
static inline f32 mn(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 mx(f32 a, f32 b) { return a > b ? a : b; }
extern "C" void func_001D93F0(O* o, f32 d) {
    f32 m = func_001D9470(o);
    o->v = mx(0.0f, mn(m, o->v + d));
}
