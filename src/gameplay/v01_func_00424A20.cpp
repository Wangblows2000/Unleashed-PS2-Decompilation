#include "common.h"
extern "C" void func_001FA490(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct M44 {
    f32 m[16];
    M44(const M44& o) { func_001FA490(this, &o); }
    M44& operator=(const M44& o) { func_001FA490(this, &o); return *this; }
};
struct Q { f32 x, y, z, w; };
struct W19B { u32 d[4]; };
struct Mgr { char pad[0x20]; };
struct Self { char pad0[0x20]; s32 x20; char pad24[4]; s32 x28; };
extern M44 D_007C2DE0;
extern Mgr D_0087C600;
extern W19B D_008977F0;
extern Mgr* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF3C0(Mgr*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(Mgr* m, void (*d)(), W19B* b);
extern "C" void* func_002D6230(s32);
extern "C" C_0084A2C0 func_00183250(void*);
extern "C" u8 func_001856C0(void*, s32);
extern "C" f32 func_001F93A0(const C_0084A2C0*);
extern "C" C_0084A2C0 func_001835D0(void*);
extern "C" Q func_001F8BE0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" M44 func_001F8A30(const Q&);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" Q func_001F8B20(f32, const C_0084A2C0&);
extern "C" M44 func_001FA500(const M44&, const M44&);
extern "C" C_0084A2C0 func_001FA620(const M44&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016DE60(void*);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_001F9D70(M44*, const C_0084A2C0&);
extern "C" void func_001FA090(M44*, f32, f32, f32);
extern "C" void func_002AFA30(Mgr*, s32, M44*);
extern "C" f32 fabsf(f32);
inline f32 Mul(f32 a, f32 b) { return a * b; }
inline f32 Mad(f32 a, f32 b, f32 c) { return c + a * b; }
inline f32 Mad2(f32 c, f32 a, f32 b) { return c + a * b; }
inline Mgr* GetMgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_008977F0);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_00424A20(Self* s) {
    if (s->x28 == -1) return;
    void* o = func_002D6230(s->x20);
    M44 m = D_007C2DE0;
    C_0084A2C0 v = func_00183250(o);
    u8 side = func_001856C0(o, 0x4F);
    f32 len = func_001F93A0(&v);
    f32 ang = 1.57079601f * (side ? 1.0f : -1.0f);
    M44 r1 = func_001F8A30(func_001F8BE0(C_0084A2C0(0.0f, 1.0f, 0.0f), func_001835D0(o)));
    M44 r2 = func_001F8A30(func_001F8B20(ang + func_0067B4B8(v.x, v.z), C_0084A2C0(0.0f, 1.0f, 0.0f)));
    r2 = func_001FA500(r1, r2);
    f32 c = fabsf(len);
    f32 a = (7.0f < c) ? 7.0f : c;
    f32 b = (0.0f > a) ? 0.0f : a;
    f32 t = b / 7.0f;
    f32 sc = Mad2(0.4f, t, 0.6f);
    C_0084A2C0 off = func_001FA620(m, C_0084A2C0(0.0f, 0.1f, 0.0f));
    m = func_001FA500(r2, m);
    func_001F9D70(&m, func_000ED300(func_0016DE60(o), off));
    func_001FA090(&m, sc, sc, sc);
    func_002AFA30(GetMgr(), s->x28, &m);
}
