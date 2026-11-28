// Sets two words at +0x494 and +0x498 to -1, loads two pointer-to-member globals into +0x7B8 and +0x7C4, then calls the first when set.
// Names unknown.
#include "common.h"
struct O;
typedef void (O::*PM)();
extern "C" PM D_007680D0;
extern "C" PM D_007680E0;
struct O { u8 pad[0x494]; int a; int b; u8 p2[0x7B8 - 0x49C]; PM pm; PM pm2; };
extern "C" void func_004EF3A0(O* o) {
    o->a = -1;
    o->b = -1;
    PM t = D_007680E0;
    o->pm = D_007680D0;
    o->pm2 = t;
    if (o->pm) (o->*(o->pm))();
}
