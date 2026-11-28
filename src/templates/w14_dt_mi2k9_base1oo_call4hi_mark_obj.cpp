// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A2@ (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body:
// func_@A1@(this, (@N3@ << 16) | @N2@, 1, handle at +@N0@); handle = -1; if the object pointer at +@N1@ is set and bit 0
// of its u16 at +4 (inline accessors) is clear, set it. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A1@(void* self, s32 id, s32 a, s32 handle);
struct UnkObj_@SELF@ {
    u32 unk0;
    u16 flags;
    bool IsDead() const { return flags & 1; }
    void Kill() { flags |= 1; }
};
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
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A2@();
};
#endif
struct C_@A0@ : CD_@A2@ {
    u8 pad0[@N0@ - 0x4C];
    s32 handle;
    u8 pad1[@N1@ - @N0@ - 4];
    UnkObj_@SELF@* obj;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A1@(this, (@N3@ << 16) | @N2@, 1, handle);
    handle = -1;
    if (obj) {
        if (!obj->IsDead()) {
            obj->Kill();
        }
    }
}
