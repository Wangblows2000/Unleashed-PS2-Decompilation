#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" s32 func_001788D0(s32 a, s32 b);
extern "C" void func_00178820(s32 a, s32 b);
extern "C" s32 func_00167650(s32 a);
extern "C" void func_0016EB80(void* a, s32 b, s32 c);
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern u8 D_007C2DD0[];
extern "C" void func_0018FF60(u8* s) {
    if (func_001788D0(*(s32*)(s + 0x37C), 0x1E)) {
        if (func_001788D0(*(s32*)(s + 0x37C), 0x1E)) {
            if (s[0x380]) func_0016EB80(s, func_00167650(*(s32*)(s + 0x4A4)), 1);
            else func_0016EB80(s, func_00167650(*(s32*)(s + 0x49C)), 1);
            func_00178820(*(s32*)(s + 0x37C), 0x1E);
            func_000DB420(s + 0x610, D_007C2DD0);
            func_000DB420(s + 0x620, D_007C2DD0);
        }
    }
}
