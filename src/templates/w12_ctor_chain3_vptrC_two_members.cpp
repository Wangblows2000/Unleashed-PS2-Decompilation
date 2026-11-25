// Family template: constructor of a three-level class chain whose vptr is at +0xC (data declared before the
// first virtual) (inline base constructors
// store vtables C_@A0@, C_@A1@, C_@A2@ in turn; the root clears the word at +0), followed by two members at
// +0x10 and +0x1C built by the out-of-line constructor CC_@A3@ from the two arguments; returns this.
// Classes are placeholders; real names unknown.
// SYMBOL: __ct__10C_@A2@FPvPv
#include "common.h"
#ifndef DEF_W12_CHAIN3C_@A2@
#define DEF_W12_CHAIN3C_@A2@
#ifndef DEF_W12_CC_@A3@
#define DEF_W12_CC_@A3@
class CC_@A3@ {
public:
    CC_@A3@(void* v);
    u32 unk0[3];
};
#endif
#ifndef DEF_W12_C_@A0@
#define DEF_W12_C_@A0@
class C_@A0@ {
public:
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_@A0@() : unk0(0) {}
    virtual void unk_key0();
};
#endif
#ifndef DEF_W12_C_@A1@
#define DEF_W12_C_@A1@
class C_@A1@ : public C_@A0@ {
public:
    C_@A1@() {}
    virtual void unk_key1();
};
#endif
class C_@A2@ : public C_@A1@ {
public:
    C_@A2@(void* a, void* b);
    virtual void unk_key2();
    CC_@A3@ m10;
    CC_@A3@ m1C;
};
#endif
C_@A2@::C_@A2@(void* a, void* b) : m10(a), m1C(b) {}
