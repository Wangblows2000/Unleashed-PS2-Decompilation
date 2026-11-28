// Family template: o = func_@A0@(self); o->vslot26(o->wN0 ? 0x19 : 0xA, 1, 0, 0.2f); this->fN1 = o->ptrN2->fN3; o2 = func_@A0@(self); o2->wN4 = 1; this->wN5 = (u8)!o->wN6.
// SYMBOL: func_@SELF@
#include "common.h"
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
};
extern "C" W22O_@SELF@* func_@A0@(void* a);
extern "C" void func_@SELF@(u8* self) {
    W22O_@SELF@* o = func_@A0@(self);
    o->unk_v26(*(u32*)((u8*)o + @N0@) ? 0x19 : 0xA, 1, 0, 0.2f);
    *(f32*)(self + @N1@) = *(f32*)(*(u8**)((u8*)o + @N2@) + @N3@);
    W22O_@SELF@* o2 = func_@A0@(self);
    *(u32*)((u8*)o2 + @N4@) = 1;
    *(u32*)(self + @N5@) = (u8)!*(u32*)((u8*)o + @N6@);
}
