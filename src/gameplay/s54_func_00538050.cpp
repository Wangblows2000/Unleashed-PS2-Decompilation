#include "common.h"
struct E { u64 q[44]; };
extern "C" E D_008A4350[];
extern "C" void func_00538050(u8 idx) {
    u64* p = D_008A4350[idx].q;
    for (int i = 0; i < 15; i += 7) {
        p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0;
        p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0;
        p += 14;
    }
    p[0] = 0; p[1] = 0;
}
