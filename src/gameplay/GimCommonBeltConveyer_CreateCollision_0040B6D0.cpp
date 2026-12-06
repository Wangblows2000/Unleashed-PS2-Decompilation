/*
 * GimCommonBeltConveyer_CreateCollision -- SLUS_218.46, 0x0040B6D0, 1232 bytes. Names are placeholders.
 * Creates two shapes (hkpBoxShape_Construct, stored at self+0x324/self+0x320), copies the matrices at
 * self+0xC0/0x290/0x2D0 and feeds the helpers returned by func_00109970/func_00109540.
 * TENTATIVE: all types and meanings.
 */
#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector* v);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
typedef CVector V;
struct P { f32 x, y, z; s32 w; };
struct Q { f32 x, y, z, w; };
struct M { f32 m[16]; };
extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void* a, unsigned int n, s32 c);
class CC_hkpBoxShape {
public:
    char pad[0x30];
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = (u16)n;
        return p;
    }
    CC_hkpBoxShape(const P& p, f32 r);
};
class CC_001FE690 { public: char pad[0x10]; CC_001FE690(); };
class CC_001FE9D0 { public: char pad[0x10]; CC_001FE9D0(s32 a, s32 b); };
class X { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 a); };
class S {
public:
    char pad0[0x1C];
    virtual void v0();
    virtual f32 v1();
    char pad20[0xC0 - 0x20];
    M mC0;
    char pad100[0x1A0 - 0x100];
    u32 n1A0;
    char pad1A4[0x290 - 0x1A4];
    M m290;
    M m2D0;
    char pad310[0x320 - 0x310];
    CC_hkpBoxShape* p320;
    CC_hkpBoxShape* p324;
};
struct H;
extern "C" f32 D_00870358;
extern "C" f32 D_008708A8;
extern "C" f32 D_008711E0;
extern "C" s32 D_00872FA0;
extern "C" f32 D_0087089C;
extern "C" f32 D_00870724;
extern "C" f32 D_008707F4;
extern "C" char D_007F6E98[];
extern "C" const V D_007C2DD0;
extern "C" void func_001096B0(S* s, CC_hkpBoxShape* p);
extern "C" X* func_00109970(S* s, s32 n);
extern "C" X* func_00109540(S* s, s32 n);
extern "C" void func_001FA490(M* d, const M* s);
extern "C" V func_001F9CF0(const M* m);
extern "C" V func_001F9C80(const M* m);
extern "C" V func_001F9D00(const M* m);
extern "C" Q func_001F8B90(const M* m);
extern "C" V func_000DB420(V& a, const V& b);
extern "C" void func_001F94D0(V* v, f32 f);
extern "C" void Vec3_Normalize(V* v);
extern "C" V func_000ED300(const V& a, const V& b);
extern "C" void func_001F9D70(M* m, const V& v);
extern "C" void func_00212DD0(X* h, const V& v);
extern "C" void func_00211690(X* h, const Q& q);
extern "C" void func_002119A0(X* h, const V& v);
extern "C" void func_0020F470(X* h, f32 f);
extern "C" void func_005BAE50(char* s, s32* out);
extern "C" void func_00201C50(X* h, s32 n, s32 k);
extern "C" s32 func_001FEE70(const CC_001FE690& a, const CC_001FE9D0& b);
extern "C" void AddShapeCollision(S* s, CC_hkpBoxShape* p);
extern "C" void func_001FE260(X* h, const M* m);
extern "C" void GimCommonBeltConveyer_CreateCollision(S* self) {
    V a;
    V b;
    f32 h = 2.5f + (f32)self->n1A0;
    P p1;
    p1.w = 0;
    p1.z = h;
    p1.x = D_00870358;
    p1.y = D_008708A8;
    self->p324 = new CC_hkpBoxShape(p1, D_008711E0);
    func_001096B0(self, self->p324);
    func_00109970(self, 0)->v3(D_00872FA0);
    func_001FA490(&self->m290, &self->mC0);
    func_000DB420(b, func_001F9CF0(&self->mC0));
    func_001F94D0(&b, D_0087089C);
    func_000DB420(a, func_001F9C80(&self->mC0));
    func_001F94D0(&a, (f32)self->n1A0);
    func_001F9D70(&self->m290, func_000ED300(func_000ED300(func_001F9D00(&self->mC0), b), a));
    func_00212DD0(func_00109970(self, 0), func_001F9D00(&self->m290));
    func_00211690(func_00109970(self, 0), func_001F8B90(&self->m290));
    s32 n = 0;
    func_005BAE50(D_007F6E98, &n);
    func_00201C50(func_00109970(self, 0), n, 1);
    P p2;
    p2.w = 0;
    p2.x = D_00870724;
    p2.y = D_008708A8;
    p2.z = h - D_008707F4;
    self->p320 = new CC_hkpBoxShape(p2, D_008711E0);
    s32 f = func_001FEE70(CC_001FE690(), CC_001FE9D0(0x10, 0x1B));
    func_001FA490(&self->m2D0, &self->m290);
    AddShapeCollision(self, self->p320);
    func_000DB420(b, func_001F9CF0(&self->m290));
    func_001F94D0(&b, 0.5f);
    func_000DB420(a, func_001F9C80(&self->mC0));
    Vec3_Normalize(&a);
    func_001F94D0(&a, D_008707F4);
    func_00109540(self, 0)->v3(f);
    func_001F9D70(&self->m2D0, func_000ED300(func_000ED300(func_001F9D00(&self->m290), b), a));
    func_001FE260(func_00109540(self, 0), &self->m2D0);
    func_00212DD0(func_00109970(self, 0), func_001F9D00(&self->m290));
    func_00211690(func_00109970(self, 0), func_001F8B90(&self->m290));
    func_002119A0(func_00109970(self, 0), D_007C2DD0);
    func_0020F470(func_00109970(self, 0), self->v1());
}
/* GimCommonBeltConveyer_CreateCollision was func_0040B6D0 (address 0x0040B6D0); evidence: analysis/naming/names.csv */
