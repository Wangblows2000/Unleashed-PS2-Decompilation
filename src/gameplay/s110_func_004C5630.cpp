#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" s32 D_007673C0[];
extern "C" void func_000D9530(void*);
extern "C" void func_000D9DD0(void*, void*, int, int);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_003D7DF0(void*, s32, void*, void*);
extern "C" void func_001F9D70(void*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_004C5630(char* self) {
    if (*(u8*)(self + 0x260)) {
        char obj[0x40];
        char tmp[0x40];
        func_000D9530(self + 0x238);
        func_000D9DD0(self + 0xC0, self + 0x218, 0x103, 0);
        func_001FA490(obj, self + 0xC0);
        func_000D9530(self + 0x1D8);
        for (u32 i = 0; i < *(u8*)(self + 0x262); i++) {
            if (*(u8*)(self + 0x263) & (1 << i)) {
                func_003D7DF0(self + 0x218, D_007673C0[i], tmp, self + 0xC0);
                func_001F9D70(obj, func_001F9D00(tmp));
                func_000D9DD0(obj, self + 0x1B8, 0x103, 0);
            }
        }
    }
}
