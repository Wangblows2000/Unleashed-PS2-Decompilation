#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() {}
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct M { f32 m[16]; };
struct V3 { f32 x, y, z; };
struct P {
    V3 a; V3 c; V3 b; char pad[0x28 - 0x24]; V3 d; s32 ang1; s32 ang2; s32 r3C; f32 len;
};
extern M D_007C2DE0;
extern "C" void func_000F2810(V3* d, s32* a, s32* b);
extern "C" void func_001FA490(M* d, const M* s);
extern "C" void func_001F9EC0(M* m, s32 a);
extern "C" void func_001F9F50(M* m, s32 a);
extern "C" C_0084A2C0 func_001FA620(const M& m, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" void func_00517E30(C_0084A2C0* d, V3* s);
extern "C" void Vec3_Normalize(C_0084A2C0* v);
extern "C" s32 func_000D76A0(C_0084A2C0* a, C_0084A2C0* b, V3* c);
extern "C" f32 func_00516E00(f32 x);
extern "C" void func_000F68F0(char* self, P* p) {
    if (!p) p = (P*)(self + 0x14C);
    p->d.x = p->b.x - p->a.x;
    p->d.y = p->b.y - p->a.y;
    p->d.z = p->b.z - p->a.z;
    func_000F2810(&p->d, &p->ang1, &p->ang2);
    {
    M m;
    func_001FA490(&m, &D_007C2DE0);
    func_001F9EC0(&m, p->ang1);
    func_001F9F50(&m, p->ang2);
    C_0084A2C0 up(0.0f, 1.0f, 0.0f);
    func_000DB420(&up, func_001FA620(m, up));
    C_0084A2C0 c;
    func_00517E30(&c, &p->c);
    Vec3_Normalize(&c);
    p->r3C = func_000D76A0(&c, &up, &p->d);
    }
    p->len = func_00516E00(p->d.x * p->d.x + p->d.y * p->d.y + p->d.z * p->d.z);
}
