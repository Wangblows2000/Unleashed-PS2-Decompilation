#include "common.h"
struct M918B20 { f32 m[16]; };
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948920[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 a, s32 b, s32 c, s32 d);
void func_002AFB80(void* m, s32 id, s32 a, s32 b);
void func_002AFA30(void* m, s32 id, const M918B20& s);
void func_002AFBD0(void* m, s32 id);
void func_001FA500(M918B20* m, const void* a, const void* b);
void func_001F9EC0(M918B20* m, s32 a);
void func_001FA090(M918B20* m, f32 x, f32 y, f32 z);
}
inline void* GetMgr918B20() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948920);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
struct O918B20 {
    u8 pad0[0x1F0];
    u8 v1F0[0x40];
    u8 v230[0x2F4 - 0x230];
    s32 i2F4;
    u8 pad2F8[4];
    s32 i2FC;
    f32 f300;
    f32 f304;
    u8 pad308[4];
    s32 i30C;
};
extern "C" void func_00918B20(O918B20* self) {
    if (self->f300 < self->f304) {
        if (self->i2F4) {
            self->i30C = func_002AF780(GetMgr918B20(), 0x68, 0, 0, 0);
            func_002AFB80(GetMgr918B20(), self->i30C, 0, 1);
            self->i2F4 = 0;
        }
        M918B20 m;
        func_001FA500(&m, self->v1F0, self->v230);
        func_001F9EC0(&m, -0x4000);
        func_001FA090(&m, 3.0f, 3.0f, 3.0f);
        func_002AFA30(GetMgr918B20(), self->i30C, m);
    } else {
        if (self->i30C >= 0) {
            func_002AFBD0(GetMgr918B20(), self->i30C);
            self->i30C = -1;
        }
        self->f300 = 0.0f;
        self->i2F4 = 1;
        self->i2FC = 1;
    }
}
