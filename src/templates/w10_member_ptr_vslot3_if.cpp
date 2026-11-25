// Family template: if the object pointer at +@N0@ is non-null, call its virtual slot 3 (vtable +0x14) with no
// arguments. Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_VSLOT3
#define DEF_W10_VSLOT3
struct W10VSlot3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
#endif
extern "C" void func_@SELF@(u8* self) {
    W10VSlot3* p = *(W10VSlot3**)(self + @N0@);
    if (p) p->v3();
}
