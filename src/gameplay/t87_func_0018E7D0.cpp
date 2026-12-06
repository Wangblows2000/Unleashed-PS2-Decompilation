#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
class CO_000DCC90_000D2760 { public: char pad[0xC]; CO_000DCC90_000D2760(const char*); ~CO_000DCC90_000D2760(); };
struct Q { f32 x, y, z, w; };
struct M { f32 m[16]; };
extern "C" const char* D_00870B90;
extern "C" const CVector D_007C2DD0;
extern "C" Q D_007C2DC0;
extern "C" void func_0016ECF0(char*);
extern "C" void func_0016E760(char*, const CO_000DCC90_000D2760&);
extern "C" CVector func_000DB420(const CVector&, const CVector&);
extern "C" void func_00183660(char*);
extern "C" void func_00188120(char*, f32);
extern "C" Q func_0016DF10(char*);
extern "C" M func_001FA1B0(const Q&);
extern "C" CVector func_001FA620(const M&, const CVector&);
extern "C" void func_001859B0(char*, CVector*);
inline void h1(char* s) { func_000DB420(*(CVector*)(s + 0x130), D_007C2DD0); }
extern "C" void func_0018E7D0(char* s) {
    func_0016ECF0(s);
    {
        CO_000DCC90_000D2760 t(D_00870B90);
        func_0016E760(s, t);
    }
    h1(s);
    *(u8*)(s + 0x464) = 1;
    func_00183660(s);
    func_00188120(s, 100.0f);
    *(f32*)(s + 0x330) = D_007C2DC0.x;
    *(f32*)(s + 0x334) = D_007C2DC0.y;
    *(f32*)(s + 0x338) = D_007C2DC0.z;
    *(f32*)(s + 0x33C) = D_007C2DC0.w;
    CVector a(0.0f, 0.0f, 1.0f);
    func_000DB420(a, func_001FA620(func_001FA1B0(func_0016DF10(s)), a));
    func_001859B0(s, &a);
}
