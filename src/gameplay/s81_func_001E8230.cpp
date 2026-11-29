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
    UnkSharedCount() : pi_(0) {}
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
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" f32 D_008701C4;
extern "C" char D_007BDD00[];
extern "C" UnkSharedPtr func_001E9100(const C_0084A2C0& v);
extern "C" u8 func_0016E8B0(void* self, const char* s, int n, int a, const UnkSharedPtr& p);
extern "C" void func_001E83B0(void* self, const C_0084A2C0& v);
extern "C" void func_001E8230(void* self, int a) {
    C_0084A2C0 v;
    u8 r;
    {
        UnkSharedPtr p = func_001E9100(v);
        r = func_0016E8B0(self, D_007BDD00, 0x25BE, a, UnkSharedPtr(p));
    }
    if (r) {
        v.y += D_008701C4;
        func_001E83B0(self, C_0084A2C0(v));
    }
}
