// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A8@ (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body: shared-flag
// release (u8 flag at +@N0@; global count D_@A1@; func_@A4@(&D_@A2@) when it reaches zero; global u8 D_@A3@
// cleared; flag cleared). Members: +@N1@ of class C_@A6@ (vptr +0, inline empty destructor) : CD_@A7@ (out of
// line, flags 0) and +@N2@ of class CD_@A5@ (out of line, flags -1); array at +@N3@ of 3 x 16-byte CD_@A9@ (out of line, __destroy_arr). Class names are placeholders.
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
#ifndef DEF_CD_@A8@
#define DEF_CD_@A8@
struct CD_@A8@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A8@();
};
#endif
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ {
    u32 unk0;
    ~CD_@A5@();
};
#endif
#ifndef DEF_CD_@A9@
#define DEF_CD_@A9@
struct CD_@A9@ {
    u8 unk0[16];
    ~CD_@A9@();
};
#endif
#ifndef DEF_CD_@A7@
#define DEF_CD_@A7@
struct CD_@A7@ {
    virtual ~CD_@A7@();
};
#endif
#ifndef DEF_C_@A6@
#define DEF_C_@A6@
struct C_@A6@ : CD_@A7@ {
    virtual ~C_@A6@() {}
};
#endif
struct C_@A0@ : CD_@A8@ {
    u8 pad0[@N0@ - 0x4C];
    u8 flag;
    u8 pad1[@N1@ - @N0@ - 1];
    C_@A6@ m;
    u8 pad2[@N2@ - @N1@ - 4];
    CD_@A5@ m2;
    u8 pad3[@N3@ - @N2@ - 4];
    CD_@A9@ arr[3];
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
