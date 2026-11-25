// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0) with five members, destroyed in
// reverse order: map-like at +4 (erase func_@A1@(m, root) if root at m+4 is set), list-like at +0x14 (erase
// [begin, end) through func_@A2@; sentinel at m+4, begin at m+8), map-like at +0x20 (func_@A3@), list-like at
// +0x44 (func_@A2@), boost::shared_ptr at +0x50 (inline sp_counted_base::release(): long counts at +0/+8,
// vptr at +0x10, dispose slot 1, destroy slot 2). Layout from the code; interpretation TENTATIVE.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct W7It {
    void* p;
    W7It(void* q) : p(q) {}
};
extern "C" void func_@A1@(void* self, void* root);
extern "C" W7It func_@A2@(void* self, const W7It& first, const W7It& last);
extern "C" void func_@A3@(void* self, void* root);
struct W7MapImpA {
    s32 unk0;
    void* root;
    ~W7MapImpA() {
        if (root) func_@A1@(this, root);
    }
};
struct W7MapA {
    W7MapImpA imp;
    u8 pad[8];
    ~W7MapA() {}
};
struct W7MapImpB {
    s32 unk0;
    void* root;
    ~W7MapImpB() {
        if (root) func_@A3@(this, root);
    }
};
struct W7MapB {
    W7MapImpB imp;
    u8 pad[0x1C];
    ~W7MapB() {}
};
struct W7ListImp {
    s32 unk0;
    s32 end_;
    void* begin_;
    ~W7ListImp() {
        func_@A2@(this, W7It(begin_), W7It(&end_));
    }
};
struct W7ListMid {
    W7ListImp imp;
    ~W7ListMid() {}
};
struct W7List {
    W7ListMid mid;
    ~W7List() {}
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
    W7MapA m4;
    W7List m14;
    W7MapB m20;
    W7List m44;
    W7SharedPtr m50;
};
C_@A0@::~C_@A0@() {}
