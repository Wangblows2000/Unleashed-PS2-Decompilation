// Family template: o = func_@A0@(self); o->vslot26(5, 0, 0, 0.2f); C t = func_@A1@(o+N0, o+N1); r = func_@A2@(o, t); v = func_@A3@(o, o->wN2, r, 0x8000); o->wN2 += v; func_@A4@(o); func_@A5@(o+N3, o+N4) (name assign, discarded); o->wN5 = 0; func_@A0@(self)->wN6 = 1; func_@A7@(o, 0).
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A6@ {
    u32 unk0[3];
    virtual ~C_@A6@() {}
    virtual void unk_v1();
};
struct W22Base_@SELF@ { u8 unk0[0x1C]; };
struct W22O_@SELF@ : W22Base_@SELF@ {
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
    virtual void unk_v26(s32 a, s32 b, s32 c, f32 d);
    u8 unk20[@N2@ - 0x20];
    s32 unkN2;
};
extern "C" W22O_@SELF@* func_@A0@(void* a);
extern "C" C_@A6@ func_@A1@(void* a, void* b);
extern "C" s32 func_@A2@(void* o, const C_@A6@& n);
extern "C" s32 func_@A3@(void* o, s32 a, s32 b, s32 c);
extern "C" void func_@A4@(void* o);
extern "C" C_@A6@ func_@A5@(void* dst, void* src);
extern "C" void func_@A7@(void* o, s32 a);
extern "C" void func_@SELF@(u8* self) {
    W22O_@SELF@* o = func_@A0@(self);
    o->unk_v26(5, 0, 0, 0.2f);
    C_@A6@ t = func_@A1@((u8*)o + @N0@, (u8*)o + @N1@);
    s32 r = func_@A2@(o, t);
    s32 v = func_@A3@(o, o->unkN2, r, 0x8000);
    o->unkN2 = o->unkN2 + v;
    func_@A4@(o);
    func_@A5@((u8*)o + @N3@, (u8*)o + @N4@);
    *(u32*)((u8*)o + @N5@) = 0;
    W22O_@SELF@* o2 = func_@A0@(self);
    *(u32*)((u8*)o2 + @N6@) = 1;
    func_@A7@(o, 0);
}
