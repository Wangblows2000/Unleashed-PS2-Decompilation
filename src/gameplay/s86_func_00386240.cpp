#include "common.h"
struct B { char p[0xA24]; int a24; char q[0x27C]; int ca4; };
extern "C" B* func_00164070();
extern "C" void func_0037E600(B*, int);
extern "C" void func_0037EF00(B*, int);
extern "C" void func_00386240(char* a) {
    B* o = func_00164070();
    *(int*)(a + 0x60) = 0;
    *(int*)(a + 0x5C) = 0;
    func_0037E600(o, 0);
    func_0037EF00(o, 0);
    switch (o->ca4) {
    case 0:
        *(int*)(a + 0x60) = 1;
        o->a24 = 1;
        break;
    case 8:
    case 9:
        *(int*)(a + 0x60) = 2;
        o->a24 = 0;
        break;
    case 10:
        *(int*)(a + 0x60) = 2;
        o->a24 = 0;
        break;
    case 6:
    case 4:
        *(int*)(a + 0x60) = 2;
        break;
    default:
        *(int*)(a + 0x60) = 3;
        o->a24 = 0;
        break;
    }
}
