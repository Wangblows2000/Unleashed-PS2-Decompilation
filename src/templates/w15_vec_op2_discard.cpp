// Family template: func_@A0@(this + @N0@, v) and func_@A0@(this + @N1@, v) with the C_@A1@ results
// discarded. Seed ENM_DAY 0x0091AB30. Names UNKNOWN.
// C_@A1@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A1@(const C_@A1@& o);
    virtual ~C_@A1@() {}
};
#endif
extern "C" C_@A1@ func_@A0@(void* dst, const C_@A1@& src);
extern "C" void func_@SELF@(u8* s, const C_@A1@& v) {
    func_@A0@(s + @N0@, v);
    func_@A0@(s + @N1@, v);
}
