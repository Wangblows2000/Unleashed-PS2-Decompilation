#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
typedef CVector V;
struct Q { f32 a, b, c, d; };
struct M { f32 m[16]; };
extern "C" f32 D_00870060;
extern "C" char D_007C2DE0[];
extern "C" Q D_007C2DC0;
extern "C" void func_001FA490(M* d, const void* s);
extern "C" int func_001F8060(void* s);
extern "C" void func_001F7510(int, Q*);
extern "C" void func_001F9E80(M*, Q*);
extern "C" M func_001FA300(f32);
extern "C" M func_001FA270(f32);
extern "C" void Matrix4_Multiply_InPlace(M*, const M&);
extern "C" void func_00517E30(V*, void*);
extern "C" V func_001F9C80(const M&);
extern "C" V func_0016F6D0(const V&, f32);
extern "C" V func_000ED300(const V&, const V&);
extern "C" void func_0035C2E0(void*, const V&, const V&, f32, f32, f32);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_003EAA10(char* s) {
    Q q = D_007C2DC0;
    M m;
    func_001FA490(&m, D_007C2DE0);
    func_001F7510(func_001F8060(s), &q);
    func_001F9E80(&m, &q);
    Matrix4_Multiply_InPlace(&m, func_001FA300(D_00870060 * *(f32*)(s + 0x1B4)));
    Matrix4_Multiply_InPlace(&m, func_001FA270(D_00870060 * *(f32*)(s + 0x1B0)));
    V v;
    func_00517E30(&v, s + 0x178);
    V u = func_000ED300(v, func_0016F6D0(func_001F9C80(m), *(f32*)(s + 0x1B8)));
    func_0035C2E0(s + 0x270, v, u, *(f32*)(s + 0x1A8), *(f32*)(s + 0x1AC), *(f32*)(s + 0x1A4));
    func_001F9D70(s + 0xC0, s + 0x2B0);
}
