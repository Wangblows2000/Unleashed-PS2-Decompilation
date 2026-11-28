#include "common.h"
extern "C" f32 func_003D8800(void* p);
extern "C" f32 func_004C40A0(void* self);
extern "C" void func_004C3B70(u8* self) {
    f32 a = func_003D8800(self + 0x268);
    f32 b = func_004C40A0(self);
    if (a >= b) {
        self[0x289] = self[0x289] + 1;
    }
}
