#include "common.h"
extern "C" char* func_00164070(void*);
extern "C" f32 func_00164080(void*);
extern "C" void* func_0018A420(void*);
extern "C" f32* func_0016EF40(void*);
extern "C" void func_0027D160(void*, f32);
extern "C" int func_0027D280(void*);
extern "C" void func_0027D140(void*);
extern "C" void func_0018A3D0(void*, f32, f32);
extern "C" void func_001F94C0(void*);
extern "C" s32 D_0087398C;
extern "C" s32 D_008727A4;
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct C_0084A6A0 { virtual ~C_0084A6A0() {} };
struct C_0084A6B0 : C_0084A6A0 {};
extern "C" void func_000D15C0(const C_0084A6A0& e);
struct UnkObjBase {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual ~UnkObjBase();
};
struct CC_00163E30 : UnkObjBase {
    u8 unk[0x60 - 4];
    CC_00163E30();
};
struct C_0085CD70 : CC_00163E30 {
    C_0085CD70() {}
    virtual ~C_0085CD70();
};
struct C_0084A2C0 {
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct C_0085CCC0 : C_0085CD70 {
    C_0084A2C0 m;
    C_0085CCC0() {}
    virtual ~C_0085CCC0();
};
struct C_0085CCF0 : C_0084A720 {
    C_0085CCC0* px_;
    C_0085CCF0(C_0085CCC0* p) : px_(p) {}
    virtual ~C_0085CCF0();
    virtual void dispose();
};
extern "C" void func_000E9D30(void* pn, C_0085CCC0* p, C_0085CCC0* q);
struct SC {
    C_0084A720* pi_;
    SC() {}
    SC(C_0085CCC0* p) : pi_(0) {
        pi_ = new C_0085CCF0(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
    SC(const SC& o) : pi_(o.pi_) { if (pi_ != 0) ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
    SP(C_0085CCC0* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" void func_000D2760(void*, int);
struct X { char b[8]; ~X() { func_000D2760(this, -1); } };
struct TE { int v; int w; };
struct TR { TE e[5]; };
struct TB { char pad[0xE4]; TR r[1]; };
extern "C" void func_000DCC90(X*, s32);
extern "C" SP func_00163F10(void*, f32, X*);
extern "C" SP func_00163F80(void*, f32, SP);
extern "C" void func_001832D0(void*, C_0084A2C0*);
struct C_0084A630 {
    int a, b, c;
    C_0084A630() : a(0) {}
    virtual ~C_0084A630() {}
};
struct C_0085CD08 : C_0084A630 {
    int v, e;
    C_0085CD08(int x) : v(x), e(0) {}
    virtual ~C_0085CD08() {}
};
extern "C" void func_004DBEA0(char* self) {
    void* s1;
    char* s0 = func_00164070(func_00164070(self));
    TB* t = (TB*)func_00164070(self);
    C_0085CD08 L(t->r[D_0087398C].e[*(int*)(self + 0x60)].v);
    s1 = func_0018A420(s0);
    char* p = func_00164070(self);
    func_0027D160(s1, *func_0016EF40(s0) / *(f32*)(p + 0x198));
    if (func_0027D280(s1)) *(int*)(self + 0x5C) = 1;
    p = func_00164070(self);
    if (func_00164080(self) > *(f32*)(p + 0x19C)) {
        func_0027D140(s1);
        D_0087398C++;
        if (*(int*)(self + 0x5C) == 0) {
            func_0018A3D0(s0, 1.0f, -1.0f);
            {
                C_0084A2C0 v(0.0f, 0.0f, 0.0f);
                func_001832D0(s0, &v);
            }
            X tmp;
            func_000DCC90(&tmp, D_008727A4);
            SP r = func_00163F10(func_00164070(self), 0.0f, &tmp);
        } else {
            SP sp(new C_0085CCC0());
            func_00163F80(self, 0.0f, sp);
        }
    }
}
