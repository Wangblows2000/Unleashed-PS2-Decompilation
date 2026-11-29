#include "common.h"
struct R { char pad[8]; u32 fl; };
extern "C" R* func_00248B00(void* p);
extern "C" s32 func_00274540(void** s) {
    u32 v = func_00248B00(*s)->fl;
    if ((v & 0x200) || (v & 0x400)) return 1;
    return 0;
}
