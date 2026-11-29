#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern "C" void func_001B7D00(u8* s, u8* o) {
    *(f32*)(o + 0x0) = *(f32*)(s + 0x70);
    *(s32*)(o + 0xC) = *(s32*)(s + 0x7C);
    *(s32*)(o + 0x10) = *(s32*)(s + 0x80);
    func_000DB420(o + 0x20, s + 0x90);
    *(f32*)(o + 0x30) = *(f32*)(s + 0xA0);
    func_000DB420(o + 0x40, s + 0xB0);
    *(f32*)(o + 0x50) = *(f32*)(s + 0xC0);
    *(u8*)(o + 0x54) = *(u8*)(s + 0xC4);
    *(u8*)(o + 0x55) = *(u8*)(s + 0xC5);
    *(s32*)(o + 0x60) = *(s32*)(s + 0xD0);
    *(s32*)(o + 0x58) = *(s32*)(s + 0xC8);
    *(u8*)(o + 0x57) = *(u8*)(s + 0xC7);
    *(f32*)(o + 0x5C) = *(f32*)(s + 0xCC);
    *(u8*)(o + 0x56) = *(u8*)(s + 0xC6);
}
