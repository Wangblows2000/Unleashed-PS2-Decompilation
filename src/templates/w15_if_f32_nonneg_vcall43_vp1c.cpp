// Family template: unless the float at +@N0@ is negative, calls virtual slot 43 (vtable offset 0xB4) of the
// object itself (vptr at +0x1C after a 0x1C-byte non-polymorphic base, as in the enemy classes).
// Hand-written from ENM_DAY 0x008D1E60. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W15NpBase1C { u8 pad[0x1C]; };
struct W15V43 : W15NpBase1C {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43();
};
extern "C" void func_@SELF@(W15V43* self) {
    if (*(f32*)((u8*)self + @N0@) < 0.0f) return;
    self->v43();
}
