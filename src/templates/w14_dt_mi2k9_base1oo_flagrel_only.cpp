// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A5@ (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)).
// User body: the shared-flag release (u8 flag at +@N0@; global count D_@A1@; func_@A4@(&D_@A2@) when it reaches zero; global u8 D_@A3@ cleared; flag
// cleared). Class names are placeholders; virtual names unknown.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern s32 D_@A1@;
extern u8 D_@A2@[];
extern u8 D_@A3@;
extern "C" void func_@A4@(void* p);
struct UnkP_@SELF@ {
    u8 unk0[0x1C];
    virtual ~UnkP_@SELF@();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    u8 unk1[0x28];
};
struct UnkQ_@SELF@ {
    virtual ~UnkQ_@SELF@();
};
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A5@();
    u8 padA[@N0@ - 0x4C];
};
#endif
struct C_@A0@ : CD_@A5@ {
    u8 flag;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (flag) {
        if (D_@A1@ > 0) {
            if (--D_@A1@ == 0) {
                func_@A4@(D_@A2@);
                D_@A3@ = 0;
            }
            flag = 0;
        }
    }
}
