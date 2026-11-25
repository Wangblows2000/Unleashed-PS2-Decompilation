// Family template (generated from the parsed shape w1_auto_v_c1_vc1_vc1_vc1_vc1_ob_200): MW C++ virtual destructor.
// Classes are placeholders named C_<vtable address> (inline destructors) or CD_<destructor address> (out of
// line). Member offsets are @N@ integers; member sizes are unknown and modelled with u8 padding.
// Deleting path calls operator delete (__dl__FPv). funcs called with this are address-named externs.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A6@(void* self);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
#if @N0@ > 0
    u8 unk0[@N0@];
#endif
    virtual ~CD_@A1@();
};
#endif
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ {
#if @N2@ - @N1@ > 0
    u8 unk0[@N2@ - @N1@];
#endif
    virtual ~C_@A2@() {}
};
#endif
#ifndef DEF_C_@A3@
#define DEF_C_@A3@
struct C_@A3@ {
#if @N4@ - @N3@ > 0
    u8 unk0[@N4@ - @N3@];
#endif
    virtual ~C_@A3@() {}
};
#endif
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
#if @N6@ - @N5@ > 0
    u8 unk0[@N6@ - @N5@];
#endif
    virtual ~C_@A4@() {}
};
#endif
#ifndef DEF_C_@A5@
#define DEF_C_@A5@
struct C_@A5@ {
#if @N8@ - @N7@ > 0
    u8 unk0[@N8@ - @N7@];
#endif
    virtual ~C_@A5@() {}
};
#endif
struct C_@A0@ : CD_@A1@ {
    virtual ~C_@A0@();
#if @N1@ - (@N0@ + 4) > 0
    u8 pad0[@N1@ - (@N0@ + 4)];
#endif
    C_@A2@ m1;
#if @N3@ - (@N2@ + 4) > 0
    u8 pad1[@N3@ - (@N2@ + 4)];
#endif
    C_@A3@ m2;
#if @N5@ - (@N4@ + 4) > 0
    u8 pad2[@N5@ - (@N4@ + 4)];
#endif
    C_@A4@ m3;
#if @N7@ - (@N6@ + 4) > 0
    u8 pad3[@N7@ - (@N6@ + 4)];
#endif
    C_@A5@ m4;
};
C_@A0@::~C_@A0@() {
    func_@A6@(this);
}
