#include "common.h"
struct UnkObj { char pad[4]; char a[0xC]; char b[1]; };
extern "C" void func_000D2760(void*, int);
extern "C" void func_002FEF90(void*, int);
extern "C" void func_000D6BF0(void*);
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_00853DF0 : C_0084A720 {
    UnkObj* px_;
    C_00853DF0(UnkObj* p) : px_(p) {}
    virtual ~C_00853DF0();
};
struct C_0084A6A0 {
    virtual ~C_0084A6A0() {}
};
struct C_0084A6B0 : C_0084A6A0 {
};
extern "C" {
void func_000D15C0(const C_0084A6A0& e);
void func_000E9D30(void* pn, UnkObj* p, UnkObj* q);
}
static inline void i2(char* x) { if (x) func_002FEF90(x, 0); }
static inline void i1(char* x) { if (x) i2(x); }
static inline void mid(UnkObj* t) {
    func_000D2760((char*)t + 0x10, -1);
    i1((char*)t + 4);
}
static inline void dd(UnkObj* t) {
    if (t) {
        mid(t);
        func_000D6BF0(t);
    }
}
struct UnkSharedCount {
    C_0084A720* pi_;
    void init(UnkObj* p) {
        pi_ = 0;
        pi_ = new C_00853DF0(p);
        if (pi_ == 0) {
            dd(p);
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    UnkObj* px;
    UnkSharedCount pn;
};
extern "C" UnkSharedPtr* func_002FDB50(UnkSharedPtr* t, UnkObj* p) {
    t->px = p;
    t->pn.init(p);
    func_000E9D30(&t->pn, p, p);
    return t;
}
