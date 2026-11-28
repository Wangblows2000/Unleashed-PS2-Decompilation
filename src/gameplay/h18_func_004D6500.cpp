#include "common.h"
extern "C" void func_0039CCA0(void* p);
extern "C" void func_000DBC80(void* p);
extern "C" void func_004D6500(u8* self) {
    if (*(s32*)(self + 0x450) == 2) {
        func_0039CCA0(self + 0x1F0);
    } else {
        func_000DBC80(self + 0xB0);
    }
}
