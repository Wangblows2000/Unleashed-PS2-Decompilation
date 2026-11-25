// Family template (single layout): MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0x1C) : CD_@A1@
// (destructor out of line, flags 0) with a user body: func_@A2@(&D_@A3@); D_@A4@ = 0. Members: array of 8 x
// 0x128-byte CD_@A5@ at +0x20 (__destroy_arr), CD_@A6@ at +0x960 and CD_@A7@ at +0x98C (flags -1).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* p);
extern u8 D_@A3@[];
extern void* D_@A4@;
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 unk0[0x1C];
    virtual ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ { u8 d[0x128]; ~CD_@A5@(); };
#endif
#ifndef DEF_CD_@A6@
#define DEF_CD_@A6@
struct CD_@A6@ { s32 unk0; ~CD_@A6@(); };
#endif
#ifndef DEF_CD_@A7@
#define DEF_CD_@A7@
struct CD_@A7@ { s32 unk0; ~CD_@A7@(); };
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
    CD_@A5@ a[8];
    CD_@A6@ m960;
    u8 pad[0x28];
    CD_@A7@ m98c;
};
C_@A0@::~C_@A0@() {
    func_@A2@(D_@A3@);
    D_@A4@ = 0;
}
