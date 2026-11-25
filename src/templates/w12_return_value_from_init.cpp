// Family template: `C_@A0@ f() { C_@A0@ tmp; func_@A1@(&tmp); return tmp; }` for a small polymorphic value
// class (three zero-initialised words, vptr at +0xC, inline destructor that only restores the vptr) whose inline
// copy constructor stores the vptr and calls func_@A2@(this, &src). Returned through the hidden pointer.
// Names unknown (func_@A1@ e.g. identity/reset, func_@A2@ the out-of-line copy body).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_RVAL_@A0@
#define DEF_W12_RVAL_@A0@
class C_@A0@;
extern "C" void func_@A2@(C_@A0@* dst, const C_@A0@* src);
class C_@A0@ {
public:
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_@A0@() { unk0 = unk4 = unk8 = 0; }
    C_@A0@(const C_@A0@& o) { func_@A2@(this, &o); }
    virtual ~C_@A0@() {}
    virtual void unk_key();
};
#endif
extern "C" void func_@A1@(C_@A0@* m);
extern "C" C_@A0@ func_@SELF@() {
    C_@A0@ tmp;
    func_@A1@(&tmp);
    return tmp;
}
