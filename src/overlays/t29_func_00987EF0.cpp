#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern void* D_00873234;
extern s8 D_008742FC;
extern u8 D_009999D0[];
extern u8 D_009999C0[];
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_008742FC) {
            func_002AF3C0(D_009999D0);
            __register_global_object(D_009999D0, (void*)func_002AF400, D_009999C0);
            D_008742FC = 1;
        }
        D_00873234 = D_009999D0;
    }
    return D_00873234;
}
extern "C" void func_001F94C0(void*);
struct CVector_BEETLE {
    u32 unk0[3];
    CVector_BEETLE() { func_001F94C0(this); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct Q { u8 b[0x40]; };
struct O { u8 u0[0x4D0]; u8 u4D0[0xC4]; void* u594; u8 p1[0xA98 - 0x598]; s32 uA98; u8 p2[0xB98 - 0xA9C]; s32 uB98; };
extern "C" void func_0039CCB0(void*, s32, Q*, void*);
extern "C" CVector_BEETLE func_001F9D00(const Q&);
extern "C" CVector_BEETLE func_00984AF0(CVector_BEETLE*, const CVector_BEETLE&);
extern "C" CVector_BEETLE func_001F9510(const CVector_BEETLE&, const CVector_BEETLE&, f32);
extern "C" void func_001F9D70(Q*, const CVector_BEETLE&);
extern "C" void func_00987EF0(O* s, s32 a) {
    if (!a) {
        Q q;
        CVector_BEETLE v0;
        CVector_BEETLE v1;
        func_0039CCB0(s->u594, s->uA98, &q, s->u4D0);
        func_00984AF0(&v0, func_001F9D00(q));
        func_0039CCB0(s->u594, s->uB98, &q, s->u4D0);
        func_00984AF0(&v1, func_001F9D00(q));
        func_00984AF0(&v0, func_001F9510(v0, v1, 0.5f));
        func_001F9D70(&q, v0);
        func_002AF780(Mgr(), 0x7C, &q, 0, 1);
    }
}
