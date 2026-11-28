#include "common.h"
extern "C" f32 func_0027FED0(...);
extern "C" f32 func_0067B168(...);
extern "C" void func_0027FEC0(f32);
extern "C" void func_002841E0(void*, f32, f32);
struct O { void* h; };
extern "C" void func_002184A0(O* o, f32 a, f32 b, f32 c) {
    if (o->h) {
        f32 old = func_0027FED0();
        if (c != func_0067B168()) func_0027FEC0(c);
        func_002841E0(o->h, a, b);
        func_0027FEC0(old);
    }
}
