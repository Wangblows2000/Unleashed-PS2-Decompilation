// Family template: factory that allocates @N0@ bytes from the allocator returned by func_@A0@ through its
// virtual slot 3 (size, file string D_@A1@, line @N1@), and if non-null runs the out-of-line base
// constructor func_@A2@ and stores the derived vptr (vtable D_@A3@) at +4, returning the object.
// Interpretation: `new (alloc, __FILE__, __LINE__) Derived` with the derived constructor inlined.
// Written with explicit calls because the classes are unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_ALLOC
#define DEF_W12_ALLOC
struct W12Alloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* Alloc(u32 size, const char* file, s32 line);
};
#endif
extern "C" W12Alloc* func_@A0@(void);
extern "C" char D_@A1@[];
extern "C" void func_@A2@(void* self);
extern "C" u8 D_@A3@[];
extern "C" void* func_@SELF@(void) {
    void* p = func_@A0@()->Alloc(@N0@, D_@A1@, @N1@);
    if (p) {
        func_@A2@(p);
        *(void**)((u8*)p + 4) = D_@A3@;
    }
    return p;
}
