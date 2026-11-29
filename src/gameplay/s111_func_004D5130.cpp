#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" void func_000E5580(void*, s32);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" u8 D_007C2DD0[];
extern "C" f32 D_007C2DC0[];
extern "C" void func_004D5130(char* s) {
    func_000E5580(s, 2);
    *(s32*)(s + 0x450) = 0;
    *(s32*)(s + 0x454) = 0;
    *(s32*)(s + 0x464) = 0;
    *(u8*)(s + 0x468) = 0;
    *(u8*)(s + 0x4B8) = 1;
    *(u8*)(s + 0x4B9) = 1;
    *(u8*)(s + 0x4BA) = 1;
    *(f32*)(s + 0x4BC) = 1.0f;
    *(f32*)(s + 0x4C0) = 1.0f;
    func_000DB420(s + 0x4D0, *(C_0084A2C0*)D_007C2DD0);
    func_000DB420(s + 0x4E0, *(C_0084A2C0*)D_007C2DD0);
    *(f32*)(s + 0x4F0) = D_007C2DC0[0];
    *(f32*)(s + 0x4F4) = D_007C2DC0[1];
    *(f32*)(s + 0x4F8) = D_007C2DC0[2];
    *(f32*)(s + 0x4FC) = D_007C2DC0[3];
    func_000DB420(s + 0x500, C_0084A2C0(1.0f, 1.0f, 1.0f));
}
