// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr 0, no base) with members MSL string
// +0x14; two maps of the same type at +0x28 and +0x38 (inline destructors erase through the w16 tree erase
// func_@A1@ when the root is set; two nested destructors, two `this` checks); boost::shared_ptr +0x48 and +0x50.
// Deleting path calls operator delete. Layout read from the code; roles TENTATIVE.
// SYMBOL: __dt__10C_@A0@Fv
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
#ifndef DEF_W16_SP
#define DEF_W16_SP
struct W16SpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~W16SpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct W16SharedCount {
    W16SpCountedBase* pi_;
    ~W16SharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct W16SharedPtr {
    void* px;
    W16SharedCount pn;
};
struct W16HoldSp {
    W16SharedPtr sp;
};
#endif
struct W16MNode_@A1@;
struct W16MTree_@A1@;
extern "C" void func_@A1@(W16MTree_@A1@* t, W16MNode_@A1@* n);
struct W16MTree_@A1@ {
    u32 size;
    W16MNode_@A1@* root;
    void* left;
    void* right;
    ~W16MTree_@A1@() {
        if (root) func_@A1@(this, root);
    }
};
struct W16Map_@A1@ {
    W16MTree_@A1@ tree;
};
struct C_@A0@ {
    virtual ~C_@A0@();
    u32 unk4[4];
    W16Str name;
    u32 unk20[2];
    W16Map_@A1@ m0;
    W16Map_@A1@ m1;
    W16SharedPtr sp0;
    W16SharedPtr sp1;
};
C_@A0@::~C_@A0@() {}
