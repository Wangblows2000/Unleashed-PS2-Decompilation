#include "common.h"
extern "C" s32 D_007605FC[];
extern "C" s32 D_00760600[];
extern "C" s32 D_00760614[];
extern "C" s32 D_00760618[];
extern "C" s32 D_00760620[];
extern "C" s32 D_00760624[];
extern "C" char* func_00420340();
extern "C" s32 func_0036C2E0(void* self);
extern "C" void func_00367650(void* self, s32 a, s32 b) {
    s32 i = func_0036C2E0(self);
    if (!(i < D_007605FC[0] || D_00760600[0] < i)) {
        if (!(a < D_00760614[0] || D_00760618[0] < a)) {
            if (!(b < D_00760620[0] || D_00760624[0] < b))
                *(s32*)(func_00420340() + i * 32 + a * 4 + 0x34C4) = b;
        }
    }
}
