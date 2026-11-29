#include "common.h"
extern "C" void func_002C69F0(s8);
extern "C" s8 func_002C53B0(s8* p, int v) {
    if ((s8)v > 127) v = 127;
    else if ((s8)v < 0) v = 0;
    p[1] = v;
    func_002C69F0(v);
    return p[1];
}
