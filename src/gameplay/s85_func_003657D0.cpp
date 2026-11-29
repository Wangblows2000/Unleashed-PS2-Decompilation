#include "common.h"
extern "C" s32 D_0076062C[];
extern "C" s32 D_00760630[];
extern "C" char* func_00420340();
extern "C" u16 func_003657D0(void* self, s32 a, s32 b) {
    if (a < D_0076062C[0] || D_00760630[0] < a) return 1;
    if (b < 0 || b > 29) return 1;
    return *(u16*)(func_00420340() + a * 600 + b * 20 + 0x41A4);
}
