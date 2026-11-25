// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that calls func_@A0@(this); the
// member at +0 is map-like (two nested inline destructor levels; erase func_@A1@(m, root) if root at m+4 is set).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* self);
extern "C" void func_@A1@(void* self, void* root);
struct W7MapImp {
    s32 unk0;
    void* root;
    ~W7MapImp() {
        if (root) func_@A1@(this, root);
    }
};
struct W7Map {
    W7MapImp imp;
    ~W7Map() {}
};
struct CD_@SELF@ {
    W7Map m0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(this);
}
