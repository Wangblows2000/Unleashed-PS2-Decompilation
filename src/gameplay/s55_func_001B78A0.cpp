#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern "C" void func_001B78A0(u8* s, s32 a1, void* a2, void* a3, f32 f, f32 g, u8 b, s32 c) {
    *(s32*)(s + 0xC8) = a1;
    func_000DB420(s + 0x90, a2);
    *(f32*)(s + 0xA0) = f;
    func_000DB420(s + 0xB0, a3);
    *(f32*)(s + 0xC0) = g;
    s[0xC4] = b;
    *(s32*)(s + 0xD0) = c;
}
