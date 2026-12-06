#include "common.h"
extern "C" void func_001F9760(void*, const void*);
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
struct SPD { void* px; UnkSharedCount pn; };
struct SPB : UnkSharedPtr { SPB(const SPD& r) : UnkSharedPtr(r.px, r.pn) {} };
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(const CVector_PHOENIX& o) { func_001F9760(this, &o); }
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_PHOENIX() {}
};
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
struct G {
    s32 a; s32 b; u8 c;
    void Play(const CVector_PHOENIX& pos);
};
inline void G::Play(const CVector_PHOENIX& pos) {
    G* g = this;
    if (g != 0) {
        if (g->c) func_002C5D30(g->a, &pos, 500.0f, 0, 0);
        else func_002C5C30(g->b, 0, 0, 0);
    }
}
struct Q { u8 b[0x40]; };
struct O {
    u8 p0x[0x20]; u8 u20[0x4]; u8 p00[0x520 - 0x24]; CVector_PHOENIX u520; u8 p0[0xA48 - 0x530]; f32 uA48; u8 p1[0xC10 - 0xA4C]; s32 uC10; u8 p2[0x1104 - 0xC14]; s32 u1104;
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern void* D_00873234;
extern s8 D_008742D4;
extern u8 D_0099FE70[];
extern u8 D_009A0140[];
static inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_008742D4) {
            func_002AF3C0(D_0099FE70);
            __register_global_object(D_0099FE70, (void*)func_002AF400, D_009A0140);
            D_008742D4 = 1;
        }
        D_00873234 = D_0099FE70;
    }
    return D_00873234;
}
extern "C" Q D_007C2DE0;
extern "C" CVector_PHOENIX D_007C2DD0;
struct K { u8 p[0xC4]; s32 uC4; };
extern G D_0099EC18[];
extern G D_0099ECA8[];
extern G D_0099ED38[];
extern G D_0099ECC0[];
extern G D_0099ECCC[];
extern G D_0099EC24[];
extern G D_0099EC6C[];
extern G D_0099ECE4[];
extern K* D_00872F48;
extern "C" char D_0099EF10[];
extern "C" void func_001FA490(Q*, const Q*);
extern "C" void func_009875B0(O*, s32, Q*);
extern "C" CVector_PHOENIX func_001F9D00(const Q&);
extern "C" void* func_001ED970(void*);
extern "C" void func_003CA780(void*, f32);
extern "C" SPD func_00994E40(const f32&, const f32&, const s32&, const CVector_PHOENIX&, const f32&);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, SPB);
extern "C" void func_0098FAC0(O* s, f32 t) {
    Q m;
    func_001FA490(&m, &D_007C2DE0);
    switch (s->u1104) {
    case 0:
        if (t >= 0.0f) {
            D_0099EC18->Play(s->u520);
            s->u1104++;
        }
        break;
    case 1:
        if (t >= 27.0f) {
            D_0099ECA8->Play(CVector_PHOENIX(D_007C2DD0));
            s->u1104++;
        }
        break;
    case 2:
        if (t >= 46.0f) {
            D_0099ED38->Play(CVector_PHOENIX(D_007C2DD0));
            s->u1104++;
        }
        break;
    case 3:
        if (t >= 86.0f) {
            D_0099ECC0->Play(CVector_PHOENIX(D_007C2DD0));
            D_0099ECCC->Play(CVector_PHOENIX(D_007C2DD0));
            D_0099EC24->Play(s->u520);
            s->u1104++;
        }
        break;
    case 4:
        if (t >= 111.0f) {
            func_009875B0(s, 0x13, &m);
            func_002AF780(GetMgr(), 0x14C, &m, 0, 1);
            CVector_PHOENIX pos = func_001F9D00(m);
            D_0099EC6C->Play(pos);
            D_0099ECE4->Play(CVector_PHOENIX(D_007C2DD0));
            f32 a = 0.19999999f;
            f32 b = 3.0f;
            s32 c = 7;
            f32 d = 0.5f;
            CVector_PHOENIX up(0.0f, 1.0f, 0.0f);
            InvokeTargetByIdWithFileLine(s->u20, D_0099EF10, 0xB5A, D_00872F48->uC4,
                          func_00994E40(a, b, c, up, d));
            f32 v = s->uA48 - 25.0f;
            if (v <= 140.0f) s->uC10 = 1;
            if (v <= 80.0f) s->uC10 = 2;
            s->uA48 = v;
            func_003CA780(func_001ED970(D_00872F48), s->uA48 / 200.0f);
            s->u1104++;
        }
        break;
    }
}
