// Family template: `C_@A0@ f(a, b) { C_@A0@ tmp; func_@A1@(&tmp, a, b); return tmp; }` for a small polymorphic
// value class (default constructor body func_@A3@(this), vptr at +0xC, inline destructor that only restores the vptr) whose inline
// copy constructor stores the vptr and calls func_@A2@(this, &src). Returned through the hidden pointer.
// Names unknown (func_@A1@ e.g. identity/reset, func_@A2@ the out-of-line copy body).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_RVAL2_@A0@_@A3@
#define DEF_W12_RVAL2_@A0@_@A3@
class C_@A0@;
extern "C" void func_@A2@(C_@A0@* dst, const C_@A0@* src);
extern "C" void func_@A3@(C_@A0@* self);
class C_@A0@ {
public:
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_@A0@() { func_@A3@(this); }
    C_@A0@(const C_@A0@& o) { func_@A2@(this, &o); }
    virtual ~C_@A0@() {}
    virtual void unk_key();
};
#endif
extern "C" void func_@A1@(C_@A0@* m, void* a, void* b);
extern "C" C_@A0@ func_@SELF@(void* a, void* b) {
    C_@A0@ tmp;
    func_@A1@(&tmp, a, b);
    return tmp;
}
