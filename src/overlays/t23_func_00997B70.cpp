#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
struct CVector_DRAGOON { f32 x, y, z; CVector_DRAGOON() {} virtual ~CVector_DRAGOON() {} };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct CC_hkpCapsuleShape {
    u8 raw[0x40];
    CC_hkpCapsuleShape(f32 s, const V4& a, const V4& b);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct CO_0098B680_0098C4C0 {
    char pad[0xC];
    CO_0098B680_0098C4C0(const char* s);
    ~CO_0098B680_0098C4C0();
};
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FEA90 { u8 b[0x10]; CC_001FEA90(s32, s32, s32); };
struct E { u8 p[0xC84]; f32 uC84; };
class UnkVirt_00997B70 {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32 a, s32 b);
    u8 p20[0x4D0 - 0x20]; u8 u4D0[0x50]; CVector_DRAGOON u520; u8 p530[0x5A0 - 0x530]; CVector_DRAGOON u5A0;
    u8 p5B0[0x10]; CVector_DRAGOON u5C0; u8 p5D0[0xE74 - 0x5D0]; E* uE74; CC_hkpCapsuleShape* uE78; s32 uE7C;
};
typedef UnkVirt_00997B70 S;
extern "C" const char* D_0099BC90[];
extern "C" void func_00378650(S*, f32);
extern "C" CVector_DRAGOON func_00995DC0(E*);
extern "C" CVector_DRAGOON func_009858E0(const CVector_DRAGOON&, const CVector_DRAGOON&);
extern "C" CVector_DRAGOON func_00985890(const CVector_DRAGOON&, const CVector_DRAGOON&);
extern "C" void Vec3_Normalize(CVector_DRAGOON*);
extern "C" CVector_DRAGOON func_00986D20(const CVector_DRAGOON&, f32);
extern "C" void func_0023AD20(S*);
extern "C" s32 func_001FEE70(const CC_001FE690&, const CC_001FEA90&);
extern "C" s32 func_0023AD70(S*, const CO_0098B680_0098C4C0&, CC_hkpCapsuleShape*, s32, void*);
extern "C" void func_00989590(E*, s32, s32, s32, void*);
extern "C" void func_00997B70(S* s) {
    s->v19(4, 0x10003E8);
    func_00378650(s, 1.0f);
    CVector_DRAGOON a = func_00995DC0(s->uE74);
    func_00985890(s->u5C0, func_009858E0(a, s->u520));
    Vec3_Normalize(&s->u5C0);
    func_00985890(s->u5A0, func_00986D20(s->u5C0, s->uE74->uC84));
    func_0023AD20(s);
    s->uE78 = new CC_hkpCapsuleShape(1.0f, V4(0.0f, 0.0f, 0.0f, 0.0f), V4(0.0f, 1.0f, 0.0f, 0.0f));
    s32 z = func_001FEE70(CC_001FE690(), CC_001FEA90(0x10, 0xB, 0x12));
    s->uE7C = func_0023AD70(s, CO_0098B680_0098C4C0(D_0099BC90[0]), s->uE78, z, s->u4D0);
    func_00989590(s->uE74, 0x1724AE, 3, -1, &s->u520);
}
