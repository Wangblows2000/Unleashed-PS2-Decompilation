#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
class CO_008D6760_008D7720 {
public:
    u8 pad[0x10];
    CO_008D6760_008D7720(const void*);
    ~CO_008D6760_008D7720();
};
struct B16 { u8 b[16]; B16() {} };
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct Obj { u8 pad[0xBC]; void* pBC; };
struct S : BA, BB {
    u8 pad24[0x510 - 0x24];
    f32 f510;
    f32 f514;
    u8 pad518[0x520 - 0x518];
    u8 m520[0x10];
    u8 m530[0xA1C - 0x530];
    u8 bA1C;
    u8 padA1D[0xA68 - 0xA1D];
    H* pA68;
    Obj* pA6C;
    u8 padA70[0xCF0 - 0xA70];
    u8 mCF0[0x10B4 - 0xCF0];
    u8 m10B4[4];
};
extern "C" void* D_00872F58;
extern "C" void* D_00872FAC;
extern "C" u8 D_007C2DC0[];
extern "C" u8 D_00972CC8[];
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" H* hkpCapsuleShape_Construct(H* p, V4* a, V4* b, f32 r);
extern "C" void func_008D2480(S* t, s32 n);
extern "C" void* func_001FE730(B16*, s32);
extern "C" void* func_001FECE0(B16*, s32, s32, s32, s32, s32);
extern "C" void* func_001FE690(B16*);
extern "C" void* Bitset128_ConstructWithBit(B16*, s32);
extern "C" void* func_001FEF90(void*, void*, void*);
extern "C" Obj* CCharacterProxy_Construct(void* o, BB* owner, void* shape, void* pos, void* rot, void* f, void* d);
extern "C" void func_00201C40(void* o, const CO_008D6760_008D7720& n);
extern "C" void func_00213000(void* o, f32 v);
extern "C" f32 func_00213010(void* o);
extern "C" void func_002115A0(void* o, const CVector_ENM_NIGH& v);
extern "C" void func_00211700(void* o, void* d);
inline void Shape(S* t) {
    f32 r = 0.6f * t->f510;
    f32 h = 1.45f * t->f514 - r;
    V4 a(0.0f, r, 0.0f, 0.0f);
    V4 b(0.0f, h, 0.0f, 0.0f);
    H* p = func_00552A30(D_00872F58, 0x40, 0x26);
    p->sz = 0x40;
    if (p) p = hkpCapsuleShape_Construct(p, &a, &b, r);
    t->pA68 = p;
}
inline void Body(S* t) {
    void* k1a = func_001FE730(&B16(), 0x25);
    void* k1b = func_001FECE0(&B16(), 0x26, 0x23, 0x25, 0x1B, 7);
    void* k1 = func_001FEF90(D_00872FAC, k1a, k1b);
    void* k2a = func_001FE690(&B16());
    void* k2b = Bitset128_ConstructWithBit(&B16(), 8);
    void* k = func_001FEF90(k1, k2a, k2b);
    Obj* o = (Obj*)func_000D6BD0(0x1B0);
    if (o) {
        u8* rot = t->m530;
        u8* pos = t->m520;
        o = CCharacterProxy_Construct(o, (BB*)t, t->pA68, pos, rot, k, t->mCF0);
    }
    t->pA6C = o;
}
inline void Tail(S* t) {
    func_00213000(t->pA6C, 0.1f);
    func_002115A0(t->pA6C, CVector_ENM_NIGH(0.0f, func_00213010(t->pA6C), 0.0f));
    func_00211700(t->pA6C, D_007C2DC0);
    t->bA1C = 1;
    t->pA6C->pBC = t->m10B4;
}
extern "C" void func_008D20E0(S* t) {
    if (t->pA68 == 0) {
        Shape(t);
        func_008D2480(t, 0);
        Body(t);
        func_00201C40(t->pA6C, CO_008D6760_008D7720(D_00972CC8));
        Tail(t);
    }
}
