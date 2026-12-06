#include "common.h"
extern "C" int D_00872F58;
extern "C" float D_0087015C;
extern "C" char* func_00552A30(int a, int b, int c);
extern "C" char* hkpBoxShape_Construct(char* p, float f, void* v);
struct V4 { float a, b, c, d; };
static inline char* mk() {
    char* p = func_00552A30(D_00872F58, 0x30, 0x26);
    *(short*)(p + 4) = 0x30;
    char* r = p;
    if (r) {
        V4 v;
        v.a = 1.0f; v.b = D_0087015C; v.c = 1.0f; v.d = 0.0f;
        r = hkpBoxShape_Construct(r, 0.0f, &v);
    }
    return r;
}
extern "C" void func_00449A70(char* s) {
    *(char**)(s + 0x20) = mk();
    *(char**)(s + 0x24) = mk();
    *(char**)(s + 0x28) = mk();
    *(char**)(s + 0x2C) = mk();
}
