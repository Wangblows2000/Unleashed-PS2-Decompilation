#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
struct H { char pad[4]; s16 sz; };
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_008621F8() {}
};
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct S : BA, BB {
    u8 pad24[0x520 - 0x24];
    u8 m520[0x10];
    u8 m530[0x5D4 - 0x530];
    H* p5D4;
    void* p5D8;
    u8 pad5DC[0x614 - 0x5DC];
    f32 f614;
    void* pos() { return m520; }
    void* rot() { return m530; }
};
extern "C" void* D_00872F58;
extern "C" void* D_00872FAC;
extern "C" u8 D_007C2DC0[];
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" H* hkpSphereShape_Construct(H* p, f32 r);
// CC_0020EFE0: placeholder class whose out-of-line ctor is CCharacterProxy_Construct (0x0020EFE0).
class CC_0020EFE0 {
public:
    char pad[0x1B0];
    CC_0020EFE0(BB* owner, void* shape, void* pos, void* rot, void* f, const C_008621F8& d);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" void func_00213000(void* o, f32 v);
extern "C" f32 func_00213010(void* o);
extern "C" void func_002115A0(void* o, const C_008621F8& v);
extern "C" void func_00211700(void* o, void* d);
extern "C" void func_0091A050(S* t) {
    H* p = func_00552A30(D_00872F58, 0x20, 0x26);
    p->sz = 0x20;
    if (p) p = hkpSphereShape_Construct(p, 0.5f * t->f614);
    t->p5D4 = p;
    void* k = D_00872FAC;
    t->p5D8 = new CC_0020EFE0(t, t->p5D4, t->pos(), t->rot(), k, C_008621F8(0.0f, 0.0f, 0.0f));
    func_00213000(t->p5D8, 0.1f);
    func_002115A0(t->p5D8, C_008621F8(0.0f, 1.0f + func_00213010(t->p5D8), 0.0f));
    func_00211700(t->p5D8, D_007C2DC0);
}
