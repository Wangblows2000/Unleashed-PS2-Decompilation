#include "common.h"
extern "C" s32 D_0076062C[];
extern "C" s32 D_00760630[];
extern "C" char* func_00420340();
extern "C" s32 func_00368A80(void* self, s32 i) {
    if (i < D_0076062C[0] || D_00760630[0] < i) return 0;
    return *(s32*)(func_00420340() + i * 4 + 0x35A8);
}
