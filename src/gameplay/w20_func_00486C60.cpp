// Counts the float at +0x1E0 down by dt while positive; otherwise tests the member at +0xC0 with func_001F81F0 (0.5) and calls func_00486CE0 when it fires.
// Names unknown.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F9D00(void* t, void* o);
extern "C" int func_001F81F0(void* t, f32 f);
extern "C" void func_00486CE0(void* o);
struct O { u8 p[0xC0]; u8 xC0[0x120]; f32 f1E0; };
extern "C" void func_00486C60(O* o, f32 dt) {
    if (o->f1E0 > 0.0f) {
        o->f1E0 = o->f1E0 - dt;
    } else {
        u32 t[4];
        func_001F9D00(t, o->xC0);
        int r = func_001F81F0(t, 0.5f);
        t[3] = (u32)D_0084A2C0;
        if (r) func_00486CE0(o);
    }
}
