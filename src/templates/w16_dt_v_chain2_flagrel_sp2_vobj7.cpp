// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr 0) : C_@A1@ (inline empty virtual
// destructor) : CD_@A2@ (out of line, flags 0). Body: shared-flag release (u8 flag +0x5C; count D_@A3@;
// func_@A4@(D_@A5@) at zero; u8 D_@A6@ cleared; flag cleared). Members: boost::shared_ptr +0x60 and +0x68; C_@A7@
// (16 bytes, vptr +0xC, inline empty virtual destructor) at +0x80, +0x90, +0xA0, +0xB0, +0xD0, +0xE0, +0x110.
// Layout read from the code; roles TENTATIVE.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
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
extern s32 D_@A3@;
extern u8 D_@A5@[];
extern u8 D_@A6@;
extern "C" void func_@A4@(void* p);
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    virtual ~CD_@A2@();
    u8 unk4[0x58];
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_@A2@ {
    virtual ~C_@A1@() {}
};
#endif
#ifndef DEF_W16_C_@A7@
#define DEF_W16_C_@A7@
struct C_@A7@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual ~C_@A7@() {}
};
#endif
struct C_@A0@ : C_@A1@ {
    u8 flag;
    u8 pad5d[3];
    W16SharedPtr sp0;
    W16SharedPtr sp1;
    u8 pad70[0x10];
    C_@A7@ v0;
    C_@A7@ v1;
    C_@A7@ v2;
    C_@A7@ v3;
    u8 padc0[0x10];
    C_@A7@ v4;
    C_@A7@ v5;
    u8 padf0[0x20];
    C_@A7@ v6;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (flag) {
        if (D_@A3@ > 0) {
            if (--D_@A3@ == 0) {
                func_@A4@(D_@A5@);
                D_@A6@ = 0;
            }
            flag = 0;
        }
    }
}
