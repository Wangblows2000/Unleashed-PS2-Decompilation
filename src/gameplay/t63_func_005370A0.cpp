#include "common.h"
typedef unsigned long long u128x;
extern "C" int func_006624A0();
extern "C" void func_006624F0();
extern "C" int func_00657F50(int a, void* f, int b, int c);
extern "C" void func_00537000();
extern "C" u128x func_006732C8();
extern "C" void func_00672C50(u128x v);
extern "C" void func_00658DA8(int a);
extern "C" int D_00873F64;
extern "C" int D_00873F5C;
extern "C" void func_005370A0(int flags) {
    int s = func_006624A0();
    D_00873F64 = 0;
    D_00873F5C = func_00657F50(0, (void*)func_00537000, 0, 0);
    u128x v = func_006732C8();
    if (flags & 0x100) v &= ~0x100;
    if (flags & 0x200) v &= ~0x200;
    func_00672C50(v);
    func_00658DA8(0);
    if (s) func_006624F0();
}
