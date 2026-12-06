#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_00517E30(void*, const void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE(const void* p) { func_00517E30(this, p); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct V3 { f32 x, y, z; };
struct M { char b[0x40]; };
struct O {
    u8 p0[0xE8]; void* uE8; u8 p1[0x640 - 0xEC]; void* u640; s32 u644[20]; V3 u694[20]; s32 u784[20];
};
struct Mg { u8 b[4]; };
extern Mg* D_00873234;
extern s8 D_008742FC;
extern Mg D_009999D0[];
extern u8 D_00999CF0[];
extern "C" char D_007C2DE0[];
extern "C" void func_002AF3C0(Mg*);
extern "C" void func_002AF400(Mg*, s32);
static inline Mg* Mgr() {
    if (!D_00873234) {
        if (!D_008742FC) {
            func_002AF3C0(D_009999D0);
            __register_global_object(D_009999D0, (void*)func_002AF400, D_00999CF0);
            D_008742FC = 1;
        }
        D_00873234 = D_009999D0;
    }
    return D_00873234;
}
extern "C" s32 func_002AF780(Mg*, s32, M*, s32, s32);
extern "C" void func_002AFA80(Mg*, s32, M*, s32, s32);
extern "C" void func_002AFC80(Mg*, s32);
extern "C" s32 func_002AF860(Mg*, s32);
extern "C" void func_000DBC90(void*, void*, M*, M*);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001F9D70(M*, const CVector_BEETLE*);
extern "C" CVector_BEETLE func_00986E70(const CVector_BEETLE&, const CVector_BEETLE&);
extern "C" void func_00995190(O* s, const V3* a, const V3* b) {
    s32 done = 0;
    for (int i = 0; i < 20; i++) {
        s32* h = &s->u644[i];
        if (*h == -1) {
            if (!done) {
                M m2;
                M m;
                func_001FA490(&m, D_007C2DE0);
                CVector_BEETLE r = func_00986E70(CVector_BEETLE(a), CVector_BEETLE(b));
                func_001F9D70(&m, &r);
                func_000DBC90(s->uE8, s->u640, &m2, &m);
                *h = func_002AF780(Mgr(), 0x66, &m2, 0, 0);
                s->u694[i] = *b;
                s->u784[i] = 0;
                done = 1;
            }
        } else {
            {
                M m2;
                M m;
                func_001FA490(&m, D_007C2DE0);
                CVector_BEETLE r = func_00986E70(CVector_BEETLE(a), CVector_BEETLE(&s->u694[i]));
                func_001F9D70(&m, &r);
                func_000DBC90(s->uE8, s->u640, &m2, &m);
                func_002AFA80(Mgr(), *h, &m2, 0, 0);
            }
            s32* f = &s->u784[i];
            if (*f == 0) {
                func_002AFC80(Mgr(), *h);
                *f = 1;
            }
            if (!func_002AF860(Mgr(), *h)) {
                *h = -1;
                *f = 0;
            }
        }
    }
}
