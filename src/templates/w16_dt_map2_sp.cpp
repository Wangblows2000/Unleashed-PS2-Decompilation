// Family template: out-of-line destructor of a class CD_@SELF@ = {map A at 0; map B at +0x10; boost::shared_ptr at
// +0x20}. Each map is {size, root, header links} (16 bytes) whose inline destructor erases the tree through the
// out-of-line recursive erase func_@A0@ / func_@A1@ (w16 tree-erase families) when the root is set; the map
// destructor wraps the tree destructor (two nested inline destructors, two `this` checks). Deleting path calls
// operator delete. Layout read from the code; container roles TENTATIVE.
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
struct W16MNode_@A0@;
struct W16MTree_@A0@;
extern "C" void func_@A0@(W16MTree_@A0@* t, W16MNode_@A0@* n);
struct W16MTree_@A0@ {
    u32 size;
    W16MNode_@A0@* root;
    void* left;
    void* right;
    ~W16MTree_@A0@() {
        if (root) func_@A0@(this, root);
    }
};
struct W16Map_@A0@ {
    W16MTree_@A0@ tree;
};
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
struct CD_@SELF@ {
    W16Map_@A0@ a;
    W16Map_@A1@ b;
    W16SharedPtr sp;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
