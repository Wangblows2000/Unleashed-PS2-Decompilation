#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M { f32 m[16]; M() {} };
struct T { s32 f0; s32 f4; char p8[0x14]; s32 f1C; char p20[0x60]; char f80[0x10]; };
extern "C" void func_00260890(s32, M*, s32);
extern "C" C_0084A2C0 func_001F9D00(const M&);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" s32 func_002F7830(T*, const M*, s32);
extern "C" M func_001FA500(const M&, const M&);
extern "C" void func_002F7BF0(T*, const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_001DA790(const M&, const C_0084A2C0&);
extern "C" s32 func_002F7310(T* t, s32 a, M* b, s32 c) {
    if (!t->f1C) return 0;
    s32 r;
    M m;
    func_00260890(a, &m, t->f0);
    if (a == 0) {
        func_000DB420(t->f80, func_001F9D00(*b));
        r = func_002F7830(t, b, c);
    } else if (t->f4 < 0) {
        M w = func_001FA500(*b, m);
        func_000DB420(t->f80, func_001F9D00(w));
        r = func_002F7830(t, &w, c);
    } else {
        M n;
        func_00260890(a, &n, t->f4);
        func_002F7BF0(t, func_001F9D00(m), func_001F9D00(n));
        func_000DB420(t->f80, func_001DA790(*b, func_001F9D00(m)));
        r = func_002F7830(t, b, c);
    }
    return r;
}
