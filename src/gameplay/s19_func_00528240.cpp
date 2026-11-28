#include "common.h"
extern "C" s32 func_005344D0();
extern "C" s32 func_00528240(char* p) {
    if (*(s32*)(p + 0x4C) & 0x600) return 0;
    if (*(s32*)(p + 0x38) == 0) *(s32*)(p + 0x38) = func_005344D0();
    return *(s32*)(p + 0x38);
}
