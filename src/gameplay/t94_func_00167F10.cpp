#include "common.h"
class UnkVirt_00167F10 {
public:
    long use_count_;
    long weak_count_;
    virtual ~UnkVirt_00167F10();
    virtual void dispose();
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
struct SC {
    UnkVirt_00167F10* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
};
struct CO_000F98C0_000D2760 { char pad[0xC]; CO_000F98C0_000D2760(const char*); ~CO_000F98C0_000D2760(); };
typedef CO_000F98C0_000D2760 Str;
extern "C" SP func_00168BF0(void*, const Str&);
extern "C" void func_001681F0(void*, const Str&, SP);
extern "C" SP func_00167F10(void* o, const char* name) {
    SP p = func_00168BF0(o, Str(name));
    func_001681F0(o, Str(name), p);
    return p;
}
