#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void*, void*);
extern "C" void CPlayer2DNormalCameraNew_RequestGet2DPath(void*);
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
    CPlayer2DNormalCameraNew_RequestGet2DPath(a0);
}
