// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0, no base) with members destroyed in
// reverse order: CD_@A1@ at +8 (out of line, flags -1), boost::shared_ptr at +0x14 (inline release, long counts),
// array owners at +0x1C and +0x20 whose inline destructors delete[] arrays of CD_@A2@ / CD_@A3@
// (__destroy_new_array). Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ { s32 unk0; ~CD_@A1@(); };
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ { s32 unk0; ~CD_@A2@(); };
#endif
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ { s32 unk0; ~CD_@A3@(); };
#endif
struct W7SpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~W7SpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) {
            destroy();
        }
    }
};
struct W7SharedCount {
    W7SpCountedBase* pi_;
    ~W7SharedCount() {
        if (pi_ != 0) {
            pi_->release();
        }
    }
};
struct W7SharedPtr {
    void* px;
    W7SharedCount pn;
    ~W7SharedPtr() {}
};
template <class T> struct W7ArrOwner {
    T* p;
    ~W7ArrOwner() { delete[] p; }
};
struct C_@A0@ {
    virtual ~C_@A0@();
    s32 unk4;
    CD_@A1@ m8;
    u8 pad[8];
    W7SharedPtr m14;
    W7ArrOwner<CD_@A2@> m1c;
    W7ArrOwner<CD_@A3@> m20;
};
C_@A0@::~C_@A0@() {}
