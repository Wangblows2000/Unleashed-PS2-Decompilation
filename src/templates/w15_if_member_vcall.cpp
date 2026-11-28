// Family template: if the object pointer at +@N0@ is set, calls its virtual function in slot 9 (vtable offset
// 0x2C, vptr at +0 of the pointee). Hand-written from ENM_DAY 0x0092CAC0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W15VObj9 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); };
extern "C" void func_@SELF@(u8* self) {
    W15VObj9* o = *(W15VObj9**)(self + @N0@);
    if (o) o->v9();
}
