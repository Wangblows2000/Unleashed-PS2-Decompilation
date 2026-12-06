#include "common.h"
class CVector_ENM_DAY;
extern "C" void func_00517E30(CVector_ENM_DAY* v, const void* p);
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const void* p) { func_00517E30(this, p); }
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct R8D5DF0 { f32 x, y, z, w; };
struct Q8D5DF0 { f32 x, y, z, w; Q8D5DF0() {} Q8D5DF0(const R8D5DF0& o) { x = o.x; y = o.y; z = o.z; w = o.w; } Q8D5DF0(const Q8D5DF0& o) { x = o.x; y = o.y; z = o.z; w = o.w; } };
struct M8D5DF0 { f32 m[16]; M8D5DF0() {} M8D5DF0(const M8D5DF0& o) { func_001FA490(this, &o); } };
extern "C" {
M8D5DF0 func_001FA1B0(const Q8D5DF0& q);
M8D5DF0 func_001FA410(const CVector_ENM_DAY& v);
M8D5DF0 func_001FA500(const M8D5DF0& a, const M8D5DF0& b);
}
inline M8D5DF0 operator*(const M8D5DF0& a, const M8D5DF0& b) { return func_001FA500(a, b); }
struct XM8D5DF0 { M8D5DF0 m; XM8D5DF0(const Q8D5DF0& q, const CVector_ENM_DAY& v) : m(func_001FA410(v) * func_001FA1B0(q)) {} };
struct T8D5DF0 {
    Q8D5DF0 q;
    CVector_ENM_DAY v;
    XM8D5DF0 m;
    T8D5DF0(const Q8D5DF0& a, const CVector_ENM_DAY& b) : q(a), v(b), m(q, v) {}
};
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct Prm8D5DF0 { s32 w[0x1F]; };
struct N8D5DF0 { char pad[0x14]; s32 f14; s32 f18; };
class CD_000FD0C0 { public: CD_000FD0C0(const CD_000FD0C0&); ~CD_000FD0C0(); char pad[0x14]; s32 f14; s32 f18; char pad1C[0x14]; };
class CO_000FD090_000FD0C0 { public: CO_000FD090_000FD0C0(); ~CO_000FD090_000FD0C0(); char pad[0x14]; s32 f14; s32 f18; char pad1C[0x14]; };
struct CO_008D2510_008D3660 { u32 flags; u32 len; char* ptr; CO_008D2510_008D3660(const char* s); ~CO_008D2510_008D3660(); const char* c_str() const { return (flags & 1) ? ptr : (const char*)this + 1; } };
class UnkVirt_008D5DF0 { public: virtual void v0(); virtual void v1(); virtual void v2(s32 a); };
class CC_00201E80 {
public:
    s32 x;
    CC_00201E80(void* a);
    void* operator new(unsigned int n);
};
extern "C" {
extern u8 D_00862370[];
extern u8 D_008623A0[];
extern u8 D_00862360[];
extern u8 D_007C2DD0[];
extern u8 D_007C2DE0[];
extern s32 D_0093CCC8[];
extern char D_0093CCE8[];
extern u8 D_008621F8[];
extern void* D_00872D88;
extern s8 D_00873F8C;
extern u8 D_00948130[];
extern u8 D_00948420[];
void* func_000D6BD0(unsigned int n);
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_00109F00(void* m, s32 a, BB* b);
void EnemyOpt_Construct(void* p, s32 a, s32 b, f32 c, f32 d);
void func_002F3960(void* p);
void func_0029BB30(void* p);
void CLCube_ConstructByKind(void* p, s32 a, s32 b);
void EnmAirChaser_CAirChaserParam_Construct_ENM_DAY(void* p);
void func_0067ECC8(void* p, s32 v, s32 n);
Q8D5DF0 func_00516E40(const void* p);
void func_001FA0B0(void* m, const CVector_ENM_DAY& v);
void func_001F9E80(void* m, const Q8D5DF0& q);
void func_00278B20(void* p, void* q);
void func_00278B80(void* p, void* q);
void* func_001F7C90(s32 a, s32 b);
void func_00681230(char* buf, const char* fmt, s32 n);
s32 func_000FE040(void* n, const char* s);
CD_000FD0C0 func_000FE1A0(void* n);
void func_002A3540(void* p, s32 a);
void func_000DA520(void* a, void* b, void* c);
void func_0039C850(void* p, s32 a, s32 b, s32 c);
void func_0039C910(void* p, s32 i, s32 a, s32 b);
CVector_ENM_DAY func_001F9D00(void* p);
void func_0029BE30(void* p, s32 a, s32 b);
void func_002F39C0(void* p);
void func_002F3A00(void* p, f32 f);
void func_002A34D0(void* p);
void func_000FE160(CO_000FD090_000FD0C0* o, void* r);
N8D5DF0* func_000FDA10(void* n, s32 i);
R8D5DF0 func_001F8AC0(const CVector_ENM_DAY& v, s32 a);
CVector_ENM_DAY func_001F9C80(const void* m);
CVector_ENM_DAY func_008CF260(void* d, const CVector_ENM_DAY& v);
void func_001F94D0(void* v, f32 f);
void func_001F92E0(void* v, const CVector_ENM_DAY& w);
void func_00278B10(void* p, f32 a, f32 b, f32 c);
}
inline void* CC_00201E80::operator new(unsigned int n) { return func_000D6BD0(n); }
inline void* GetMgr() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, (void*)CMessageManager_Destruct, D_00948420);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    return D_00872D88;
}
static inline void vdef(u8* v) {
    *(void**)(v + 0xC) = D_008621F8;
    func_001F94C0(v);
}
static inline void SetupAnim(u8* p, CO_000FD090_000FD0C0& o) {
    s32 tab[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    func_0039C850(p + 0x5A0, 10, o.f14, 0);
    for (u32 i = 0; i < 10; i++) {
        s32 t2 = func_000FDA10(func_000FDA10(&o, 2), i)->f18;
        func_0039C910(p + 0x5A0, tab[i], func_000FDA10(func_000FDA10(&o, 2), i)->f14, t2);
    }
    }
#define LOADK(N, BUF) { \
        func_000FE160(&o, func_001F7C90(1, N)); \
        s32 k = func_000FE040(func_000FDA10(&o, 4), str.c_str()); \
        if (k >= 0) { \
            CD_000FD0C0 t = func_000FE1A0(func_000FDA10(func_000FDA10(&o, 4), k)); \
            func_002A3540(p + 0xB0C, t.f14); \
        } }
extern "C" u8* EnmAirCannon_Construct_ENM_DAY(u8* p, Prm8D5DF0* a) {
    EnemyOpt_Construct(p, 1, 0, ((volatile f32*)a)[12], ((volatile f32*)a)[13]);
    *(void**)(p + 0x1C) = D_00862370;
    *(void**)(p + 0x48) = D_008623A0;
    p[0x990] = 0;
    *(Prm8D5DF0*)(p + 0x99C) = *a;
    *(s32*)(p + 0xA18) = 1;
    *(s32*)(p + 0xA1C) = 0;
    *(s32*)(p + 0xA20) = 0;
    *(s32*)(p + 0xA24) = 0;
    *(s32*)(p + 0xA28) = 0;
    *(s32*)(p + 0xA2C) = 0;
    *(s32*)(p + 0xA34) = 0;
    vdef(p + 0xA50);
    vdef(p + 0xA60);
    *(void**)(p + 0xA7C) = D_008621F8;
    func_001F9760(p + 0xA70, D_007C2DD0);
    vdef(p + 0xA80);
    vdef(p + 0xA90);
    vdef(p + 0xAA0);
    vdef(p + 0xAB0);
    vdef(p + 0xAC0);
    vdef(p + 0xAD0);
    *(s32*)(p + 0xAE4) = -1;
    *(s32*)(p + 0xAE8) = 0;
    *(s32*)(p + 0xAEC) = 1;
    *(s32*)(p + 0xAFC) = -1;
    {
        u8* b = p + 0xB0C;
        func_002A34D0(b);
        *(void**)(b + 8) = D_00862360;
    }
    BB* bb = (BB*)(SS*)p;
    func_00109F00(GetMgr(), 1, bb);
    *(s32*)p = D_0093CCC8[0];
    CO_008D2510_008D3660 str(D_0093CCE8);
    CO_000FD090_000FD0C0 o;
    if (*(s32*)(p + 0xA00) == 1) LOADK(0xD, 0) else LOADK(7, 1)
    {
        CVector_ENM_DAY v(p + 0x9A4);
        Q8D5DF0 q = func_001F8AC0(CVector_ENM_DAY(0.0f, 1.0f, 0.0f), (s32)(182.04443359375f * *(f32*)(p + 0xA0C)));
        *(Q8D5DF0*)(p + 0x530) = q;
        Q8D5DF0 q2 = func_00516E40(p + 0x9B0);
        M8D5DF0 m(*(M8D5DF0*)D_007C2DE0);
        func_001F9E80(&m, q2);
        func_008CF260(p + 0xAD0, func_001F9C80(&m));
        func_001F94D0(p + 0xAD0, *(f32*)(p + 0x9FC));
        func_001F92E0(p + 0xAD0, v);
        T8D5DF0 t(q, v);
        func_001FA490(p + 0x4D0, D_007C2DE0);
        func_001FA0B0(p + 0x4D0, CVector_ENM_DAY(p + 0x9A4));
        func_008CF260(p + 0xA80, func_008CF260(p + 0xA90, func_008CF260(p + 0x520, v)));
        func_008CF260(p + 0xA60, func_008CF260(p + 0xA50, func_001F9C80(p + 0x4D0)));
        if (0.0f == *(f32*)(p + 0x9F0)) *(f32*)(p + 0x9F0) = 1.0f;
        f32 s = *(f32*)(p + 0x9F0);
        func_00278B10(p, s, s, s);
        *(s32*)(p + 0xA24) = *(s32*)(p + 0x9F4);
            }
    if (*(s32*)(p + 0xA00) == 1) {
        ((UnkVirt_008D5DF0*)(p + 0x5A0))->v2(func_000FDA10(func_000FDA10(&o, 0), 0)->f14);
        func_000DA520(p + 0x4B0, p + 0x5A0, func_000FDA10(&o, 1));
    } else {
        ((UnkVirt_008D5DF0*)(p + 0x5A0))->v2(func_000FDA10(func_000FDA10(&o, 0), 1)->f14);
        func_000DA520(p + 0x4B0, p + 0x5A0, func_000FDA10(&o, 1));
    }
    SetupAnim(p, o);
    *(void**)(p + 0x594) = p + 0x5A0;
    return p;
}
