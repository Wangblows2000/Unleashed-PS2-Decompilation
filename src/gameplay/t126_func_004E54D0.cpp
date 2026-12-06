#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct M { f32 m[16]; };
struct Q { f32 x, y, z, w; Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct S8 { u32 a, b; };
struct W { u32 d[4]; };
extern S8 D_00872C50;
extern W D_008988E0;
extern S8* D_00873080;
extern s8 D_00872C4C;
extern "C" char* D_00872F48;
extern "C" f32 D_00870424;
extern "C" void* func_000D94E0();
extern "C" void func_00520C30(M* m);
extern "C" void func_00518650(M* d, M* s, int n);
extern "C" void func_000D9530(char* p);
extern "C" M* func_000D9350();
extern "C" void func_001FA490(M* d, const M* s);
extern "C" V func_001FA620(const M& m, const V& v);
extern "C" V func_000DB420(V* d, const V& s);
extern "C" M func_001FA1B0(const Q& q);
extern "C" f32 func_0067B4B8(f32 y, f32 x);
extern "C" void func_005186D0(void* d, void* s, int n);
extern "C" void func_00222930(S8* m);
extern "C" void func_00222940();
extern "C" void func_00539F80(S8* m, void (*d)(), W* b);
extern "C" int func_00222AB0(S8* m);
extern "C" void Matrix4_Multiply(M* d, M* a, void* b);
extern "C" void* func_003D7D90(void* p);
extern "C" void func_0051E430(void* a, void* b, int c);
extern "C" void func_0051D960(void* a, void* b, void* c, void* d, M* m, void* e, int f);
extern "C" void func_005239A0(void* a, void* b, void* c, int d, int e);
struct P { char p0[4]; void* n4; char p8[8]; void* n10; void* n14; void* n18; };
static inline S8* inst() {
    if (!D_00873080) {
        if (!D_00872C4C) {
            func_00222930(&D_00872C50);
            func_00539F80(&D_00872C50, func_00222940, &D_008988E0);
            D_00872C4C = 1;
        }
        D_00873080 = &D_00872C50;
    }
    return D_00873080;
}
extern "C" void func_004E54D0(char* self, void* mtx, P* p) {
    M a;
    M m2;
    M b;
    void* r0 = func_000D94E0();
    func_00520C30(&a);
    func_00518650(&a, &a, 0x3FFF);
    func_000D9530(self + 0x33C);
    func_001FA490(&b, func_000D9350());
    V up(1.0f, 0.0f, 0.0f);
    func_000DB420(&up, func_001FA620(b, up));
    Q q = *(Q*)(D_00872F48 + 0x110);
    V d = func_001FA620(func_001FA1B0(q), V(0.0f, 0.0f, 1.0f));
    s32 v = (s32)(10430.378f * func_0067B4B8(-d.z, d.x));
    func_005186D0(mtx, mtx, (s32)(182.04444f * (0.0054931640625f * (f32)(v + 0x4000) - 180.0f)));
    func_005186D0(mtx, mtx, -(s32)(D_00870424 * func_0067B4B8(up.z, up.x)));
    f32 x, y, z;
    if (func_00222AB0(inst())) {
        x = 12.3f;
        y = -5.9f;
        z = -5.0f;
    } else {
        x = 3.0f;
        y = -1.8f;
        z = -13.0f;
    }
    a.m[12] = x;
    a.m[13] = y;
    a.m[14] = z;
    Matrix4_Multiply(&m2, &a, mtx);
    void* n = p->n14;
    func_0051E430(n, func_003D7D90(p), 0);
    func_0051D960(p->n10, p->n14, p->n4, p->n18, &m2, r0, 1);
    func_005239A0(p->n4, p->n10, p->n14, (s32)0x80000000, 0);
}
