#include "common.h"
struct T { char b[64]; };
struct P { char pad[4]; u16 fl; char pad2[0x387 - 6]; u8 m; };
struct O { char pad[8]; int st; char pad2[0xC]; int k; char pad3[0x140 - 0x1C]; f32 a; char pad4[4]; f32 b; };
extern "C" T func_001EF2E0();
extern "C" void func_0024BF30(P*, int, int);
extern "C" int func_0024C300(P*);
extern "C" void func_0037ADD0();
extern "C" void func_00271460(O* o, P* p) {
    int s = 0;
    if (o->st == 0) {
        o->k = -1;
        if (p->m == 1) {
            func_001EF2E0();
            func_0024BF30(p, 0xA3, 0);
            o->st = 1;
        } else {
            s = 1;
            o->st = 2;
        }
    } else if (o->st == 1) {
        if (func_0024C300(p)) { o->st = 2; s = 1; }
    } else if (o->st == 2) {
        p->fl |= 8;
    }
    o->a *= 0.5f;
    o->b *= 0.5f;
    if (s) { p->m = 0; func_0037ADD0(); }
}
