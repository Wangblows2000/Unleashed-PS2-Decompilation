#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
typedef CVector_MORAY V;
struct M { u8 b[64]; };
struct S {
    u8 p0[0x530]; u8 u530[0x9F0 - 0x530]; V u9F0; u8 pA00[0xA64 - 0xA00];
    f32 fA64; f32 fA68; f32 fA6C; s32 uA70; s32 uA74; s32 uA78; s32 uA7C;
    u8 pA80[0xC40 - 0xA80]; u8 uC40[0xCF0 - 0xC40]; s32 uCF0; u8 pCF4[0xD30 - 0xCF4]; V uD30;
};
extern "C" V D_007C2DD0;
extern "C" s32 D_009A3720[];
extern "C" V func_001F9D00(const void*);
extern "C" V func_001F9C90(const void*);
extern "C" V func_00985B10(const V*, const V*);
extern "C" V func_00984220(V*, const V*);
extern "C" f32 Vec3_Normalize(V*);
extern "C" M func_001F8A30(const void*);
extern "C" V func_001F9C80(const M*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" f32 func_00516E00(f32);
extern "C" f32 func_00278F40(S*, f32);
extern "C" f32 func_00278FB0(S*, f32);
extern "C" f32 func_00986140(S*, f32, f32, f32);
extern "C" f32 func_00986190(S*, f32, f32, f32);
extern "C" void func_00987980(S*, s32, M*);
extern "C" void func_009861C0(S*);
static inline f32 deg(f32 r) { return 0.0054931640625f * (f32)(s32)(10430.378f * r); }
extern "C" void func_00985DD0(S* s) {
    V pos = func_001F9D00(s->uC40);
    V dir = func_001F9C90(s->uC40);
    if (s->uA7C == 1) {
        V d = func_00985B10(&s->u9F0, &pos);
        Vec3_Normalize(&d);
        const M& mm = func_001F8A30(s->u530);
        V f = func_001F9C80(&mm);
        f32 h = func_00278F40(s, deg(func_0067B4B8(f.x, f.z))); f32 cur = h + s->fA68;
        f32 r = func_00986140(s, func_00278F40(s, deg(func_0067B4B8(d.x, d.z))), cur, s->fA6C);
        s->fA68 = s->fA68 + r;
        s->fA68 = func_00986190(s, s->fA68, -40.0f, 40.0f);
    } else {
        s->uA74 = 0;
        s->fA68 = 0.0f;
    }
    if (s->uA78 == 1) {
        V v(D_007C2DD0);
        f32 off;
        if (s->uCF0 == 0) {
            off = -25.0f;
            func_00984220(&v, &func_00985B10(&s->uD30, &pos));
        } else {
            off = 0.0f;
            func_00984220(&v, &func_00985B10(&s->u9F0, &pos));
        }
        Vec3_Normalize(&v);
        M m;
        func_00987980(s, D_009A3720[0], &m);
        V t = func_001F9C90(&m);
        f32 lo = func_00278FB0(s, deg(func_0067B4B8(func_00516E00(t.x * t.x + t.z * t.z), t.y)));
        f32 h = func_00278FB0(s, deg(func_0067B4B8(func_00516E00(dir.x * dir.x + dir.z * dir.z), dir.y)));
        f32 cur = func_00278FB0(s, (h + s->fA64) - off);
        f32 r = func_00986140(s, func_00278FB0(s, deg(func_0067B4B8(func_00516E00(v.x * v.x + v.z * v.z), v.y))), cur, s->fA6C);
        s->fA64 = s->fA64 + r;
        s->fA64 = func_00986190(s, s->fA64, -lo, 175.0f - lo);
    } else {
        s->uA70 = 0;
        s->fA64 = 0.0f;
    }
    func_009861C0(s);
}
