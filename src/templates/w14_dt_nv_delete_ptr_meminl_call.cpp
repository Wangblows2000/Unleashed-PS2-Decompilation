// Family template: MW C++ non-virtual destructor of CD_@SELF@ owning the object at +0 (deleted; non-polymorphic,
// inline destructor). The owned object has a member at +4 whose class derives (inline, empty) from a base whose inline destructor calls func_@A0@(this, p) when
// its pointer at +4 (absolute +8) is set. Deleting paths call operator delete. Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* self, void* p);
struct UnkMB_@SELF@ {
    u32 unk0;
    void* p;
    ~UnkMB_@SELF@() {
        if (p) {
            func_@A0@(this, p);
        }
    }
};
struct UnkM_@SELF@ : UnkMB_@SELF@ {
    ~UnkM_@SELF@() {}
};
struct UnkO_@SELF@ {
    u32 unk0;
    UnkM_@SELF@ m;
};
struct CD_@SELF@ {
    UnkO_@SELF@* obj;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    delete obj;
}
