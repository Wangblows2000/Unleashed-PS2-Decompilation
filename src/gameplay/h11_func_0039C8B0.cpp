#include "common.h"
extern "C" void func_0039C9A0(void* self, s32 i);
extern "C" void func_0039C8B0(u8* self) {
    for (u32 i = 0; i < *(u32*)(self + 0x104); i++) {
        func_0039C9A0(self, (s32)i);
    }
    *(s32*)(self + 0x104) = 0;
}
