#include "common.h"
#define V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
class UnkVirt_002C3CF0 {
public:
    char pad[8];
    V4(0) V4(1) V4(2) virtual void v12x();
    virtual s32 v13(s32 a, s32 b);
    V4(3) V4(4) V4(5)
    virtual void v26(); virtual void v27();
    virtual s32 v28(s32 a, s32 b);
};
extern "C" char D_0087C320[];
extern "C" s32 func_000E6890(void* p);
struct S2C3CF0 {
    char pad0[0x20];
    s8 c20;
    char pad21[0x28 - 0x21];
    s32 n28;
    char pad2C[4];
    s32 n30, n34, n38, n3C;
};
extern "C" void func_002C38B0(S2C3CF0* s, s32 a, s32 b);
extern "C" UnkVirt_002C3CF0* func_002C3480(S2C3CF0* s);
extern "C" s32 func_002C3340(s32 v);
extern "C" void func_002C3CF0(S2C3CF0* s, s32 a) {
    s32 n = a * func_000E6890(D_0087C320) / 30;
    if (n <= 0) n = 1;
    switch (s->n28) {
    case 1:
    case 3:
    case 4:
    case 5: {
        func_002C38B0(s, 4, 0);
        UnkVirt_002C3CF0* x = func_002C3480(s);
        s->n34 = func_002C3340(x->v13(s->c20, 2));
        s->n38 = n;
        s->n3C = n;
        s->n30 = func_002C3340((s32)(f32)x->v28(s->c20, 2));
        break;
    }
    }
}
