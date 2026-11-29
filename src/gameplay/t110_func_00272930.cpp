#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct M44 { f32 m[16]; };
struct A { char pad[0x4E]; u8 b4E; char pad2[0x60 - 0x4F]; f32 f60; char pad3[0x140 - 0x64]; f32 f140, f144, f148; };
struct B {
    char pad[0x37C]; u8 b37C; char p1[0x39E - 0x37D]; u8 b39E; char p2[0x3CC - 0x39F]; void* p3CC;
    char p3[0x14B0 - 0x3D0]; f32 f14B0; char p4[0x1680 - 0x14B4]; char f1680[0x17D0 - 0x1680];
    C_0084A2C0 v17D0; C_0084A2C0 v17E0; char p5[0x1820 - 0x17F0]; u8 b1820; u8 b1821; u8 b1822;
};
extern "C" C_0084A2C0 D_00880F30;
extern "C" s32 func_00248400(B*);
extern "C" void func_0024B900(B*, void*);
extern "C" void func_002676B0(A*, s32, B*);
extern "C" void func_001FA2C0(M44*, void*);
extern "C" C_0084A2C0 func_001DA790(M44*, const C_0084A2C0&);
extern "C" f32 func_001F96E0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void* func_001EF220(B*);
extern "C" C_0084A2C0 func_000ED2F0(void*, const C_0084A2C0&);
extern "C" f32 func_00516E00(f32);
extern "C" s32 func_00272930(A* a, B* b) {
    if (func_00248400(b)) {
        if (!b->b39E) {
            if (b->b1822) {
                func_0024B900(b, b->f1680);
                func_002676B0(a, 0xB, b);
                a->b4E = 1;
                return 1;
            }
            if (b->b1820) {
                C_0084A2C0 v1(b->v17E0);
                M44 m;
                func_001FA2C0(&m, b->p3CC);
                C_0084A2C0 v2 = func_001DA790(&m, D_00880F30);
                if (func_001F96E0(v2, v1) > 0.1f) {
                    C_0084A2C0 v3(b->v17D0);
                    C_0084A2C0 v4 = func_000ED2F0(func_001EF220(b), v3);
                    if (func_001F96E0(v4, v1) > 0.0f) {
                        func_002676B0(a, 0xA, b);
                        b->b37C = 1;
                        return 1;
                    }
                }
            }
        }
    }
    if (b->f14B0 <= 0.39999998f) goto fail;
    func_002676B0(a, 3, b);
    f32 r = func_00516E00(a->f140 * a->f140 + a->f148 * a->f148);
    a->f60 = r;
    if (r < 0.5f) a->f60 = 0.5f;
    if (a->f144 < 0.0f) a->f144 = 0.0f;
    b->b37C = 0;
    return 1;
fail:
    return 0;
}
