// Family template: out-of-line destructor of a map value_type pair CD_@SELF@ (MSL string at 0, boost::shared_ptr at +0xC); the members are
// destroyed in reverse order through their inline destructors; deleting path calls operator delete.
// Companion of the w16 tree-erase templates (called from their level-1 expansion). Layout TENTATIVE.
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

struct CD_@SELF@ {
    W16Str first;
    W16SharedPtr second;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
