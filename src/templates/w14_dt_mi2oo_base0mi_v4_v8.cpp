// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) with two bases whose destructors are out of
// line (flags 0): CD_@A1@ at +0 (itself with two polymorphic bases: UnkP at +0 with vptr +0 and UnkQ at +@N0@;
// size @N1@) and CD_@A2@ at +@N1@ (vptr at +@N2@ absolute). Primary sub-table 0x18 bytes (destructor + 3
// virtual functions), UnkQ sub-table 0x28 bytes (destructor + 7). No body. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct UnkP_@SELF@ {
    virtual ~UnkP_@SELF@();
    virtual void unk_p1();
    virtual void unk_p2();
    virtual void unk_p3();
    u8 unk_p[@N0@ - 4];
};
struct UnkQ_@SELF@ {
    virtual ~UnkQ_@SELF@();
    virtual void unk_q1();
    virtual void unk_q2();
    virtual void unk_q3();
    virtual void unk_q4();
    virtual void unk_q5();
    virtual void unk_q6();
    virtual void unk_q7();
    u8 unk_q[@N1@ - @N0@ - 4];
};
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
#if @N2@ - @N1@ > 0
    u8 unk0[@N2@ - @N1@];
#endif
    virtual ~CD_@A2@();
};
#endif
struct C_@A0@ : CD_@A1@, CD_@A2@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
