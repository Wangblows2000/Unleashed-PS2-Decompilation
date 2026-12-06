#include "common.h"
class UnkVirt_00441DB0 {
public:
    long use_count_;
    long weak_count_;
    virtual ~UnkVirt_00441DB0();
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
    UnkVirt_00441DB0* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
};
extern "C" void* D_00872F48;
extern "C" char D_007FA5C0[];
extern "C" int func_001ED750(void*, int, int);
extern "C" SP func_0032D540(const int&);
extern "C" void func_0010BD30(void*, const char*, int, int, f32, SP);
extern "C" void func_003D7DF0(void*, void*, void*, void*);
extern "C" void GimSonicFerrisWheel_StartExternalTakeOn(char* s, void* h) {
    int x = func_001ED750(D_00872F48, 0, 0);
    {
        int n = 4;
        SP p = func_0032D540(n);
        func_0010BD30(s + 0x20, D_007FA5C0, 0x17E, x, 0.0f, p);
    }
    *(void**)(s + 0x210) = h;
    s[0x204] = 1;
    s[0x205] = 0;
    if (*(void**)(s + 0x210)) func_003D7DF0(s + 0x1A4, *(void**)(s + 0x210), s + 0x250, s + 0xC0);
}
/* GimSonicFerrisWheel_StartExternalTakeOn was func_00441DB0 (address 0x00441DB0); evidence: analysis/naming/names.csv */
