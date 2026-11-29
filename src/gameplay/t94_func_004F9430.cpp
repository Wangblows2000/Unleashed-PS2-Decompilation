#include "common.h"
class O;
typedef void (O::*PM)();
struct E4F { int a, b, c, d; };
class O {
public:
    int f0, f4, f8;
    u8 pC[0x8C - 0xC];
    int f8C;
    int f90;
    u8 p94[0xA4 - 0x94];
    PM pm;
    u8 pB0[0x340 - 0xB0];
    E4F arr[1];
    void func_004F9590();
};
extern "C" int func_004FA220(O*);
extern "C" int func_004FA3E0(O*);
extern "C" int func_0068C3E0(int, int, int*, int*, int*);
extern "C" int func_004FA480(O*, int, u8*);
extern "C" u8 func_004F9430(O* s, int a, int b, int c, u8 tag) {
    if (func_004FA220(s)) return 0;
    if (s->f90 == 1) {
        if (!func_004FA3E0(s)) return 1;
    } else {
        s->f8C = 0;
    }
    bool n = !a;
    int r;
    do {
        int* p1 = n ? 0 : &(s->arr + s->f4)[s->f8].a;
        int* p2 = b ? &(s->arr + s->f4)[s->f8].b : 0;
        int* p3 = c ? &(s->arr + s->f4)[s->f8].c : 0;
        r = func_0068C3E0(s->f4, s->f8, p1, p2, p3);
        s->pm = &O::func_004F9590;
    } while (func_004FA480(s, r, &tag));
    if (r < 0) return 1;
    return tag;
}
