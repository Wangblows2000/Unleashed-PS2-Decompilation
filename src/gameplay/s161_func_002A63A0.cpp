#include "common.h"
struct V { u64 a, b; };
extern "C" V* func_001FF5E0(V* p, s32 b);
extern "C" V func_002A63A0(const V* a, s32 b) {
    V t = *a;
    return *func_001FF5E0(&t, b);
}
