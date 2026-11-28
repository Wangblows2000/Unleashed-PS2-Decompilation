#include "common.h"
extern "C" void func_0028D040(u8* p);
extern "C" void func_0028CFF0(u8* self) {
    for (s32 i = 0; i < *(s32*)(self + 0x24); i++) {
        func_0028D040(*(u8**)(self + 0x28) + i * 16);
    }
}
