#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
class CC_001FA490 { public: f32 m[16]; CC_001FA490(const CC_001FA490& o); };
struct Q24BE20 { f32 x, y, z, w; };
extern "C" char D_00880F30[];
extern "C" CVector func_001F9D00(const void* m);
extern "C" void func_001EF1E0(void* s, const CVector& v);
extern "C" void func_001F9D70(CC_001FA490* m, const CVector& v);
extern "C" Q24BE20 func_001F8B90(const CC_001FA490* m);
extern "C" void func_001EF2A0(void* s, const Q24BE20& q);
extern "C" CVector func_001DA790(const CC_001FA490& m, void* d);
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" f32 func_0067B4B8(f32 a, f32 b);
extern "C" void func_0024BE20(char* s, const CC_001FA490* mat) {
    func_001EF1E0(s, func_001F9D00(mat));
    CC_001FA490 m(*mat);
    func_001F9D70(&m, CVector(0.0f, 0.0f, 0.0f));
    func_001EF2A0(s, func_001F8B90(&m));
    func_000DB420(s + 0x460, func_001DA790(m, D_00880F30));
    f32 r = func_0067B4B8(-*(f32*)(s + 0x468), *(f32*)(s + 0x460));
    *(s32*)(s + 0x3CC) = (s32)(10430.378f * r) + 0x4000;
    *(u8*)(s + 0x38D) = 1;
}
