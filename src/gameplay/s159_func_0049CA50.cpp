#include "common.h"
struct Q { u32 a[4]; };
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" void func_00517E30(C_0084A2C0*, int);
class C_0084A2C0 {
public:
    char pad[0xC];
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(int a) { func_00517E30(this, a); }
    virtual ~C_0084A2C0() {}
};
struct S2C { u8 on; char p[3]; void* h; char z[0x20]; };
extern "C" C_0084A2C0 func_0016DE60(void*);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_001F92F0(C_0084A2C0*, C_0084A2C0*);
extern "C" void func_001F92E0(C_0084A2C0*, C_0084A2C0*);
extern "C" void func_001F94D0(C_0084A2C0*, f32);
extern "C" void func_001F97A0(Q*, C_0084A2C0*);
extern "C" void func_002C2510(S2C*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(S2C*, void (*)(), void*);
extern "C" void func_002C50D0(void*, int, Q*);
extern S2C D_00874A00;
extern char D_00898260[];
extern S2C* D_00873264;
extern s8 D_00872C2C;
extern int** D_00872D68;
struct Ent { u8 on; char p[7]; f32 f; char q[4]; };
extern Ent D_00801664[];
extern "C" void func_0049CA50(void* self, int id, int idx, f32 s) {
    if (id == -1) return;
    if (!D_00801664[idx].on) return;
    Q q;
    C_0084A2C0 v80;
    s *= D_00801664[idx].f;
    func_000DB420(v80, func_0016DE60(self));
    if (s != 1.0f) {
        int* x = *D_00872D68;
        char* b = x ? (char*)*(int*)x : 0;
        C_0084A2C0 v70((int)(b + 0x14C));
        func_001F92F0(&v80, &v70);
        func_001F94D0(&v80, s);
        func_001F92E0(&v80, &v70);
    }
    func_001F97A0(&q, &v80);
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, D_00898260);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    S2C* g = D_00873264;
    if (g) {
        if (g->on) {
            if (g->h) func_002C50D0(g->h, id, &q);
        }
    }
}
