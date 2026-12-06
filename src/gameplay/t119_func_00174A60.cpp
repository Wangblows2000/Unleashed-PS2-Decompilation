#include "common.h"
extern "C" void* func_000D6BD0(u32);
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct C_0084A6A0 {
    virtual ~C_0084A6A0() {}
};
struct C_0084A6B0 : C_0084A6A0 {
};
extern "C" void func_000D15C0(const C_0084A6A0& e);
class CC_00163E30 {
public:
    CC_00163E30();
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual ~CC_00163E30();
};
class C_0084BB70 : public CC_00163E30 {
public:
    C_0084BB70() {}
    virtual ~C_0084BB70();
};
class C_0084BB00 : public C_0084BB70 {
public:
    char pad[0x60 - 4];
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    C_0084BB00() {}
    virtual ~C_0084BB00();
};
struct C_0084BB30 : C_0084A720 {
    C_0084BB00* px_;
    C_0084BB30(C_0084BB00* p) : px_(p) {}
    virtual ~C_0084BB30();
};
extern "C" void func_000E9D30(void* pn, C_0084BB00* p, C_0084BB00* q);
struct SC {
    C_0084A720* pi_;
    SC(C_0084BB00* p) : pi_(0) {
        pi_ = new C_0084BB30(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    C_0084BB00* px;
    SC pn;
    SP(C_0084BB00* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    SP(const SP& r) : px(r.px), pn(r.pn) {}
};
extern "C" {
extern f32 D_00870B04;
void* func_00164070(void* p);
f32 func_00184230(void* p);
void* func_00170A40(void* p);
f32 func_00184210(void* p);
void func_00174CC0(void* p, f32 f, s32 n);
SP func_00163F80(void* self, SP p, f32 f);
}
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" u8 D_0084BB70[];
extern "C" u8 D_0084BB00[];
extern "C" void func_00174A60(void* self) {
    void* q;
    void* p = func_00164070(self);
    q = func_00170A40(p);
    func_00174CC0(p, func_00184210(q), 1);
    if (func_00184230(q) < D_00870B04) {
        u8* r;
        if ((r = (u8*)func_000D6BD0(0x60)) != 0) {
            CStateMachineBase_CStateBase_Construct(r);
            *(void**)r = D_0084BB70;
            *(void**)r = D_0084BB00;
        }
        SP sp((C_0084BB00*)r);
        func_00163F80(self, sp, 0.0f);
    }
}
