#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001FA490(void*, const void*);
class CVector_LANCER {
public:
    f32 x, y, z;
    CVector_LANCER() { func_001F94C0(this); }
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    CVector_LANCER(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_LANCER() {}
};
typedef CVector_LANCER V;
class CMessage_LANCER { public: s32 a; char pad[8]; CMessage_LANCER() : a(0) {} virtual ~CMessage_LANCER() {} };
class Message_MsgIsDead_LANCER : public CMessage_LANCER { public: Message_MsgIsDead_LANCER() {} virtual ~Message_MsgIsDead_LANCER() {} };
struct M { u8 b[0x40]; M() {} M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
struct M2 { u32 w[16]; M2() {} M2& operator=(const M2& o) { const u32* s = o.w; u32* d = w; for (int i = 8; i > 0; i--) { d[0] = s[0]; d[1] = s[1]; d += 2; s += 2; } return *this; } };
struct M3 { u8 b[0x40]; };
struct F { f32 v; s32 w; F() : v(0), w(0) {} };
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_00985F30 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6)
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual s32 v61(CMessage_LANCER*);
};
class P594 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(f32);
};
struct P994 { u8 p0[0x10]; V v10; u8 p20[0x10]; M m30; u8 p70[0x80 - 0x70]; s32 u80; };
struct P1220 { u8 p[0xBC]; s32 uBC; };
struct E12 { u8 b[0xC]; };
struct O {
    u8 p0[0x4D0]; M m4D0; u8 p510[0x10]; V v520; u8 p530[0x594 - 0x530]; P594* p594; u8 p598[0x994 - 0x598]; P994* p994;
    u8 p998[0x9E4 - 0x998]; s32 u9E4; s32 u9E8; u8 p9EC[0xA00 - 0x9EC]; s32 uA00; u8 pA04[0xA20 - 0xA04]; M mA20;
    u8 uA60[0xAD0 - 0xA60]; V vAD0; s32 uAE0; u8 pAE4[0xB64 - 0xAE4]; s32 uB64; u8 uB68[0xBB0 - 0xB68];
    u8 uBB0[0xC40 - 0xBB0]; u8 uC40[0xCE0 - 0xC40]; s32 uCE0; u8 pCE4[0xCF0 - 0xCE4]; V vCF0; f32 fD00;
    u8 pD04[0xF70 - 0xD04]; u8 uF70[0x1110 - 0xF70]; s32 u1110; E12 e1114[12]; s32 u11A4; u8 p11A8[0x11E0 - 0x11A8];
    u8 u11E0[0x1220 - 0x11E0]; P1220* p1220;
};
struct Fx { u8 p[4]; void* p4; };
extern "C" void* D_00873234;
extern s8 D_008743CC;
extern u8 D_0099FD80[];
extern u8 D_0099FD68[];
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
static inline void* FxMgr() {
    if (!D_00873234) {
        if (!D_008743CC) {
            func_002AF3C0(D_0099FD80);
            __register_global_object(D_0099FD80, (void*)func_002AF400, D_0099FD68);
            D_008743CC = 1;
        }
        D_00873234 = D_0099FD80;
    }
    return D_00873234;
}
extern "C" void* D_00872F48;
extern "C" const char* D_0099D018[];
extern "C" UnkVirt_00985F30* func_001ED790(void*, s32, s32);
extern "C" void func_00447FE0(P994*, f32, s32, s32);
extern "C" void func_00988690(O*);
extern "C" void func_00446690(P994*);
extern "C" void func_00161D50(void*, const F&);
extern "C" void func_00448070(P994*, V*);
extern "C" void func_00446880(P994*, V*);
extern "C" void* func_00164120(void*);
extern "C" s32 func_00996600(void*, const char*);
extern "C" V func_00987F80(O*, V);
extern "C" V func_009865F0(const V&, const V&);
extern "C" V func_009865E0(const V&, const V&);
extern "C" V func_009865D0(const V&, f32);
extern "C" V func_00985EA0(const V&);
extern "C" void func_00278B40(O*, const V&);
extern "C" void func_00278BB0(O*, const void*);
extern "C" void func_00279180(O*);
extern "C" void func_00986C60(O*);
extern "C" void func_00987A70(O*, s32);
extern "C" V func_001F93C0(const M&);
extern "C" void func_001F92E0(V*, const V&);
extern "C" M func_00987E20(O*, V, V);
extern "C" void func_001F9F50(M*, s32);
extern "C" void func_0048D960(void*, M*);
extern "C" void func_0048D170(void*, f32);
extern "C" void func_001F9D70(M*, const V&);
extern "C" void func_00490450(void*, M*);
extern "C" M3 func_00988040(O*, s32);
extern "C" void func_00490430(void*, const M3&);
extern "C" void func_004900A0(void*, f32);
extern "C" void func_0099C7E0(void*, f32);
extern "C" void func_009877C0(O*);
extern "C" void func_00987820(O*);
extern "C" void func_00388EA0(void*, V*);
extern "C" void func_00988900(O*);
extern "C" void func_00986DC0(O*, s32);
extern "C" void func_009890A0(O*);
extern "C" void func_00988E30(O*, E12*, s32, s32);
extern "C" void func_00992AE0(void*);
extern "C" s32 func_002AF860(void*, s32);
extern "C" f32 func_001F9300(V*, const V&);
extern "C" V func_001F9D00(const M&);
extern "C" M2 func_001FA6C0(const M&);
extern "C" Fx* func_002AFD00(void*, s32);
extern "C" void func_002437A0(void*, const M2&);
extern "C" void func_00985F30(O* s, f32 dt) {
    s->u9E8 = (s32)((f32)s->u9E8 + dt);
    UnkVirt_00985F30* p = func_001ED790(D_00872F48, 0, 0);
    if (p) {
        Message_MsgIsDead_LANCER c;
        if (p->v61(&c)) func_00447FE0(s->p994, 0.0f, 8, 0);
    }
    V pos(s->v520);
    if (s->p1220->uBC) func_00988690(s);
    func_00446690(s->p994);
    if (s->p594) s->p594->v11(dt / 2.0f);
    {
        F f;
        f.v = dt;
        f.w = s->u9E8;
        func_00161D50(s->uA60, f);
    }
    if (s->p994->u80 == 9) {
        V t;
        func_00448070(s->p994, &t);
        func_00446880(s->p994, &t);
    } else {
        func_00446880(s->p994, 0);
    }
    if (func_00996600(func_00164120(s->uA60), D_0099D018[0])) {
        func_00278B40(s, func_009865F0(s->p994->v10, func_00987F80(s, s->vAD0)));
        func_00278BB0(s, (u8*)s->p994 + 0x60);
    }
    func_00279180(s);
    func_00986C60(s);
    func_00987A70(s, 1);
    {
        V m = func_001F93C0(s->p994->m30);
        V q(s->v520);
        V r(q);
        func_001F92E0(&r, func_00987F80(s, s->vCF0));
        M mat = func_00987E20(s, r, func_00985EA0(m));
        func_001F9F50(&mat, (s32)(182.04445f * s->fD00));
        func_0048D960(s->uB68, &mat);
        func_0048D170(s->uB68, dt);
        mat = s->m4D0;
        func_001F9D70(&mat, V(q.x, q.y, q.z));
        if (s->u1110) {
            func_00490450(s->uBB0, &mat);
            func_00490430(s->uBB0, func_00988040(s, s->uCE0));
        }
        func_004900A0(s->uBB0, dt);
    }
    func_0099C7E0(s->uC40, dt);
    if (s->uB64 && !s->uAE0) {
        func_009877C0(s);
        func_00987820(s);
    }
    func_00388EA0(s->uF70, &s->v520);
    func_00988900(s);
    func_00986DC0(s, s->u9E4);
    func_009890A0(s);
    func_00988E30(s, &s->e1114[s->u11A4], 1, 0);
    func_00992AE0(s->u11E0);
    if (s->uA00 >= 0) {
        V k = func_001F93C0(s->p994->m30);
        if (func_002AF860(FxMgr(), s->uA00)) {
            V w = func_009865D0(k, func_001F9300(&k, func_009865E0(s->v520, pos)));
            func_001F9D70(&s->mA20, func_009865F0(func_001F9D00(s->mA20), w));
            M2 t;
            t = func_001FA6C0(s->mA20);
            func_002437A0(func_002AFD00(FxMgr(), s->uA00)->p4, t);
        } else {
            s->uA00 = -1;
        }
    }
}
