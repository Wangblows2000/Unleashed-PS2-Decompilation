#include "common.h"
struct M { char b[0x40]; } __attribute__((aligned(16)));
struct Q4 { f32 x, y, z, w; };
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Self { char pad[0x1B8]; s32 n1B8; };
extern "C" void* D_00873234;
extern "C" char D_00872CEC;
extern "C" char D_0087C600[];
extern "C" char D_00898600[];
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" Q4 func_001F8BE0(const C_0084A2C0& a, const C_0084A2C0* b);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0* v, f32 f);
extern "C" C_0084A2C0 func_000ED300(void* a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_001FA0A0(M* m);
extern "C" void func_001FA0B0(M* m, C_0084A2C0* v);
extern "C" void func_001F9E80(M* m, Q4* q);
extern "C" void func_002AFA30(void* p, s32 a, M* m);
extern "C" void func_002AFAE0(void* p, s32 a, s32 b);
inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00898600);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_004C78F0(Self* self, s32 f, void* a, const C_0084A2C0* b) {
    M m;
    s32 id = self->n1B8;
    C_0084A2C0 v;
    if (f) {
        Q4 q;
        q = func_001F8BE0(C_0084A2C0(0.0f, 1.0f, 0.0f), b);
        func_000DB420(v, func_000ED300(a, func_0016F6D0(b, 0.05f)));
        func_001FA0A0(&m);
        func_001FA0B0(&m, &v);
        func_001F9E80(&m, &q);
        func_002AFA30(inst(), id, &m);
        func_002AFAE0(inst(), id, 0);
    } else {
        func_002AFAE0(inst(), id, 1);
    }
}
