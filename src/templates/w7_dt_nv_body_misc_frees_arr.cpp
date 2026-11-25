// Family template (single layout): MW C++ non-virtual destructor of CD_@SELF@ with a user body: if the pointer at
// +0x514 is set, delete it (trivial type) and clear it; func_@A0@(this); func_@A1@(this, this + 0x120); for the
// pointers at +0x1AC, +0x1B0, +0x1B4: if set, func_@A2@(p) and clear. Member: array of 3 x 0x1C-byte CD_@A3@ at
// +0x1BC (__destroy_arr). Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* self);
extern "C" void func_@A1@(void* self, void* sub);
extern "C" void func_@A2@(void* p);
struct W7Pod { s32 unk0; };
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ { u8 d[0x1C]; ~CD_@A3@(); };
#endif
struct CD_@SELF@ {
    u8 pad0[0x120];
    s32 sub;
    u8 pad1[0x1AC - 0x124];
    void* p0;
    void* p1;
    void* p2;
    u8 pad2[4];
    CD_@A3@ a[3];
    u8 pad3[0x514 - 0x1BC - 3 * 0x1C];
    W7Pod* q;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (q) {
        delete q;
        q = 0;
    }
    func_@A0@(this);
    func_@A1@(this, &sub);
    if (p0) {
        func_@A2@(p0);
        p0 = 0;
    }
    if (p1) {
        func_@A2@(p1);
        p1 = 0;
    }
    if (p2) {
        func_@A2@(p2);
        p2 = 0;
    }
}
