// Family template: boost::detail::function::functor_manager<F>::manage for a small functor stored in place in the
// function_buffer, F = 16 bytes {pointer to member function (MW ptmf, 12 bytes), bound object pointer} -- e.g.
// boost::bind(&T::f, p) = bind_t<R, mf0<R,T>, list1<value<T*> > > (TENTATIVE: layout from the code).
// manage(in, out, op): switch: op 3 (get_functor_type_tag) -> &typeid(F) (@A0@); default -> manager(..., small tag):
// 0 clone: placement-new copy of F into out (member-wise because mf0/list1 have constructors: the ptmf is copied
// as a 12-byte block through FPU registers, the bound pointer separately) (MW null check on the placement address); 1 destroy: trivial;
// else check type: strcmp (@A1@) of the type_info names -> &in or 0. Same dispatch as
// w2_boost_functor_manager_fnptr.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W2_FUNCTOR_MANAGER_BIND_MF0
#define DEF_W2_FUNCTOR_MANAGER_BIND_MF0
struct UnkTypeInfo {
    const char* name;
};
struct UnkBoundClass;
struct UnkMf0 {
    void (UnkBoundClass::*f_)();
    explicit UnkMf0(void (UnkBoundClass::*f)()) : f_(f) {}
};
struct UnkValue {
    UnkBoundClass* t_;
    UnkValue(UnkBoundClass* t) : t_(t) {}
};
struct UnkList1 {
    UnkValue a1_;
    explicit UnkList1(UnkBoundClass* a1) : a1_(a1) {}
};
struct UnkBindMf0 {
    UnkMf0 f_;
    UnkList1 l_;
    UnkBindMf0(UnkMf0 f, const UnkList1& l) : f_(f), l_(l) {}
};
union UnkFunctionBuffer {
    void* obj_ptr;
    const void* const_obj_ptr;
    u8 data[16];
};
struct UnkSmallTag {};
inline void* operator new(unsigned int, void* p) { return p; }
#endif
extern "C" {
extern const char* D_@A0@[];
int func_@A1@(const char* a, const char* b);
}
static inline void UnkManager_@SELF@(const UnkFunctionBuffer& in, UnkFunctionBuffer& out, s32 op, UnkSmallTag) {
    if (op == 0) {
        const UnkBindMf0* in_functor = reinterpret_cast<const UnkBindMf0*>(&in.data);
        new ((void*)&out.data) UnkBindMf0(*in_functor);
    } else if (op == 1) {
        reinterpret_cast<UnkBindMf0*>(&out.data)->~UnkBindMf0();
    } else {
        const UnkTypeInfo& check_type = *static_cast<const UnkTypeInfo*>(out.const_obj_ptr);
        if (func_@A1@(check_type.name, D_@A0@[0]) == 0) {
            out.obj_ptr = (void*)&in.data;
        } else {
            out.obj_ptr = 0;
        }
    }
}
extern "C" void func_@SELF@(const UnkFunctionBuffer& in, UnkFunctionBuffer& out, s32 op) {
    switch (op) {
    case 3:
        out.const_obj_ptr = D_@A0@;
        break;
    default:
        UnkManager_@SELF@(in, out, op, UnkSmallTag());
        break;
    }
}
