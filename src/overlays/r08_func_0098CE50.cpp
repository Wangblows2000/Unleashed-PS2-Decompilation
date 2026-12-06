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
struct SpObj { void* px; UnkSharedCount pn; };
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
};
struct SPB : UnkSharedPtr { SPB(const SpObj& r) : UnkSharedPtr(r.px, r.pn) {} };
extern "C" void func_001F9760(void*, const void*);
class CVector_LANCER {
public:
    f32 x, y, z;
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    virtual ~CVector_LANCER() {}
};
class CMessage_LANCER { public: s32 a; char pad[8]; CMessage_LANCER() : a(0) {} virtual ~CMessage_LANCER() {} };
class Message_MsgIsForwardAutoRunMode_LANCER : public CMessage_LANCER { public: u8 b; s32 n; Message_MsgIsForwardAutoRunMode_LANCER() : b(0), n(4) {} virtual ~Message_MsgIsForwardAutoRunMode_LANCER() {} };
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_0098CE50 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14) V8(15)
    virtual void v128(); virtual void v129();
    virtual void v130(CMessage_LANCER*);
};
extern "C" const CVector_LANCER D_007C2DD0;
struct Bp {
    f32 a, b, c, d; CVector_LANCER v; u8 f; char pad[3]; f32 k0, k1, k2; s32 n0; s32 n1;
    Bp() : a(0.0f), b(0.0f), c(0.0f), d(0.0f), v(D_007C2DD0), f(1), k0(0.15f), k1(0.15f), k2(0.03f), n0(0), n1(7) {}
};
struct Prm {
    s32 u00, u04, u08, u0C, u10, u14, u18, u1C;
    f32 f20, f24, f28, f2C, f30, f34, f38, f3C;
    Bp b;
    Prm() : u00(0), u04(0), u08(0), u0C(0), u10(0), u14(0), u18(0), u1C(0),
        f20(0.0f), f24(0.0f), f28(0.0f), f2C(0.0f), f30(0.0f), f34(0.0f), f38(1.0f), f3C(10.0f) {}
};
extern "C" void* D_00872F48;
extern "C" char D_0099D460[];
extern "C" UnkVirt_0098CE50* func_001ED790(void*, s32, s32);
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" u8* func_00164070(void*);
extern "C" SpObj func_00994060(const Prm*);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, SPB sp);
extern "C" void func_0098CE50(void* s) {
    Message_MsgIsForwardAutoRunMode_LANCER m;
    func_001ED790(D_00872F48, 0, 0)->v130(&m);
    if (m.b) return;
    u8* q = func_00164070(s);
    Prm pr;
    pr.u1C = 1;
    pr.f38 = 2.0f;
    pr.f24 = 40.0f;
    pr.f20 = 40.0f;
    pr.f30 = 30.0f;
    pr.f34 = 20.0f;
    pr.u00 = 0;
    pr.u0C = 0;
    pr.u14 = 0;
    pr.u18 = 0;
    pr.f28 = 0.0f;
    pr.f2C = 0.0f;
    InvokeTargetByIdWithFileLine(q + 0x20, D_0099D460, 0xC89, func_001ED750(D_00872F48, 0, 0), func_00994060(&pr));
}
