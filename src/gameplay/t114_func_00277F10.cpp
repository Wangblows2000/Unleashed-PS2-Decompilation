#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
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
struct std_exception {
    virtual ~std_exception() {}
};
struct std_bad_alloc : std_exception {
};
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void* func_00552A30(void* heap, u32 n, s32 al);
extern "C" void* D_00872F58;
extern "C" void* D_00872F48;
class CC_hkpRigidBody {
public:
    CC_hkpRigidBody(void* a);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x2C);
        *(u16*)((char*)p + 4) = n;
        return p;
    }
    char pad[0x200];
};
struct A0 { char pad[0x20]; };
struct B0 { char pad[0x4]; };
class CC_CRigidBody_2 {
public:
    CC_CRigidBody_2(B0* o, CC_hkpRigidBody* t);
    virtual ~CC_CRigidBody_2();
    char pad[0xCC];
};
struct boost_detail_sp_counted_impl_p_CRigidBody : boost_detail_sp_counted_base {
    CC_CRigidBody_2* px_;
    boost_detail_sp_counted_impl_p_CRigidBody(CC_CRigidBody_2* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CRigidBody();
    virtual void dispose();
};
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(CC_CRigidBody_2* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CRigidBody(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        boost_detail_sp_counted_base* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(CC_CRigidBody_2* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
};
struct Self : A0, B0 {
    char pad[0xD0 - 0x24];
    UnkSharedPtr sp;
};
extern "C" void func_005F4340(CC_hkpRigidBody*);
extern "C" void func_001ECFB0(void*, void*);
extern "C" void func_00277F10(Self* self, void* a) {
    CC_hkpRigidBody* t = new CC_hkpRigidBody(a);
    self->sp = UnkSharedPtr(new CC_CRigidBody_2(self, t));
    func_005F4340(t);
    func_001ECFB0(D_00872F48, self->sp.px);
}
