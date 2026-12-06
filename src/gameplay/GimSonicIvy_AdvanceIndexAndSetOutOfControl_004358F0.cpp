#include "common.h"
class UnkVirt_004358F0 {
public:
    long use_count_;
    long weak_count_;
    virtual ~UnkVirt_004358F0();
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
    UnkVirt_004358F0* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
};
struct S43 {
    char pad[0x260];
    int* p260;
    char pad264[0x274 - 0x264];
    int f274;
    int f278;
    int f27C;
};
extern "C" void* D_00872F48;
extern "C" char D_007F9BC8[];
extern "C" char D_007F9BB0[];
extern "C" int func_001ED750(void*, int, int);
extern "C" SP Message_MsgSetOutOfControl_MakeSharedPtr(const char*);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, int, int, SP);
extern "C" void GimSonicIvy_AdvanceIndexAndSetOutOfControl(S43* s) {
    if (!s->f274) return;
    int max = *s->p260 - 1;
    if (s->f27C > max) return;
    if (++s->f27C < max) return;
    s->f27C = max;
    int x = func_001ED750(D_00872F48, 0, 0);
    SP p = Message_MsgSetOutOfControl_MakeSharedPtr(D_007F9BC8);
    InvokeTargetByIdWithFileLine((char*)s + 0x20, D_007F9BB0, 0x2EB, x, p);
}
/* GimSonicIvy_AdvanceIndexAndSetOutOfControl was func_004358F0 (address 0x004358F0); evidence: analysis/naming/names.csv */
