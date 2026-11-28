// Family template: o = func_00164070(); virtual slot 26 of o (vptr +0x1C) with (0.2f, 0, 1, 0);
// this->float@N0@ = 2.0f / o->float@N1@, then scaled by the gp float D_@A0@; this->word@N2@ = 0;
// func_@A1@(o, @N3@). Seed ENM_DAY 0x0092EA40. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W15NpBase1C_@SELF@ { u8 pad[0x1C]; };
struct W15Enemy_@SELF@ : W15NpBase1C_@SELF@ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(f32 t, s32 a, s32 b, s32 c);
};
extern "C" W15Enemy_@SELF@* func_00164070();
extern "C" f32 D_@A0@;
extern "C" void func_@A1@(W15Enemy_@SELF@* o, s32 a);
extern "C" void func_@SELF@(u8* s) {
    W15Enemy_@SELF@* o = func_00164070();
    o->v26(0.2f, 0, 1, 0);
    *(f32*)(s + @N0@) = 2.0f / *(f32*)((u8*)o + @N1@);
    *(f32*)(s + @N0@) = *(f32*)(s + @N0@) * D_@A0@;
    *(s32*)(s + @N2@) = 0;
    func_@A1@(o, @N3@);
}
