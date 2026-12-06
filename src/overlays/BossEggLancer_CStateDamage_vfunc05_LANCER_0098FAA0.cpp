#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
};
struct CO_00993B40_009968C0 { u32 unk0, unk4, unk8; CO_00993B40_009968C0(const char*); ~CO_00993B40_009968C0(); };
struct O { u8 p0[0x9E4]; s32 u9E4; u8 p9E8[0xA60 - 0x9E8]; u8 uA60[4]; };
struct CVector_LANCER;
extern "C" void func_001F9760(CVector_LANCER*, const CVector_LANCER*);
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    virtual ~CVector_LANCER() {}
};
struct W16 { f32 x, y, z; };
extern "C" void func_001F97A0(W16*, const CVector_LANCER*);
class UnkVirt_0098FAA0 {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28();
    u8 p20[0x520 - 0x20]; CVector_LANCER u520; u8 p530[0xA60 - 0x530]; u8 uA60[0xAC0 - 0xA60]; f32 uAC0;
    u8 pAC4[0xB40 - 0xAC4]; char uB40[0x11AC - 0xB40]; s32 u11AC;
};
struct A_0098FAA0 { u8 p[0x5C]; void* u5C; s32 u60; };
struct G_0098FAA0 { u8 p[0x6F8]; void* u6F8; };
extern "C" G_0098FAA0* D_00872CE8;
extern "C" UnkVirt_0098FAA0* func_00164070(A_0098FAA0*);
extern "C" void func_00447460(void*, f32);
extern "C" void func_00987A70(UnkVirt_0098FAA0*, s32);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_00993B40_009968C0& a, f32 f);
extern "C" void func_00298CE0(void*, s32, W16*, W16*, W16*, f32);
extern "C" void BossEggLancer_CStateDamage_vfunc05_LANCER(A_0098FAA0* a) {
    UnkVirt_0098FAA0* s = func_00164070(a);
    s->uAC0 *= 0.98f;
    func_00447460(a->u5C, s->uAC0);
    if (s->v28()) {
        func_00987A70(s, 0);
        CO_00993B40_009968C0 c(s->uB40);
        UnkSharedPtr r = func_001620C0(s->uA60, c, 0.0f);
    }
    if (s->u11AC == 2) {
        W16 c, b, w;
        CVector_LANCER k(1377.78f, -182.18f, 1412.12f);
        CVector_LANCER cp(s->u520);
        CVector_LANCER up(0.0f, 1.0f, 0.0f);
        void* o = D_00872CE8->u6F8;
        func_001F97A0(&w, &cp);
        func_001F97A0(&b, &up);
        func_001F97A0(&c, &k);
        func_00298CE0(o, a->u60, &c, &b, &w, -1.0f);
    }
}
