#include "common.h"
extern "C" void func_001FA6B0(void* a, void* b);
extern "C" void func_004D5F00(void* a, void* b, s32 c);
extern "C" s32** D_00872D68;
extern "C" void func_004D5800(u8* self) {
    char buf[0x40];
    if (self[0x468]) {
        if (self[0x4BA] != 0) {
            s32* p = *D_00872D68;
            s32 v = p ? *p : 0;
            if (v != 0) {
                func_001FA6B0(self + 0x510, buf);
                if (1.0f <= *(f32*)(self + 0x4C0)) {
                    func_004D5F00(self, buf, 0x301);
                }
            }
        }
    }
}
