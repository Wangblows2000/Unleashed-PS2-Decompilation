// out u64 copied to union, call with member ptr
// Names unknown.
#include "common.h"
struct V { f32 a; f32 b; };
extern "C" void func_00280DC0(u64* out, int x);
extern "C" void func_0028F530(V* a, f32* b);
struct O { u8 p0[0x34]; int w34; };
extern "C" f32 func_00282EF0(O* o) {
    union { u64 q; V v; } u;
    u64 r;
    func_00280DC0(&r, o->w34);
    u.q = r;
    func_0028F530(&u.v, &u.v.b);
    return u.v.a;
}
