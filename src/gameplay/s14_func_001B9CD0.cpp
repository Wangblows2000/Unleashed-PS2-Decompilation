#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(char*, char*);
extern "C" void func_001B9CD0(char* self, char* out) {
    *(s32*)(out + 0) = *(s32*)(self + 0x70);
    *(s32*)(out + 4) = *(s32*)(self + 0x74);
    *(f32*)(out + 8) = *(f32*)(self + 0x78);
    *(f32*)(out + 0x14) = *(f32*)(self + 0x84);
    *(f32*)(out + 0x18) = *(f32*)(self + 0x88);
    *(f32*)(out + 0x1C) = *(f32*)(self + 0x8C);
    *(f32*)(out + 0x20) = *(f32*)(self + 0x90);
    *(f32*)(out + 0x24) = *(f32*)(self + 0x94);
    func_000DB420(out + 0x30, self + 0xA0);
}
