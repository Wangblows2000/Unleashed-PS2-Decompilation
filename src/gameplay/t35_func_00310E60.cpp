#include "common.h"
struct D { ~D() {} };
extern "C" s32 func_00310E80(void* a, s32 b, void* c, void* d, double e);
extern "C" s32 func_00310E60(void* a, s32 b, void* c, void* d, double e) {
    D g;
    return func_00310E80(a, b, c, d, e);
}
