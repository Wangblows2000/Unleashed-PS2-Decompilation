// Family template: release an intrusively counted object held at this+@N0@: if it is non-null and its
// "counted" halfword (+4) is set, decrement the count at +6 and delete it (virtual destructor, first virtual)
// when the count reaches zero; then clear the member. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_INTRUSIVE
#define DEF_W4_INTRUSIVE
struct W4Intrusive {
    virtual ~W4Intrusive();
    u16 unk4;
    s16 unk6;
};
#endif
extern "C" void func_@SELF@(u8* self) {
    W4Intrusive* p = *(W4Intrusive**)(self + @N0@);
    if (p) {
        if (p->unk4) {
            if (--p->unk6 == 0) {
                delete p;
            }
        }
        *(W4Intrusive**)(self + @N0@) = 0;
    }
}
