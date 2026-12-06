/*
 * CFreeCamera_MakeSharedPtr_MakeFunction0 -- SLUS_218.46, 0x000F7580, 144 bytes. Hand reconstruction (representative of a 546-member family).
 * boost::function<R()> constructed from the constant function pointer CFreeCamera_MakeSharedPtr and returned through the
 * hidden return pointer ($a0). Inlined boost 1.34-style pieces: function_base() sets vtable = 0; assign_to(f)
 * lazily initialises a guarded static stored_vtable {manager = func_000F74F0 (functor_manager::manage),
 * invoker = func_000F74E0}; stored_vtable.assign_to(f, functor, function_ptr_tag()) calls clear() (manager op 1)
 * and stores the pointer. The empty function_ptr_tag temporaries account for the 0x30-byte frame (experiment X14).
 * Original static is a function-local static (MW @GUARD@/@LOCAL@ symbols); written as address-named globals here.
 * Compiler: mwcps2-3.0.1b198/b205/b210 only, -O4,s with -inline level>=5 or -inline bottomup.
 */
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
void func_000F74F0(const UnkAnyPointer& in, UnkAnyPointer& out, s32 op);
void* func_000F74E0(UnkAnyPointer& functor);
void* CFreeCamera_MakeSharedPtr();
}
struct UnkFunctionPtrTag {};
struct UnkVtable {
    UnkManager manager;
    void* invoker;
    void init(UnkFactory f) { init(f, UnkFunctionPtrTag()); }
    void init(UnkFactory, UnkFunctionPtrTag) {
        invoker = (void*)func_000F74E0;
        manager = func_000F74F0;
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
extern s8 D_00872D5C;
extern UnkVtable D_00872D60;
}
struct UnkFunction0 {
    UnkVtable* vtable;
    UnkAnyPointer functor;
    UnkFunction0(UnkFactory f) : vtable(0) { assign_to(f); }
    void assign_to(UnkFactory f) {
        if (!D_00872D5C) {
            D_00872D60.init(f);
            D_00872D5C = 1;
        }
        if (D_00872D60.assign_to(f, functor)) vtable = &D_00872D60;
        else vtable = 0;
    }
};
extern "C" UnkFunction0 CFreeCamera_MakeSharedPtr_MakeFunction0() {
    return UnkFunction0(CFreeCamera_MakeSharedPtr);
}
/* CFreeCamera_MakeSharedPtr_MakeFunction0 was func_000F7580 (address 0x000F7580); evidence: analysis/naming/names.csv */
