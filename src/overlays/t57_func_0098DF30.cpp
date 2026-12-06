#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern "C" void func_002AFBD0(void* mgr, s32 h);
extern "C" void func_002AFA30(void* mgr, s32 h, void* m);
extern void* D_00873234;
extern s8 D_008743CC;
extern u8 D_0099FD80[];
extern u8 D_0099FD68[];
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_008743CC) {
            func_002AF3C0(D_0099FD80);
            __register_global_object(D_0099FD80, (void*)func_002AF400, D_0099FD68);
            D_008743CC = 1;
        }
        D_00873234 = D_0099FD80;
    }
    return D_00873234;
}
struct M { u8 b[0x40]; };
struct CVector_LANCER { f32 x, y, z; CVector_LANCER(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector_LANCER() {} };
struct R { u8 p[0xA0]; f32 fA0; f32 fA4; };
struct T0 { u8 p[0x1C]; };
struct T : T0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const void* v24();
    u8 p2[0x9D8 - 0x20]; R* r9D8;
};
struct S { u8 p[0x5C]; s32 w5C; };
extern "C" T* func_00164070(S*);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001F9F50(M*, s32);
extern "C" void func_001FA0B0(M*, const CVector_LANCER*);
extern "C" void func_0098DF30(S* s, s32 mode) {
    T* t = func_00164070(s);
    if (mode == 2) {
        if (s->w5C != -1) func_002AFBD0(Mgr(), s->w5C);
    } else {
        M m;
        func_001FA490(&m, t->v24());
        CVector_LANCER v(0.0f, t->r9D8->fA0, t->r9D8->fA4);
        func_001F9F50(&m, 0x8000);
        func_001FA0B0(&m, &v);
        if (mode == 0) {
            if (s->w5C == -1) func_002AFBD0(Mgr(), s->w5C);
            s->w5C = func_002AF780(Mgr(), 0xE3, &m, 0, 0);
        } else if (mode == 1) {
            if (s->w5C != -1) func_002AFA30(Mgr(), s->w5C, &m);
        }
    }
}
