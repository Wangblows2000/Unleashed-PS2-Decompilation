#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_00874458;
extern u8 D_009A0070[];
extern u8 D_009A02F0[];
extern void* D_00873234;
extern s8 D_00874464;
extern u8 D_009A02A0[];
extern u8 D_009A0300[];
extern void* D_00872F48;
extern const char* D_00872B94;
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
}
static inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_00874458) {
            func_002C2510(D_009A0070);
            func_00539F80(D_009A0070, (void*)func_002C2570, D_009A02F0);
            D_00874458 = 1;
        }
        D_00873264 = (Mgr1*)D_009A0070;
    }
    return D_00873264;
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
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_00999F60 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3)
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40();
    char p20[0x4D0 - 0x20]; u8 mtx[0x40]; char p510[0xEE0 - 0x510]; f32 ee0; char pee4[4]; s32 ee8; s32 eec; char pef0[4]; s32 ef4;
};
struct M { u8 b[0x40]; };
struct V { f32 x, y, z, w; };
class CVector_GAIA_2ND { public: f32 x, y, z; virtual ~CVector_GAIA_2ND() {} };
extern "C" void* func_001ED790(void*, s32, s32);
extern "C" void* func_0016B850(void*);
extern "C" s32 func_009941A0(void*, const char*);
extern "C" void func_0099A210(UnkVirt_00999F60*, f32);
extern "C" void func_00279180(void*);
extern "C" void func_0023B010(void*, void*);
extern "C" void func_002784C0(void*);
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_002AFA30(void*, s32, M*);
extern "C" CVector_GAIA_2ND func_001F9D00(const void*);
extern "C" void func_001F97A0(V*, const void*);
extern "C" void func_002C50D0(void*, s32, V*);
inline void UpdFx(UnkVirt_00999F60* s) {
    M m;
    func_001FA490(&m, s->mtx);
    func_001FA090(&m, 5.0f, 5.0f, 5.0f);
    if (s->ee8 != -1) func_002AFA30(Mgr2(), s->ee8, &m);
    if (s->eec != -1) func_002AFA30(Mgr2(), s->eec, &m);
}
inline void SetPos(s32 id, const V& r) {
    Mgr1* g = GetMgr1();
    if (g && g->on && g->impl) func_002C50D0(g->impl, id, (V*)&r);
}
extern "C" void func_00999F60(UnkVirt_00999F60* s, f32 dt) {
    V r;
    if (!func_009941A0(func_0016B850(func_001ED790(D_00872F48, 0, 0)), D_00872B94)) {
        s->v38();
        return;
    }
    s->v40();
    func_0099A210(s, dt);
    func_00279180(s);
    func_0023B010(s, s->mtx);
    func_002784C0(s);
    s->ee0 -= dt / 60.0f;
    if (s->ee0 < 0.0f) s->v38();
    M m;
    func_001FA490(&m, s->mtx);
    func_001FA090(&m, 5.0f, 5.0f, 5.0f);
    if (s->ee8 != -1) func_002AFA30(Mgr2(), s->ee8, &m);
    if (s->eec != -1) func_002AFA30(Mgr2(), s->eec, &m);
    if (s->ef4 != -1) {
        CVector_GAIA_2ND p = func_001F9D00(s->mtx);
        func_001F97A0(&r, &p);
        s32 id = s->ef4;
        Mgr1* g = GetMgr1();
        if (g && g->on && g->impl) func_002C50D0(g->impl, id, &r);
    }
}
