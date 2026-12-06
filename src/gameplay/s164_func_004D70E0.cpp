#include "common.h"
struct M { char b[0x40]; } __attribute__((aligned(16)));
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct P { char pad[0x4B8]; u8 b4B8; };
struct O {
    char pad0[0x21];
    u8 b21;
    char pad22[0x184 - 0x22];
    u8 b184;
    u8 b185;
    char pad186[2];
    s32 n188;
    s32 n18C;
};
struct E { char pad[4]; O* p4; };
struct Self {
    char pad0[0x4C];
    u8 b4C;
    char pad4D[3];
    P* p50;
    char pad54[4];
    s32 n58;
};
extern "C" void* D_00873234;
extern "C" char D_00872CEC;
extern "C" char D_0087C600[];
extern "C" char D_00898770[];
extern "C" char D_007C2DE0[];
extern "C" f32 D_00872780;
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void* func_000D6BD0(u32 n);
extern "C" P* clConsoleModel_Construct(void* p, Self* s);
extern "C" void func_004D60A0(P* p, void* a);
extern "C" void func_004D65B0(P* p, s32 a, s32 b, s32 c, f32 f);
extern "C" void func_003F4660(P* p, const C_0084A2C0& v);
extern "C" void func_001FA490(M* m, const char* s);
extern "C" s32 func_002AF780(void* p, s32 a, M* m, s32 b, s32 c);
extern "C" E* func_002AFD00(void* p, s32 a);
extern "C" void func_000E5580(O* o, s32 a);
extern "C" void func_002AFAE0(void* p, s32 a, s32 b);
inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00898770);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_004D70E0(Self* self, void* a) {
    void* p = func_000D6BD0(0x570);
    if (p) p = clConsoleModel_Construct(p, self);
    self->p50 = (P*)p;
    func_004D60A0(self->p50, a);
    self->p50->b4B8 = 0;
    func_004D65B0(self->p50, 0, 1, 0, 0.2f);
    func_003F4660(self->p50, C_0084A2C0(0.0f, D_00872780, 0.0f));
    M m;
    func_001FA490(&m, D_007C2DE0);
    self->n58 = func_002AF780(inst(), 0x159, &m, 0, 1);
    if (self->n58 != -1) {
        O* o = func_002AFD00(inst(), self->n58)->p4;
        func_000E5580(o, 2);
        o->b184 = 1;
        o->b185 = 0;
        o->n188 = 5;
        o->n18C = 1000;
        o->b21 &= 0xF7;
        func_002AFAE0(inst(), self->n58, 1);
    }
    self->b4C = 1;
}
