// Family template: o = func_00164070(); virtual slots 26 (0.2f, @N0@, 0, 0) and 31 (D_@A0@) of o (vptr +0x1C);
// func_@A1@(o + @N1@, D_@A2@) (vector result discarded); t = func_@A3@(o + @N2@, o + @N3@);
// o->word@N4@ += func_@A5@(o, o->word@N4@, func_@A4@(o, &t), 0x8000); func_@A6@(o). Seed ENM_DAY 0x008FE8C0.
// Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A7@_C3
#define DEF_C_@A7@_C3
struct C_@A7@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A7@() {}
    C_@A7@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    C_@A7@(const C_@A7@& o);
    virtual ~C_@A7@() {}
};
#endif
// C_@A7@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
struct W15NpBase1C_@SELF@ { u8 pad[0x1C]; };
struct W15Enemy_@SELF@ : W15NpBase1C_@SELF@ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(f32 t, s32 a, s32 b, s32 c); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(f32 a);
};
extern "C" W15Enemy_@SELF@* func_00164070();
extern "C" f32 D_@A0@[];
extern "C" C_@A7@ func_@A1@(void* dst, const C_@A7@& src);
extern "C" const C_@A7@ D_@A2@;
extern "C" C_@A7@ func_@A3@(void* a, void* b);
extern "C" s32 func_@A4@(void* o, C_@A7@* v);
extern "C" s32 func_@A5@(void* o, s32 cur, s32 target, s32 step);
extern "C" void func_@A6@(void* o);
struct W15Acc_@SELF@ { u8 pad[@N4@]; s32 w; };
extern "C" void func_@SELF@() {
    W15Enemy_@SELF@* o = func_00164070();
    o->v26(0.2f, @N0@, 0, 0);
    o->v31(D_@A0@[0]);
    func_@A1@((u8*)o + @N1@, D_@A2@);
    C_@A7@ t = func_@A3@((u8*)o + @N2@, (u8*)o + @N3@);
    W15Acc_@SELF@* a = (W15Acc_@SELF@*)o;
    a->w += func_@A5@(o, a->w, func_@A4@(o, &t), 0x8000);
    func_@A6@(o);
}
