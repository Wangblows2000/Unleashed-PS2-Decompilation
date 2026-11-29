#include "common.h"
struct G { char pad[0x6F8]; void* f; };
extern "C" G* D_00872CE8;
extern "C" void* func_00170A40();
extern "C" int func_0018A450(void*);
extern "C" void func_002987E0(void*, int, int);
extern "C" void func_0042EF80(unsigned char* t) {
    void* v = func_00170A40();
    void* s = D_00872CE8->f;
    if (s) {
        if (t[0xC8]) {
            if (!func_0018A450(v)) func_002987E0(s, 2, 0);
            t[0xC8] = 0;
        }
    }
}
