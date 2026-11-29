#include "common.h"
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void* D_00871068;
extern "C" void* D_008710E4;
class B { public: virtual void v0(); char p0[1668]; int a; u32 b; };
extern "C" void func_001E3E60(B* s) {
    if (s->a) {
        switch (s->b) {
        case 0: { char l[16]; func_000DCC90(l, D_00871068); func_0016E760(s, l); func_000D2760(l, -1); break; }
        case 1: { char l[16]; func_000DCC90(l, D_00871068); func_0016E760(s, l); func_000D2760(l, -1); break; }
        case 2: { char l[16]; func_000DCC90(l, D_00871068); func_0016E760(s, l); func_000D2760(l, -1); break; }
        case 3: { char l[16]; func_000DCC90(l, D_00871068); func_0016E760(s, l); func_000D2760(l, -1); break; }
        case 4: case 6: case 7: break;
        case 5: { char l[16]; func_000DCC90(l, D_008710E4); func_0016E760(s, l); func_000D2760(l, -1); break; }
        }
        s->a = 0;
        s->b = -1;
    }
}
