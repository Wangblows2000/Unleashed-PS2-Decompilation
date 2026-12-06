#include "common.h"
struct V { f32 x, y, z, w; };
struct P { char pad[0x2C]; int a, b; };
extern "C" void func_005182C0(V*, int);
extern "C" void func_00265B20(P*, int, int, V*);
extern "C" void* func_000D6BD0(int);
extern "C" void* GimMissTreasureItem_Construct(void*, P*);
extern "C" void func_00405E10(int x) {
    V v;
    func_005182C0(&v, x);
    v.y = v.y + 1.0f;
    P p;
    func_00265B20(&p, 0x34, 0x10060001, &v);
    p.a = 0; p.b = 1;
    void* q = func_000D6BD0(0x210);
    if (q) GimMissTreasureItem_Construct(q, &p);
}
