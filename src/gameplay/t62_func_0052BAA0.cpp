#include "common.h"
typedef int T62V __attribute__((mode(TI)));
struct T62P523 { T62V v[4]; };
struct T62G523 { char pad[0x14]; void* w; };
extern "C" T62G523* D_00873F48;
extern "C" void (*D_00872898)(void* a, void* b, void* c);
extern "C" T62P523 D_008A4160;
extern "C" char D_008A41E0[];
extern "C" s32 D_0089C698[];
extern "C" u32* func_00537960(T62G523* g, int n);
extern "C" void func_00537B60(T62G523* g, void* e);
static inline void t62_put(T62P523* src) {
    u32* d = func_00537960(D_00873F48, 1);
    T62V* o = (T62V*)d;
    T62V* s = (T62V*)src;
    T62P523* q = (T62P523*)(d + 4);
    D_00873F48->w = q;
    *(T62V*)d = 0;
    d[0] = 0x01000404;
    d[3] = 0x6C0403F8;
    o[1] = s[0]; o[2] = s[1]; o[3] = s[2]; o[4] = s[3];
    func_00537B60(D_00873F48, (char*)q + 0x40);
}
extern "C" void func_0052BAA0(void* a) {
    D_00872898(&D_008A4160, D_008A41E0, a);
    t62_put(&D_008A4160);
    D_0089C698[0] = 0;
}
