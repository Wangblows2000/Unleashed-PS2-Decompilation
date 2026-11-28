#include "common.h"
struct T { u32 y, x; };
extern "C" void func_0068A170(u64 v, u32* x, u32* y);
extern "C" u32 func_000E3190(u32 a, u32 b) {
    T t;
    func_0068A170((u32)(a - b), &t.x, &t.y);
    t.y += t.x * 1000000;
    return t.y / 1000;
}
