#include "common.h"
typedef int V __attribute__((mode(TI)));
struct W { s32 pad0; V* cur; char pad[0x14]; s32 n; };
extern "C" void func_005374C0(W* w, s32 a) {
    u32 v = (a | 7) << 12;
    V* q = w->cur;
    *q = 0;
    *(s16*)((char*)q + 2) = v;
    w->cur = w->cur + 1;
    w->n = w->n + 1;
}
