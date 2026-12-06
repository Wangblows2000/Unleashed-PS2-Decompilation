#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o);
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F9760(CVector_ENM_NIGH* d, const CVector_ENM_NIGH* s);
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
struct E {
    u8 pad0[0x520];
    u8 m520[0xA78 - 0x520];
    f32 fA78;
    f32 fA7C;
    u8 padA80[0xB10 - 0xA80];
    CVector_ENM_NIGH vB10;
    u8 padB20[0xBB0 - 0xB20];
    s32 fBB0;
    u8 padBB4[0xBD4 - 0xBB4];
    s32 fBD4;
    void* pBD8;
};
struct Ctx {
    u8 pad0[0x5C];
    f32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[0x70 - 0x68];
    u8 m70[0x10];
};
extern "C" void* const D_00974460[];
extern "C" E* func_00164070();
extern "C" f32* func_00164090(Ctx* c);
extern "C" CVector_ENM_NIGH func_008D2A00(void* a, void* b);
extern "C" f32 func_001F93B0(CVector_ENM_NIGH* v);
extern "C" void Vec3_Normalize(CVector_ENM_NIGH* v);
extern "C" s32 func_008DFF30(E* s);
extern "C" void func_00905D20(E* s, s32 a, s32 b, s32 c);
extern "C" void func_00905680(E* s, const void* st);
extern "C" void EnmDarkFloatNormal_CStateDamage_vfunc05_ENM_NIGH(Ctx* c) {
    E* s = func_00164070();
    s->vB10.x *= 0.9f;
    s->vB10.z *= 0.9f;
    if (s->pBD8) {
        if (c->f64) {
            c->f5C = c->f5C + 0.016666668f * *func_00164090(c);
            CVector_ENM_NIGH v = func_008D2A00(s->m520, c->m70);
            v.y = 0.0f;
            f32 r = s->fA78;
            if (c->f5C > 1.0f || func_001F93B0(&v) >= r * r) c->f64 = 0;
        }
        if (c->f64) {
            CVector_ENM_NIGH w(s->vB10);
            w.y = 0.0f;
            Vec3_Normalize(&w);
            s->vB10.x = w.x * s->fA7C;
            s->vB10.z = w.z * s->fA7C;
        }
    }
    if (func_008DFF30(s) == 0) return;
    if (c->f60 == 0) {
        if (c->f64 == 0) {
            s->fBB0 = 0;
            func_00905D20(s, 2, 1, 0);
            s->fBD4 = 0;
            c->f5C = 0.0f;
            c->f60 = 1;
        }
    } else if (c->f60 == 1) {
        c->f5C = c->f5C + 0.016666668f * *func_00164090(c);
        if (c->f5C > 0.25f) func_00905680(s, D_00974460[0]);
    }
}
