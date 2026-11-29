#include "common.h"
struct Q_0015F500 { u8 b; f32 v; Q_0015F500(u8 b_, f32 v_) : b(b_), v(v_) {} };
struct Arg_0015F500 {
    int x;
    u8 b;
    f32 v;
    Arg_0015F500(int x_, Q_0015F500 q) : x(x_), b(q.b), v(q.v) {}
};
struct R_0015F500 { int a; int b; };
extern "C" R_0015F500 func_0015FE80(void*, const Arg_0015F500&);
struct S_0015F500 {
    char pad[0x1E8];
    char** arr;
    u32 count;
    char* get(int i) {
        if (arr != 0 && i != -1 && i >= 0 && (u32)i < count) return arr[i];
        return 0;
    }
};
extern "C" void func_0015F500(S_0015F500* s, int i, int x) {
    char* o = s->get(i);
    if (o) {
        func_0015FE80(o + 0x14, Arg_0015F500(x, Q_0015F500(0, 0.0f)));
    }
}
