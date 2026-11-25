// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0) with members destroyed in
// reverse order: object at +0x14 with out-of-line destructor CD_@A1@ (flags -1), map-like members at +0x28 and
// +0x38 (erase func_@A2@(m, root) if root at m+4 is set), boost::shared_ptr members at +0x48 and +0x50 (inline
// sp_counted_base::release(): long counts at +0/+8, vptr at +0x10, dispose slot 1, destroy slot 2).
// Layout from the code; interpretation TENTATIVE. Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* self, void* root);
struct CD_@A1@ {
    u8 unk0[0x14];
    ~CD_@A1@();
};
struct W7MapImp {
    s32 unk0;
    void* root;
    ~W7MapImp() {
        if (root) func_@A2@(this, root);
    }
};
struct W7Map {
    W7MapImp imp;
    u8 pad[8];
    ~W7Map() {}
};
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
struct C_@A0@ {
    virtual ~C_@A0@();
    u8 pad4[0x10];
    CD_@A1@ m14;
    W7Map m28;
    W7Map m38;
    W7SharedPtr m48;
    W7SharedPtr m50;
};
C_@A0@::~C_@A0@() {}
