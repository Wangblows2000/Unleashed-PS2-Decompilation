// Family template (single layout): MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0x1C) : CD_@A1@
// (destructor out of line, flags 0) with a user body func_@A2@(this + 0x4C). Members: CD_@A3@ at +0x20 and
// CD_@A4@ at +0x4C (out-of-line destructors, flags -1), array of 32 x 0x20-byte CD_@A5@ at +0x70 (__destroy_arr).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* p);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 unk0[0x1C];
    virtual ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ { s32 unk0; ~CD_@A3@(); };
#endif
#ifndef DEF_CD_@A4@
#define DEF_CD_@A4@
struct CD_@A4@ { s32 unk0; ~CD_@A4@(); };
#endif
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ { u8 d[0x20]; ~CD_@A5@(); };
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
    CD_@A3@ m20;
    u8 pad0[0x28];
    CD_@A4@ m4c;
    u8 pad1[0x20];
    CD_@A5@ a[32];
};
C_@A0@::~C_@A0@() {
    func_@A2@(&m4c);
}
