#include "common.h"
extern "C" int func_000EBA80(void*);
extern "C" int func_000E77C0(void*);
extern "C" int func_000FD610(void*);
extern char D_0087F7B0[];
extern int D_00872CF0;
extern "C" u8 func_000F08E0(char* s) {
    void* p;
    if (func_000EBA80(D_0087F7B0)) { int j = D_00872CF0 << 2; p = *(void**)(j + (int)s + 0x20C); }
    else {
        int i = func_000E77C0(D_0087F7B0) + 1;
        i = i << 2;
        p = *(void**)(i + (int)s + 0x20C);
    }
    if (p) return func_000FD610(p);
    return 0;
}
