// Updates the member at +0x26C with func_001F7E30, calls func_001099B0 with 2 when its value is not below func_003C6100, and clears the bytes at +0x294 and +0x295 when func_003D8780 on the member fails.
// Names unknown.
#include "common.h"
extern "C" f32 func_001F7E30();
extern "C" void func_003D8670(void* p, f32 v);
extern "C" f32 func_003D8800(void* p);
extern "C" f32 func_003C6100(void* o);
extern "C" void func_001099B0(void* o, int a, int b);
extern "C" int func_003D8780(void* p);
struct O { u8 p[0x26C]; u8 x26C[0x28]; u8 b294; u8 b295; };
extern "C" void func_003C59B0(O* o) {
    func_003D8670(o->x26C, func_001F7E30());
    f32 a = func_003D8800(o->x26C);
    if (!(a < func_003C6100(o))) func_001099B0(o, 2, 0);
    if (!func_003D8780(o->x26C)) {
        o->b294 = 0;
        o->b295 = 0;
    }
}
