#include "common.h"
extern "C" int func_00364F90();
extern "C" int func_00365270(int, int, int);
extern "C" int func_00372820(int, int);
extern "C" int func_00368DF0(int);
extern "C" void func_0029F270(int, int);
class O;
typedef void (O::*PM)();
extern PM D_00767F00;
extern PM D_00767F10;
extern PM D_00767F20;
extern PM D_00767F30;
class O {
public:
    char pad0[0x10]; int p10; int p14;
    char pad1[0x534 - 0x18]; int* p534;
    char pad2[0x7A0 - 0x538]; int i7A0;
    char pad3[0x7B0 - 0x7A4]; u8 b7B0;
    char pad4[0x7B8 - 0x7B1];
    PM pm;
    PM pm2;
};
extern "C" void func_004EDA80(O* o) {
    o->b7B0 = 0;
    if (func_00365270(func_00364F90(), 7, 2)) {
        o->pm = D_00767F00;
        if (o->pm) (o->*(o->pm))();
        return;
    }
    if (func_00365270(func_00364F90(), 1, 0x55)) {
        o->pm = D_00767F10;
        if (o->pm) (o->*(o->pm))();
        return;
    }
    if (o->p10 == 0) {
        if ((func_00365270(func_00364F90(), 1, 10) && func_00372820(func_00364F90(), 0)) ||
            (func_00365270(func_00364F90(), 1, 11) && func_00372820(func_00364F90(), 0))) {
            *o->p534 = 1;
            o->i7A0 = func_00368DF0(func_00364F90());
            PM t2 = D_00767F30;
            o->pm = D_00767F20;
            o->pm2 = t2;
            if (o->pm) (o->*(o->pm))();
        }
    } else {
        func_0029F270(o->p10, 1);
        func_0029F270(o->p14, 1);
        *o->p534 = 0;
    }
}
