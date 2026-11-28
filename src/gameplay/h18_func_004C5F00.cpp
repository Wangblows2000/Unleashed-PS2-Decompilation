#include "common.h"
extern "C" s32 func_001F8160(void* a);
extern "C" void func_001F8130(void* a, s32 b);
extern "C" void func_004C5F00(u8* self) {
    void* a = *(void**)(self + 0x1AC);
    if (a == 0 || func_001F8160(a) != 0) {
        func_001F8130(*(void**)(self + 0x1B0), 1);
        *(f32*)(self + 0x264) = *(f32*)(self + 0x1B4);
        self[0x261] = self[0x261] + 1;
    }
}
