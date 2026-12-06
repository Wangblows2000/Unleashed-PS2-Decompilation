#include "common.h"
extern "C" {
void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
extern void* D_00873234;
extern s8 D_00874464;
extern u8 D_009A02A0[];
extern u8 D_009A0300[];
extern char D_0099F9F0[];
extern int** D_00872D68;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
}
static inline void* Mgr2() {
    if (!D_00873234) {
        if (!D_00874464) {
            func_002AF3C0(D_009A02A0);
            func_00539F80(D_009A02A0, (void*)func_002AF400, D_009A0300);
            D_00874464 = 1;
        }
        D_00873234 = D_009A02A0;
    }
    return D_00873234;
}
struct CC_hkpSphereShape {
    u8 raw[0x20];
    CC_hkpSphereShape(f32 r);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct CO_00992360_00994490 { u8 b[0x10]; CO_00992360_00994490(const char* s); ~CO_00992360_00994490(); };
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_001FA090(void*, f32, f32, f32);
struct Mtx { u8 b[0x40]; Mtx(const void* o) { func_001FA490(this, o); } };
extern "C" void func_00517E30(void*, const void*);
class CVector_GAIA_2ND { public: f32 x, y, z; CVector_GAIA_2ND(const char* p) { func_00517E30(this, p); } virtual ~CVector_GAIA_2ND() {} };
extern "C" CVector_GAIA_2ND func_001F9D00(const void*);
extern "C" void func_001F92F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND*);
extern "C" void func_001F92E0(CVector_GAIA_2ND*, const CVector_GAIA_2ND*);
extern "C" void func_001F94D0(CVector_GAIA_2ND*, f32);
extern "C" s32 func_002C5D30(s32 id, CVector_GAIA_2ND* v, s32 a, s32 b, f32 f);
struct Q { char pad[0x5A28]; int cnt; };
struct S { char p0[0x4D0]; u8 mtx[0x40]; char p1[0xE70 - 0x510]; Q* q; CC_hkpSphereShape* e74; char p2[0xEC8 - 0xE78]; s32 ec8;
    char p3[0xEE8 - 0xECC]; s32 ee8; s32 eec; s32 ef0; s32 ef4; };
extern "C" void func_0023AD20(S*);
extern "C" s32 func_0023AD70(S*, CO_00992360_00994490*, CC_hkpSphereShape*, s32, void*);
extern "C" void func_0023B0A0(S*, s32);
extern "C" void func_0023B0D0(S*, s32);
extern "C" s32 func_002AF780(void*, s32, Mtx*, S*, s32);
extern "C" void func_00999D00(S* s) {
    func_0023AD20(s);
    s->e74 = new CC_hkpSphereShape(7.5f);
    {
        CO_00992360_00994490 t(D_0099F9F0);
        s->ef0 = func_0023AD70(s, &t, s->e74, s->ec8, s->mtx);
    }
    func_0023B0A0(s, 1);
    func_0023B0D0(s, 1);
    Mtx m(s->mtx);
    func_001FA090(&m, 5.0f, 5.0f, 5.0f);
    s->ee8 = func_002AF780(Mgr2(), 0xEA, &m, s, 0);
    s->eec = func_002AF780(Mgr2(), 0xEB, &m, s, 0);
    s->q->cnt++;
    CVector_GAIA_2ND v = func_001F9D00(s->mtx);
    int* p = *D_00872D68;
    CVector_GAIA_2ND w((p ? (char*)*p : 0) + 0x14C);
    func_001F92F0(&v, &w);
    func_001F94D0(&v, 0.1f);
    func_001F92E0(&v, &w);
    s->ef4 = func_002C5D30(0xA26AE, &v, 0, 0, 500.0f);
}
