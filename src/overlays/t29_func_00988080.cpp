#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern "C" void func_002AFA80(void* mgr, s32 h, void* m, s32 a, s32 b);
extern "C" s32 func_002AF860(void* mgr, s32 h);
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
extern "C" void func_00517E30(void*, const void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE(const void* p) { func_00517E30(this, p); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct Q { u8 b[0x40]; };
struct X { u8 p0[0x14C]; u8 u14C[4]; };
struct H { X* x; };
extern H** D_00872D68;
struct O { u8 u0[0x4D0]; u8 u4D0[0xC4]; void* u594; u8 p1[0xD08 - 0x598]; s32 uD08; s32 uD0C; };
extern "C" s32 func_0039CCA0(void*, const char*);
extern "C" void func_0039CCB0(void*, s32, Q*, void*);
extern "C" CVector_BEETLE func_001F9D00(const Q&);
extern "C" CVector_BEETLE func_00986E90(CVector_BEETLE*, CVector_BEETLE*);
extern "C" CVector_BEETLE func_00984AF0(CVector_BEETLE*, const CVector_BEETLE&);
extern "C" CVector_BEETLE func_001F93C0(CVector_BEETLE*);
extern "C" void func_001F94D0(CVector_BEETLE*, f32);
extern "C" void func_001FA0B0(Q*, CVector_BEETLE*);
extern "C" s32 func_00988080(O* s, s32 mode, const char* name) {
    if (mode != 3) {
        if (mode == 0) {
        if (s->uD0C < 0 && name) {
            s->uD08 = func_0039CCA0(s->u594, name);
            Q m;
            func_0039CCB0(s->u594, s->uD08, &m, s->u4D0);
            H* h = *D_00872D68;
            CVector_BEETLE b((h ? h->x : 0)->u14C);
            CVector_BEETLE a = func_001F9D00(m);
            func_00984AF0(&a, func_00986E90(&b, &a));
            func_00984AF0(&a, func_001F93C0(&a));
            func_001F94D0(&a, 5.0f);
            func_001FA0B0(&m, &a);
            s->uD0C = func_002AF780(Mgr(), 0, &m, 0, 1);
        }
        }
    } else {
        if (s->uD0C >= 0) {
            Q m;
            func_0039CCB0(s->u594, s->uD08, &m, s->u4D0);
            func_002AFA80(Mgr(), s->uD0C, &m, 0, 0);
            if (!func_002AF860(Mgr(), s->uD0C)) {
                s->uD0C = -1;
                return 1;
            }
        }
    }
    return 0;
}
