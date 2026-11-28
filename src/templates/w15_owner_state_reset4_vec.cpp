// Family template: o = func_00164070(); virtual slot 26 of o (vptr +0x1C) with (0.2f, @N0@, 0, 0);
// this->word@N1@/@N3@/@N4@ = 0, this->word@N5@ = -1; func_@A0@(o + @N2@, D_@A1@) (C_@A2@ result discarded).
// Seed ENM_DAY 0x008E52D0. Names UNKNOWN.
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
struct W15NpBase1C_@SELF@ { u8 pad[0x1C]; };
struct W15Enemy_@SELF@ : W15NpBase1C_@SELF@ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(f32 t, s32 a, s32 b, s32 c);
};
extern "C" W15Enemy_@SELF@* func_00164070();
extern "C" C_@A2@ func_@A0@(void* dst, const C_@A2@& src);
extern "C" const C_@A2@ D_@A1@;
extern "C" void func_@SELF@(u8* s) {
    W15Enemy_@SELF@* o = func_00164070();
    o->v26(0.2f, @N0@, 0, 0);
    *(s32*)(s + @N1@) = 0;
    *(s32*)(s + @N3@) = 0;
    *(s32*)(s + @N4@) = 0;
    *(s32*)(s + @N5@) = -1;
    func_@A0@((u8*)o + @N2@, D_@A1@);
}
