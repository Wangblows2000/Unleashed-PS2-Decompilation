#include "common.h"
typedef int V __attribute__((mode(TI)));
extern "C" V* func_005371A0(s32);
extern "C" void func_005371B0(V*);
extern "C" void func_00538210(V* s) {
    s32 n = (*(s32*)s & 0x7FFF) + 1;
    V* d = func_005371A0(0);
    do { *d++ = *s++; } while (--n);
    func_005371B0(d);
}
