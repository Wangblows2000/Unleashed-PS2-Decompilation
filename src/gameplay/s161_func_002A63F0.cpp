#include "common.h"
struct V { u64 a, b; };
extern "C" V* func_001FF660(V* p, s32 b);
extern "C" V func_002A63F0(const V* a) {
    V t = *a;
    return *func_001FF660(&t, 0);
}
