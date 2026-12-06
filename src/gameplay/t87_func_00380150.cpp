#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct M { char b[0x40]; };
struct Q { char b[0x10]; };
extern "C" CVector func_000DB420(const CVector&, const CVector&);
extern "C" CVector func_000ED2F0(const CVector&, const CVector&);
extern "C" char D_00880F30[];
extern "C" char D_00880F90[];
extern "C" M func_001F8A30(char*);
extern "C" CVector func_001DA790(const M&, void*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" Q func_001F8AC0(void*, int);
extern "C" void func_00278BB0(char*, const Q&);
inline int cl(int d, int mx) {
    int u = d & 0xFFFF;
    if (u & 0x8000) {
        u -= 0x10000;
        if (u < -mx) u = -mx;
    } else {
        if (u > mx) u = mx;
    }
    return u;
}
extern "C" void func_00380150(char* s, const CVector* t, int mx, f32 k) {
    CVector d = func_000ED2F0(*t, *(CVector*)(s + 0x520));
    *(int*)(s + 0xA4C) += cl(((int)(10430.378f * func_0067B4B8(-d.z, d.x)) + 0x4000) - *(int*)(s + 0xA4C), mx);
    int v = *(int*)(s + 0xA4C);
    func_00278BB0(s, func_001F8AC0(D_00880F90, v));
    func_000DB420(*(CVector*)(s + 0xA50), func_001DA790(func_001F8A30(s + 0x530), D_00880F30));
    *(f32*)(s + 0xA80) = *(f32*)(s + 0xA50) * k;
    *(f32*)(s + 0xA88) = *(f32*)(s + 0xA58) * k;
}
