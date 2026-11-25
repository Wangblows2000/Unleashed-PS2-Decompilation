// Family template: `C_@A0@ f(Owner* o) { if (o->dirty byte at +N0) func_@A1@(o); return o->value at +N1; }`
// where C_@A0@ is the small polymorphic value class of w12_return_value_from_init (inline copy constructor:
// vptr store + func_@A2@(this, &src)). Returned through the hidden pointer. Names unknown.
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
extern "C" void func_@A1@(u8* o);
extern "C" C_@A0@ func_@SELF@(u8* o) {
    if (o[@N0@]) func_@A1@(o);
    return *(C_@A0@*)(o + @N1@);
}
