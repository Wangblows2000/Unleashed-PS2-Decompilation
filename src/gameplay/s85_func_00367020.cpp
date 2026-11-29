#include "common.h"
extern "C" s32 D_00760554[];
extern "C" s32 D_00760558[];
extern "C" s32 D_00760560[];
extern "C" s32 D_00760564[];
extern "C" char* func_00420340();
extern "C" void func_00367020(void* self, s32 i, s32 a, s32 b) {
    if (i < 0 || i > 6) return;
    if (a < D_00760554[0] || D_00760558[0] < a) return;
    if (b < D_00760560[0] || D_00760564[0] < b) return;
    *(s32*)(func_00420340() + i * 44 + a * 4 + 0x3EA8) = b;
}
