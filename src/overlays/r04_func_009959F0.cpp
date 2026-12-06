#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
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
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FE9D0 { u8 b[0x10]; CC_001FE9D0(s32 a, s32 b); };
extern "C" s32 func_001FEE70(const CC_001FE690& a, const CC_001FE9D0& b);
struct CO_0098B680_0098C4C0 { u32 unk0, unk4, unk8; CO_0098B680_0098C4C0(u32 a); ~CO_0098B680_0098C4C0(); };
extern u32 D_0099B890[];
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern void* D_00873234;
extern s8 D_00874408;
extern u8 D_0099C5D0[];
extern u8 D_0099D630[];
static inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874408) {
            func_002AF3C0(D_0099C5D0);
            __register_global_object(D_0099C5D0, (void*)func_002AF400, D_0099D630);
            D_00874408 = 1;
        }
        D_00873234 = D_0099C5D0;
    }
    return D_00873234;
}
struct M { u8 b[0x40]; };
class CVector_DRAGOON {
public:
    f32 x, y, z;
    virtual ~CVector_DRAGOON() {}
};
struct PE74 { u8 p0[0xC84]; f32 fC84; u8 pC88[0xC90 - 0xC88]; f32 fC90; };
struct S {
    u8 p0[0x4D0]; M m4D0; u8 p510[0x520 - 0x510]; CVector_DRAGOON v520; u8 p530[0x5A0 - 0x530];
    CVector_DRAGOON v5A0; u8 p5B0[0x5C0 - 0x5B0]; CVector_DRAGOON v5C0;
    u8 p5D0[0xE74 - 0x5D0]; PE74* pE74; CC_hkpCapsuleShape* pE78; s32 wE7C; s32 wE80; u8 pE84[4]; f32 fE88;
};
extern "C" char D_0099B8C0[];
extern "C" void func_00378650(f32);
extern "C" void func_009859D0(PE74*, const char*, M*);
extern "C" s32 func_00680488();
extern "C" void func_001FA0D0(M*, f32, f32, f32);
extern "C" CVector_DRAGOON func_001F9D00(const M&);
extern "C" CVector_DRAGOON func_00985890(CVector_DRAGOON*, const CVector_DRAGOON&);
extern "C" CVector_DRAGOON func_00995DC0(PE74*);
extern "C" CVector_DRAGOON func_009858E0(const CVector_DRAGOON&, const CVector_DRAGOON&);
extern "C" void Vec3_Normalize(CVector_DRAGOON*);
extern "C" CVector_DRAGOON func_00986D20(const CVector_DRAGOON&, f32);
extern "C" void func_0023AD20(S*);
extern "C" s32 func_0023AD70(S*, const CO_0098B680_0098C4C0&, CC_hkpCapsuleShape*, s32, M*);
extern "C" void func_0023B0A0(S*, s32);
extern "C" void func_00989590(PE74* s, s32 id, s32 a, s32 b, CVector_DRAGOON* c);
static inline f32 rnd(f32 w) {
    s32 r = func_00680488() % 100;
    return 2.0f * w * (0.01f * (f32)r) - w;
}
extern "C" void func_009959F0(S* s) {
    func_00378650(0.15f);
    func_009859D0(s->pE74, D_0099B8C0, &s->m4D0);
    func_001FA0D0(&s->m4D0, (func_00680488() & 1) ? 1.0f : -1.0f, 0.0f, (func_00680488() & 1) ? 1.0f : -1.0f);
    func_00985890(&s->v520, func_001F9D00(s->m4D0));
    CVector_DRAGOON v = func_00995DC0(s->pE74);
    f32 w = s->pE74->fC90;
    v.x += rnd(w);
    v.z += rnd(w);
    v.y += s->fE88;
    func_00985890(&s->v5C0, func_009858E0(v, s->v520));
    Vec3_Normalize(&s->v5C0);
    func_00985890(&s->v5A0, func_00986D20(s->v5C0, s->pE74->fC84));
    func_0023AD20(s);
    s->pE78 = new CC_hkpCapsuleShape(0.3f, V4(0.0f, -0.075f, 0.0f, 0.0f), V4(0.0f, 0.075f, 0.0f, 0.0f));
    s32 f = func_001FEE70(CC_001FE690(), CC_001FE9D0(0x10, 0xB));
    s->wE7C = func_0023AD70(s, CO_0098B680_0098C4C0(D_0099B890[0]), s->pE78, f, &s->m4D0);
    func_0023B0A0(s, 1);
    func_002AF780(GetMgr(), 0xB5, &s->m4D0, 0, 1);
    s->wE80 = func_002AF780(GetMgr(), 0xB1, &s->m4D0, 0, 0);
    func_00989590(s->pE74, 0x1524AE, 3, -1, &s->v520);
}
