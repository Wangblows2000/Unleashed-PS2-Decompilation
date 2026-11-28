#include "common.h"
extern "C" void func_00322290(void*, s32, void*);
extern "C" void func_003227C0(void*, f32, void*);
extern "C" void func_00413DB0(void*, f32);
extern "C" void func_00413B60(u8* a0) {
    *(f32*)(a0 + 0x288) = *(f32*)(a0 + 0x1A8);
    func_00322290(a0 + 0x1F0, *(s32*)(a0 + 0x1A4), a0 + 0xC0);
    func_003227C0(a0 + 0x1F0, *(f32*)(a0 + 0x288), a0 + 0x240);
    func_00413DB0(a0, *(f32*)(a0 + 0x288));
}
