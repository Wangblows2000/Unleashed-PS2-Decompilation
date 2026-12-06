#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o);
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F9760(CVector_ENM_NIGH* d, const CVector_ENM_NIGH* s);
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
struct B16 { u8 b[16]; B16() {} };
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct Obj { u8 pad[0xBC]; void* pBC; };
struct S : BA, BB {
    u8 pad24[0x520 - 0x24];
    CVector_ENM_NIGH v520;
    u8 m530[0xA14 - 0x530];
    s32 fA14;
    u8 padA18[0xA80 - 0xA18];
    u8 mA80[0xC48 - 0xA80];
    H* pC48;
    u8 padC4C[4];
    Obj* pC50;
    u8 padC54[0xC98 - 0xC54];
    u8 mC98[4];
};
extern "C" void* D_00872F58;
extern "C" void* D_00872FAC;
extern "C" u8 D_007C2DC0[];
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" H* hkpCapsuleShape_Construct(H* p, V4* a, V4* b, f32 r);
extern "C" void func_00969780(S* t, s32 n);
extern "C" void* func_001FE730(B16*, s32);
extern "C" void* func_001FEA90(B16*, s32, s32, s32);
extern "C" void* func_001FE690(B16*);
extern "C" void* func_001FE9D0(B16*, s32, s32);
extern "C" void* func_001FEF90(void*, void*, void*);
extern "C" Obj* CCharacterProxy_Construct(void* o, BB* owner, void* shape, void* pos, void* rot, void* f, void* d);
extern "C" void func_00213000(void* o, f32 v);
extern "C" f32 func_00213010(void* o);
extern "C" void func_002115A0(void* o, const CVector_ENM_NIGH& v);
extern "C" void func_00211700(void* o, void* d);
extern "C" void func_009683B0(S* t) {
    if (t->pC48 == 0 && t->pC50 == 0) {
        V4 a(0.0f, -0.1f, 0.0f, 0.0f);
        V4 b(0.0f, 0.2f, 0.0f, 0.0f);
        H* p = func_00552A30(D_00872F58, 0x40, 0x26);
        p->sz = 0x40;
        if (p) p = hkpCapsuleShape_Construct(p, &a, &b, 0.35f);
        t->pC48 = p;
        func_00969780(t, 0);
        void* k1a = func_001FE730(&B16(), 0x25);
        void* k1b = func_001FEA90(&B16(), 0x26, 0x23, 0x1B);
        void* k1 = func_001FEF90(D_00872FAC, k1a, k1b);
        void* k2a = func_001FE690(&B16());
        void* k2b = func_001FE9D0(&B16(), 8, 0x1E);
        void* k = func_001FEF90(k1, k2a, k2b);
        CVector_ENM_NIGH c(t->v520);
        Obj* o = (Obj*)func_000D6BD0(0x1B0);
        if (o) {
            u8* rot = t->m530;
            o = CCharacterProxy_Construct(o, (BB*)t, t->pC48, &c, rot, k, t->mA80);
        }
        t->pC50 = o;
        func_00213000(t->pC50, 0.1f);
        func_002115A0(t->pC50, CVector_ENM_NIGH(0.0f, func_00213010(t->pC50), 0.0f));
        func_00211700(t->pC50, D_007C2DC0);
        t->fA14 = 1;
        t->pC50->pBC = t->mC98;
    }
}
