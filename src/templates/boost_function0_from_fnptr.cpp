// Family template: boost::function<R()> constructed from a constant function pointer and returned by value
// (hidden return pointer in $a0), e.g. `boost::function<Base*()> GetFactory<T>() { return &Create<T>; }`.
// The inlined pieces restate boost 1.34's function0/basic_vtable0/function_ptr_tag dispatch (experiment X14):
//   function_base(): vtable = 0;  assign_to(f): static vtable_type stored_vtable(f) (guarded local static);
//   stored_vtable.assign_to(f, functor, function_ptr_tag()): clear (manager op 1 = destroy) + store func_ptr.
// The original static is a function-local static (MW symbols @GUARD@...@stored_vtable / @LOCAL@...); it is written
// here as two address-named globals with an explicit guard, which compiles to identical code (checked) and lets
// the relocations verify. Requires -inline level>=5 or -inline bottomup (the boost chain is 5 deep).
// @A0@ guard byte, @A1@ static vtable {manager, invoker}, @A2@ invoker, @A3@ functor_manager<F>::manage,
// @A4@ the stored function (e.g. Create<T>).
// SYMBOL: func_@SELF@
#include "common.h"
typedef void (*UnkFuncPtr)();
union UnkAnyPointer {
    void* obj_ptr;
    const void* const_obj_ptr;
    UnkFuncPtr func_ptr;
};
typedef void (*UnkManager)(const UnkAnyPointer& in, UnkAnyPointer& out, s32 op);
typedef void* (*UnkFactory)();
extern "C" {
void func_@A3@(const UnkAnyPointer& in, UnkAnyPointer& out, s32 op);
void* func_@A2@(UnkAnyPointer& functor);
void* func_@A4@();
}
struct UnkFunctionPtrTag {};
struct UnkVtable {
    UnkManager manager;
    void* invoker;
    void init(UnkFactory f) { init(f, UnkFunctionPtrTag()); }
    void init(UnkFactory, UnkFunctionPtrTag) {
        invoker = (void*)func_@A2@;
        manager = func_@A3@;
    }
    void clear(UnkAnyPointer& functor) {
        if (manager) manager(functor, functor, 1);
    }
    bool assign_to(UnkFactory f, UnkAnyPointer& functor) {
        return assign_to(f, functor, UnkFunctionPtrTag());
    }
    bool assign_to(UnkFactory f, UnkAnyPointer& functor, UnkFunctionPtrTag) {
        clear(functor);
        if (f) {
            functor.func_ptr = (UnkFuncPtr)f;
            return true;
        }
        return false;
    }
};
extern "C" {
extern s8 D_@A0@;
extern UnkVtable D_@A1@;
}
struct UnkFunction0 {
    UnkVtable* vtable;
    UnkAnyPointer functor;
    UnkFunction0(UnkFactory f) : vtable(0) { assign_to(f); }
    void assign_to(UnkFactory f) {
        if (!D_@A0@) {
            D_@A1@.init(f);
            D_@A0@ = 1;
        }
        if (D_@A1@.assign_to(f, functor)) vtable = &D_@A1@;
        else vtable = 0;
    }
};
extern "C" UnkFunction0 func_@SELF@() {
    return UnkFunction0(func_@A4@);
}
