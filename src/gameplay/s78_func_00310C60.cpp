#include "common.h"
struct UnkObj { virtual void v0(); };
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct C_00852F50 : boost_detail_sp_counted_base {
    UnkObj* px_;
    u8 d_;
    C_00852F50(UnkObj* p, u8 d) : px_(p), d_(d) {}
    virtual ~C_00852F50();
};
struct std_exception {
    virtual ~std_exception() {}
};
struct std_bad_alloc : std_exception {
};
extern "C" {
void func_000D15C0(const std_exception& e);
void func_000E9D30(void* pn, UnkObj* p, UnkObj* q);
}
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    void init(UnkObj* p, u8 d) {
        pi_ = 0;
        pi_ = new C_00852F50(p, d);
        if (pi_ == 0) {
            func_000D15C0(std_bad_alloc());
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
