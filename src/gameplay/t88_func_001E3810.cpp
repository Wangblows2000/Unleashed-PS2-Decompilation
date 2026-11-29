#include "common.h"
class CO_000DCC90_000D2760 { public: char pad[0xC]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
class UnkVirt_001E3810 {
public:
    long use_count_;
    long weak_count_;
    virtual ~UnkVirt_001E3810();
    virtual void dispose();
    virtual void destroy();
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
    UnkVirt_001E3810* pi_;
    SC() : pi_(0) {}
    ~SC() { if (pi_ != 0) pi_->release(); }
    void swap(SC& r) { UnkVirt_001E3810* tmp = r.pi_; r.pi_ = pi_; pi_ = tmp; }
};
struct SP {
    void* px;
    SC pn;
    SP() : px(0), pn() {}
    void swap(SP& o) { void* t = px; px = o.px; o.px = t; pn.swap(o.pn); }
    void reset() { SP().swap(*this); }
    void* get() const { return px; }
};
extern "C" const char* D_00871078;
extern "C" s32 func_001856C0(void* s, s32 k);
extern "C" void func_001856E0(void* s, s32 k);
extern "C" void func_0016EEB0(void* s, const CO_000DCC90_000D2760& n);
extern "C" s32 func_00184920(void* s);
extern "C" void func_00184850(void* s, s32 v);
extern "C" void func_0018F3C0(void* s);
struct S { char pad[0xDC8]; SP sp; char pad2[0xDD4 - 0xDD0]; s32 dd4; char pad3[0xEA4 - 0xDD8]; s32 ea4; };
extern "C" s32 func_001E3810(S* s) {
    if (func_001856C0(s, 0x2B)) {
        func_001856E0(s, 0x2F);
        func_001856E0(s, 0x2A);
        func_001856E0(s, 0x2B);
        func_0016EEB0(s, CO_000DCC90_000D2760(D_00871078));
        func_00184850(s, func_00184920(s));
        if (s->sp.get()) {
            if (s->sp.get()) {
                s->sp.reset();
                func_00184850(s, func_00184920(s));
                s->ea4 = 0;
                s->dd4 = 0;
            }
        }
        func_0018F3C0(s);
    }
    return 1;
}
