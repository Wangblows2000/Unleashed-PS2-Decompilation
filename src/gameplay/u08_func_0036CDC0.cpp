#include "common.h"
extern "C" s32 D_0076053C[];
extern "C" s32 D_00760540[];
extern "C" char* func_00420340();
extern "C" void func_0036CDC0(void* self, s32 i, s32 v) {
    if (i < 0 || i > 6) return;
    if (v < D_0076053C[0] || D_00760540[0] < v) return;
    *(s32*)(func_00420340() + i * 4 + 0x3C94) = v;
}
