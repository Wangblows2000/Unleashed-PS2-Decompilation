#include "common.h"
extern "C" void func_00537B60(char* g, void* e);
static inline u64* begin(char* p, s32 a) {
    char* q = p + (*(u16*)(p + 4) << 6);
    s32 v = *(s32*)(q + 0x2C);
    *(s32*)(q + 0x30) = v;
    *(s32*)(p + 0x10) = a;
    *(s32*)(q + 0x44) = 1;
    return (u64*)(((u32)v & 0x0FFFFFFF) | 0x30000000);
}
extern "C" void func_00537E30(char* g, u32 a, u64 b) {
    u64* d = begin(g, 0);
    d[0] = 0x1000000000008001ULL;
    d[1] = 0xE;
    d[2] = b;
    d[3] = a;
    func_00537B60(g, d + 4);
}
