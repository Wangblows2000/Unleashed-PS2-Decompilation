// Family template (single layout): MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0x1C) : CD_@A1@
// (destructor out of line, flags 0) with a user body calling func_@A2@, func_@A3@, func_@A4@, func_@A5@ (each with
// this). Members: CD_@A6@ at +0x20 (flags -1), arrays of 7 x 0x20-byte CD_@A7@ at +0x4C and 7 x 0x18-byte CD_@A8@
// at +0x12C (__destroy_arr). Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* self);
extern "C" void func_@A3@(void* self);
extern "C" void func_@A4@(void* self);
extern "C" void func_@A5@(void* self);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 unk0[0x1C];
    virtual ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A6@
#define DEF_CD_@A6@
struct CD_@A6@ { s32 unk0; ~CD_@A6@(); };
#endif
#ifndef DEF_CD_@A7@
#define DEF_CD_@A7@
struct CD_@A7@ { u8 d[0x20]; ~CD_@A7@(); };
#endif
#ifndef DEF_CD_@A8@
#define DEF_CD_@A8@
struct CD_@A8@ { u8 d[0x18]; ~CD_@A8@(); };
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
    CD_@A6@ m20;
    u8 pad0[0x28];
    CD_@A7@ a[7];
    CD_@A8@ b[7];
};
C_@A0@::~C_@A0@() {
    func_@A2@(this);
    func_@A3@(this);
    func_@A4@(this);
    func_@A5@(this);
}
