#include "common.h"
extern "C" char* func_00420340();
extern "C" s32 func_0010CF00(u16 v);
extern "C" void func_0010D8D0(void* p, u16 v);
extern "C" char D_0087F7B0[];
extern "C" void func_0036B3B0() {
    s32 a = *(s32*)(func_00420340() + 0x545C);
    s32 b = *(s32*)(func_00420340() + 0x5460);
    u16 r = (u16)func_0010CF00(*(u16*)(func_00420340() + a * 600 + b * 20 + 0x41A4));
    if (r == 0x6D) r = 0x6C;
    func_0010D8D0(D_0087F7B0, r);
}
