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
class C_008534F0 : public CC_00163E30 {
public:
    C_008534F0() {}
    virtual ~C_008534F0();
};
class C_00853450 : public C_008534F0 {
public:
    char pad[0x5C - 4];
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    C_00853450() {}
    virtual ~C_00853450();
};
struct C_00853480 : C_0084A720 {
    C_00853450* px_;
    C_00853480(C_00853450* p) : px_(p) {}
    virtual ~C_00853480();
};
extern "C" void func_000E9D30(void* pn, C_00853450* p, C_00853450* q);
struct SC {
    C_0084A720* pi_;
    SC(C_00853450* p) : pi_(0) {
        pi_ = new C_00853480(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    C_00853450* px;
    SC pn;
    SP(C_00853450* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    SP(const SP& r) : px(r.px), pn(r.pn) {}
};
extern "C" {
void* func_00164070(void* p);
f32 func_00184230(void* p);
f32 func_00164080(void* p);
SP func_00163F80(void* self, SP p, f32 f);
}
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" u8 D_008534F0[];
extern "C" u8 D_00853450[];
extern "C" void func_002DE770(void* self) {
    if (func_00184230(func_00164070(func_00164070(self))) < 0.1f || func_00164080(self) > 2.0f) {
        u8* r;
        if ((r = (u8*)func_000D6BD0(0x5C)) != 0) {
            CStateMachineBase_CStateBase_Construct(r);
            *(void**)r = D_008534F0;
            *(void**)r = D_00853450;
        }
        SP sp((C_00853450*)r);
        func_00163F80(self, sp, 0.0f);
    }
}
