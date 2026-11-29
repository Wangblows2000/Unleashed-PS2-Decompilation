#include "common.h"
extern "C" void func_001F9760(void* a, const void* b);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct T4 { s32 a, b, c, d; };
extern "C" V D_007C2DD0;
extern "C" T4 D_007664A0[];
extern "C" void func_0043C700(void* p, f32 t);
extern "C" V func_0043CCC0(void* p);
extern "C" void func_00479E40(void* self, V v);
extern "C" void func_0047A2C0(void* self, V v);
extern "C" void func_0047ABB0(void* self, s32 i, V v);
extern "C" void func_0047A810(void* self, V v);
struct S { char pad0[0x190]; f32 t; char pad1[0x4C0 - 0x194]; char sub[0x50]; s32 n; };
extern "C" void func_0047AC90(S* self) {
    func_0043C700(self->sub, self->t);
    if (self->n == -1) {
        V v(D_007C2DD0);
        func_00479E40(self, v);
        func_0047A2C0(self, v);
        func_0047ABB0(self, 0, v);
        func_0047ABB0(self, 1, v);
        func_0047ABB0(self, 2, v);
        func_0047A810(self, v);
    } else {
        V w = func_0043CCC0(self->sub);
        if (D_007664A0[self->n].a) {
            func_00479E40(self, w);
            func_0047A2C0(self, w);
        }
        if (D_007664A0[self->n].b) {
            func_0047ABB0(self, 0, w);
        }
        if (D_007664A0[self->n].c) {
            func_0047ABB0(self, 1, w);
            func_0047ABB0(self, 2, w);
        }
        if (D_007664A0[self->n].d) {
            func_0047A810(self, w);
        }
    }
}
