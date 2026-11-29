#include "common.h"
struct E { u64 q[44]; };
extern "C" E D_008A4350[];
extern "C" u64 D_00817E80[];
extern "C" u64 D_00817E90[];
extern "C" void func_00538510(u64* s, u8 idx) {
    E* e = &D_008A4350[idx];
    e->q[0x110 / 8] = s[1];
    e->q[0x118 / 8] = D_00817E80[idx];
    e->q[0x100 / 8] = s[0];
    e->q[0x108 / 8] = D_00817E90[idx];
}
