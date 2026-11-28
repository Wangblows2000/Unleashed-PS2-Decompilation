#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(char*, char*);
extern "C" void func_001B9D40(char* self, char* in) {
    *(s32*)(self + 0x70) = *(s32*)(in + 0);
    *(s32*)(self + 0x74) = *(s32*)(in + 4);
    *(f32*)(self + 0x78) = *(f32*)(in + 8);
    *(f32*)(self + 0x84) = *(f32*)(in + 0x14);
    *(f32*)(self + 0x88) = *(f32*)(in + 0x18);
    *(f32*)(self + 0x8C) = *(f32*)(in + 0x1C);
    *(f32*)(self + 0x90) = *(f32*)(in + 0x20);
    *(f32*)(self + 0x94) = *(f32*)(in + 0x24);
    func_000DB420(self + 0xA0, in + 0x30);
}
