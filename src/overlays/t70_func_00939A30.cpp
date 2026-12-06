#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q939A30 { f32 x, y, z, w; Q939A30() {} Q939A30(const Q939A30& o) { x = o.x; y = o.y; z = o.z; w = o.w; } Q939A30& operator=(const Q939A30& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
struct M939A30 { f32 m[16]; };
struct V4_939A30 { f32 a, b, c, d; V4_939A30(f32 p, f32 q, f32 r, f32 s) : a(p), b(q), c(r), d(s) {} };
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(const char* s); ~CO_008D2510_008D3660(); };
extern "C" {
extern void* D_00872F58;
extern void* D_00872FA4;
extern f32 D_00946BD0[];
extern f32 D_00946BD8[];
extern f32 D_00946BE0[];
extern f32 D_00946BE8[];
extern char D_00946C00[];
void* func_00552A30(void* pool, u32 n, s32 tag);
}
class CC_hkpCapsuleShape {
public:
    char pad[0x40];
    CC_hkpCapsuleShape(const V4_939A30& a, const V4_939A30& b, f32 f);
    void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((u8*)p + 4) = n;
        return p;
    }
};
struct S_00939A30 {
    u8 pad0[0x4D0];
    u8 m4D0[0x520 - 0x4D0];
    CVector_ENM_DAY v520;
    Q939A30 q530;
    u8 pad540[0x5EC - 0x540];
    void* p5EC;
    u8 pad5F0[0x61C - 0x5F0];
    s32 i61C;
    s32 i620;
    u8 pad624[0x62C - 0x624];
    s32 i62C;
    CVector_ENM_DAY v630;
    CVector_ENM_DAY v640;
    CVector_ENM_DAY v650;
    CVector_ENM_DAY v660;
    CVector_ENM_DAY v670;
    CVector_ENM_DAY v680;
    u32 i690;
    u32 i694;
    f32 f698;
    f32 f69C;
    s32 i6A0;
};
extern "C" {
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* d, const CVector_ENM_DAY& v);
CVector_ENM_DAY func_002791F0(void* s);
Q939A30 func_001F90B0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b, const CVector_ENM_DAY& c);
M939A30 func_001FA1B0(const Q939A30& q);
CVector_ENM_DAY func_001FA620(const M939A30& m, const CVector_ENM_DAY& v);
void func_001F92E0(CVector_ENM_DAY* v, const CVector_ENM_DAY& w);
f32 func_001F94F0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
void func_0023AD20(void* s);
s32 func_0023AD70(void* s, const CO_008D2510_008D3660& n, void* e, void* d, void* m);
void func_00938C50(void* s);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 f);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& v);
void func_001F94D0(CVector_ENM_DAY* v, f32 f);
CVector_ENM_DAY func_001F9310(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
Q939A30 func_001F8E60(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b, const CVector_ENM_DAY& c);
Q939A30 func_001F8930(const Q939A30& q, f32 f);
Q939A30 func_001F8550(const Q939A30& a, const Q939A30& b);
Q939A30 func_001F8890(const Q939A30& q);
void func_0093A0D0(void* s);
}
inline CC_hkpCapsuleShape* MakeFx() { return new CC_hkpCapsuleShape(V4_939A30(0.0f, 0.2f, 0.0f, 0.0f), V4_939A30(0.0f, 1.5f, 0.0f, 0.0f), 0.3f); }
inline Q939A30 operator*(const Q939A30& q, f32 f) { return func_001F8930(q, f); }
inline Q939A30 operator+(const Q939A30& a, const Q939A30& b) { return func_001F8550(a, b); }
extern "C" void func_00939A30(S_00939A30* s) {
    func_008CF260(&s->v630, s->v640);
    func_008CF260(&s->v640, func_002791F0(s));
    Q939A30 q = func_001F90B0(CVector_ENM_DAY(0.0f, 0.0f, -1.0f), s->v680, CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
    func_001F92E0(&s->v640, func_001FA620(func_001FA1B0(q), s->v650));
    if (func_001F94F0(&s->v640, &s->v520) < 3.0f) s->i6A0 = 1;
    if (s->i6A0 == 0) {
        if (D_00946BD8[0] == (f32)s->i694) {
            s->f698 = 0.3f;
            s->f69C = 0.08f;
            func_0023AD20(s);
            s->p5EC = MakeFx();
            {
                CO_008D2510_008D3660 str(D_00946C00);
                s->i62C = func_0023AD70(s, str, s->p5EC, D_00872FA4, s->m4D0);
            }
            func_00938C50(s);
        }
        if (D_00946BD0[0] <= (f32)s->i694 && (f32)s->i694 <= D_00946BE0[0]) {
            func_008CF260(&s->v670, s->v660);
            CVector_ENM_DAY dir = func_008D0AE0(s->v640, s->v630);
            dir.y = 0.0f;
            CVector_ENM_DAY t;
            func_008CF260(&t, func_008D0870(s->v640, func_008CF250(dir, 2.5f)));
            t.y = t.y + -1.0f;
            CVector_ENM_DAY dd = func_008D0AE0(t, s->v520);
            func_008CF260(&dd, func_001F93C0(dd));
            f32 k = 0.8f;
            if (s->i620 >= 0) {
                CVector_ENM_DAY p(s->i61C ? 0.5f : -0.5f, 0.0f, 0.0f);
                Q939A30 r = func_001F90B0(CVector_ENM_DAY(0.0f, 0.0f, -1.0f), s->v680, CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
                func_008CF260(&p, func_001FA620(func_001FA1B0(r), p));
                f32 b = (f32)s->i620 / D_00946BE8[0];
                func_008CF260(&dd, func_008D0870(func_008CF250(func_001F93C0(dd), 1.0f - b), func_008CF250(func_001F93C0(p), b)));
                k = k * (1.0f - b);
                s->i620--;
            }
            func_001F94D0(&dd, s->f69C);
            func_008CF260(&s->v660, func_008D0870(s->v670, dd));
            func_008CF260(&s->v660, func_001F93C0(s->v660));
            func_001F94D0(&s->v660, s->f698);
            CVector_ENM_DAY cr = func_001F9310(s->v670, dd);
            Q939A30 cur(s->q530);
            Q939A30 tgt = func_001F8E60(CVector_ENM_DAY(0.0f, 1.0f, 0.0f), dd, cr);
            s->q530 = func_001F8890(cur * (1.0f - k) + tgt * k);
        }
    }
    s->i694++;
    if (--s->i690 == 0) func_0093A0D0(s);
}
