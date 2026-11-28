// Family template: returns (hidden pointer) a C_@A2@ v built by its default constructor (func_001F94C0)
// and filled by func_@A1@(q, &v, b + func_@A0@(q)) with q = p->ptr@N0@ (second float parameter b; the first is
// unused). Seed ENM_DAY 0x00923390. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A2@_FN
#define DEF_C_@A2@_FN
struct C_@A2@;
extern "C" void func_@A3@(C_@A2@* d, const C_@A2@* s);
extern "C" void func_@A4@(C_@A2@* d);
struct C_@A2@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A2@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    C_@A2@() { func_@A4@(this); }
    C_@A2@(const C_@A2@& o) { func_@A3@(this, &o); }
    virtual ~C_@A2@() {}
};
#endif
// C_@A2@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy); inline
// constructors call func_@A3@ (copy) / func_@A4@ (default) as free functions so the class name can vary.
extern "C" f32 func_@A0@(void* q);
extern "C" void func_@A1@(void* q, C_@A2@* v, f32 f);
extern "C" C_@A2@ func_@SELF@(u8* p, f32 a, f32 b) {
    C_@A2@ v;
    void* q = *(void**)(p + @N0@);
    func_@A1@(q, &v, b + func_@A0@(q));
    return v;
}
