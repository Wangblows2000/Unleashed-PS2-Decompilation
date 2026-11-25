// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +@N0@ after a map-like member at +0,
// no base) with a user body that calls func_@A1@(this); the map-like member has two nested inline destructor
// levels and erases through func_@A2@(m, root) if root at m+4 is set.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A1@(void* self);
extern "C" void func_@A2@(void* self, void* root);
struct W7MapImp {
    s32 unk0;
    void* root;
    ~W7MapImp() {
        if (root) func_@A2@(this, root);
    }
};
struct W7Map {
    W7MapImp imp;
    ~W7Map() {}
};
struct C_@A0@ {
    W7Map m0;
#if @N0@ - 8 > 0
    u8 pad0[@N0@ - 8];
#endif
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A1@(this);
}
