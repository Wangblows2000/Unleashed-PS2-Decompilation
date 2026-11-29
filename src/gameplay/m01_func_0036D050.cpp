#include "common.h"
extern "C" s32 D_00760584[];
extern "C" s32 D_00760588[];
extern "C" void func_0036D050(char* p, s32 v) {
    if (v < D_00760584[0] || v > D_00760588[0]) return;
    *(s32*)(p + 0xA038) = v;
}
