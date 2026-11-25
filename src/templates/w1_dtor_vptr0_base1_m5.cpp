// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : C_@A1@ (vtable @A1@, inline destructor),
// vptr at +0x0. The base owns five member objects (at @N0@, @N1@, @N2@, @N3@, @N4@) whose destructors are out of
// line (CD_<address>, called with flags -1 in reverse declaration order). Member sizes are unknown: each member
// is modelled as 4 bytes with explicit padding. Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ { s32 unk0; ~CD_@A2@(); };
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
struct CD_@A5@ { s32 unk0; ~CD_@A5@(); };
#endif
#ifndef DEF_CD_@A6@
#define DEF_CD_@A6@
struct CD_@A6@ { s32 unk0; ~CD_@A6@(); };
#endif
struct C_@A1@ {
    virtual ~C_@A1@() {}
#if @N0@ - 4 > 0
    u8 pad0[@N0@ - 4];
#endif
    CD_@A6@ m0;
#if @N1@ - @N0@ - 4 > 0
    u8 pad1[@N1@ - @N0@ - 4];
#endif
    CD_@A5@ m1;
#if @N2@ - @N1@ - 4 > 0
    u8 pad2[@N2@ - @N1@ - 4];
#endif
    CD_@A4@ m2;
#if @N3@ - @N2@ - 4 > 0
    u8 pad3[@N3@ - @N2@ - 4];
#endif
    CD_@A3@ m3;
#if @N4@ - @N3@ - 4 > 0
    u8 pad4[@N4@ - @N3@ - 4];
#endif
    CD_@A2@ m4;
};
struct C_@A0@ : C_@A1@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
