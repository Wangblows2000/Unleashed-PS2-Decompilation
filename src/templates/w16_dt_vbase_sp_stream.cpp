// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) with a virtual base (iostream-style class
// TENTATIVE): C_@A0@ : H (boost::shared_ptr holder at 0), C_@A1@ (at +8: virtual-base pointer at +0, vptr +4,
// inline empty destructor) where C_@A1@ : virtual C_@A2@ (inline empty destructor) : CD_@A3@ (vptr 0, out of
// line; word +4 and 8-byte-aligned data +8..+0x47, then the MW virtual-base displacement word at +0x48).
// C_@A0@ adds its own vptr (+0x10); the 8-aligned virtual base sits at +0x18 and is destroyed only for the complete object.
// Layout and vtable order verified by byte match; class identities TENTATIVE.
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
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
    virtual ~CD_@A3@();
    u32 unk4;
    long unk8[8];
};
#endif
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ : CD_@A3@ {
    virtual ~C_@A2@() {}
};
#endif
struct W16SpHoldV {
    W16SharedPtr sp;
};
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : virtual C_@A2@ {
    virtual ~C_@A1@() {}
};
#endif
struct C_@A0@ : W16SpHoldV, C_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
