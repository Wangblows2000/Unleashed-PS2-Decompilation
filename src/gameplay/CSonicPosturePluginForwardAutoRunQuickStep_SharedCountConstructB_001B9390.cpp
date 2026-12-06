#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000D6BF0(void* p);
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class B0_00197190 { public: virtual void v0(); };
class CSonicPosturePluginForwardAutoRunQuickStep : public B0_00197190 {
public:
    char pad4[0x1C];
    CVector m20;
    char pad30[0x10];
    CVector m40;
    ~CSonicPosturePluginForwardAutoRunQuickStep() {}
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class boost_detail_sp_counted_base {
public:
    long use_count;
    long weak_count;
    boost_detail_sp_counted_base() : use_count(1), weak_count(1) {}
    virtual ~boost_detail_sp_counted_base() {}
    virtual void dispose() = 0;
    static void* operator new(u32 n) { return func_000D6BD0(n); }
};
class boost_detail_sp_counted_impl_p_CSonicPosturePluginForwardAutoRunQuickStep : public boost_detail_sp_counted_base {
public:
    CSonicPosturePluginForwardAutoRunQuickStep* px;
    boost_detail_sp_counted_impl_p_CSonicPosturePluginForwardAutoRunQuickStep(CSonicPosturePluginForwardAutoRunQuickStep* p) : px(p) {}
    virtual void dispose();
};
class std_exception { public: std_exception() {} virtual ~std_exception() {} virtual const char* what() const; };
class std_bad_alloc : public std_exception { public: std_bad_alloc() {} virtual const char* what() const; };
extern "C" void func_000D15C0(const std_exception& e);
struct SC { boost_detail_sp_counted_base* pi; };
extern "C" SC* CSonicPosturePluginForwardAutoRunQuickStep_SharedCountConstructB(SC* self, CSonicPosturePluginForwardAutoRunQuickStep* p) {
    self->pi = 0;
    self->pi = new boost_detail_sp_counted_impl_p_CSonicPosturePluginForwardAutoRunQuickStep(p);
    if (self->pi == 0) {
        delete p;
        func_000D15C0(std_bad_alloc());
    }
    return self;
}
/* CSonicPosturePluginForwardAutoRunQuickStep_SharedCountConstructB was func_001B9390 (address 0x001B9390); evidence: analysis/naming/names.csv */
