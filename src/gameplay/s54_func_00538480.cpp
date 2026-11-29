#include "common.h"
extern "C" u64* func_005371A0(int a);
extern "C" void func_005371B0(void* p);
extern "C" void func_00538480(u64* s, u8 n) {
    u64* d = func_005371A0(0);
    d[0] = 0x1000000000008002ULL;
    d[1] = 0xE;
    d[2] = s[0];
    d[3] = (s64)(n + 0x14);
    d[4] = s[1];
    d[5] = (s64)(n + 6);
    func_005371B0(d + 6);
}
