#include "common.h"
struct UnkObj { char pad[4]; char a[0xC]; char b[1]; };
extern "C" void func_000D2760(void*, int);
extern "C" void func_002FEF90(void*, int);
extern "C" void func_000D6BF0(void*);
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct boost_detail_sp_counted_impl_p_CFontConverseGroup : boost_detail_sp_counted_base {
    UnkObj* px_;
    boost_detail_sp_counted_impl_p_CFontConverseGroup(UnkObj* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CFontConverseGroup();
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
    boost_detail_sp_counted_base* pi_;
    void init(UnkObj* p) {
        pi_ = 0;
        pi_ = new boost_detail_sp_counted_impl_p_CFontConverseGroup(p);
        if (pi_ == 0) {
            dd(p);
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    UnkObj* px;
    UnkSharedCount pn;
};
extern "C" UnkSharedPtr* SharedPtr_CFontConverseGroup_Construct(UnkSharedPtr* t, UnkObj* p) {
    t->px = p;
    t->pn.init(p);
    func_000E9D30(&t->pn, p, p);
    return t;
}
/* SharedPtr_CFontConverseGroup_Construct was func_002FDB50 (address 0x002FDB50); evidence: analysis/naming/names.csv */
