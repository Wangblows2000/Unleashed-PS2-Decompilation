#include "common.h"
class C_0084A2C0;
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct Q4 { f32 x, y, z, w; };
struct X { char pad[0x10]; void* p10; };
extern "C" char D_008144F0[];
extern "C" char D_00814510[];
extern "C" char D_00814520[];
extern "C" char D_00814530[];
extern "C" char D_00814540[];
extern "C" char D_00814550[];
extern "C" char D_00814560[];
extern "C" char D_00814570[];
extern "C" Q4 D_007C2DC0;
extern "C" Q4* func_001EF2D0(void* p);
extern "C" void func_0029FDC0(void* p, const Q4* q);
extern "C" C_0084A2C0 func_0029FDE0(void* p, const char* n);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_004E9530(X* x, s32 idx, s32 flag) {
    C_0084A2C0 r(0.0f, 0.0f, 0.0f);
    if (x->p10) {
        char* tbl[8] = { D_008144F0, D_00814510, D_00814520, D_00814530, D_00814540, D_00814550, D_00814560, D_00814570 };
        if (flag) {
            Q4 q;
            q = *func_001EF2D0(x->p10);
            func_0029FDC0(x->p10, &D_007C2DC0);
            func_000DB420(r, func_0029FDE0(x->p10, tbl[idx]));
            func_0029FDC0(x->p10, &q);
        } else {
            func_000DB420(r, func_0029FDE0(x->p10, tbl[idx]));
        }
    }
    return r;
}
