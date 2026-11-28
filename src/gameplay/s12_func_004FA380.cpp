#include "common.h"
extern "C" int func_0068C2C0(int a, void* b, void* c);
extern "C" int func_0068D7B0(int a, int b);
struct S12N { char pad[0x90]; int f90; int f94; int f98; char pad2[4]; int fa0; };
extern "C" int func_004FA380(S12N* s, int a) {
    int r = func_0068C2C0(a, &s->f90, &s->f94);
    s->fa0 = r;
    if (r == 1) {
        if (s->f94 < 0) {
            s->f98 = func_0068D7B0(s->f90, s->f94);
            s->f98 = (u16)s->f98;
        } else {
            s->f98 = 0;
        }
    }
    return s->fa0;
}
