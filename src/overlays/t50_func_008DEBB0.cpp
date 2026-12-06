#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() {}
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
struct Q { f32 x, y, z, w; };
struct MR { f32 m[16]; };
#define FV(o) (*(f32*)(s + (o)))
#define IV(o) (*(s32*)(s + (o)))
#define VV(o) (*(CVector_ENM_NIGH*)(s + (o)))
extern "C" {
extern CVector_ENM_NIGH D_00880F30;
extern Q D_00880F90;
extern CVector_ENM_NIGH D_007C2DD0;
extern CVector_ENM_NIGH D_007A7090;
void func_00278A30(u8*, f32);
void func_00517E30(CVector_ENM_NIGH*, const void*);
void func_00516E40(Q*, const void*);
void func_001FA130(void* m, const CVector_ENM_NIGH* t, const Q* r, const CVector_ENM_NIGH* sc);
void func_00278B20(u8*, void*);
void func_00278B80(u8*, void*);
MR func_001F8A30(const void*);
CVector_ENM_NIGH func_008D0240(const MR&, const CVector_ENM_NIGH&);
CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
s32 func_008DF940(u8*, CVector_ENM_NIGH*);
Q func_001F8AC0(const Q&, s32);
void func_00278BB0(u8*, const Q&);
void func_00278B10(u8*, f32, f32, f32);
void func_00279180(u8*);
void func_008DF5D0(u8*);
CVector_ENM_NIGH func_008DEE50(CVector_ENM_NIGH*, void*);
}
extern "C" void func_008DEBB0(u8* s) {
    func_00278A30(s, FV(0x9CC));
    {
        CVector_ENM_NIGH p;
        func_00517E30(&p, s + 0x9A4);
        Q q;
        f32 f = FV(0x9DC);
        CVector_ENM_NIGH sc(f, f, f);
        func_00516E40(&q, s + 0x9B0);
        func_001FA130(s + 0x4D0, &p, &q, &sc);
    }
    func_00278B20(s, s + 0x9A4);
    func_00278B80(s, s + 0x9B0);
    func_008D0250(&VV(0xAF0), func_008D0240(func_001F8A30(s + 0x530), D_00880F30));
    func_00278BB0(s, func_001F8AC0(D_00880F90, IV(0xBBC) = func_008DF940(s, &VV(0xAF0))));
    func_00278B10(s, FV(0x9DC), FV(0x9DC), FV(0x9DC));
    func_00279180(s);
    func_008DF5D0(s);
    IV(0xBA0) = IV(0x9E4);
    func_008D0250(&VV(0xB00), D_007C2DD0);
    func_008D0250(&VV(0xB10), D_007C2DD0);
    func_008D0250(&VV(0xB20), D_007A7090);
    IV(0xB30) = 0;
    FV(0xB34) = 1.0f;
    IV(0xB38) = 0;
    func_008DEE50(&VV(0xB80), s + 0x9A4);
    IV(0xBC4) = 0;
    IV(0xBC0) = 0;
    IV(0xBC8) = 0;
    IV(0xBCC) = 0;
    IV(0xBE4) = 0;
    IV(0xBD4) = 0;
    IV(0xBE8) = 0;
    IV(0xBEC) = 0;
    IV(0xBF0) = 0;
    IV(0xBD0) = 0;
    IV(0xBD8) = 0;
    IV(0xBDC) = 1;
    IV(0xBF4) = 1;
    IV(0xBF8) = 0;
    IV(0xBFC) = 0;
    IV(0xC00) = 0;
    IV(0xB98) = 0;
    s[0xB90] = 0;
    IV(0xBA4) = 0;
    FV(0xBA8) = FV(0x9A8);
    FV(0xBAC) = 0.5f;
    IV(0xBB0) = 0;
    func_008D0250(&VV(0xB40), D_007C2DD0);
    func_008DEE50(&VV(0xB70), s + 0x9A4);
    IV(0xA3C) = 0;
    IV(0xA40) = 0;
    IV(0xA44) = 0;
    IV(0x990) = 0;
    IV(0x994) = 0;
    IV(0x998) = 0;
    IV(0xB94) = 0;
    IV(0xB9C) = 0;
    IV(0xA4C) = 0;
    FV(0xBB4) = 4.0f;
    FV(0xBB8) = 3.5f;
}
