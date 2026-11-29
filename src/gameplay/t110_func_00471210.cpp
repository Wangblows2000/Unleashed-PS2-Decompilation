#include "common.h"
struct V3 { s32 w[3]; };
struct E { V3 a; V3 b; };
struct R { u32 v; };
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(s32, f32, s32, s32); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(f32);
};
class P : public B {
public:
    char pad1[0x364 - 0x20];
    f32 f364;
    char pad2[0x568 - 0x368];
    u8 b568;
    char pad3[3];
    u8 b56C;
    char pad4[0x5AC - 0x56D];
    s32 i5AC;
    char pad5[0x5BA - 0x5B0];
    char f5BA[0x64D - 0x5BA];
    u8 b64D;
    char pad6[0x68C - 0x64E];
    E* tab;
    char pad7[0x6A4 - 0x690];
    f32 f6A4;
    f32 f6A8;
};
struct S {
    char pad[0x5C];
    V3 v5C;
    V3 v68;
    s32 i74;
    s32 i78;
    s32 i7C;
    s32 i80;
    u8 b84;
};
extern "C" P* func_00164070();
extern "C" R func_002F3800(void*, s32);
extern "C" void func_00474B70(P*, V3*);
extern "C" void func_00475500(P*, s32, s32);
extern s32 D_008737E4;
extern "C" s32 D_007FD250[];
extern "C" void func_00471210(S* s) {
    P* p = func_00164070();
    s->b84 = p->b56C;
    E* e = &p->tab[s->b84];
    s->v5C = e->a;
    s->v68 = e->b;
    p->i5AC = 0;
    D_008737E4 = 0;
    R r = func_002F3800(p->f5BA, 0);
    if (p->b64D) {
        p->v26(D_007FD250[p->b568], 0.3f, 0, 0);
        p->v30(p->f6A8);
        p->f364 = p->f6A4;
        p->b64D = 0;
    } else {
        p->v26(D_007FD250[p->b568], 0.3f, 0, 0);
        func_00474B70(p, &s->v5C);
    }
    if (s->b84 == 2) {
        func_00475500(p, 6, 0);
        func_00475500(p, 7, 0);
    }
    s32 a[3] = {0x26, 0x26, 0x3A};
    s->i78 = a[s->b84];
    s->i7C = 0;
    s->i74 = (s32)*(f32*)&s->v68;
    s32 b[3] = {2, 4, 5};
    s->i80 = b[s->b84];
}
