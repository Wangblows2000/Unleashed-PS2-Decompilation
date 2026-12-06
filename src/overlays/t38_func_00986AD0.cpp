#include "common.h"
struct CVector_RAYBIRD { f32 x, y, z; CVector_RAYBIRD(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector_RAYBIRD() {} };
struct Mat { u8 b[0x40]; Mat(const Mat& o); };
extern "C" void func_001FA490(Mat*, const Mat*);
inline Mat::Mat(const Mat& o) { func_001FA490(this, &o); }
struct Item { u8 p[0x240]; Mat m; };
struct Arr {
    Item** p; u32 n;
    bool ok(u32 i) { bool r = false; if (p != 0 && i < n) r = true; return r; }
    Item* at(u32 i) { return ok(i) ? p[i] : 0; }
};
struct S { u8 p0[0xAD4]; Arr aAD4; };
extern "C" s32 func_00680488();
extern "C" f32 func_00518920(s32);
extern "C" f32 func_005189C0(s32);
extern "C" CVector_RAYBIRD func_001F9D00(const Mat*);
extern "C" CVector_RAYBIRD func_009861D0(const void*, const void*);
extern "C" void func_001F9D70(Mat*, const void*);
extern "C" void func_0048C370(Item*, Mat*, f32, s32);
extern "C" void func_00986AD0(S* s, f32 r) {
    for (s32 i = 0; i < s->aAD4.n; i++) {
        Mat m(s->aAD4.at(i)->m);
        s32 a = (s32)(182.04445f * (f32)(func_00680488() % 90));
        CVector_RAYBIRD v(r * func_005189C0(a), r * func_00518920(a), 0.0f);
        if (i % 2) v.x = -v.x;
        func_001F9D70(&m, &func_009861D0(&func_001F9D00(&m), &v));
        func_0048C370(s->aAD4.at(i), &m, 0.5f + 0.01f * (f32)(func_00680488() % 50), 0);
    }
}
