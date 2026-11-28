// Family template: out-of-line destructor of CD_@SELF@ = {vector-like V0 at 0; V1 at +0xC (clear func_@A0@); V2 at
// +0x18 (clear func_@A1@); V1 at +0x24; MSL string at +0x30}. Vector layout {word; size; data at +8}; its
// destructor (three nested inline destructors, three `this` checks) calls the out-of-line clear (none for V0, a
// POD vector) and frees data with operator delete. Members destroyed in reverse order; deleting path calls
// operator delete. Layout read from the code; roles TENTATIVE.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
void operator delete(void* p);
#ifndef DEF_W16_STR
#define DEF_W16_STR
struct W16Str {
    u32 w0;
    u32 w4;
    char* data;
    ~W16Str() {
        if (w0 & 1) operator delete(data);
    }
};
#endif
struct W16VImplP {
    u32 unk0;
    u32 size;
    void* data;
    ~W16VImplP() {
        if (data) operator delete(data);
    }
};
struct W16VMidP {
    W16VImplP i;
};
struct W16VecP {
    W16VMidP m;
};
struct W16VImpl_@A0@;
extern "C" void func_@A0@(W16VImpl_@A0@* v);
struct W16VImpl_@A0@ {
    u32 unk0;
    u32 size;
    void* data;
    ~W16VImpl_@A0@() {
        func_@A0@(this);
        if (data) operator delete(data);
    }
};
struct W16VMid_@A0@ {
    W16VImpl_@A0@ i;
};
struct W16Vec_@A0@ {
    W16VMid_@A0@ m;
};
struct W16VImpl_@A1@;
extern "C" void func_@A1@(W16VImpl_@A1@* v);
struct W16VImpl_@A1@ {
    u32 unk0;
    u32 size;
    void* data;
    ~W16VImpl_@A1@() {
        func_@A1@(this);
        if (data) operator delete(data);
    }
};
struct W16VMid_@A1@ {
    W16VImpl_@A1@ i;
};
struct W16Vec_@A1@ {
    W16VMid_@A1@ m;
};
struct CD_@SELF@ {
    W16VecP v0;
    W16Vec_@A0@ v1;
    W16Vec_@A1@ v2;
    W16Vec_@A0@ v3;
    W16Str s;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
