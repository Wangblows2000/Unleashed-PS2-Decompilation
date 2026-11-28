#include "common.h"
extern "C" void func_0068A170(u64, int*, int*);
extern "C" int func_000E3130(u32 a, u32 b) {
    int x;
    int y;
    func_0068A170(a - b, &x, &y);
    y += x * 1000000;
    return y;
}
