#include "common.h"
extern s32 D_00872CA0;
extern "C" void* func_000D64E0(u32 i);
extern "C" void func_000D52A0(void* p);
extern "C" void func_000D6180() {
    for (u32 i = 0; i < 12; i++) {
        func_000D52A0(func_000D64E0(i));
    }
    D_00872CA0 = 0;
}
