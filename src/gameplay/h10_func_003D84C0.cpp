#include "common.h"
extern "C" s32 func_003D7D90(u8* p);
extern "C" void func_0067EB10(u8* a0, s32 a1, s32 a2);
extern "C" void func_003D84C0(u8* self, f32 f) {
    *(f32*)(self + 0x20) = f;
    *(s32*)(self + 0x24) = 0;
    u8* p = *(u8**)(self + 4);
    s32 s0 = *(s32*)(p + 0x18);
    s32 v0 = func_003D7D90(p);
    s32 v3 = v0 * 3;
    func_0067EB10(*(u8**)(self + 0xC), s0, v3 << 4);
    *(u16*)(self + 0x1A) = *(u16*)(self + 0x1A) | 9;
}
