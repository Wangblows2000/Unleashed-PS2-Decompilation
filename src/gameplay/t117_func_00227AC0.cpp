#include "common.h"
class C_00850590 {
public:
    C_00850590() {}
    virtual ~C_00850590();
};
class C_00850560 : public C_00850590 {
public:
    s32 m4, m8, mC, m10, m14, m18;
    char pad[0x60 - 0x1C];
    C_00850560() : m4(0), m8(1), mC(0), m10(0), m14(0), m18(0) {}
};
class C_0084A720 {
public:
    s64 use;
    s64 weak;
    C_0084A720() : use(1), weak(1) {}
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
};
class C_00850540 : public C_0084A720 {
public:
    C_00850560* px;
    C_00850540(C_00850560* p) : px(p) {}
};
class C_0084A6A0 {
public:
    virtual ~C_0084A6A0() {}
};
class C_0084A6B0 : public C_0084A6A0 {
public:
    C_0084A6B0() {}
    virtual ~C_0084A6B0() {}
};
extern "C" void func_000D15C0(C_0084A6B0*);
struct SC {
    C_0084A720* pi;
    SC() : pi(0) {}
    SC(C_00850560* p) : pi(0) {
        pi = new C_00850540(p);
        if (pi == 0) {
            delete p;
            C_0084A6B0 e;
            func_000D15C0(&e);
        }
    }
};
extern "C" void func_000E9D30(SC*, void*, void*);
struct SP {
    C_00850560* px;
    SC pn;
    SP() : px(0) {}
    SP(C_00850560* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
struct AP {
    C_00850560* p;
    AP(C_00850560* x) : p(x) {}
    ~AP() { delete p; }
    C_00850560* get() { return p; }
    C_00850560* release() { C_00850560* t = p; p = 0; return t; }
};
struct Info { char pad[8]; s32 type; };
struct IP { Info* px; };
extern "C" s32 func_00228040(C_00850560*, IP*, void*, void*, void*);
extern "C" s32 func_00227E20(C_00850560*, IP*, void*, void*, void*);
extern "C" SP func_00227AC0(void* self, IP* info, void* a, void* b, void* c) {
    s32 type = info->px->type;
    if (type == 0) return SP();
    AP ap(new C_00850560);
    if (!ap.get()) return SP();
    if (type == 2) {
        if (!(u8)func_00228040(ap.get(), info, a, b, c)) return SP();
    } else {
        if (!(u8)func_00227E20(ap.get(), info, a, b, c)) return SP();
    }
    return SP(ap.release());
}
