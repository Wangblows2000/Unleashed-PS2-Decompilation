// Family template: o = func_00164070(); func_@A0@(o + @N0@, D_@A1@) (vector result discarded); virtual slot 26
// of o with (0.2f, 0, 1, 0); o->word@N1@ = 1; o->float@N2@ = 0.66f; this->word@N3@ = 0; this->float@N4@ = 0.8f,
// then scaled by the gp float D_@A2@; o->word@N5@ = o->word@N6@ = 0; func_@A3@(o, 2); this->word@N7@ = 0.
// Seed ENM_DAY 0x0092DFD0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A4@(const C_@A4@& o);
    virtual ~C_@A4@() {}
};
#endif
// C_@A4@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
struct W15NpBase1C_@SELF@ { u8 pad[0x1C]; };
struct W15Enemy_@SELF@ : W15NpBase1C_@SELF@ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(f32 t, s32 a, s32 b, s32 c);
};
extern "C" W15Enemy_@SELF@* func_00164070();
extern "C" C_@A4@ func_@A0@(void* dst, const C_@A4@& src);
extern "C" const C_@A4@ D_@A1@;
extern "C" f32 D_@A2@;
extern "C" void func_@A3@(W15Enemy_@SELF@* o, s32 a);
extern "C" void func_@SELF@(u8* s) {
    W15Enemy_@SELF@* o = func_00164070();
    func_@A0@((u8*)o + @N0@, D_@A1@);
    o->v26(0.2f, 0, 1, 0);
    *(s32*)((u8*)o + @N1@) = 1;
    *(f32*)((u8*)o + @N2@) = 0.66f;
    *(s32*)(s + @N3@) = 0;
    *(f32*)(s + @N4@) = 0.8f;
    *(f32*)(s + @N4@) = *(f32*)(s + @N4@) * D_@A2@;
    *(s32*)((u8*)o + @N5@) = 0;
    *(s32*)((u8*)o + @N6@) = 0;
    func_@A3@(o, 2);
    *(s32*)(s + @N7@) = 0;
}
