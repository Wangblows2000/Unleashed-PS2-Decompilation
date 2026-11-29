#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct CO_000DCC90_000D2760 {
    char pad[0xC];
    CO_000DCC90_000D2760(const char* a);
    ~CO_000DCC90_000D2760();
};
class UnkVirt_002DE350 { public: virtual void v0(); virtual void v1(); virtual void v2(char*); };
class C_0084A720 { public:
    long use_count_; long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref() { ++use_count_; }
    void weak_release() { if (--weak_count_ == 0) destroy(); }
    void release() { if (--use_count_ == 0) { dispose(); weak_release(); } }
};
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); CC_00163E30(); };
class C_008534F0 : public CC_00163E30 { public: C_008534F0() {} virtual ~C_008534F0(); };
class C_008534A0 : public C_008534F0 { public: char pad[0x58]; C_008534A0() {} virtual ~C_008534A0(); };
class C_008534D0 : public C_0084A720 { public: C_008534A0* px_;
    C_008534D0(C_008534A0* p) : px_(p) {}
    virtual ~C_008534D0();
    virtual void dispose(); };
extern "C" void func_000D15C0(const C_0084A6A0&);
extern "C" void func_000E9D30(void*, C_008534A0*, C_008534A0*);
struct SC {
    C_0084A720* pi_;
    SC(C_008534A0* p) : pi_(0) {
        pi_ = new C_008534D0(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
    SC(const SC& r) : pi_(r.pi_) { if (pi_) pi_->add_ref(); }
    ~SC() { if (pi_) pi_->release(); }
};
struct SP {
    C_008534A0* px;
    SC pn;
    SP(C_008534A0* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" {
extern char* D_008717CC;
char* func_00164070();
SP func_00162200(char*, SP, f32);
void func_0016E590(char*, const CO_000DCC90_000D2760&);
void func_00185AB0(char*, f32);
void func_0016E2C0(char*, int);
}
extern "C" void func_002DE350(char* s) {
    char* p = func_00164070();
    ((UnkVirt_002DE350*)(s + 0x70))->v2(s);
    {
        SP sp(new C_008534A0);
        func_00162200(s + 0x70, sp, 0.0f);
    }
    func_0016E590(p, CO_000DCC90_000D2760(D_008717CC));
    func_00185AB0(p, -1.0f);
    func_0016E2C0(p, 1);
}
