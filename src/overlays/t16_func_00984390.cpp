#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
class CVector_PHOENIX {
public:
    f32 x, y, z;
    virtual ~CVector_PHOENIX() {}
};
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
};
struct CC_hkpCapsuleShape {
    u8 raw[0x40];
    CC_hkpCapsuleShape(f32 r, const V4& a, const V4& b);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
};
static inline CC_hkpCapsuleShape* T16Mk() { return new CC_hkpCapsuleShape(0.3f, V4(0.0f, 0.2f, 0.0f, 0.0f), V4(0.0f, 0.8f, 0.0f, 0.0f)); }
struct CO_00985040_00985AF0 { u8 b[0x10]; CO_00985040_00985AF0(const void* d); ~CO_00985040_00985AF0(); };
extern "C" u8 D_0099D130[];
extern "C" u8 D_0099E140[];
extern "C" void func_000D2990(void* d, void* s, s32 n, void* t, u32 f);
extern "C" void func_0023AD20(void* s);
extern "C" void func_0023AD70(void* s, CO_00985040_00985AF0* o, CC_hkpCapsuleShape* sh, s32 a, void* q);
extern "C" void func_0023B0A0(void* s, s32 a);
extern "C" CVector_PHOENIX EnemyShotBase_GetTargetPositionRaised(void* s);
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" s32 func_002C5D30(s32 id, void* p, s32 a, s32 b, f32 f);
struct T16O4390 {
    u8 p0[0x4D0]; u8 u4d0[0x50]; u8 u520[0xE70 - 0x520]; u8 ue70[0x2C]; CC_hkpCapsuleShape* ue9c;
    CVector_PHOENIX uea0; CVector_PHOENIX ueb0; u8 p1[0xF18 - 0xEC0]; s32 uf18; u8 p2[0xF30 - 0xF1C]; s32 uf30;
};
extern "C" void func_00984390(T16O4390* s) {
    func_000D2990(s->ue70, s, 2, D_0099D130, 0x10003E8);
    func_0023AD20(s);
    s->ue9c = T16Mk();
    {
        CO_00985040_00985AF0 o(D_0099E140);
        func_0023AD70(s, &o, s->ue9c, s->uf18, s->u4d0);
    }
    func_0023B0A0(s, 1);
    func_00984190(s->uea0, func_00984190(s->ueb0, EnemyShotBase_GetTargetPositionRaised(s)));
    s->uf30 = func_002C5D30(0x821AE, s->u520, 0, 0, 500.0f);
}
