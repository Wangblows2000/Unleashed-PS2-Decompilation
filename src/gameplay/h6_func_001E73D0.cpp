#include "common.h"
extern "C" s32 func_001856C0(void* self, s32 n);
extern "C" void func_001E73D0(u8* self, s32 v) {
    if (func_001856C0(self, 0x30) != 0) {
        *(u8*)(self + 0x11E8) = (u8)v;
    }
}
