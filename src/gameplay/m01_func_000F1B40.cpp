#include "common.h"
extern "C" void func_000F1B40(s64* p, s32 n, const s64* v) {
    for (; n > 0; --n) *p++ = *v;
}
