#include "common.h"
extern "C" void func_003D7F00(void* p);
extern "C" void func_000DA190(void* p);
extern "C" void func_003D7B40(void* p);
extern "C" void func_004DF790(u8* self) {
    s32 i;
    for (i = 0; i < 2; i++) {
        func_003D7F00(self + i * 0x28 + 0x250);
    }
    for (i = 0; i < 3; i++) {
        func_000DA190(self + i * 0x18 + 0x208);
        func_003D7B40(self + i * 0x20 + 0x1A8);
    }
}
