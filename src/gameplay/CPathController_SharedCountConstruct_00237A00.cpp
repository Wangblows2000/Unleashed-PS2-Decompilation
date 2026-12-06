#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void* func_000D6BD0(u32);
class boost_detail_sp_counted_base {
public:
    s64 use;
    s64 weak;
    boost_detail_sp_counted_base() : use(1), weak(1) {}
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct SC {
    boost_detail_sp_counted_base* pi;
    ~SC() { if (pi != 0) pi->release(); }
};
struct X { void* px; SC c; };
struct B {
    s32 f0;
    SC c4;
};
struct Y : B {
    X x8;
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class boost_detail_sp_counted_impl_p_CPathController : public boost_detail_sp_counted_base {
public:
    Y* px;
    boost_detail_sp_counted_impl_p_CPathController(Y* p) : px(p) {}
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
extern "C" void func_000D15C0(const std_bad_alloc&);
extern "C" SC* CPathController_SharedCountConstruct(SC* t, Y* p) {
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_CPathController(p);
    if (t->pi == 0) {
        delete p;
        func_000D15C0(std_bad_alloc());
    }
    return t;
}
/* CPathController_SharedCountConstruct was func_00237A00 (address 0x00237A00); evidence: analysis/naming/names.csv */
