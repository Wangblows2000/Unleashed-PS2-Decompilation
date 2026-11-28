// Family template: o = func_@A0@(self); func_@A1@(this+N0, *(C_@A2@*)(o+N1)); this->wN2 = 0; this->fN3 = o->ptrN4->fN5; o->vslot26(o->wN6 ? 0x14 : 8, 1, 0, 0.2f); func_@A0@(self)->wN7 = 1.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A2@ {
    u32 unk0[3];
    virtual ~C_@A2@() {}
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
};
extern "C" W22O_@SELF@* func_@A0@(void* a);
extern "C" C_@A2@ func_@A1@(void* dst, const C_@A2@& src);
extern "C" void func_@SELF@(u8* self) {
    W22O_@SELF@* o = func_@A0@(self);
    func_@A1@(self + @N0@, *(C_@A2@*)((u8*)o + @N1@));
    *(u32*)(self + @N2@) = 0;
    *(f32*)(self + @N3@) = *(f32*)(*(u8**)((u8*)o + @N4@) + @N5@);
    o->unk_v26(*(u32*)((u8*)o + @N6@) ? 0x14 : 8, 1, 0, 0.2f);
    W22O_@SELF@* o2 = func_@A0@(self);
    *(u32*)((u8*)o2 + @N7@) = 1;
}
