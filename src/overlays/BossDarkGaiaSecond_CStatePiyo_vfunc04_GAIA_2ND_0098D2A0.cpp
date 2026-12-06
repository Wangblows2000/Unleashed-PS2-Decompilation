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
class UnkVirtO_0098D2A0 {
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
class O : public UnkVirtO_0098D2A0 {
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
};
struct T { char p0[0x5C]; O* o; s32 u60; f32 f64; s32 u68; s32 u6C; s32 u70; };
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
void func_0039CCF0(void*, const char*, M*, void*);
void func_001FA090(M*, f32, f32, f32);
s32 func_002AF780(Obj8*, s32, M*, O*, s32);
}
inline Obj8* GetInst_0098D2A0() {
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
extern "C" void BossDarkGaiaSecond_CStatePiyo_vfunc04_GAIA_2ND(T* t) {
    t->o = func_00164070(t);
    t->u6C = -1;
    t->u70 = -1;
    M m;
    func_0039CCF0(t->o->u594, D_0099DA30, &m, t->o->u4D0);
    func_001FA090(&m, 10.0f, 10.0f, 10.0f);
    t->u68 = func_002AF780(GetInst_0098D2A0(), 0xF5, &m, t->o, 0);
    for (u32 j = 0; j < 7; j++) {
        Ent* e = &t->o->ents[j];
        if (!e->b69) {
            e->b6A = 1;
            e->f30 = e->f2C;
            e->f34 = 1.0f;
            e->f38 = 0.0f;
            e->f3C = 0.0f;
            e->f2C = e->f34;
        }
    }
    t->o->state = 0;
    t->o->v26(0x19, 1, 0, 0.2f);
    t->o->f5A0C = 1.0f;
    t->f64 = t->o->u135C;
    t->u60 = 0;
}
