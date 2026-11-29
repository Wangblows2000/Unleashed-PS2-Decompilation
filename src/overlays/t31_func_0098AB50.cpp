#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00874464;
extern u8 D_009A02A0[];
extern u8 D_009A0290[];
extern s32 D_0099D600[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AFBD0(void* m, s32 id);
}
static inline void* Mgr2() {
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
struct M { u8 b[0x40]; };
struct B { char p0[0x4D0]; u8 mtx[0x40]; char p1[0x594 - 0x510]; void* h594; char p2[0x133C - 0x598]; f32 x133C; };
extern "C" void func_0039CCF0(void*, s32, M*, void*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_002AFA30(void*, s32, M*);
struct S { B* owner; char p4[0x2C - 4]; f32 x2C, x30, x34, x38, x3C; char p40[8]; f32 x48, x4C; char p50[4]; f32 x54; s32 st; s32 id; f32 x60; s32 x64; u8 x68; u8 x69; };
extern "C" void func_0098AB50(S* s, f32 dt) {
    switch (s->st) {
    case 0:
        if (s->x48 >= 0.0f) {
            s->x54 += dt;
            if (s->x54 >= s->x48) {
                f32 f = s->owner->x133C;
                s->x30 = s->x2C;
                s->x34 = 0.0f;
                s->x38 = 0.0f;
                if (f > 0.0f) s->x3C = f;
                else { s->x3C = 0.0f; s->x2C = s->x34; }
                s->x54 = 0.0f;
                s->st = 1;
            }
        }
        break;
    case 1:
        if (s->x2C == s->x34) s->st = 2;
        break;
    case 2:
        if (!s->x69) {
            s->x54 += dt;
            if (s->x54 >= s->x4C) {
                f32 f = s->owner->x133C;
                s->x30 = s->x2C;
                s->x34 = 1.0f;
                s->x38 = 0.0f;
                if (f > 0.0f) s->x3C = f;
                else { s->x3C = 0.0f; s->x2C = s->x34; }
                s->x54 = 0.0f;
                s->st = 3;
            }
        }
        break;
    case 3:
        if (s->x2C == s->x34) s->st = 0;
        break;
    }
    if (s->id != -1) {
        s->x60 = dt;
        if (dt >= 1.0f) {
            func_002AFBD0(Mgr2(), s->id);
            s->id = -1;
        } else {
            M m;
            func_0039CCF0(s->owner->h594, D_0099D600[s->x64], &m, s->owner->mtx);
            func_001FA090(&m, 20.0f, 20.0f, 20.0f);
            func_002AFA30(Mgr2(), s->id, &m);
        }
    }
}
