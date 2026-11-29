#include "common.h"
typedef int V __attribute__((mode(TI)));
extern "C" void func_00537B60(char* g, void* e);
static inline u32* begin(char* p, s32 a) {
    char* q = p + (*(u16*)(p + 4) << 6);
    s32 v = *(s32*)(q + 0x2C);
    *(s32*)(q + 0x30) = v;
    *(s32*)(p + 0x10) = a;
    *(s32*)(q + 0x44) = 1;
    return (u32*)(((u32)v & 0x0FFFFFFF) | 0x30000000);
}
extern "C" void func_00537D40(char* g, u32 a, V* s, s32 n) {
    u32* d = begin(g, 1);
    *(V*)d = 0;
    d[0] = 0x01000404;
    d[3] = (a | (n << 16)) | 0x6C000000;
    *(void**)(g + 0x14) = d + 4;
    V* o = (V*)(d + 4);
    do { *o = *s; s++; o++; n--; } while (n != 0);
    func_00537B60(g, o);
}
