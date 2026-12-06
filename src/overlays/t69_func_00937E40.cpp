#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q937E40 { f32 x, y, z, w; Q937E40() {} Q937E40(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct M937E40 { f32 m[16]; };
extern "C" void func_008D2510(void* t, const void* s);
extern "C" void func_008D3660(void* t, s32 f);
struct Name937E40 {
    u32 unk0, unk4, unk8;
    Name937E40(const void* s) { func_008D2510(this, s); }
    ~Name937E40() { func_008D3660(this, -1); }
};
extern "C" void* func_00552A30(void* heap, unsigned int n, s32 tag);
struct CC_hkpCapsuleShape {
    u8 raw[0x40];
    CC_hkpCapsuleShape(const Q937E40& a, const Q937E40& b, f32 f);
    static void* operator new(unsigned int n, void* heap, s32 tag) {
        void* p = func_00552A30(heap, n, tag);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct O937E40 {
    u8 pad0[0x4D0];
    u8 m4D0[0x50];
    CVector_ENM_DAY v520;
    u8 pad530[0x5A0 - 0x530];
    u8 m5A0[0x62C - 0x5A0];
    CC_hkpCapsuleShape* p62C;
    u8 pad630[0x66C - 0x630];
    s32 w66C;
    CVector_ENM_DAY v670;
    CVector_ENM_DAY v680;
    CVector_ENM_DAY v690;
    CVector_ENM_DAY v6A0;
    CVector_ENM_DAY v6B0;
    CVector_ENM_DAY v6C0;
    s32 w6D0;
    u32 w6D4;
    f32 f6D8;
    f32 f6DC;
    s32 w6E0;
};
extern "C" {
extern void* D_00872F58;
extern void* D_00872FA4;
extern u8 D_00946AB0[];
extern u8 D_00946AC0[];
extern const f32 D_00946A98[];
extern const f32 D_00946A88[];
extern const f32 D_00946A80[];
extern const f32 D_00946A90[];
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_002791F0(O937E40* s);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
Q937E40 func_001F90B0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b, const CVector_ENM_DAY& c);
M937E40 func_001FA1B0(const Q937E40& q);
CVector_ENM_DAY func_001FA620(const M937E40& m, const CVector_ENM_DAY& v);
void func_001F92E0(CVector_ENM_DAY* v, const CVector_ENM_DAY& b);
f32 func_001F94F0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
void func_0023AD20(O937E40* s);
s32 func_0023AD70(O937E40* s, const Name937E40& n, CC_hkpCapsuleShape* p, void* d, void* m);
void func_00937210(O937E40* s);
CVector_ENM_DAY func_001F9D00(const void* m);
CVector_ENM_DAY func_001F9C80(const void* m);
CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& a, f32 f);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& a);
void func_001F94D0(CVector_ENM_DAY* v, f32 f);
void Vec3_Normalize(CVector_ENM_DAY* v);
void func_009382F0(O937E40* s);
}
inline CC_hkpCapsuleShape* Make() {
    return new (D_00872F58, 0x26) CC_hkpCapsuleShape(Q937E40(0.0f, 0.2f, 0.0f, 0.0f), Q937E40(0.0f, 1.5f, 0.0f, 0.0f), 0.3f);
}
extern "C" void func_00937E40(O937E40* s) {
    func_008CF260(&s->v670, s->v680);
    func_008CF260(&s->v680, func_008D0870(func_002791F0(s), *(const CVector_ENM_DAY*)D_00946AB0));
    Q937E40 q = func_001F90B0(CVector_ENM_DAY(0.0f, 0.0f, -1.0f), s->v6C0, CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
    func_001F92E0(&s->v680, func_001FA620(func_001FA1B0(q), s->v690));
    if (func_001F94F0(&s->v680, &s->v520) < D_00946A98[0]) s->w6E0 = 1;
    if (s->w6E0 == 0) {
        if (D_00946A88[0] == (f32)s->w6D4) {
            s->f6D8 = 0.5f;
            s->f6DC = 0.08f;
            func_0023AD20(s);
            s->p62C = Make();
            {
                Name937E40 n(D_00946AC0);
                s->w66C = func_0023AD70(s, n, s->p62C, D_00872FA4, s->m4D0);
            }
            func_00937210(s);
        }
        u32 k = s->w6D4;
        if (D_00946A80[0] <= (f32)k && (f32)k <= D_00946A90[0]) {
            {
                func_008CF260(&s->v6B0, s->v6A0);
                CVector_ENM_DAY a = func_001F9D00(s->m5A0);
                a.y = s->v520.y;
                func_001F92E0(&a, func_008CF250(func_001F9C80(s->m5A0), 3.0f));
                CVector_ENM_DAY b = func_008D0AE0(a, s->v520);
                func_008CF260(&b, func_001F93C0(b));
                func_001F94D0(&b, s->f6DC);
                func_008CF260(&s->v6A0, func_008D0870(s->v6B0, b));
                func_008CF260(&s->v6A0, func_001F93C0(s->v6A0));
                func_001F94D0(&s->v6A0, s->f6D8);
            }
        } else if (1.0f + D_00946A90[0] == (f32)k) {
                CVector_ENM_DAY c = func_001F9C80(s->m5A0);
                Vec3_Normalize(&c);
                func_008CF260(&s->v6A0, c);
                func_001F94D0(&s->v6A0, s->f6D8);
                s->f6D8 = s->f6D8 + 0.01f;
        }
    }
    s->w6D4++;
    if (--s->w6D0 == 0) func_009382F0(s);
}
