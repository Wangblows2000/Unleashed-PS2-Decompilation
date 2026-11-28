// Family template: func_@A0@(this); release the intrusively counted members at +@N0@, +@N1@, +@N2@ (as w13_release_three_members), the middle one a plain delete;
// then clear the word at +@N3@. Real names unknown.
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
static inline void W17Release_@SELF@(W13RefObj** pp) {
    W13RefObj* p = *pp;
    if (p) {
        if (p->unk4) {
            if (--p->unk6 == 0) delete p;
        }
        *pp = 0;
    }
}
extern "C" void func_@A0@(void* self);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self);
    W17Release_@SELF@((W13RefObj**)(self + @N0@));
    W13RefObj* q = *(W13RefObj**)(self + @N1@);
    if (q) {
        delete q;
        *(W13RefObj**)(self + @N1@) = 0;
    }
    W17Release_@SELF@((W13RefObj**)(self + @N2@));
    *(u32*)(self + @N3@) = 0;
}
