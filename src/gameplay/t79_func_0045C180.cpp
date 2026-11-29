#include "common.h"
extern "C" char D_007FBE90[];
extern "C" char D_007FBEA0[];
extern "C" char D_007FBEA8[];
extern "C" char D_007FBEB0[];
extern "C" char D_007FBEC0[];
extern "C" char D_007FBED0[];
extern "C" char D_007FBEE0[];
struct P { char pad[0xF0]; void* w; };
struct S { char pad[0x108]; P* p; };
extern "C" void func_00218A70(void* w, char* a, char* b, s32 n);
extern "C" void func_0045C180(S* s) {
    char* a[5] = { D_007FBEA0, D_007FBEA8, D_007FBEB0, D_007FBEC0, 0 };
    char* b[3] = { D_007FBED0, D_007FBEE0, 0 };
    s32 i;
    for (i = 0; a[i]; i++) func_00218A70(s->p->w, D_007FBE90, a[i], 0);
    for (i = 0; b[i]; i++) func_00218A70(s->p->w, D_007FBE90, b[i], 1);
    func_00218A70(s->p->w, D_007FBE90, D_007FBEE0, 2);
}
