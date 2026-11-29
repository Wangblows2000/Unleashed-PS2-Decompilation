#include "common.h"
extern "C" s32 D_00760518[];
extern "C" s32 D_0076051C[];
extern "C" char* func_00420340();
extern "C" u8 func_0036CB90(void* self, s32 i) {
    if (i < D_00760518[0] || D_0076051C[0] < i) return 1;
    char* b = func_00420340(); int j = i + 0x365D; return *(u8*)(j + (int)b);
}
