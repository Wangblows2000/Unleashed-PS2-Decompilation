#include "common.h"
struct M { char b[0x40]; } __attribute__((aligned(16)));
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct E { C_0084A2C0 v0; C_0084A2C0 v10; M m20; };
struct S { s32 n0; s32 n4; char pad[8]; C_0084A2C0 v10; C_0084A2C0 v20; M m30; };
extern "C" M D_007C2DE0;
extern "C" C_0084A2C0 func_001F9D00(const M* m);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_001FA490(M* d, const M* s);
extern "C" E* func_00434400(S* s, s32 i);
extern "C" void func_00433F10(S* s, const M* m) {
    C_0084A2C0 v = func_001F9D00(m);
    func_000DB420(s->v10, v);
    func_000DB420(s->v20, C_0084A2C0(0.0f, 0.0f, 0.0f));
    func_001FA490(&s->m30, &D_007C2DE0);
    for (s32 i = 0; i < s->n0; i++) {
        s32 k = s->n4 * (i + 1);
        func_000DB420(func_00434400(s, i)->v0, v);
        func_00434400(s, i)->v0.y -= (f32)k;
        func_000DB420(func_00434400(s, i)->v10, C_0084A2C0(0.0f, 0.0f, 0.0f));
        func_001FA490(&func_00434400(s, i)->m20, &D_007C2DE0);
    }
}
