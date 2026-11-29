#include "common.h"
extern "C" int func_0016DFC0(void*, int);
extern "C" int func_0016DF70(void*, int);
extern "C" int func_00184920(void*);
extern "C" int func_0016B8F0(int);
extern "C" int func_00176C10(int, int);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void* D_00871090;
class B { public: virtual void v0(); char p0[204]; int h; };
extern "C" int func_001DD4B0(B* s, int a1, int a2) {
    bool f = false;
    if (a2) {
        if (func_0016DFC0(s, 0x1000)) f = true;
        if (func_00184920(s)) {
            if (func_0016DFC0(s, 0x2000)) f = true;
        }
    } else {
        if (func_0016DF70(s, 0x1000)) f = true;
        if (func_00184920(s)) {
            if (func_0016DF70(s, 0x2000)) f = true;
        }
    }
    if (func_00176C10(func_0016B8F0(s->h), 4)) return 0;
    if (f) {
        char l[16];
        func_000DCC90(l, D_00871090);
        func_0016E760(s, l);
        func_000D2760(l, -1);
        return 1;
    }
    return 0;
}
