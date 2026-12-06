#include "common.h"
extern "C" u8 D_0087F7B0[];
extern "C" s32 func_000E7490(void* p);
extern "C" s32 func_000E77C0(void* p);
extern "C" void func_000E8D80(void* self, s32 n);
extern "C" void func_000F1120(void* self, s32 b);
extern "C" s32 func_000FD610(void* p);
enum Flag_000EBDA0 { FLAG_OFF, FLAG_ON };
static inline Flag_000EBDA0 chk() {
    return func_000E77C0(D_0087F7B0) == 0 ? FLAG_OFF : FLAG_ON;
}
extern "C" void func_000EBDA0(u8* self) {
    if (func_000E7490(D_0087F7B0) != 0x2E) {
        func_000E8D80(self, 7);
        return;
    }
    if (*(s32*)(self + 0x24) == 0) {
        func_000F1120(self, chk());
        *(s32*)(self + 0x24) += 1;
    } else if (func_000FD610(self + 0x7B0)) {
        func_000E8D80(self, 7);
    }
}
