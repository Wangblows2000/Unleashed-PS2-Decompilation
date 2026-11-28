// Family template: o = func_00164070(); func_@A0@(o + @N0@, o + @N1@); o->float@N2@ += 6 + rand() % 10;
// this->float@N3@ = 5 + rand() % 20; this->float@N4@ = 5 + rand() % 20 (rand = func_@A1@); this->word@N5@ = 0;
// then virtual slot 30 of o (vptr +0x1C). Seed ENM_DAY 0x008E5810. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W15NpBase1C_@SELF@ { u8 pad[0x1C]; };
struct W15Enemy_@SELF@ : W15NpBase1C_@SELF@ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30();
};
extern "C" W15Enemy_@SELF@* func_00164070();
extern "C" void func_@A0@(void* a, void* b);
extern "C" s32 func_@A1@();
extern "C" void func_@SELF@(u8* s) {
    W15Enemy_@SELF@* o = func_00164070();
    func_@A0@((u8*)o + @N0@, (u8*)o + @N1@);
    *(f32*)((u8*)o + @N2@) += 6.0f + (f32)(func_@A1@() % 10);
    *(f32*)(s + @N3@) = 5.0f + (f32)(func_@A1@() % 20);
    *(f32*)(s + @N4@) = 5.0f + (f32)(func_@A1@() % 20);
    *(s32*)(s + @N5@) = 0;
    o->v30();
}
