#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_002B21E0(void*);
extern "C" void func_002B0D00(char* a0, char* a1) {
    char* s0 = *(char**)(a1 + 0x10);
    *(u8*)(a0 + 0x60) = *(u8*)(s0 + 0);
    *(u8*)(a0 + 0x61) = *(u8*)(s0 + 1);
    *(f32*)(a0 + 0x64) = *(f32*)(s0 + 4);
    func_000DB420(a0 + 0x70, s0 + 0x10);
    *(f32*)(a0 + 0x80) = *(f32*)(s0 + 0x20);
    *(f32*)(a0 + 0x84) = *(f32*)(s0 + 0x24);
    *(f32*)(a0 + 0x88) = *(f32*)(s0 + 0x28);
    *(f32*)(a0 + 0x8C) = *(f32*)(s0 + 0x2C);
    func_002B21E0(a0);
}
