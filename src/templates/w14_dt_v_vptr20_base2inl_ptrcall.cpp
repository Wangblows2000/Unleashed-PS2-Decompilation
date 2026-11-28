// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr at +0x20 after its bases) with two
// non-polymorphic bases, each deriving (inline, empty) from a holder whose inline destructor calls func(this, p) when
// its pointer at +4 is set: UnkB1 at +0 (func_@A1@) and UnkB2 at +0x10 (func_@A2@). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A1@(void* self, void* p);
extern "C" void func_@A2@(void* self, void* p);
struct UnkH1_@SELF@ {
    u32 unk0;
    void* p;
    u8 unk8[8];
    ~UnkH1_@SELF@() {
        if (p) {
            func_@A1@(this, p);
        }
    }
};
struct UnkB1_@SELF@ : UnkH1_@SELF@ {
    ~UnkB1_@SELF@() {}
};
struct UnkH2_@SELF@ {
    u32 unk0;
    void* p;
    u8 unk8[8];
    ~UnkH2_@SELF@() {
        if (p) {
            func_@A2@(this, p);
        }
    }
};
struct UnkB2_@SELF@ : UnkH2_@SELF@ {
    ~UnkB2_@SELF@() {}
};
struct C_@A0@ : UnkB1_@SELF@, UnkB2_@SELF@ {
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {}
