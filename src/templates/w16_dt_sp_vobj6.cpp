// Family template: out-of-line destructor of CD_@SELF@ = {boost::shared_ptr at 0; polymorphic 16-byte members
// C_@A0@ (3 words, vptr at +0xC, inline empty virtual destructor; same class as w16_tree_erase_pair_vec2_n16) at
// +0x10, +0x20, +0x30, +0x40, +0x50 and +0x90; trivially destructible words between}; members destroyed in
// reverse order; deleting path calls operator delete. Layout read from the code; roles TENTATIVE.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
void operator delete(void* p);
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
#ifndef DEF_W16_C_@A0@
#define DEF_W16_C_@A0@
struct C_@A0@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual ~C_@A0@() {}
};
#endif
struct CD_@SELF@ {
    W16SharedPtr sp;
    u32 pad8[2];
    C_@A0@ a;
    C_@A0@ b;
    C_@A0@ c;
    C_@A0@ d;
    C_@A0@ e;
    u32 pad60[12];
    C_@A0@ f;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
