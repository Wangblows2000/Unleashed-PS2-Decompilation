#include "common.h"
extern "C" int func_00364F90();
extern "C" int func_003689C0(int);
class O;
typedef void (O::*PM)();
extern PM D_00767EB0;
class O {
public:
    char pad0[0x478]; int k;
    char pad1[0x7B4 - 0x47C]; u16 h;
    char pad2[2];
    PM pm;
    PM pm2;
};
extern "C" void func_004ECEC0(O* o) {
    int k = o->k;
    if (k == func_003689C0(func_00364F90())) {
        o->pm = o->pm2;
        o->pm2 = 0;
    } else {
        o->h = 0;
        o->pm = D_00767EB0;
        if (o->pm) (o->*(o->pm))();
    }
}
