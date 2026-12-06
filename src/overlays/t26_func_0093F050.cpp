/* t26: ENM_NIGH 0x0093F050, 408 bytes. Create the capsule shape of the given height at +0xA80, build its collision filter, create the rigid body at +0xA84 owned by this object and reset its velocity and orientation; roles TENTATIVE. */
#include "common.h"
struct Q { u8 b[16]; };
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c) : x(a), y(b), z(c), w(0.0f) {}
};
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
struct Base0 { u8 pad[0x20]; };
struct Owner { u8 tag; };
struct S93F050 : public Base0, public Owner {
    u8 pad21[0xA80 - 0x21];
    void* shape;
    void* body;
};
extern "C" void* func_000D6BD0(unsigned int n);
struct CC_CCharacterProxy {
    u8 pad[0x1B0];
    CC_CCharacterProxy(Owner* o, void* shape, const V& a, const V& b, void* filt, void* desc);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" void* D_00872F58;
extern "C" void* D_00872FAC;
extern "C" s32 D_008731BC;
extern "C" const V D_007C2DD0;
extern "C" const V D_007C2DC0;
extern "C" u8 D_007A7090[];
extern "C" void* func_00552A30(void* h, s32 a, s32 b);
extern "C" void* hkpCapsuleShape_Construct(void* m, const V4& a, const V4& b, f32 r);
extern "C" void* func_001FE730(Q* q, s32 a);
extern "C" void* func_001FECE0(Q* q, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void* func_001FE690(Q* q);
extern "C" void* Bitset128_ConstructWithBit(Q* q, s32 a);
extern "C" void* func_001FEF90(void* a, void* b, void* c);
extern "C" void func_00201C50(void* b, s32 a, s32 c);
extern "C" void func_002115A0(void* b, const V& v);
extern "C" void func_00211700(void* b, const V& v);
extern "C" void func_0093F050(S93F050* s, f32 h) {
    V4 top(0.0f, h, 0.0f);
    V4 bot(0.0f, h, 0.0f);
    void* m = func_00552A30(D_00872F58, 0x40, 0x26);
    *(u16*)((u8*)m + 4) = 0x40;
    if (m != 0) {
        m = hkpCapsuleShape_Construct(m, top, bot, h);
    }
    s->shape = m;
    Q q0; void* x = func_001FE730(&q0, 0x25);
    Q q1; void* r = func_001FEF90(D_00872FAC, x, func_001FECE0(&q1, 0x26, 0x23, 0x25, 0x1B, 7));
    Q q2; x = func_001FE690(&q2);
    Q q3; r = func_001FEF90(r, x, Bitset128_ConstructWithBit(&q3, 8));
    s->body = new CC_CCharacterProxy(s, s->shape, D_007C2DD0, D_007C2DC0, r, D_007A7090);
    func_00201C50(s->body, 0x2002, D_008731BC);
    func_002115A0(s->body, V(0.0f, 0.0f, 0.0f));
    func_00211700(s->body, D_007C2DC0);
}
