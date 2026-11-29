#include "common.h"
struct P { char pad0[4]; unsigned short h4; char pad6[0x12]; unsigned short h18, h1a, h1c, h1e; };
extern unsigned D_0089C96C[];
extern void* D_00873D40;
extern int D_00873D44;
extern "C" void func_00538270(void*, int, long, unsigned long);
extern "C" void func_0052AE70(int idx, P* p) {
    unsigned t = p->h4;
    unsigned long v;
    if ((t & 0xA) == 0 && t == D_0089C96C[idx]) return;
    D_0089C96C[idx] = t;
    v = t;
    if (t & 2) {
        v |= ((unsigned long)p->h18 << 4) | ((unsigned long)p->h1a << 14);
    }
    if (t & 8) {
        v |= ((unsigned long)p->h1c << 24) | ((unsigned long)p->h1e << 34);
    }
    func_00538270(D_00873D40, D_00873D44++, idx + 8, v);
}
