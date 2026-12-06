#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct Q { f32 x, y, z, w; Q() {} Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct M { f32 m[16]; M() {} M(const M& o); };
extern "C" {
Q func_001F90B0(const CVector_ENM_DAY& a, void* b, void* c);
M func_001FA1B0(const Q* q);
void func_001FA0E0(M* m);
CVector_ENM_DAY func_001FA620(const M* m, const CVector_ENM_DAY& v);
f32 func_0067B4B8(f32 a, f32 b);
M func_001F8A30(void* p);
CVector_ENM_DAY func_001F9C80(const M& m);
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
Q func_001F8AC0(const CVector_ENM_DAY& axis, s32 ang);
Q func_001F8840(const Q* a, const Q* b);
void func_001F88E0(Q* q);
void func_00278B80(void* s, Q* q);
}
static inline s32 Wrap(s32 a) {
    s32 r = a & 0xFFFF;
    if (r > 0x8000) r -= 0x10000;
    return r;
}
extern "C" s32 func_0091FE20(u8* self, const CVector_ENM_DAY& tgt, f32 speed) {
    Q q = func_001F90B0(CVector_ENM_DAY(0.0f, 1.0f, 0.0f), self + 0xCB0, self + 0xCA0);
    M m = func_001FA1B0(&q);
    func_001FA0E0(&m);
    CVector_ENM_DAY d = func_001FA620(&m, tgt);
    d.y = 0.0f;
    s32 want = (s32)(func_0067B4B8(d.x, d.z) * 10430.378f);
    func_008CF260(&d, func_001FA620(&m, func_001F9C80(func_001F8A30(self + 0x530))));
    d.y = 0.0f;
    s32 cur = (s32)(10430.378f * func_0067B4B8(d.x, d.z));
    s32 step = (s32)(182.04445f * speed);
    s32 diff = (want - cur) & 0xFFFF;
    if (diff > 0x8000) {
        diff -= 0x10000;
        if (diff < -step) diff = -step;
    } else {
        if (step < diff) diff = step;
    }
    s32 ang = Wrap(diff + cur);
    Q r = func_001F8AC0(CVector_ENM_DAY(0.0f, 1.0f, 0.0f), ang);
    Q r2 = func_001F8840(&q, &r);
    func_001F88E0(&r2);
    func_00278B80(self, &r2);
    return 0;
}
