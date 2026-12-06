#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { f32 m[16]; Mtx(const void* s) { func_001FA490(this, s); } };
struct Mtx;
struct Qt { f32 x, y, z, w; Qt(const Mtx* m); };
struct B16 { u8 b[16]; B16() {} };
struct VC {
    f32 x, y, z, w;
    VC(f32 a, f32 b, f32 c) : x(a), y(b), z(c), w(0.0f) {}
};
class UnkVirt_00913ED0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* p);
};
struct S {
    u8 pad0[0xD0];
    UnkVirt_00913ED0* pD0;
    u8 padD4[0xD64 - 0xD4];
    void* pD64;
    u8 padD68[0xEE0 - 0xD68];
    u8 mEE0[0x40];
};
extern "C" void* D_00872FAC;
extern "C" void* D_00872F58;
extern "C" f32 D_008711E0;
extern "C" CVector_ENM_NIGH func_001F9D00(const Mtx* m);
extern "C" CVector_ENM_NIGH func_001F9CF0(const Mtx* m);
extern "C" CVector_ENM_NIGH func_001F9C90(const Mtx* m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& a, f32 k);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_001F9D70(Mtx* m, const CVector_ENM_NIGH& v);
extern "C" void func_001F8B90(Qt* q, const Mtx* m);
inline Qt::Qt(const Mtx* m) { func_001F8B90(this, m); }
extern "C" void func_001F88E0(Qt* q);
extern "C" void* func_001FE730(B16*, s32);
extern "C" void* Bitset128_ConstructWithBit(B16*, s32);
extern "C" void* func_001FEF90(void*, void*, void*);
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void* hkpBoxShape_Construct(void*, VC, f32);
extern "C" void func_00277C60(S* self, s32 a, void* b, void* c, const CVector_ENM_NIGH& d, const CVector_ENM_NIGH& e, const Qt* q, s32 f);
extern "C" void func_002156D0(void* p, f32 k);
extern "C" void func_00215630(void* p, s32 n);
extern "C" void func_002152F0(void* p, Mtx* m);
extern "C" void func_00913ED0(S* self) {
    if (self->pD64 == 0) {
        Mtx m(self->mEE0);
        CVector_ENM_NIGH t = func_001F9D00(&m);
        CVector_ENM_NIGH r = func_001F9CF0(&m);
        CVector_ENM_NIGH s = func_001F9C90(&m);
        func_001F9D70(&m, func_008D1D10(t, func_008D29B0(r, 2.0f)));
        CVector_ENM_NIGH a = func_001F9D00(&m);
        Qt q(&m);
        func_001F88E0(&q);
        void* ka = func_001FE730(&B16(), 0x25);
        void* kb = Bitset128_ConstructWithBit(&B16(), 0x26);
        void* k = func_001FEF90(D_00872FAC, ka, kb);
        void* p = func_00552A30(D_00872F58, 0x30, 0x26);
        *(u16*)((u8*)p + 4) = 0x30;
        if (p != 0) {
            p = hkpBoxShape_Construct(p, VC(0.5f, 2.0f, 0.5f), D_008711E0);
        }
        self->pD64 = p;
        func_00277C60(self, 1, D_00872FAC, self->pD64, a, CVector_ENM_NIGH(1.0f, 1.0f, 1.0f), &q, 0);
        func_002156D0(self->pD0, 10.0f);
        func_00215630(self->pD0, 2);
        self->pD0->v3(k);
        func_002152F0(self->pD0, &m);
    }
}
