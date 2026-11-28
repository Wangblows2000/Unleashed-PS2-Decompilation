// Family template: func_@A0@(this + @N0@, this, 2, D_@A1@, 0x10003E8); func_@A3@(this + @N2@,
// func_@A3@(this + @N1@, func_@A2@(this))) (vector temporaries, result discarded); then sound 0x82DAE at the
// position of the matrix at +@N3@: func_@A5@(0x82DAE, func_@A4@(this + @N3@), 0, 0, 500.0f).
// Seed ENM_DAY 0x0091A190. Names UNKNOWN.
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
// C_@A6@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
extern "C" void func_@A0@(void* a, void* s, s32 n, void* d, s32 f);
extern "C" u8 D_@A1@[];
extern "C" C_@A6@ func_@A2@(void* s);
extern "C" C_@A6@ func_@A3@(void* dst, const C_@A6@& v);
extern "C" C_@A6@ func_@A4@(void* m);
extern "C" void func_@A5@(s32 id, const C_@A6@& pos, s32 a, s32 b, f32 r);
extern "C" void func_@SELF@(u8* s) {
    func_@A0@(s + @N0@, s, 2, D_@A1@, 0x10003E8);
    func_@A3@(s + @N2@, func_@A3@(s + @N1@, func_@A2@(s)));
    func_@A5@(0x82DAE, func_@A4@(s + @N3@), 0, 0, 500.0f);
}
