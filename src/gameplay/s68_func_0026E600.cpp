#include "common.h"
struct G { char pad[0x6F8]; int h; };
extern "C" G* D_00872CE8;
struct V3 { int a, b, c; };
struct S { V3 p, q, r; int z[8]; };
extern "C" int func_00298870(int, int);
extern "C" void func_00298C50(int, int, int);
extern "C" char* func_000EFED0(G*);
extern "C" void func_00298CE0(f32, int, int, int, int, int);
struct O { char pad[0x1A0]; int id; };
extern "C" void func_0026E600(O* o) {
    if (o->id == -1) {
        int h = D_00872CE8->h;
        o->id = func_00298870(h, 3);
        func_00298C50(h, o->id, 1);
        S s = *(S*)(func_000EFED0(D_00872CE8) + 0x14C);
        func_00298CE0(-1.0f, h, o->id, (int)&s.p, (int)&s.q, (int)&s.r);
    }
}
