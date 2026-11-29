#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern "C" void func_001B7DD0(u8* s, u8* o) {
    *(f32*)(s + 0x70) = *(f32*)(o + 0x0);
    *(s32*)(s + 0x7C) = *(s32*)(o + 0xC);
    *(s32*)(s + 0x80) = *(s32*)(o + 0x10);
    func_000DB420(s + 0x90, o + 0x20);
    *(f32*)(s + 0xA0) = *(f32*)(o + 0x30);
    func_000DB420(s + 0xB0, o + 0x40);
    *(f32*)(s + 0xC0) = *(f32*)(o + 0x50);
    *(u8*)(s + 0xC4) = *(u8*)(o + 0x54);
    *(u8*)(s + 0xC5) = *(u8*)(o + 0x55);
    *(s32*)(s + 0xD0) = *(s32*)(o + 0x60);
    *(s32*)(s + 0xC8) = *(s32*)(o + 0x58);
    *(u8*)(s + 0xC7) = *(u8*)(o + 0x57);
    *(f32*)(s + 0xCC) = *(f32*)(o + 0x5C);
    *(u8*)(s + 0xC6) = *(u8*)(o + 0x56);
}
