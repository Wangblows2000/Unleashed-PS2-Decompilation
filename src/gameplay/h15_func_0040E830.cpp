#include "common.h"
extern "C" s32 func_0040E880(void*);
extern "C" s32 func_0040E890(void*);
extern "C" s32 func_0040E8B0(void*);
extern "C" s32 func_0040E830(void* a0) {
    s32 r = func_0040E880(a0) != 0;
    if (!r) {
        r = func_0040E890(a0) != 0;
    }
    if (!r) {
        r = func_0040E8B0(a0) != 0;
    }
    return r;
}
