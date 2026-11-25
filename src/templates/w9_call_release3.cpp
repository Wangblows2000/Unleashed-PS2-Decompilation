// Family template: func_@A0@(this); then release three members: intrusively counted at +@N0@ (as
// w4_release_intrusive_member), plain-owned at +@N1@ (virtual delete), intrusively counted at +@N2@.
// Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W9_INTRUSIVE
#define DEF_W9_INTRUSIVE
struct W9Intrusive {
    virtual ~W9Intrusive();
    u16 unk4;
    s16 unk6;
};
struct W9Owned {
    virtual ~W9Owned();
};
static inline void W9ReleaseIntrusive(W9Intrusive** pp) {
    W9Intrusive* p = *pp;
    if (p) {
        if (p->unk4) {
            if (--p->unk6 == 0) {
                delete p;
            }
        }
        *pp = 0;
    }
}
static inline void W9ReleaseOwned(W9Owned** pp) {
    W9Owned* p = *pp;
    if (p) {
        delete p;
        *pp = 0;
    }
}
#endif
extern "C" void func_@A0@(void* self);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self);
    W9ReleaseIntrusive((W9Intrusive**)(self + @N0@));
    W9ReleaseOwned((W9Owned**)(self + @N1@));
    W9ReleaseIntrusive((W9Intrusive**)(self + @N2@));
}
