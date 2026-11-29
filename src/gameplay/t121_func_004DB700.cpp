#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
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
class C_0085CD70 : public CC_00163E30 { public: C_0085CD70() {} virtual ~C_0085CD70(); };
class C_0085CD20 : public C_0085CD70 { public: char pad[0x60]; C_0085CD20() {} virtual ~C_0085CD20(); };
class C_0085CD50 : public C_0084A720 { public: C_0085CD20* px_;
    C_0085CD50(C_0085CD20* p) : px_(p) {}
    virtual ~C_0085CD50();
    virtual void dispose(); };
extern "C" void func_000D15C0(const C_0084A6A0&);
extern "C" void func_000E9D30(void*, C_0085CD20*, C_0085CD20*);
struct SC {
    C_0084A720* pi_;
    SC(C_0085CD20* p) : pi_(0) {
        pi_ = new C_0085CD50(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
    SC(const SC& r) : pi_(r.pi_) { if (pi_) pi_->add_ref(); }
    ~SC() { if (pi_) pi_->release(); }
};
struct SP {
    C_0085CD20* px;
    SC pn;
    SP(C_0085CD20* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" {
extern s32 D_008731D0;
char* func_00164070();
void func_001DC480(char*);
C_0084A2C0 func_00183250(char*);
void func_001859B0(char*, C_0084A2C0*);
void func_001871A0(char*, f32);
void func_001856E0(char*, int);
void func_00188DC0(char*, s32);
SP func_00162200(char*, SP, f32);
}
extern "C" void func_004DB700(char* s) {
    char* p = func_00164070();
    func_001DC480(p);
    {
        C_0084A2C0 v = func_00183250(p);
        func_001859B0(p, &v);
    }
    func_001871A0(p, -1.0f);
    func_001856E0(p, 0x15);
    func_00188DC0(p, D_008731D0);
    SP sp(new C_0085CD20);
    func_00162200(s + 0x68, sp, 0.0f);
}
