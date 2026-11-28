// Family template: out-of-line destructor of CD_@SELF@ = three 16-byte members {2 words; boost::shared_ptr at +8}
// at 0, +0x10 and +0x20 (implicit member destructors, `this` checks); destroyed in reverse order; deleting path
// calls operator delete. Layout read from the code.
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
#ifndef DEF_W16_W2SP
#define DEF_W16_W2SP
struct W16W2Sp {
    u32 unk0;
    u32 unk4;
    W16SharedPtr sp;
};
#endif
struct CD_@SELF@ {
    W16W2Sp a;
    W16W2Sp b;
    W16W2Sp c;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
