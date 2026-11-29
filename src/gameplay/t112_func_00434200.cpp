#include "common.h"
struct C_0084A2C0 {
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct N434200 { C_0084A2C0 a; C_0084A2C0 b; };
struct S434200 { s32 n; s32 n4; };
extern "C" N434200* func_00434400(S434200* s, s32 i);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_001F94F0(const C_0084A2C0* a, const C_0084A2C0* b);
extern "C" C_0084A2C0 func_0016F6D0(f32 f, const C_0084A2C0& v);
extern "C" void func_001F92E0(C_0084A2C0* d, const C_0084A2C0& v);
extern "C" void func_001F92F0(C_0084A2C0* d, const C_0084A2C0& v);
extern "C" void func_00434200(S434200* self) {
    for (s32 j = 0; j < 10; j++) {
        for (s32 i = 0; i < self->n; i++) {
            s32 p = i - 1;
            N434200* n = func_00434400(self, i);
            C_0084A2C0 a = func_000ED300(n->a, func_00434400(self, i)->b);
            n = func_00434400(self, p);
            C_0084A2C0 b = func_000ED300(n->a, func_00434400(self, p)->b);
            C_0084A2C0 d = func_000ED2F0(b, a);
            f32 f = func_001F94F0(&a, &b);
            if (f > 0.0f) {
                C_0084A2C0 e = func_0016F6D0((f - (f32)self->n4) / f, d);
                if (i == -1) {
                    func_001F92F0(&func_00434400(self, p)->b, e);
                } else if (p == -1) {
                    func_001F92E0(&func_00434400(self, i)->b, e);
                } else {
                    func_001F92E0(&func_00434400(self, i)->b, func_0016F6D0(0.5f, e));
                    func_001F92F0(&func_00434400(self, p)->b, func_0016F6D0(0.5f, e));
                }
            }
        }
    }
}
