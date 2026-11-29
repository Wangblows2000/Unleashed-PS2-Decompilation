#include "common.h"
struct W { u32 d[4]; };
struct O { u32 d[4]; };
extern O D_008771D0;
extern W D_008984F0;
extern O* D_00872C64;
extern s8 D_00872C54;
extern "C" void func_000D2F60(O*);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(O* m, void (*d)(), W* b);
extern "C" void func_000D3120(O*, s32);
extern "C" void func_000DED30();
extern "C" void func_00218440(void* p, f32 a);
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(void* p, f32 a, f32 b, f32 c);
extern "C" f32 D_008709B0;
struct T { char pad[0xC8]; void* c8; void* cc; };
struct S { char pad[4]; T* t; };
extern "C" void func_004C1180(S* s) {
    if (s->t->cc) {
        func_00218440(s->t->cc, D_008709B0);
        f32 r = func_0067B168();
        func_002184A0(s->t->cc, 1.17549435e-38f, 3.40282347e+38f, r);
    }
    if (s->t->c8) {
        func_00218440(s->t->c8, D_008709B0);
        f32 r = func_0067B168();
        func_002184A0(s->t->c8, 1.17549435e-38f, 3.40282347e+38f, r);
    }
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            func_00539F80(&D_008771D0, func_000D2F90, &D_008984F0);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    func_000D3120(D_00872C64, 0xB);
    func_000DED30();
}
