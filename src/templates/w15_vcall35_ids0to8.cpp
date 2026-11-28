// Family template: local s32 ids[9] = {0, ..., 8} (copied from data), then virtual slot 35 (vptr at +0x1C) with
// (x, ids, 9, D_@A0@). Seed ENM_DAY 0x00931CF0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W15NpBase1C_@SELF@ { u8 pad[0x1C]; };
struct W15Enemy_@SELF@ : W15NpBase1C_@SELF@ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(s32 x, s32* ids, s32 n, void* p);
};
extern "C" u8 D_@A0@[];
extern "C" void func_@SELF@(W15Enemy_@SELF@* s, s32 x) {
    s32 ids[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    s->v35(x, ids, 9, D_@A0@);
}
