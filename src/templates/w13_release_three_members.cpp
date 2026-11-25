// Family template: releases three intrusively reference-counted objects held at this+@N0@, @N1@ and @N2@ (same
// inline release as w13_call_then_release_member: if set and the u16 at +4 is non-zero, decrement the s16 count at
// +6 and delete through the virtual destructor at zero; clear the member). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W13_RELEASE_MEMBER
#define DEF_W13_RELEASE_MEMBER
struct W13RefObj {
    virtual ~W13RefObj();
    u16 unk4;
    s16 unk6;
};
#endif
static inline void W13Release_@SELF@(W13RefObj** pp) {
    W13RefObj* p = *pp;
    if (p) {
        if (p->unk4) {
            if (--p->unk6 == 0) delete p;
        }
        *pp = 0;
    }
}
extern "C" void func_@SELF@(u8* self) {
    W13Release_@SELF@((W13RefObj**)(self + @N0@));
    W13Release_@SELF@((W13RefObj**)(self + @N1@));
    W13Release_@SELF@((W13RefObj**)(self + @N2@));
}
