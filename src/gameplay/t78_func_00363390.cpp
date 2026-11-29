#include "common.h"
struct V16_00363390 { f32 x, y, z, w; };
struct M_00363390 { char b[0x40]; };
class C_0084A2C0;
extern "C" void func_00517E30(C_0084A2C0* d, const V16_00363390* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const V16_00363390& v) { func_00517E30(this, &v); }
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001EF230(void* o, V16_00363390* out);
extern "C" void func_00363760(void* e, M_00363390* out);
extern "C" C_0084A2C0 func_001DA790(M_00363390* m, const C_0084A2C0& v);
struct G_00363390 { char pad[0xC]; void* pC; };
extern G_00363390* D_00872CE8;
struct E_00363390 { s16 h0; s16 h2; char pad[0x64]; };
struct P_00363390 { int k; f32 f; };
struct H_00363390 { char pad[8]; int n; };
struct S_00363390 { int a0; H_00363390* p4; E_00363390* p8; char pad[0x10]; P_00363390* p1C; };
extern "C" f32 func_00363390(S_00363390* self, int id) {
    E_00363390* e = self->p8;
    for (int i = 0; i < self->p4->n; i++, e++) {
        if (e->h2 == id) {
            P_00363390* p = &self->p1C[i];
            if (p->k == 1) return p->f;
            if (D_00872CE8->pC) {
                V16_00363390 a;
                M_00363390 m;
                func_001EF230(D_00872CE8->pC, &a);
                func_00363760(e, &m);
                C_0084A2C0 r = func_001DA790(&m, C_0084A2C0(a));
                if (r.x > 0.0f) return 1.0f;
                return 0.0f;
            }
        }
    }
    return 0.0f;
}
