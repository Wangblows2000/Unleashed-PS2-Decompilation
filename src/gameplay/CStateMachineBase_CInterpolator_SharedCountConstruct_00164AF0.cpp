#include "common.h"
extern "C" {
void* func_000D6BD0(u32 n);
void func_000D6BF0(void* p);
}
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
inline void operator delete(void* p) { func_000D6BF0(p); }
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
};
struct Y;
class boost_detail_sp_counted_impl_p_CStateMachineBase_CInterpolator : public boost_detail_sp_counted_base {
public:
    Y* px;
    boost_detail_sp_counted_impl_p_CStateMachineBase_CInterpolator(Y* p) : px(p) {}
    virtual void dispose();
};
struct SC { boost_detail_sp_counted_base* pi; ~SC() { if (pi) pi->release(); } };
struct SP { void* px; SC pn; };
struct Y { char pad[0x10]; SP a; SP b; };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: std_bad_alloc() {} virtual ~std_bad_alloc() {} };
extern "C" {
void func_000D15C0(const std_exception& e);
SC* CStateMachineBase_CInterpolator_SharedCountConstruct(SC* self, Y* p) {
    self->pi = 0;
    self->pi = new boost_detail_sp_counted_impl_p_CStateMachineBase_CInterpolator(p);
    if (self->pi == 0) {
        delete p;
        func_000D15C0(std_bad_alloc());
    }
    return self;
}
}
/* CStateMachineBase_CInterpolator_SharedCountConstruct was func_00164AF0 (address 0x00164AF0); evidence: analysis/naming/names.csv */
