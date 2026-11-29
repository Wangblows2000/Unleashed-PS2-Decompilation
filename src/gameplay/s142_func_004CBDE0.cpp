#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern char* D_0087448C;
extern "C" C_0084A2C0* func_00473130(void*);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_001F9760(C_0084A2C0*, void*);
extern "C" void func_001F94D0(C_0084A2C0*, f32);
extern "C" int func_00298870(void*, int);
struct P { int a, b; };
extern "C" void func_00298E00(void*, int, P);
extern "C" void func_00298C50(void*, int, int);
extern "C" u8 D_00804320[];
extern "C" void func_004CBDE0(char* self) {
    char* s1 = D_0087448C;
    P z;
    z.b = 0;
    z.a = 0;
    func_000DB420(*(C_0084A2C0*)(self + 0x60), *func_00473130(*(void**)self));
    func_000DB420(*(C_0084A2C0*)(self + 0x50), *(C_0084A2C0*)(s1 + 0x520));
    *(f32*)(self + 0x54) += *(f32*)(s1 + 0xE2C);
    C_0084A2C0 v;
    func_001F9760(&v, D_00804320);
    func_001F94D0(&v, *(f32*)(s1 + 0xE30));
    f32 t68 = *(f32*)(self + 0x68) - v.z;
    f32 t64 = *(f32*)(self + 0x64) + *(f32*)(s1 + 0xE34);
    f32 t60 = *(f32*)(self + 0x60) - v.x;
    func_000DB420(*(C_0084A2C0*)(self + 0x60), C_0084A2C0(t60, t64, t68));
    func_000DB420(*(C_0084A2C0*)(self + 0x30), *(C_0084A2C0*)(self + 0x50));
    func_000DB420(*(C_0084A2C0*)(self + 0x40), *(C_0084A2C0*)(self + 0x60));
    int r = func_00298870(*(void**)(self + 4), 5);
    *(int*)(self + 0x94) = r;
    func_00298E00(*(void**)(self + 4), r, z);
    func_00298C50(*(void**)(self + 4), *(int*)(self + 0x94), 1);
}
