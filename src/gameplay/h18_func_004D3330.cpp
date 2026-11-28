#include "common.h"
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9DD0(void* a, void* b, s32 c, s32 d);
extern "C" void func_004D3330(u8* self) {
    if (*(s32*)(self + 0x208) < 4) {
        func_000D9530(self + 0x1D8);
        func_000D9DD0(self + 0xC0, self + 0x1B8, 0x80000000, 0);
    }
}
