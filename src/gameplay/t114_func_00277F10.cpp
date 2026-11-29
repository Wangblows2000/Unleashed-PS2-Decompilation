#include "common.h"
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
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
struct C_0084A6A0 {
    virtual ~C_0084A6A0() {}
};
struct C_0084A6B0 : C_0084A6A0 {
};
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void* func_00552A30(void* heap, u32 n, s32 al);
extern "C" void* D_00872F58;
extern "C" void* D_00872F48;
class CC_005D07D0 {
public:
    CC_005D07D0(void* a);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x2C);
        *(u16*)((char*)p + 4) = n;
        return p;
    }
    char pad[0x200];
};
struct A0 { char pad[0x20]; };
struct B0 { char pad[0x4]; };
class CC_002147D0 {
public:
    CC_002147D0(B0* o, CC_005D07D0* t);
    virtual ~CC_002147D0();
    char pad[0xCC];
};
struct C_00850260 : C_0084A720 {
    CC_002147D0* px_;
    C_00850260(CC_002147D0* p) : px_(p) {}
    virtual ~C_00850260();
    virtual void dispose();
};
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(CC_002147D0* p) : pi_(0) {
        pi_ = new C_00850260(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        C_0084A720* tmp = r.pi_;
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
    UnkSharedPtr(CC_002147D0* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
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
extern "C" void func_005F4340(CC_005D07D0*);
extern "C" void func_001ECFB0(void*, void*);
extern "C" void func_00277F10(Self* self, void* a) {
    CC_005D07D0* t = new CC_005D07D0(a);
    self->sp = UnkSharedPtr(new CC_002147D0(self, t));
    func_005F4340(t);
    func_001ECFB0(D_00872F48, self->sp.px);
}
