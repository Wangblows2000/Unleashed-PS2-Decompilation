#include "common.h"
extern "C" s32 func_004E3800(void* self, s32 a);
extern "C" s32 func_004E37D0(void* self, s32 a);
extern "C" void func_004E3A20(void* self, s32 a);
extern "C" void func_004E33E0(u8* self) {
    if (func_004E3800(self, 0x200) != 0 || func_004E3800(self, 0x100) != 0) {
        if (func_004E37D0(self, *(s32*)(self + 0xC)) != 0) {
            func_004E3A20(self, 1);
        }
    }
}
