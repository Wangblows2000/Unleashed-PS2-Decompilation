#include "common.h"
extern "C" void func_00216E70(void*);
extern "C" void func_00222E30(void*, int);
class O;
typedef void (O::*PM)();
extern PM D_00768480;
struct E1 { char b[0x70]; };
struct E2 { char b[0x18]; };
class O {
public:
    char pad0[0x88]; E1 e1[8];
    char pad1[0x694 - 0x88 - 8 * 0x70]; void* p694;
    E2 e2[5];
    char pad2[0x7A8 - 0x698 - 5 * 0x18]; u16* p7a8; u16* p7ac;
    char pad3[0x7B8 - 0x7B0];
    PM pm;
};
extern "C" void func_004F16F0(O* o) {
    for (int i = 0; i < 8; i++) func_00216E70(&o->e1[i]);
    for (int i = 0; i < 5; i++) func_00216E70(&o->e2[i]);
    if (o->p694) { func_00222E30(o->p694, 1); o->p694 = 0; }
    if (o->p7ac) { o->p7ac[2] |= 1; o->p7ac = 0; }
    if (o->p7a8) { o->p7a8[2] |= 1; o->p7a8 = 0; }
    o->pm = D_00768480;
}
