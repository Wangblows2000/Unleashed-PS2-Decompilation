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
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q90F4E0 { f32 v[4]; Q90F4E0() {} Q90F4E0(const Q90F4E0& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; v[3] = o.v[3]; } };
struct M90F4E0 { f32 m[16]; M90F4E0() {} M90F4E0(const M90F4E0& o) { func_001FA490(this, &o); } };
extern "C" {
M90F4E0 func_001FA1B0(const Q90F4E0& q);
M90F4E0 func_001FA410(const CVector_ENM_DAY& v);
M90F4E0 func_001FA500(const M90F4E0& a, const M90F4E0& b);
}
inline M90F4E0 operator*(const M90F4E0& a, const M90F4E0& b) { return func_001FA500(a, b); }
struct T90F4E0 {
    Q90F4E0 q;
    CVector_ENM_DAY v;
    M90F4E0 m;
    T90F4E0(const Q90F4E0& a, const CVector_ENM_DAY& b) : q(a), v(b), m(func_001FA410(v) * func_001FA1B0(q)) {}
};
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct Prm90F4E0 { s32 w[0x13]; };
struct N90F4E0 { char pad[0x14]; s32 f14; s32 f18; };
class CD_000FD0C0 { public: CD_000FD0C0(const CD_000FD0C0&); ~CD_000FD0C0(); char pad[0x14]; s32 f14; s32 f18; char pad1C[0x14]; };
class UnkVirt_0090F4E0 { public: virtual void v0(); virtual void v1(); virtual void v2(s32 a); };
class CC_00201E80 {
public:
    s32 x;
    CC_00201E80(void* a);
    void* operator new(unsigned int n);
};
extern "C" {
extern u8 D_00865160[];
extern u8 D_00865190[];
extern u8 D_008621F8[];
extern void* D_00872D88;
extern s8 D_00873F8C;
extern u8 D_00948130[];
extern u8 D_009488B0[];
extern s32 D_00872968;
extern void* D_00872F48;
extern char D_00943E10[];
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
Q90F4E0 func_00516E40(const void* p);
void func_001FA0B0(void* m, const CVector_ENM_DAY& v);
void func_001F9E80(void* m, const Q90F4E0& q);
void func_00278B20(void* p, void* q);
void func_00278B80(void* p, void* q);
void* func_001F7C90(s32 a, s32 b);
void func_00681230(char* buf, const char* fmt, s32 n);
N90F4E0* func_000FDA10(void* n, s32 i);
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
}
inline void* CC_00201E80::operator new(unsigned int n) { return func_000D6BD0(n); }
inline void* GetMgr() {
    if (!D_00872D88) {
        if (!D_00873F8C) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, (void*)CMessageManager_Destruct, D_009488B0);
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
extern "C" u8* CVector_Construct4_ENM_DAY(u8* p, Prm90F4E0* a) {
    EnemyOpt_Construct(p, 1, 0, ((volatile f32*)a)[12], ((volatile f32*)a)[13]);
    *(void**)(p + 0x1C) = D_00865160;
    *(void**)(p + 0x48) = D_00865190;
    p[0x990] = 0;
    *(s32*)(p + 0x994) = 0;
    {
        u8* q = p + 0x9A0;
        vdef(q + 0x10);
        vdef(q + 0x20);
        vdef(q + 0x40);
        vdef(q + 0x50);
        vdef(q + 0x80);
    }
    *(Prm90F4E0*)(p + 0xA40) = *a;
    *(s32*)(p + 0xA8C) = 0;
    *(s32*)(p + 0xA90) = 0;
    *(s32*)(p + 0xA94) = 0;
    *(s32*)(p + 0xA98) = 0;
    func_002F3960(p + 0xA9C);
    *(s32*)(p + 0xAA0) = 0;
    *(s32*)(p + 0xAA4) = 0;
    *(f32*)(p + 0xAAC) = 1.0f;
    func_0029BB30(p + 0xAB0);
    vdef(p + 0xAF0);
    vdef(p + 0xB00);
    vdef(p + 0xB10);
    vdef(p + 0xB20);
    vdef(p + 0xB30);
    vdef(p + 0xB40);
    vdef(p + 0xB50);
    vdef(p + 0xB60);
    vdef(p + 0xB70);
    *(s32*)(p + 0xB80) = 0;
    *(f32*)(p + 0xB84) = 1.0f;
    *(s32*)(p + 0xB94) = 0;
    *(s32*)(p + 0xB98) = 1;
    *(s32*)(p + 0xB9C) = 0;
    *(f32*)(p + 0xBA8) = 0.02f;
    *(s32*)(p + 0xBB0) = 0;
    *(f32*)(p + 0xBB8) = 15.0f;
    *(s32*)(p + 0xBBC) = 0;
    *(s32*)(p + 0xBD4) = 0;
    *(s32*)(p + 0xBD8) = 0;
    vdef(p + 0xD00);
    CLCube_ConstructByKind(p + 0xD14, 0, 1);
    *(s32*)(p + 0xD20) = 0;
    *(s32*)(p + 0xD24) = -1;
    *(s32*)(p + 0xD28) = -1;
    EnmAirChaser_CAirChaserParam_Construct_ENM_DAY(p + 0xD2C);
    func_0067ECC8(p + 0xBC0, 0, 0x10);
    func_0067ECC8(p + 0xBDC, -1, 8);
    func_0067ECC8(p + 0xBE4, -1, 0x10);
    CVector_ENM_DAY v(p + 0xA48);
    Q90F4E0 q = func_00516E40(p + 0xA54);
    T90F4E0 t(q, v);
    BB* bb = (BB*)(SS*)p;
    func_00109F00(GetMgr(), 1, bb);
    func_001FA0B0(p + 0x4D0, CVector_ENM_DAY(p + 0xA48));
    func_001F9E80(p + 0x4D0, func_00516E40(p + 0xA54));
    func_00278B20(p, p + 0xA48);
    func_00278B80(p, p + 0xA54);
    void* r = func_001F7C90(1, 5);
    char buf[0x20];
    if (*(s32*)(p + 0xA80) >= 0) {
        func_00681230(buf, D_00943E10, *(s32*)(p + 0xA80));
        s32 k = func_000FE040(func_000FDA10(r, 4), buf);
        if (k >= 0) {
            CD_000FD0C0 o = func_000FE1A0(func_000FDA10(func_000FDA10(r, 4), k));
            func_002A3540(p + 0xD2C, o.f14);
        }
    }
    ((UnkVirt_0090F4E0*)(p + 0x5A0))->v2(func_000FDA10(func_000FDA10(r, 0), 1)->f14);
    func_000DA520(p + 0x4B0, p + 0x5A0, func_000FDA10(r, 1));
    func_0039C850(p + 0x5A0, 0xF, func_000FDA10(r, 2)->f14, 0);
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
    SETI(12);
    SETI(13);
    SETI(14);
    *(void**)(p + 0x594) = p + 0x5A0;
    *(void**)(p + 0x598) = p + 0x5A0;
    func_001F9D00(p + 0x4D0);
    {
        CD_000FD0C0 o = func_000FE1A0(func_000FDA10(func_000FDA10(r, 4), 2));
        s32 b = *(volatile s32*)&o.f18;
        func_0029BE30(p + 0xAB0, o.f14, b);
        *(s32*)(p + 0xAB8) = 0;
    }
    *(s32*)p = D_00872968;
    func_002F39C0(p + 0xA9C);
    func_002F3A00(p + 0xA9C, 4.0f);
    *(CC_00201E80**)(p + 0xD1C) = new CC_00201E80(func_001ECFA0(D_00872F48));
    return p;
}
