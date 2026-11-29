#include "common.h"
struct UnkObj { virtual void v0(); };
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_00852F50 : C_0084A720 {
    UnkObj* px_;
    u8 d_;
    C_00852F50(UnkObj* p, u8 d) : px_(p), d_(d) {}
    virtual ~C_00852F50();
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
struct UnkSharedCount {
    C_0084A720* pi_;
    void init(UnkObj* p, u8 d) {
        pi_ = 0;
        pi_ = new C_00852F50(p, d);
        if (pi_ == 0) {
            func_000D15C0(C_0084A6B0());
        }
    }
};
struct UnkSharedPtr {
    UnkObj* px;
    UnkSharedCount pn;
};
extern "C" UnkSharedPtr* func_00310C60(UnkSharedPtr* t, UnkObj* p, u8 d) {
    t->px = p;
    t->pn.init(p, d);
    func_000E9D30(&t->pn, p, p);
    return t;
}
