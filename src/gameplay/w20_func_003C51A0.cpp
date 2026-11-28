// When func_001F8160 accepts the word at +0x1A8, sets the bytes at +0x294 and +0x295; then drives the member at +0x25C through four calls.
// Names unknown.
#include "common.h"
extern "C" int func_001F8160(void* p);
extern "C" f32 func_003D8810(void* p);
extern "C" void func_003D87F0(void* p, f32 v);
extern "C" void func_003D8790(void* p, int a);
extern "C" void func_003D8750(void* p);
struct O { u8 p[0x1A8]; void* w1A8; u8 q[0x25C - 0x1AC]; u8 x25C[0x38]; u8 b294; u8 b295; };
extern "C" void func_003C51A0(O* o) {
    if (func_001F8160(o->w1A8)) {
        o->b294 = 2;
        o->b295 = 0;
    }
    func_003D87F0(o->x25C, func_003D8810(o->x25C));
    func_003D8790(o->x25C, 1);
    func_003D8750(o->x25C);
}
