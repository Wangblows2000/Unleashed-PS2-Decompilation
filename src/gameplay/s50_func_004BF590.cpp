#include "common.h"
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9DD0(void* a, void* b, u32 c, s32 d);
extern "C" void func_001FA490(void* out, void* in);
extern "C" void func_004BF590(u8* self) {
    func_000D9530(self + 0x1DC);
    func_000D9DD0(self + 0xC0, self + 0x1BC, 0x80000000, 0);
    if (*(s32*)(self + 0x278) != 0) {
        if (self[0x267] == 0) {
            char tmp[0x40];
            func_001FA490(tmp, self + 0xC0);
            func_000D9530(self + 0x23C);
            func_000D9DD0(tmp, self + 0x21C, 0x80000000, 0);
        }
    }
}
