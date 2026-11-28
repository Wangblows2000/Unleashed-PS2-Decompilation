#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* a);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_001F93A0(const C_0084A2C0& a);
extern "C" void func_00397410(char* t) {
    C_0084A2C0 c = func_000ED2F0(func_001F9D00(t + 0x1F0), func_001F9D00(t + 0xC0));
    if (!(func_001F93A0(c) < *(f32*)(t + 0x1A4))) *(u8*)(t + 0x271) += 1;
}
