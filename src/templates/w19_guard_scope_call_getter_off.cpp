// Family template: Guard g(get(b)) [p+N0 acquire(1)/release]; use(a, get(b) + N1); return 0. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* b);
extern "C" void func_@A1@(u8* p, s32 k);
extern "C" void func_@A2@(u8* p);
extern "C" void func_@A3@(void* a, u8* p);
struct W19Guard_@SELF@ {
    u8* p;
    W19Guard_@SELF@(u8* x) : p(x) { if (p) func_@A1@(p + @N0@, 1); }
    ~W19Guard_@SELF@() { if (p) func_@A2@(p + @N0@); }
};
extern "C" s32 func_@SELF@(void* a, void* b) {
    W19Guard_@SELF@ g(func_@A0@(b));
    func_@A3@(a, func_@A0@(b) + @N1@);
    return 0;
}
