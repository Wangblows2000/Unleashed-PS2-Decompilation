#include "common.h"
struct P { char pad[0x830]; s32 n; };
struct Q { char pad[0x68]; void* h; };
struct O { char pad[0x78]; P* a[1]; };
extern "C" Q* func_001F35B0(P* p, s32 i);
extern "C" void func_000DBF10(void* h, s32 b, u8 f);
extern "C" void func_001121E0(O* o, s32 x, s32 idx, s32 i, s32 b) {
    P* p = o->a[idx];
    if (p) {
        if (i < p->n) {
            Q* q = func_001F35B0(p, i);
            if (q) {
                if (q->h) func_000DBF10(q->h, b, (x != 0) ^ 1);
            }
        }
    }
}
