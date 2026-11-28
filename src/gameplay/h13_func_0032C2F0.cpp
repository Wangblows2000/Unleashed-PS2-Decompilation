#include "common.h"
extern "C" s32 func_0032C620(void*, f32);
extern "C" void func_0032C340(void*, f32);
extern "C" void func_0032C2F0(u8* self, f32 f) {
    if (func_0032C620(self, f)) {
        self[0x200] = 1;
        self[0x201] = 0;
        func_0032C340(self, f);
    }
}
