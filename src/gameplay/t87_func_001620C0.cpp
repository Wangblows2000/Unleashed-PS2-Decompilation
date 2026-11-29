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
struct SP { void* px; UnkSharedCount pn; };
class CO_000F98C0_000D2760 { public: char pad[0xC]; CO_000F98C0_000D2760(int); ~CO_000F98C0_000D2760(); };
extern "C" SP func_00163D40(void*, const CO_000F98C0_000D2760&);
extern "C" void func_00162200(void*, void*, SP, f32);
extern "C" int func_001620C0(void* self, void* a, int b, f32 f) {
    SP sp = func_00163D40(a, CO_000F98C0_000D2760(b));
    func_00162200(self, a, sp, f);
    return 0;
}
