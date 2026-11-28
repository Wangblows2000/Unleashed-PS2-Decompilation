#include "common.h"
extern "C" void* func_001F7960(u8* self, s32 i);
extern "C" void func_001F6EF0(void* p);
extern "C" void func_001F7900(u8* self) {
    s32 i = 0;
    while (i < *(s32*)(self + 0x5A0)) {
        void* x = func_001F7960(self, i);
        func_001F6EF0(x);
        i++;
    }
    *(s32*)(self + 0x5A0) = 0;
}
