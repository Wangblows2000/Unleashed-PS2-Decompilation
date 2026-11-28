#include "common.h"
extern "C" void func_000FEC40(void* p);
extern "C" void func_0023AB30(u8* p) {
    if (!p[0]) p[0] = 1; else p[0] = 0;
    u32 sz = p[5] | ((p[6] << 8) | ((p[8] << 24) | (p[7] << 16)));
    u32 n = (sz - 0x10) >> 2;
    u8* q = p + 0x10;
    for (u32 i = 0; i < n; i++, q += 4) func_000FEC40(q);
}
