#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 Vec;
struct Q { f32 v[4]; };
extern "C" Vec func_001F93C0(const Vec& v);
extern "C" Vec func_000DB420(Vec& d, const Vec& s);
extern "C" f32 func_00516E00(f32 v);
extern "C" f32 func_0067B4B8(f32 y, f32 x);
extern "C" f32 func_00278FB0(void* self, f32 v);
extern "C" f32 func_00278F40(void* self, f32 v);
extern "C" void func_00278BE0(void* self, void* p, f32 a, f32 b, f32 c, f32 d);
extern "C" void func_00517780(Q* q, s32 ang, f32 x, f32 y, f32 z);
extern "C" void func_00516E70(void* d, void* a, void* b);
extern "C" void func_00516EF0(void* d, void* s);
extern "C" f32 D_0087055C;
extern "C" f32 D_00870560;
static inline void pitch(char* self, Q& q, Vec& a, Vec& b, f32 p1, f32 p2, f32 p3) {
    f32 t = func_00278FB0(self, 0.0054931640625f * (f32)(s32)(10430.378f * func_0067B4B8(a.y, func_00516E00(a.x * a.x + a.z * a.z))));
    func_00278BE0(self, self + 0x540,
        func_00278FB0(self, t - func_00278FB0(self, 0.0054931640625f * (f32)(s32)(10430.378f * func_0067B4B8(b.y, func_00516E00(b.x * b.x + b.z * b.z))))),
        p2, p1, p3);
    func_00517780(&q, (s32)(182.04443f * *(f32*)(self + 0x540)), -1.0f, 0.0f, 0.0f);
    func_00516E70(self + 0x530, self + 0x530, &q);
    func_00516EF0(self + 0x530, self + 0x530);
}
static inline void yaw(char* self, Q& q, Vec& a, Vec& b, f32 p1, f32 p2, f32 p3) {
    f32 t = func_00278F40(self, 0.0054931640625f * (f32)(s32)(D_0087055C * func_0067B4B8(a.z, a.x)));
    func_00278BE0(self, self + 0x544,
        func_00278FB0(self, t - func_00278F40(self, 0.0054931640625f * (f32)(s32)(D_0087055C * func_0067B4B8(b.z, b.x)))),
        p2, p1, p3);
    func_00517780(&q, (s32)(D_00870560 * *(f32*)(self + 0x544)), 0.0f, -1.0f, 0.0f);
    func_00516E70(self + 0x530, &q, self + 0x530);
    func_00516EF0(self + 0x530, self + 0x530);
}
extern "C" void func_00278C80(char* self, f32 p1, f32 p2, f32 p3, const Vec& va, const Vec& vb) {
    Q q;
    Vec a(va);
    func_000DB420(a, func_001F93C0(a));
    Vec b(vb);
    func_000DB420(b, func_001F93C0(b));
    pitch(self, q, a, b, p1, p2, p3);
    yaw(self, q, a, b, p1, p2, p3);
}
