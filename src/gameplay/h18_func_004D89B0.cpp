#include "common.h"
extern "C" void func_001F8120(void* self, s32 b);
extern "C" void func_0023B0D0(void* self, s32 b);
extern "C" void func_004D89B0(u8* self, s32 b) {
    func_001F8120(self, b);
    if (b != 0) {
        func_0023B0D0(self, 1);
        *(s32*)(self + 0x6DC) = 1;
    } else {
        func_0023B0D0(self, 0);
        *(s32*)(self + 0x6DC) = 0;
    }
}
