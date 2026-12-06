#include "common.h"
struct M { u8 b[0x40]; };
struct G { u8 p0[0x34]; s32 u34; u8 p38[0x40 - 0x38]; M u40; u8 p80[0x120 - 0x80]; M u120; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874350;
extern u8 D_009A6450[];
extern u8 D_009A68D0[];
extern s32 D_009A37D8[];
extern G* D_00872F48;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_002AFA30(void* m, s32 id, void* mat);
void func_002AFC50(void* m, s32 id);
void func_001ECC90(G* p, s32 a);
void func_001FA490(void* d, const void* s);
f32 func_001F7DE0();
void func_001EE310(G* p, f32 v);
}
static inline void* Mgr2() {
    if (!D_00873234) {
        if (!D_00874350) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A68D0);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
struct P { u8 p0[0x110]; f32 f110; };
class S {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28();
    u8 p20[0xCC - 0x20]; f32 uCC; u8 pD0[0x594 - 0xD0]; P* u594; u8 p598[0xA04 - 0x598]; s32 uA04;
    u8 pA08[0x1074 - 0xA08]; s32 u1074; u8 p1078[0x10C4 - 0x1078]; s32 u10C4;
};
struct T { u8 p0[0x5C]; f32 f5C; };
extern "C" S* func_00164070(T* t);
extern "C" f32 func_001640A0(T* t);
extern "C" void func_00987980(S* s, s32 a, M* m);
extern "C" s32 func_0098D780(S* s, s32 a, s32 b, s32 c);
extern "C" void func_009862B0(S* s, s32 a);
extern "C" void func_00986430(S* s);
extern "C" void BossMoray_CStateDie_vfunc05_MORAY(T* t) {
    S* s = func_00164070(t);
    M m;
    func_00987980(s, D_009A37D8[0], &m);
    func_002AFA30(Mgr2(), s->u1074, &m);
    if (s->u594->f110 > 84.0f) s->uCC = func_001640A0(t) / 2.0f;
    if (s->v28()) {
        if (s->u1074 != -1) {
            t->f5C += func_001640A0(t);
            if (t->f5C > 60.0f) {
                func_002AFC50(Mgr2(), s->u1074);
                func_0098D780(s, 0x251FAE, 1, s->u10C4);
                s->u1074 = -1;
                s->uA04 = 3;
                func_009862B0(s, 0);
                M m2;
                func_001FA490(&m2, &D_00872F48->u120);
                G* g = D_00872F48;
                g->u34 = 1;
                func_001ECC90(g, 0);
                func_001FA490(&D_00872F48->u40, &m2);
                G* d = D_00872F48;
                func_001EE310(d, func_001F7DE0());
                func_00986430(s);
            }
        }
    }
}
