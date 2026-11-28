// Family template: o = func_00164070(); virtual slot 26 of o (vptr +0x1C) with (0.2f, @N0@, 0, 0);
// t = func_@A0@(o + @N1@, o + @N2@) (C_@A4@ by value); o->word@N3@ += func_@A2@(o, o->word@N3@,
// func_@A1@(o, &t), 0x8000); func_@A3@(o). Seed ENM_DAY 0x00904630. Names UNKNOWN.
// C_@A4@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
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
struct W15NpBase1C_@SELF@ { u8 pad[0x1C]; };
struct W15Enemy_@SELF@ : W15NpBase1C_@SELF@ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(f32 t, s32 a, s32 b, s32 c);
};
extern "C" W15Enemy_@SELF@* func_00164070();
extern "C" C_@A4@ func_@A0@(void* a, void* b);
extern "C" s32 func_@A1@(void* o, C_@A4@* v);
extern "C" s32 func_@A2@(void* o, s32 cur, s32 target, s32 step);
extern "C" void func_@A3@(void* o);
struct W15Acc_@SELF@ { u8 pad[@N3@]; s32 w; };
extern "C" void func_@SELF@() {
    W15Enemy_@SELF@* o = func_00164070();
    o->v26(0.2f, @N0@, 0, 0);
    C_@A4@ t = func_@A0@((u8*)o + @N1@, (u8*)o + @N2@);
    W15Acc_@SELF@* a = (W15Acc_@SELF@*)o;
    a->w += func_@A2@(o, a->w, func_@A1@(o, &t), 0x8000);
    func_@A3@(o);
}
