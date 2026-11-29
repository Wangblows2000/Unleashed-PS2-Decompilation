#include "common.h"
typedef int V __attribute__((mode(TI)));
struct P { V v[4]; };
struct G { char pad[0x14]; void* w; };
extern "C" G* D_00873F48;
extern "C" u32* func_00537960(G* g, int n);
extern "C" void func_00537B60(G* g, void* e);
extern "C" void func_00536B00(P* src) {
    u32* d = func_00537960(D_00873F48, 1);
    *(V*)d = 0;
    d[0] = 0x01000404;
    d[3] = 0x6C0401FC;
    P* q = (P*)(d + 4);
    D_00873F48->w = q;
    V* o = (V*)d; V* s = (V*)src; o[1] = s[0]; o[2] = s[1]; o[3] = s[2]; o[4] = s[3];
    func_00537B60(D_00873F48, (char*)q + 0x40);
}
