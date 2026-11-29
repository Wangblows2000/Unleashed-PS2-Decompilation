#include "common.h"
extern "C" char* func_002F31C0();
struct S42C { char pad[8]; f32 f8; f32* fC; };
extern "C" void func_003ED0A0(S42C* t, s8 i) {
    if (i > 2) i = 2;
    else if (i < 0) i = 0;
    char* r = func_002F31C0();
    if (r) {
        f32* p = (f32*)(r + i * 16 + 0x5F8);
        t->fC = p;
        t->f8 = *p;
    } else {
        t->fC = 0;
        t->f8 = 1.0f;
    }
}
