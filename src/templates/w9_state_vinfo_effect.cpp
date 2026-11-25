// Family template (TENTATIVE): owner = func_@A0@(state) (class with vptr at +0x1C); if owner->v53()->unk7C == 1 then
// { CC_@A1@ m(owner->v24()); func_@A2@(&m); }; owner->unkB40 = 0; func_@A3@(@N0@, owner + 0x520,
// owner->v53()->unk44, 0, (s8)owner->unkB06); if owner->unk9DC then func_@A4@(owner); set bit 0 of the halfword +4.
// Virtual slots 24 (vtable +0x68) and 53 (+0xDC). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Info {
    u8 unk0[0x44];
    u32 unk44;
    u8 unk48[0x34];
    s32 unk7C;
};
struct W9VObj {
    u8 unk0[4];
    u16 unk4;
    u8 unk6[0x16];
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
    virtual void* unk_v24();
    virtual void unk_v25();
    virtual void unk_v26();
    virtual void unk_v27();
    virtual void unk_v28();
    virtual void unk_v29();
    virtual void unk_v30();
    virtual void unk_v31();
    virtual void unk_v32();
    virtual void unk_v33();
    virtual void unk_v34();
    virtual void unk_v35();
    virtual void unk_v36();
    virtual void unk_v37();
    virtual void unk_v38();
    virtual void unk_v39();
    virtual void unk_v40();
    virtual void unk_v41();
    virtual void unk_v42();
    virtual void unk_v43();
    virtual void unk_v44();
    virtual void unk_v45();
    virtual void unk_v46();
    virtual void unk_v47();
    virtual void unk_v48();
    virtual void unk_v49();
    virtual void unk_v50();
    virtual void unk_v51();
    virtual void unk_v52();
    virtual W9Info* unk_v53();
    u8 unk20[0x500];
    u8 unk520[0x4BC];
    u32 unk9DC;
    u8 unk9E0[0x126];
    s8 unkB06;
    u8 unkB07[0x39];
    u32 unkB40;
};
struct CC_@A1@ {
    u32 unk0[16];
    CC_@A1@(void* src);
};
extern "C" {
W9VObj* func_@A0@(void* state);
void func_@A2@(CC_@A1@* m);
void func_@A3@(s32 id, void* pos, u32 a, s32 b, s32 c);
void func_@A4@(void* owner);
}
extern "C" void func_@SELF@(void* state) {
    W9VObj* o = func_@A0@(state);
    if (o->unk_v53()->unk7C == 1) {
        CC_@A1@ m(o->unk_v24());
        func_@A2@(&m);
    }
    o->unkB40 = 0;
    u32 v = o->unk_v53()->unk44;
    func_@A3@(@N0@, o->unk520, v, 0, o->unkB06);
    if (o->unk9DC) {
        func_@A4@(o);
    }
    o->unk4 |= 1;
}
