#include "common.h"
extern "C" char* D_00872CE8;
extern "C" void func_000FE1A0(void*, void*);
extern "C" void* func_000FDA10(void*, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" int func_004DDBE0(void*, void*, void*);
extern "C" void func_004DDEE0(int, void*);
extern "C" void func_004DDEF0(int, int, void*, f32);
struct S {
    char b[0x1C]; int n; char pd[0x10];
    S(void* p) { func_000FE1A0(this, p); }
    ~S() { func_000FD0C0(this, -1); }
    void* at(int i) { return func_000FDA10(this, i); }
};
struct O { char pad0[0x124]; char s124[0x2C]; char pad1[0x1E8 - 0x150]; int h; };
struct M { int a; f32 f; char pad[0x8]; };
extern "C" int func_0038C6D0(O* t, M* v) {
    if (!t->h) {
        if (D_00872CE8) {
            S a(D_00872CE8 + 0xF8);
            S b(a.at(0));
            if (b.n > 0) {
                S c(b.at(0));
                if (c.n > 1) {
                    S d(c.at(1));
                    S e(func_000FDA10(t->s124, 3));
                    t->h = func_004DDBE0(t, &d, &e);
                }
            }
        }
        if (!t->h) return 0;
    }
    func_004DDEE0(t->h, (char*)t + 0x150);
    func_004DDEF0(t->h, v->a, (char*)v + 8, v->f);
    return 1;
}
