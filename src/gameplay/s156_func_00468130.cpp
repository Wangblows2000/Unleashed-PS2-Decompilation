#include "common.h"
extern "C" char D_007FCB08[];
extern "C" char D_007FCB18[];
extern "C" char D_007FCB20[];
extern "C" char D_007FCB28[];
extern "C" char D_007FCB30[];
extern "C" char D_007FCB38[];
extern "C" char D_007FCB40[];
extern "C" char D_007FCB48[];
extern "C" char D_007FCB50[];
extern "C" u8 D_0087233C;
extern "C" void BasicString_AssignCStr(void* d, char* s);
extern "C" void func_00232C20(void* d, char* s);
extern "C" void func_000F98C0(void* a, void* b);
extern "C" void func_000D2760(void* a, int b);
struct Str { int a[3]; };
static inline void zr(Str* t) { int* p = t->a; for (unsigned i = 0; i < 3; i++) p[i] = 0; }
extern "C" int func_00468130(void* self, char* p) {
    Str s;
    zr(&s);
    if (D_0087233C) BasicString_AssignCStr(&s, D_007FCB08);
    else BasicString_AssignCStr(&s, D_007FCB18);
    switch (((u8*)p)[0x2E]) {
    case 0: func_00232C20(&s, D_007FCB20); break;
    case 3: func_00232C20(&s, D_007FCB28); break;
    case 1: func_00232C20(&s, D_007FCB30); break;
    case 5: func_00232C20(&s, D_007FCB38); break;
    case 6: func_00232C20(&s, D_007FCB40); break;
    case 4: func_00232C20(&s, D_007FCB48); break;
    case 2: func_00232C20(&s, D_007FCB50); break;
    case 7: func_00232C20(&s, D_007FCB20); break;
    default: func_00232C20(&s, D_007FCB20); break;
    }
    func_000F98C0(self, &s);
    func_000D2760(&s, -1);
    return 0;
}
