// Family template (single layout): MW C++ virtual destructor of C_@A0@ (vtable @A0@) deriving from CD_@A1@
// (destructor out of line, flags 0), which has two polymorphic bases: UnkP (vptr at 0x1C, destructor plus 9 more
// virtual functions, primary sub-table 0x30 bytes) and UnkQ (vptr at 0x48). User body: func_@A2@(this);
// func_@A3@(this); func_@A4@(this). Members: arrays of 3 x 0x20-byte CD_@A5@ at +0x1AC, 3 x 0x18-byte CD_@A6@ at
// +0x210 and 3 x 0x10-byte CD_@A7@ at +0x25C (__destroy_arr). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* self);
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* self);
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ { u8 d[0x20]; ~CD_@A5@(); };
#endif
#ifndef DEF_CD_@A6@
#define DEF_CD_@A6@
struct CD_@A6@ { u8 d[0x18]; ~CD_@A6@(); };
#endif
#ifndef DEF_CD_@A7@
#define DEF_CD_@A7@
struct CD_@A7@ { u8 d[0x10]; ~CD_@A7@(); };
#endif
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
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A1@();
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
    u8 pad0[0x1AC - 0x4C];
    CD_@A5@ a[3];
    u8 pad1[4];
    CD_@A6@ b[3];
    u8 pad2[4];
    CD_@A7@ c[3];
};
C_@A0@::~C_@A0@() {
    func_@A2@(this);
    func_@A3@(this);
    func_@A4@(this);
}
