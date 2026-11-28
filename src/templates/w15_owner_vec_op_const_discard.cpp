// Family template: func_@A0@(owner + @N0@, D_@A1@) with owner = func_00164070(); the C_@A2@ vector returned
// by value is discarded (trivially destroyed; vptr at +0xC). Seed ENM_DAY 0x009340F0. Names UNKNOWN.
// C_@A2@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A2@(const C_@A2@& o);
    virtual ~C_@A2@() {}
};
#endif
extern "C" u8* func_00164070();
extern "C" C_@A2@ func_@A0@(void* dst, const C_@A2@& src);
extern "C" const C_@A2@ D_@A1@;
extern "C" void func_@SELF@() {
    func_@A0@(func_00164070() + @N0@, D_@A1@);
}
