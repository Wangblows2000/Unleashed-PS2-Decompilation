// Family template: virtual call slot 26 (vptr at +0x1C) passing the 8-byte pair {f32 arg, 0} by value. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19P_@SELF@ { f32 f; s32 z; };
struct W19C_@SELF@ {
    u32 d[7];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26(W19P_@SELF@ p);
};
extern "C" void func_@SELF@(W19C_@SELF@* o, f32 f) {
    W19P_@SELF@ p;
    p.f = f;
    p.z = 0;
    o->v26(p);
}
