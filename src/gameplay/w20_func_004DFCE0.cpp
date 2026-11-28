// Applies the float from func_001F7E30 to the members at +0x250 and +0x278, and when func_003D8530 on the first fails sets the bytes at +0x2A0 and +0x2A1.
// Names unknown.
#include "common.h"
extern "C" f32 func_001F7E30();
extern "C" void func_003D80C0(void* p, f32 v);
extern "C" int func_003D8530(void* p);
struct O { u8 p[0x250]; u8 x250[0x28]; u8 x278[0x28]; u8 b2A0; u8 b2A1; };
extern "C" void func_004DFCE0(O* o) {
    f32 f = func_001F7E30();
    func_003D80C0(o->x250, f);
    func_003D80C0(o->x278, f);
    if (!func_003D8530(o->x250)) {
        o->b2A0 = 2;
        o->b2A1 = 0;
    }
}
