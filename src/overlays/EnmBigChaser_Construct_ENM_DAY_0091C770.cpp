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
    void* operator new(unsigned int, void* q) { return q; }
    virtual ~CVector_ENM_DAY() {}
};
struct Q91C770 { f32 v[4]; Q91C770() {} Q91C770(const Q91C770& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; v[3] = o.v[3]; } };
struct M91C770 { f32 m[16]; M91C770() {} M91C770(const M91C770& o) { func_001FA490(this, &o); } };
extern "C" {
M91C770 func_001FA1B0(const Q91C770& q);
M91C770 func_001FA410(const CVector_ENM_DAY& v);
M91C770 func_001FA500(const M91C770& a, const M91C770& b);
}
inline M91C770 operator*(const M91C770& a, const M91C770& b) { return func_001FA500(a, b); }
struct T91C770 {
    Q91C770 q;
    CVector_ENM_DAY v;
    M91C770 m;
    T91C770(const Q91C770& a, const CVector_ENM_DAY& b) : q(a), v(b), m(func_001FA410(v) * func_001FA1B0(q)) {}
};
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct Prm91C770 { s32 w[0x14]; };
struct N91C770 { char pad[0x14]; s32 f14; s32 f18; };
class CD_000FD0C0 { public: CD_000FD0C0(const CD_000FD0C0&); ~CD_000FD0C0(); char pad[0x14]; s32 f14; s32 f18; char pad1C[0x14]; };
class UnkVirt_0091C770 { public: virtual void v0(); virtual void v1(); virtual void v2(s32 a); };
class CC_00201E80 {
public:
    s32 x;
    CC_00201E80(void* a);
    void* operator new(unsigned int n);
};
extern "C" {
extern u8 D_00865560[];
extern u8 D_00865590[];
extern u8 D_008621F8[];
extern void* D_00872D88;
extern s8 D_00873F8C;
extern u8 D_00948130[];
extern u8 D_009489F0[];
extern s32 D_00872990;
extern void* D_00872F48;
extern char D_00944990[];
extern char D_009449A8[];
extern char D_009449B8[];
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
Q91C770 func_00516E40(const void* p);
void func_001FA0B0(void* m, const CVector_ENM_DAY& v);
void func_001F9E80(void* m, const Q91C770& q);
void func_00278B20(void* p, void* q);
void func_00278B80(void* p, void* q);
void* func_001F7C90(s32 a, s32 b);
void func_00681230(char* buf, const char* fmt, s32 n);
N91C770* func_000FDA10(void* n, s32 i);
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
void* func_001ECFA0(void* p);
void EnmBigChaser_CBigChaserParam_Construct_ENM_DAY(void* p);
void func_00278B10(void* p, f32 a, f32 b, f32 c);
void func_0028FBF0(void* p, s32 a);
void func_0028FEC0(void* p, const char* s);
void func_0028FF10(void* p, const char* s);
void func_0028FAF0(void* p, s32 a);
void func_0039C140(void* p, s32 a);
}
inline void* CC_00201E80::operator new(unsigned int n) { return func_000D6BD0(n); }
inline void* GetMgr() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, (void*)CMessageManager_Destruct, D_009489F0);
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
#define SETI(i) { s32 t = func_000FDA10(func_000FDA10(r, 2), i)->f18; func_0039C910(p + 0x5A0, i, func_000FDA10(func_000FDA10(r, 2), i)->f14, t); }
extern "C" u8* EnmBigChaser_Construct_ENM_DAY(u8* p, Prm91C770* a) {
    char buf[0x20];
    EnemyOpt_Construct(p, 1, 0, ((volatile f32*)a)[12], ((volatile f32*)a)[13]);
    *(void**)(p + 0x1C) = D_00865560;
    *(void**)(p + 0x48) = D_00865590;
    p[0x990] = 0;
    *(s32*)(p + 0x994) = 0;
    {
        u8* q = p + 0x9A0;
        vdef(q + 0x10);
        vdef(q + 0x20);
    }
    *(Prm91C770*)(p + 0xA30) = *a;
    *(s32*)(p + 0xA80) = 0;
    *(s32*)(p + 0xA84) = 0;
    CLCube_ConstructByKind(p + 0xA88, 0, 1);
    *(s32*)(p + 0xA90) = 0;
    *(s32*)(p + 0xA94) = 0;
    func_002F3960(p + 0xA98);
    *(s32*)(p + 0xC80) = 0;
    *(s32*)(p + 0xC84) = 0;
    *(s32*)(p + 0xC88) = 0;
    *(s32*)(p + 0xC8C) = 0;
    *(s32*)(p + 0xC90) = -1;
    *(s32*)(p + 0xC94) = 1;
    *(s32*)(p + 0xC98) = 0;
    *(s32*)(p + 0xC9C) = 0;
    vdef(p + 0xCA0);
    vdef(p + 0xCB0);
    vdef(p + 0xCC0);
    vdef(p + 0xCD0);
    vdef(p + 0xCE0);
    vdef(p + 0xCF0);
    vdef(p + 0xD00);
    *(void**)(p + 0xD1C) = D_008621F8;
    *(f32*)(p + 0xD10) = 1.0f;
    *(f32*)(p + 0xD14) = 1.0f;
    *(f32*)(p + 0xD18) = 1.0f;
    *(f32*)(p + 0xD20) = 1.0f;
    *(s32*)(p + 0xD24) = 0;
    *(s32*)(p + 0xD28) = 0;
    *(s32*)(p + 0xD2C) = 0;
    *(s32*)(p + 0xD34) = 0;
    *(s32*)(p + 0xD3C) = 0;
    *(s32*)(p + 0x15D0) = 0;
    *(s32*)(p + 0x15DC) = -1;
    *(s32*)(p + 0x1648) = 0;
    *(s32*)(p + 0x164C) = 0;
    *(s32*)(p + 0x1650) = 0;
    *(s32*)(p + 0x1654) = -1;
    vdef(p + 0x1660);
    vdef(p + 0x1670);
    vdef(p + 0x1680);
    vdef(p + 0x1690);
    vdef(p + 0x16A0);
    vdef(p + 0x16B0);
    vdef(p + 0x16C0);
    vdef(p + 0x16D0);
    *(s32*)(p + 0x16F4) = 0;
    *(s32*)(p + 0x16F8) = 0;
    *(s32*)(p + 0x16FC) = 0;
    *(s32*)(p + 0x1700) = 0;
    *(s32*)(p + 0x170C) = -1;
    *(s32*)(p + 0x1728) = 0;
    EnmBigChaser_CBigChaserParam_Construct_ENM_DAY(p + 0x1730);
    func_0067ECC8(p + 0xA9C, -1, 0x1C);
    func_0067ECC8(p + 0x15F0, 0, 8);
    func_0067ECC8(p + 0x15E0, -1, 0x10);
    func_0067ECC8(p + 0xAC0, 0, 0x1C0);
    func_0067ECC8(p + 0xD44, -1, 0x80);
    func_0067ECC8(p + 0x1710, -1, 8);
    func_0067ECC8(p + 0x1718, -1, 8);
    func_0067ECC8(p + 0x1720, 0, 8);
    BB* bb = (BB*)(SS*)p;
    func_00109F00(GetMgr(), 1, bb);
    func_001FA0B0(p + 0x4D0, CVector_ENM_DAY(p + 0xA38));
    func_001F9E80(p + 0x4D0, func_00516E40(p + 0xA44));
    func_00278B20(p, p + 0xA38);
    func_00278B80(p, p + 0xA44);
    f32 s = *(f32*)(p + 0xA70);
    func_00278B10(p, s, s, s);
    void* r = func_001F7C90(1, 0x14);
    if (*(s32*)(p + 0xA74) >= 0) {
        func_00681230(buf, D_00944990, *(s32*)(p + 0xA74));
        s32 k = func_000FE040(func_000FDA10(r, 4), buf);
        if (k >= 0) {
            CD_000FD0C0 o = func_000FE1A0(func_000FDA10(func_000FDA10(r, 4), k));
            func_002A3540(p + 0x1730, o.f14);
        }
    }
    ((UnkVirt_0091C770*)(p + 0x5A0))->v2(func_000FDA10(func_000FDA10(r, 0), 0)->f14);
    func_000DA520(p + 0x4B0, p + 0x5A0, func_000FDA10(r, 1));
    func_0039C850(p + 0x5A0, 0xC, func_000FDA10(r, 2)->f14, 0);
    SETI(0);
    SETI(1);
    SETI(2);
    SETI(3);
    SETI(4);
    SETI(5);
    SETI(6);
    SETI(7);
    SETI(8);
    SETI(9);
    SETI(10);
    SETI(11);
    *(void**)(p + 0x594) = p + 0x5A0;
    *(void**)(p + 0x598) = p + 0x5A0;
    func_0028FBF0(*(u8**)(p + 0x594) + 0x20, func_000FDA10(func_000FDA10(r, 0), 0)->f14);
    func_0028FEC0(*(u8**)(p + 0x594) + 0x20, D_009449A8);
    func_0028FF10(*(u8**)(p + 0x594) + 0x20, D_009449B8);
    func_0028FAF0(*(u8**)(p + 0x594) + 0x20, 0);
    func_0039C140(*(u8**)(p + 0x594), 0);
    func_001F9D00(p + 0x4D0);
    *(s32*)p = D_00872990;
    func_002F39C0(p + 0xA98);
    func_002F3A00(p + 0xA98, 5.0f);
    *(CC_00201E80**)(p + 0x1640) = new CC_00201E80(func_001ECFA0(D_00872F48));
    return p;
}
