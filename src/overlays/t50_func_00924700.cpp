#include "common.h"
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct B16 { u8 b[16]; B16() {} };
struct CD_000FD0C0 {
    u8 unk0[0x14];
    u32 unk14;
    u8 unk18[0x18];
    CD_000FD0C0(const CD_000FD0C0& o);
    ~CD_000FD0C0();
};
struct CC_003BF830 {
    s32 a;
    u8 p4[0xC];
    u8 m[0x40];
    s32 x50, x54, x58;
    u8 p5C[4];
    CC_003BF830();
};
extern "C" void* func_000D6BD0(unsigned int);
struct G294 { u8 p[0x294]; f32 f294; };
struct CC_EnemyGenerator {
    u8 p[0x2A0];
    CC_EnemyGenerator(CC_003BF830*);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class UnkVirt_00924700 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
class S : public UnkVirt_00924700 {
public:
    u8 p20[0x594 - 0x20]; s32 f594;
    u8 p598[0x9F8 - 0x598]; s32 i9F8; s32 i9FC;
    u8 pA00[0xB00 - 0xA00]; u8 mB00[0xFCC - 0xB00];
    CC_EnemyGenerator* pFCC;
    u8 mFD0[0x1064 - 0xFD0];
    s32 i1064, i1068, i106C;
    u8 m1070[0x40];
    s32 i10B0;
};
struct G24 { u8 p[0x24]; f32 f24; };
extern "C" {
extern void* D_008732BC;
extern void* D_00872F58;
extern f32 D_008711E0;
extern char D_0097AE40[];
extern char D_0097AE58[];
extern char D_0097ADB8[];
void func_001F7BD0(S*, s32, s32);
void func_00923F30(S*);
void func_00924170(S*);
void* func_001F7C90(s32 a, s32 b);
void* func_000FDA10(void* n, s32 i);
CD_000FD0C0 func_000FE1A0(void* n);
void func_002EF2F0(void* mgr, u32 v);
void func_00921100(S*);
G24* func_002EF2E0();
void func_00278A30(S*, f32);
void func_00925240(S*, s32);
void func_001FA490(void* d, const void* s);
void func_0029BBE0(void*, s32);
void func_0029BC90(void*, s32);
void func_0029BC70(void*, s32);
void func_003BFAC0(CC_EnemyGenerator*);
void* func_001FE690(B16*);
void* func_001FECE0(B16*, s32, s32, s32, s32, s32);
void* func_001FEE70(void*, void*);
H* func_00552A30(void* h, int sz, int tag);
H* hkpCylinderShape_Construct(H* p, V4* a, V4* b, f32 r, f32 q);
void func_002F7040(void* p, const char* name, H* shape, void* k);
void func_002F72F0(void* p, s32, S*);
void func_002F7280(void* p, s32 n, const char* name);
void func_00925050(S*, const char*);
}
extern "C" void func_00924700(S* s) {
    func_001F7BD0(s, 2, 0x10003E8);
    func_00923F30(s);
    func_00924170(s);
    {
        CD_000FD0C0 t = func_000FE1A0(func_000FDA10(func_000FDA10(func_001F7C90(1, 0x24), 4), 0));
        func_002EF2F0(D_008732BC, t.unk14);
    }
    func_00921100(s);
    func_00278A30(s, func_002EF2E0()->f24);
    func_00925240(s, 0);
    s->pFCC = 0;
    func_001FA490(s->m1070, s->v24());
    s->i106C = 0;
    s->i1068 = 0;
    s->i1064 = 0;
    s->i10B0 = 1;
    func_0029BBE0(s->mB00, 1);
    func_0029BC90(s->mB00, 3);
    func_0029BC70(s->mB00, 3);
    s->pFCC = 0;
    CC_003BF830 p;
    if (s->i9F8 == 0) p.a = 7;
    else p.a = 8;
    func_001FA490(p.m, s->v24());
    p.x50 = s->i9FC;
    p.x54 = 0;
    p.x58 = 0;
    s->pFCC = new CC_EnemyGenerator(&p);
    func_003BFAC0(s->pFCC);
    ((G294*)s->pFCC)->f294 = 0.35f;
    void* ka = func_001FE690(&B16());
    void* k = func_001FEE70(ka, func_001FECE0(&B16(), 0xB, 0xF, 7, 8, 0x1B));
    V4 b(0.0f, -1.0f, 0.0f, 0.0f);
    V4 a(0.0f, 1.0f, 0.0f, 0.0f);
    f32 r = 0.35f * (f32)s->i9FC;
    H* h = func_00552A30(D_00872F58, 0x60, 0x26);
    h->sz = 0x60;
    if (h) h = hkpCylinderShape_Construct(h, &b, &a, r, D_008711E0);
    func_002F7040(s->mFD0, D_0097AE40, h, k);
    func_002F72F0(s->mFD0, 0, s);
    func_002F7280(s->mFD0, s->f594, D_0097AE58);
    func_00925050(s, D_0097ADB8);
}
