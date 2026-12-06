#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M { f32 m[16]; } __attribute__((aligned(16)));
struct Q { f32 q[4]; } __attribute__((aligned(16)));
struct B { char pad[0x80]; char m80[0x40]; };
struct O {
    char pad0[0xBC]; B* fBC;
    char padC0[0x190 - 0xC0];
    f32 f190, f194, f198, f19C, f1A0, f1A4, f1A8, f1AC, f1B0;
};
extern "C" {
void func_000E1670(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0();
u32* func_000E1830(void* p, s32 a);
void func_001FA490(M*, void*);
C_0084A2C0 func_001F9D00(M*);
C_0084A2C0 func_001F9CF0(M*);
C_0084A2C0 func_001F9C80(M*);
Q func_001F8AC0(C_0084A2C0*, s32);
void func_001FA1B0(M*, Q*);
C_0084A2C0 func_0016FF70(C_0084A2C0*);
void Vec3_Normalize(C_0084A2C0*);
extern u8 D_00874C40[]; extern u8 D_008802D0[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern f32 D_00872F4C;
extern f32 D_00872F50;
}
static inline f32 mulf(f32 a, f32 b) { return a * b; }
extern "C" void func_001EF530(O* self) {
    M m;
    func_001FA490(&m, self->fBC->m80);
    C_0084A2C0 pos = func_001F9D00(&m);
    C_0084A2C0 a = func_001F9CF0(&m);
    C_0084A2C0 b = func_001F9C80(&m);
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_008802D0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    u32 btn = *func_000E1830(D_00872CC0, 0);
    if (btn & 0x800) {
        D_00872F4C += 1.0f;
    } else if (btn & 0x100) {
        D_00872F4C -= 1.0f;
    } else if (btn & 0x80) {
        D_00872F50 -= 0.300000011920928955078125f;
        if (D_00872F50 < 3.0f) D_00872F50 = 3.0f;
    } else if (btn & 0x10) {
        D_00872F50 += 0.300000011920928955078125f;
        if (!(D_00872F50 <= 40.0f)) D_00872F50 = 40.0f;
    } else if (btn & 0x02000000) {
        D_00872F4C = 0.0f;
        D_00872F50 = 3.0f;
    }
    f32 h = 1.0f + 9.0f * ((D_00872F50 - 3.0f) / 37.0f);
    M m2;
    func_001FA1B0(&m2, &func_001F8AC0(&a, (s32)(182.04443359375f * D_00872F4C)));
    C_0084A2C0 r = func_0016FF70(&func_001F9C80(&m2));
    Vec3_Normalize(&r);
    self->f190 = pos.x + r.x * D_00872F50;
    self->f194 = pos.y + h;
    self->f198 = pos.z + r.z * D_00872F50;
    self->f19C = 0.0f;
    self->f1A0 = 1.0f;
    self->f1A4 = 0.0f;
    self->f1A8 = pos.x;
    self->f1AC = 1.2000000476837158203125f + pos.y;
    self->f1B0 = pos.z;
}
