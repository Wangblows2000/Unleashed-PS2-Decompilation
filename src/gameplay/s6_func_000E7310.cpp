#include "common.h"
extern "C" void func_005332D0(int, int, void*);
extern "C" void func_00533280(u32);
struct It { char b[32]; };
extern char D_007A7050[];
extern It D_007A6FF0[];
struct S { int p; int cur; };
extern "C" void func_000E7310(S* s) {
    func_005332D0(3, 3, D_007A7050);
    u32 i = 0;
    goto test;
body:
    if (i == s->cur) func_00533280(0xFFFF00FF);
    else func_00533280(0x46B4D2FF);
    func_005332D0(5, i + 5, &D_007A6FF0[i]);
    i++;
test:
    if (i < 3) goto body;
    func_00533280(-1);
}
