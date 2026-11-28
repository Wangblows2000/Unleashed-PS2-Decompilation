#include "common.h"
extern "C" int func_000E0510(void* self, void* out);
extern "C" void func_000D7590(void* a, void* b, void* c);
extern "C" f32 func_005189C0(int a);
extern "C" f32 func_00518920(int a);
extern "C" void func_000D7EB0(void* o, int a, f32 x, f32 y);
extern "C" void func_000D8000(void* o, int a, f32 x, f32 y);
extern "C" void func_000D7A30(void* o);
extern "C" int func_000E05F0(void* self, void* o) {
    struct { char pad0[8]; char buf[0x10]; int p2; int p1; } L;
    if (func_000E0510(self, L.buf)) {
        func_000D7590(L.buf, &L.p1, &L.p2);
        int s0 = L.p1;
        f32 a = func_005189C0(s0);
        f32 b = func_00518920(s0);
        func_000D7EB0(o, 0, a, b);
        s0 = L.p2;
        a = func_005189C0(s0);
        b = func_00518920(s0);
        func_000D8000(o, 1, a, b);
        return 1;
    } else {
        func_000D7A30(o);
        return 1;
    }
}
