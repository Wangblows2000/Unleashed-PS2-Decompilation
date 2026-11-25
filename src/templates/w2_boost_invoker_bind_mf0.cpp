// Family template: boost::detail::function::void_function_obj_invoker0<F, void>::invoke(function_buffer& buf)
// { F* f = reinterpret_cast<F*>(&buf.data); (*f)(); } for F = bind_t<void, mf0<void,T>, list1<value<T*> > >
// stored in place (see w2_boost_functor_manager_bind_mf0): the call inlines to (p->*f_)() through MW's
// __ptmf_scall ($t9 = &ptmf, $a0 = bound pointer at +0xC). boost's bind_t::operator()() builds an empty list0 and
// passes a type<void> tag by value (l_(type<void>(), f_, a, 0)); these give the 0x20 frame and prevent MW's tail
// call. Classes are placeholders.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkBoundClass;
struct UnkMf0 {
    void (UnkBoundClass::*f_)();
    void operator()(UnkBoundClass* p) const { (p->*f_)(); }
};
template <class T> struct UnkType {};
struct UnkList0 {
    UnkBoundClass* operator[](UnkBoundClass* v) const { return v; }
};
struct UnkList1 {
    UnkBoundClass* a1_;
    template <class F, class A> void operator()(UnkType<void>, F& f, A& a, int) { f(a[a1_]); }
};
struct UnkBindMf0 {
    UnkMf0 f_;
    UnkList1 l_;
    void operator()() {
        UnkList0 a;
        l_(UnkType<void>(), f_, a, 0);
    }
};
union UnkFunctionBuffer {
    void* obj_ptr;
    u8 data[16];
};
extern "C" void func_@SELF@(UnkFunctionBuffer& buf) {
    UnkBindMf0* f = reinterpret_cast<UnkBindMf0*>(&buf.data);
    (*f)();
}
