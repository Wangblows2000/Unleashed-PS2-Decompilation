// Family template: boost::detail::function::functor_manager<F>::manage for a plain function pointer F
// (boost 1.35-style signature manage(const function_buffer& in, function_buffer& out, op)), one instance per
// module (callers: the boost_function0_from_fnptr family, experiment X14). op 3 (get_functor_type_tag) stores
// &typeid(F); otherwise manage_ptr (tag dispatch on function_ptr_tag, an empty object passed by value):
// 0 clone (copy func_ptr), 1 destroy (null), else check_functor_type: strcmp of the type_info names.
// @A0@ typeid(F) (type_info object whose first word is the name; declared unsized), @A1@ strcmp.
// The op dispatch is a switch with one case plus default (boost 1.34 style), which gives the original's
// beq/b layout; an if/else does not.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W2_FUNCTOR_MANAGER_FNPTR
#define DEF_W2_FUNCTOR_MANAGER_FNPTR
typedef void (*UnkFuncPtr)();
union UnkFunctionBuffer {
    void* obj_ptr;
    const void* const_obj_ptr;
    UnkFuncPtr func_ptr;
};
struct UnkTypeInfo {
    const char* name;
};
struct UnkFunctionPtrTag {};
#endif
extern "C" {
extern const char* D_@A0@[];
int func_@A1@(const char* a, const char* b);
}
static inline void UnkManagePtr_@SELF@(const UnkFunctionBuffer& in, UnkFunctionBuffer& out, s32 op) {
    if (op == 0) {
        out.func_ptr = in.func_ptr;
    } else if (op == 1) {
        out.func_ptr = 0;
    } else {
        const UnkTypeInfo& check_type = *static_cast<const UnkTypeInfo*>(out.const_obj_ptr);
        if (func_@A1@(check_type.name, D_@A0@[0]) == 0) {
            out.obj_ptr = (void*)&in.func_ptr;
        } else {
            out.obj_ptr = 0;
        }
    }
}
static inline void UnkManager_@SELF@(const UnkFunctionBuffer& in, UnkFunctionBuffer& out, s32 op, UnkFunctionPtrTag) {
    UnkManagePtr_@SELF@(in, out, op);
}
extern "C" void func_@SELF@(const UnkFunctionBuffer& in, UnkFunctionBuffer& out, s32 op) {
    switch (op) {
    case 3:
        out.const_obj_ptr = D_@A0@;
        break;
    default:
        UnkManager_@SELF@(in, out, op, UnkFunctionPtrTag());
        break;
    }
}
