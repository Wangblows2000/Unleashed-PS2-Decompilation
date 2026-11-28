#include "common.h"
extern "C" void func_0028FD00(void* self);
extern "C" void func_0028FE30(u8* self, s32 p) {
    if (*(s32*)(self + 4) != p) {
        func_0028FD00(self);
    }
    *(u8*)(self + 0xC0) = 1;
    *(s32*)(self + 4) = p;
}
