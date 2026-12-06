#include "common.h"
extern "C" u8* func_001F8060(void* p);
extern "C" s32 D_0087F7BC[];
extern "C" s32 func_004D7E70(u8* self, u8* m) {
    func_001F8060(self);
    s32 k = D_0087F7BC[0];
    s32 v = *(s32*)(func_001F8060(self) + 0x50);
    if (v != k) return 0;
    **(s32**)(m + 0x10) = 0x28;
    *(s32*)(m + 0x14) = *(s32*)(self + 0x6E0);
    return 1;
}
