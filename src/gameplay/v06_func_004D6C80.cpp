#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
typedef CVector V;
extern "C" void func_001FA490(void* d, const void* s);
struct M { f32 m[16]; M(const M& o) { func_001FA490(this, &o); } M(); };
struct Q { f32 x, y, z, w; };
struct Mgr { char b[0x20]; };
struct W { u32 d[4]; };
extern Mgr D_0087C600;
extern W D_00898770;
extern Mgr* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF3C0(Mgr* m);
extern "C" void func_002AF400();
extern "C" void func_00539F80(Mgr* m, void (*d)(), W* b);
extern "C" void func_002AFA30(Mgr* m, s32 id, M* mat);
extern "C" void func_002AFAE0(Mgr* m, s32 id, s32 k);
inline Mgr* GetMgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_00898770);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}
struct P { char pad[0x4F0]; Q q; };
struct S { char pad0[0x4C]; u8 on; u8 dir; char pad1[2]; P* p; f32 t; s32 id; };
extern f32 D_00872780;
extern f32 D_00872784;
extern f32 D_00872788;
extern f32 D_0087278C;
extern f32 D_00873964;
extern "C" M D_007C2DE0;
extern "C" void func_004D6F90(P* p, const V& v);
extern "C" Q func_001F8AC0(const V& axis, s32 ang);
extern "C" M func_001FA410(const V& v);
extern "C" M func_001FA390(const V& v);
extern "C" void Matrix4_Multiply_InPlace(M* m, const M& r);
extern "C" void func_004D6C80(S* self, f32 dt) {
    if (self->on == 0) return;
    if (self->dir == 0) {
        f32 f = self->t + D_00872784 * dt;
        self->t = f;
        if (1.0f < f) self->t = 1.0f;
    } else {
        f32 f = self->t - D_00872784 * dt;
        self->t = f;
        if (f < 0.0f) self->t = 0.0f;
    }
    func_004D6F90(self->p, V(self->t, self->t, self->t));
    f32 a;
    if (self->dir == 0) {
        a = D_00872788 * (1.0f - self->t);
    } else {
        a = -1.0f * (D_00872788 * (1.0f - self->t));
    }
    self->p->q = func_001F8AC0(V(0.0f, 1.0f, 0.0f), (s32)(182.04445f * a));
    if (self->id == -1) return;
    M m(D_007C2DE0);
    Matrix4_Multiply_InPlace(&m, func_001FA410(V(0.0f, D_00872780 + D_00873964, 0.0f)));
    Matrix4_Multiply_InPlace(&m, func_001FA390(V(D_0087278C, D_0087278C, D_0087278C)));
    Matrix4_Multiply_InPlace(&m, func_001FA390(V(self->t, self->t, self->t)));
    func_002AFA30(GetMgr(), self->id, &m);
    func_002AFAE0(GetMgr(), self->id, 0);
}
