#include "common.h"
struct M { char b[0x40]; };
struct Ent {
    char p0[0x2C];
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    char p1[0x68 - 0x40];
    u8 b68;
    u8 b69;
    u8 b6A;
    u8 b6B;
};
class UnkVirtO_009900F0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void v26(s32, s32, s32, f32);
};
class O : public UnkVirtO_009900F0 {
public:
    char p1[0x4D0 - 0x20];
    char u4D0[0x594 - 0x4D0];
    void* u594;
    char p2[0xD30 - 0x598];
    Ent ents[7];
    char p3[0x135C - 0xD30 - 7 * 0x6C];
    u32 u135C;
    char p4[0x5A00 - 0x1360];
    s32 state;
    char p5[0x5A0C - 0x5A04];
    f32 f5A0C;
    char p6[0x5A28 - 0x5A10];
    s32 u5A28;
    s32 u5A2C;
};
struct T { char p0[0x5C]; O* o; s32 u60; f32 f64; s32 u68; u8 b6C; s32 u70; s32 u74; s32 u78; s32 u7C; s32 u80; s32 u84; };
struct Obj8 { u8 b[8]; };
extern "C" {
extern Obj8* D_00873234;
extern s8 D_00874464;
extern Obj8 D_009A02A0[];
extern u8 D_009A0290[];
extern char D_0099DA30[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
O* func_00164070(T*);
}
inline Obj8* GetInst_009900F0() {
    if (!D_00873234) {
        if (!D_00874464) {
            func_002AF3C0(D_009A02A0);
            func_00539F80(D_009A02A0, (void*)func_002AF400, D_009A0290);
            D_00874464 = 1;
        }
        D_00873234 = D_009A02A0;
    }
    return D_00873234;
}
struct CMessage_GAIA_2ND {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct Message_MsgSSoIsChipTalkPlay : CMessage_GAIA_2ND {
    s32 i10;
    u8 b14;
    Message_MsgSSoIsChipTalkPlay(s32 v) : i10(v) {}
    virtual ~Message_MsgSSoIsChipTalkPlay() {}
};
struct C_0086EB80 : CMessage_GAIA_2ND {
    s32 i10;
    u8 b14;
    C_0086EB80(s32 v, u8 w) : i10(v), b14(w) {}
    virtual ~C_0086EB80() {}
};
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_009900F0 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14) V8(15)
    V8(16) V8(17) V8(18) V8(19)
    virtual void v160(); virtual void v161();
    virtual void v162(CMessage_GAIA_2ND*);
    virtual void v163(CMessage_GAIA_2ND*);
};
extern "C" void* D_00872F48;
extern "C" UnkVirt_009900F0* func_001ED790(void*, s32, s32);
extern "C" void func_002AFC50(Obj8*, s32);
extern "C" void* func_0042D1F0();
extern "C" void func_0042D560(void*, s32);
extern "C" void BossDarkGaiaSecond_CStateAtk8_vfunc04_GAIA_2ND(T* t) {
    t->o = func_00164070(t);
    t->o->v26(0xA, 0, 0, 0.2f);
    t->o->f5A0C = 1.0f;
    t->o->state = 0;
    t->u74 = 0;
    t->u84 = -1;
    t->u80 = -1;
    t->u68 = 0;
    t->b6C = 0;
    t->o->u5A2C = 0;
    t->o->u5A28 = 0;
    t->u70 = 0;
    if (t->u78 != -1) {
        func_002AFC50(GetInst_009900F0(), t->u78);
        t->u78 = -1;
    }
    t->u7C = 0;
    UnkVirt_009900F0* p = func_001ED790(D_00872F48, 0, 0);
    Message_MsgSSoIsChipTalkPlay a(1);
    p->v162(&a);
    if (!a.b14) {
        func_0042D560(func_0042D1F0(), 0x50);
        C_0086EB80 b(1, 1);
        p->v163(&b);
    }
}
