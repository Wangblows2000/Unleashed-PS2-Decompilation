#include "common.h"
extern "C" int func_00159680(u16*, int, int, void*);
extern "C" s8 func_00159080(void* a) {
    u16 v;
    bool ok = func_00159680(&v, 2, 1, a) > 0;
    if (ok) {
        v = (u16)(((v >> 8) & 0xFF) | ((v << 8) & 0xFF00));
        return (s8)v;
    }
    return 0;
}
