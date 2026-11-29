#include "common.h"
struct S3 { char pad0[0x34]; int f34; char pad38[4]; int f3c; char pad40[0xC]; unsigned f4c; };
struct S1 { char pad0[4]; int f4; char pad8[4]; int* fc; };
extern int D_00873E48;
extern "C" void func_00535EA0(S3*, int, int);
extern "C" void func_00539180(int, int, int, int);
extern "C" int func_005287E0(S3* o, int a, S1* s) {
    int* p = s->fc;
    int d = 0;
    if (D_00873E48 == 1) {
        p = p + 1;
        d = 0x20;
    }
    int v = *p - d;
    int r;
    if (o->f4c & 0x600) {
        r = 0;
    } else if (!(o->f4c & 0x100)) {
        r = -1;
    } else {
        func_00535EA0(o, a, 0);
        func_00539180(v, a, o->f3c, 0);
        o->f34 = a;
        r = 1;
    }
    s->f4 = a;
    return r;
}
