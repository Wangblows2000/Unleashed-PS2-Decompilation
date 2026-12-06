#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_RAYBIRD {
    f32 x, y, z;
    CVector_RAYBIRD(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_RAYBIRD(const CVector_RAYBIRD& o) { func_001F9760(this, &o); }
    virtual ~CVector_RAYBIRD() {}
};
struct M { u8 b[0x40]; M() {} M(const M& o); };
struct E { u8 p[0x200]; u8 m200[0x40]; u8 m240[0x40]; };
struct Arr {
    char p[0xC]; E** data; u32 n;
    E* get(u32 i) { bool ok = data != 0 && i < n; if (ok) return data[i]; return 0; }
    E* at(u32 i) { if (data) { if (i >= n) return 0; return data[i]; } return 0; }
};
struct V3 { f32 x, y, z; u32 pad; };
struct S_B { u8 unk0[0x1c]; };
struct S : S_B {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void v26(f32 f, s32 a, s32 b, s32 c);
    u8 p0[0x9A0 - 0x20]; s32 w9A0; u8 p1[0x9B4 - 0x9A4]; f32 f9B4; f32 f9B8; u8 p2[0x9C0 - 0x9BC];
    u8 u9C0[0x10]; u8 u9D0[0x10]; u8 p3[0xAB4 - 0x9E0]; s32 wAB4; f32 fAB8; u8 p4[0xAC8 - 0xABC];
    Arr aAC8; u8 p5[0xAFC - 0xADC]; s32 wAFC; u8 p6[0xBB0 - 0xB00]; u8 uBB0[0x10]; u8 uBC0[0x10];
    V3 vBD0; u8 p7[0xBE4 - 0xBE0]; f32 fBE4; u8 p8[0xBF0 - 0xBE8]; CVector_RAYBIRD vBF0; f32 fC00;
    u8 p9[0xC10 - 0xC04]; s32 wC10;
};
extern void* D_00873260;
extern "C" s32 func_00986A00(S*, f32, f32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" CVector_RAYBIRD func_00985180(const void*, const void*);
extern "C" CVector_RAYBIRD func_009861C0(const void*, const void*);
extern "C" CVector_RAYBIRD func_009861D0(const void*, const void*);
extern "C" CVector_RAYBIRD func_009860F0(const void*, f32);
extern "C" CVector_RAYBIRD func_00989490(const void*, f32);
extern "C" CVector_RAYBIRD func_00986320(S*, CVector_RAYBIRD);
extern "C" CVector_RAYBIRD func_00985140(const void*);
extern "C" M func_009863C0(S*, CVector_RAYBIRD, CVector_RAYBIRD);
extern "C" M func_001FA500(const void*, const void*);
extern "C" M func_001F9E20(const M*);
static inline M mul(const void* a, const void* b) { return func_001FA500(a, b); }
static inline M mulr(const M& a, const M& b) { return func_001FA500(&a, &b); }
extern "C" void func_0048C1F0(E*, M*);
extern "C" void func_0048C2A0(E*, const M*);
extern "C" void func_0048D2E0(void*, s32, s32, s32, f32);
extern "C" s32 func_00680488();
extern "C" void func_002C1A00(void*, s32, s32);
extern "C" void func_00986960(S*);
extern "C" f32 func_001EC4E0(f32);
extern "C" void func_00988E40(S* s) {
    switch (s->w9A0) {
    case 0:
        if (func_00986A00(s, 14.0f, 0.2f)) {
            s->wAB4 = 1;
            if (s->wC10) {
                func_002C5C30(0x1720A9, 0, 0, 0);
                s->wC10 = 0;
            }
            s->w9A0++;
        }
    case 1:
    case 2:
        if (s->f9B4 < s->f9B8) {
            func_00985180(&s->vBD0, &func_009861D0(&func_00989490(&func_009860F0(&func_009861C0(s->u9D0, s->u9C0), s->f9B4), s->f9B8), s->u9C0));
            func_00985180(&s->vBF0, &s->vBD0);
        } else {
            func_00985180(&s->vBD0, s->u9D0);
            func_00985180(&s->vBF0, &s->vBD0);
            if (s->w9A0 == 0) return;
            if (s->w9A0 == 1) {
                func_00985180(s->u9C0, &s->vBD0);
                func_00985180(s->u9D0, &CVector_RAYBIRD(s->vBD0.x, 1.5f, -10.0f));
                s->f9B4 = 0.0f;
                s->f9B8 = 1.0f;
                s->fBE4 = 90.0f;
                s->fC00 = 90.0f;
            } else {
                func_00985180(&s->vBF0, &CVector_RAYBIRD(0.0f, 1.0f, -5.0f));
                s->fC00 = 0.0f;
                CVector_RAYBIRD c = func_009861D0(s->uBB0, &func_00986320(s, s->vBF0));
                M m = func_009863C0(s, c, func_00985140(s->uBC0));
                for (u32 i = 0; i < s->aAC8.n; i++) {
                    M q = mul(s->aAC8.at(i)->m200, s->aAC8.get(i)->m240);
                    func_0048C1F0(s->aAC8.get(i), &m);
                    const M* r = &mulr(func_001F9E20(&m), q);
                    func_0048C2A0(s->aAC8.get(i), r);
                }
                func_0048D2E0(&s->aAC8, 2, 0, 1, 1.0f);
                s->f9B4 = 0.0f;
                s->f9B8 = 1.0f;
            }
            s->w9A0++;
        }
        break;
    case 3:
        if (!(s->f9B4 < s->f9B8)) {
            func_00985180(s->u9C0, &s->vBD0);
            func_00985180(s->u9D0, &CVector_RAYBIRD(s->vBD0.x, s->vBD0.y, 40.0f));
            s->f9B4 = 0.0f;
            s->f9B8 = 1.0f;
            s32 b;
            switch (func_00680488() % 2) { case 0: b = 1; break; default: b = 0; break; }
            func_002C1A00(D_00873260, 5, b);
            s->w9A0++;
        }
        break;
    case 4:
    case 5:
        if (s->f9B4 < s->f9B8) {
            func_00985180(&s->vBD0, &func_009861D0(&func_00989490(&func_009860F0(&func_009861C0(s->u9D0, s->u9C0), s->f9B4), s->f9B8), s->u9C0));
        } else {
            func_00985180(&s->vBD0, s->u9D0);
            if (s->w9A0 == 4) {
                func_00985180(s->u9C0, &CVector_RAYBIRD(0.0f, 1.0f, s->vBD0.z));
                func_00985180(s->u9D0, &CVector_RAYBIRD(0.0f, 1.0f, 3.0f));
                s->f9B4 = 0.0f;
                s->f9B8 = 1.0f;
                s->fBE4 = 0.0f;
            }
            s->w9A0++;
        }
        break;
    case 6: {
        s32 b = ~s->wAFC != 0;
        if (!b) func_00986960(s);
        break;
    }
    }
    s->f9B4 += func_001EC4E0(s->fAB8);
}
