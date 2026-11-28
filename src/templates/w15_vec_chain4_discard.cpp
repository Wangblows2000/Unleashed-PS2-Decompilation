// Family template: func_@A0@(this + @N0@, this, 2, D_@A1@, 0x10003E8); then
// func_@A4@(this + @N2@, func_@A4@(this + @N1@, func_@A3@(func_@A2@(this), D_@A5@))) with every C_@A6@
// result a temporary (final result discarded). Seed ENM_DAY 0x00938DC0. Names UNKNOWN.
// C_@A6@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A6@
#define DEF_C_@A6@
struct C_@A6@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A6@(const C_@A6@& o);
    virtual ~C_@A6@() {}
};
#endif
extern "C" void func_@A0@(void* a, void* s, s32 n, void* d, s32 f);
extern "C" u8 D_@A1@[];
extern "C" C_@A6@ func_@A2@(void* s);
extern "C" C_@A6@ func_@A3@(const C_@A6@& a, const C_@A6@& b);
extern "C" C_@A6@ func_@A4@(void* dst, const C_@A6@& v);
extern "C" const C_@A6@ D_@A5@;
extern "C" void func_@SELF@(u8* s) {
    func_@A0@(s + @N0@, s, 2, D_@A1@, 0x10003E8);
    func_@A4@(s + @N2@, func_@A4@(s + @N1@, func_@A3@(func_@A2@(s), D_@A5@)));
}
