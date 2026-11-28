// Family template: o = *(self+@N0@) (vptr at +0x1C, slot 34 returns a pointer); return ((f32*)p)[N1/4] i.e.
// *(f32*)((u8*)o->unk_v34() + @N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19R_@SELF@ { u8 unk[@N1@]; f32 val; };
struct W19T_@SELF@ {
    u32 unk[7];
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    virtual void unk_v13();
    virtual void unk_v14();
    virtual void unk_v15();
    virtual void unk_v16();
    virtual void unk_v17();
    virtual void unk_v18();
    virtual void unk_v19();
    virtual void unk_v20();
    virtual void unk_v21();
    virtual void unk_v22();
    virtual void unk_v23();
    virtual void unk_v24();
    virtual void unk_v25();
    virtual void unk_v26();
    virtual void unk_v27();
    virtual void unk_v28();
    virtual void unk_v29();
    virtual void unk_v30();
    virtual void unk_v31();
    virtual void unk_v32();
    virtual void unk_v33();
    virtual W19R_@SELF@* unk_v34();
};
extern "C" f32 func_@SELF@(u8* self) {
    return (*(W19T_@SELF@**)(self + @N0@))->unk_v34()->val;
}
