#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000D6BF0(void* p);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class boost_detail_sp_counted_base {
public:
    s64 use;
    s64 weak;
    boost_detail_sp_counted_base() : use(1), weak(1) {}
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
    static void* operator new(u32 n) { return func_000D6BD0(n); }
};
class boost_detail_sp_counted_impl_p_SplinePath_Instance : public boost_detail_sp_counted_base {
public:
    void* px;
    boost_detail_sp_counted_impl_p_SplinePath_Instance(void* p) : px(p) {}
    virtual void dispose();
    virtual void destroy();
};
struct SCount {
    boost_detail_sp_counted_base* pi;
    ~SCount() { if (pi) pi->release(); }
};
struct SPtr { void* px; SCount pn; };
struct M10 { char pad[0x10]; CVector v; };
struct T {
    u32 f0;
    SPtr sp;
    char padC[4];
    M10 m10;
    char pad30[0x70 - 0x30];
    CVector m70;
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
extern "C" void func_000D15C0(const std_exception* e);
extern "C" SCount* SplinePathInstance_SharedCountConstruct(SCount* self, T* p) {
    self->pi = 0;
    self->pi = new boost_detail_sp_counted_impl_p_SplinePath_Instance(p);
    if (self->pi == 0) {
        delete p;
        std_bad_alloc e;
        func_000D15C0(&e);
    }
    return self;
}
/* SplinePathInstance_SharedCountConstruct was func_002B7CC0 (address 0x002B7CC0); evidence: analysis/naming/names.csv */
