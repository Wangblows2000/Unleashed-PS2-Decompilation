// Family template: MW C++ non-virtual destructor of CD_@SELF@, an intrusive reference holder (pointer at +0) to a
// polymorphic object {vptr +0, u16 counted flag +4, s16 reference count +6}. User body: if the pointer is set and
// the object is counted, decrement the count and delete the object (virtual destructor) when it reaches zero;
// clear the pointer. Deleting path calls operator delete. Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_W14_REFOBJ
#define DEF_W14_REFOBJ
struct W14RefObj {
    virtual ~W14RefObj();
    u16 counted;
    s16 ref;
};
#endif
struct CD_@SELF@ {
    W14RefObj* p;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    W14RefObj* q = p;
    if (q) {
        if (q->counted) {
            if (--q->ref == 0) {
                delete q;
            }
        }
        p = 0;
    }
}
