#include "common.h"
extern "C" s32 func_001F8160(void* a);
extern "C" s32 func_004C3C10(u8* self) {
    void* a = *(void**)(self + 0x1AC);
    if (a == 0) return 0;
    s32 x = func_001F8160(a);
    if (*(s32*)(self + 0x1A8) == 0) {
        return x;
    }
    return (u8)((x != 0) ^ 1);
}
