// Family template: `p->~T(); func_@A0@(p, @N0@);` -- explicit call of the virtual destructor (first virtual,
// complete-object flag -1) followed by returning the storage of size @N0@ to an allocator. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_VDTOR0
#define DEF_W4_VDTOR0
struct W4VDtor0 {
    virtual ~W4VDtor0();
};
#endif
extern "C" void func_@A0@(void* p, s32 size);
extern "C" void func_@SELF@(W4VDtor0* p) {
    p->~W4VDtor0();
    func_@A0@(p, @N0@);
}
