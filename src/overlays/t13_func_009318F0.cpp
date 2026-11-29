#include "common.h"
extern "C" char D_0097CB60[];
extern "C" s32 func_008D7460(void* a, void* b);
extern "C" s32 func_009318F0(char* p, char* q) {
    if (func_008D7460(q + 0x10, D_0097CB60) == 0) {
        *(s32*)(p + 0xD98) = 0;
    }
    return 1;
}
