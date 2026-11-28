#include "common.h"
extern "C" s32 func_004C3C10(void* self);
extern "C" void func_004C34A0(u8* self) {
    if (func_004C3C10(self) != 0) {
        self[0x288] = 2;
        self[0x289] = 0;
    } else {
        self[0x288] = 0;
        self[0x289] = 0;
    }
}
