// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr 0) : CD_@A1@ (out of line, flags 0).
// Body: `if (p4) func_@A2@(p4, this); func_@A3@(this);`. Members: handle holder at +0x24 (inline destructor:
// `if (h) { func_@A4@(h); h = 0; }`) and boost::shared_ptr at +0x2C. Roles TENTATIVE.
// SYMBOL: __dt__10C_@A0@Fv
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
extern "C" void func_@A2@(void* p, void* self);
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* h);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    virtual ~CD_@A1@();
    void* p4;
    u8 unk8[0x1C];
};
#endif
struct W16Handle_@A4@ {
    void* h;
    ~W16Handle_@A4@() {
        if (h) {
            func_@A4@(h);
            h = 0;
        }
    }
};
struct C_@A0@ : CD_@A1@ {
    W16Handle_@A4@ handle;
    u32 unk28;
    W16SharedPtr sp;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (p4) func_@A2@(p4, this);
    func_@A3@(this);
}
