#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_000E9D30(void*, void*, void*);
void* func_00164070(void*);
void* func_00170A40(void*);
void func_00263F70(void*);
s32 func_00182E60(void*);
f32 func_0017F480(void*);
f32 func_00164080(void*);
s32 CPlayerSpeedContext_Request2DPath(void*, f32);
void func_001F94C0(void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); CC_00163E30(); char pad[0x58]; };
class CStateMachine_CPlayerSpeedPosture2DCommon_CState : public CC_00163E30 { public: CStateMachine_CPlayerSpeedPosture2DCommon_CState() {} virtual ~CStateMachine_CPlayerSpeedPosture2DCommon_CState() {} };
class CPlayerSpeedPosture2DCommon_CStateNormal : public CStateMachine_CPlayerSpeedPosture2DCommon_CState { public: CPlayerSpeedPosture2DCommon_CStateNormal() {} virtual ~CPlayerSpeedPosture2DCommon_CStateNormal() {} char pad2[4]; };
class boost_detail_sp_counted_base {
public:
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() { use_count_ = 1; weak_count_ = 1; }
    virtual ~boost_detail_sp_counted_base() {}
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
class boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateNormal : public boost_detail_sp_counted_base { public: CPlayerSpeedPosture2DCommon_CStateNormal* p; boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateNormal(CPlayerSpeedPosture2DCommon_CStateNormal* q) { p = q; } virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateNormal() {} virtual void dispose(); };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() { func_000D15C0(this); } };
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    UnkSharedCount() {}
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(CPlayerSpeedPosture2DCommon_CStateNormal* t) {
        px = t;
        pn.pi_ = 0;
        pn.pi_ = new boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateNormal(t);
        if (!pn.pi_) {
            delete t;
            std_bad_alloc e;
        }
        func_000E9D30(&pn, t, t);
    }
};
extern "C" UnkSharedPtr func_001847F0(void*);
extern "C" void func_00238480(void*, CVector*);
extern "C" CVector func_000ED2F0(const CVector&, void*);
extern "C" f32 func_001F93B0(const CVector*);
extern "C" UnkSharedPtr func_00163F80(void* self, UnkSharedPtr p, f32 f);
extern "C" void func_00263BB0(char* self) {
    void* a = func_00164070(self);
    func_00263F70(a);
    if (func_00182E60(func_00170A40(a))) {
        *(f32*)(self + 0x5C) = 0.0f;
    } else {
        *(f32*)(self + 0x5C) += func_0017F480(func_00170A40(a));
    }
    if (func_00164080(self) <= 1.0f && *(f32*)(self + 0x5C) <= 0.1f) return;
    if (CPlayerSpeedContext_Request2DPath(func_00170A40(a), 20.0f)) {
        void* o;
        {
            UnkSharedPtr t = func_001847F0(func_00170A40(a));
            o = t.px;
        }
        CVector v;
        func_00238480(o, &v);
        if (func_001F93B0(&func_000ED2F0(v, self + 0x60)) > 0.25f) {
            UnkSharedPtr p(new CPlayerSpeedPosture2DCommon_CStateNormal);
            func_00163F80(self, p, 0.0f);
            return;
        }
    }
}
