#include "common.h"
extern "C" int func_0010D4B0(void*);
extern "C" int func_000E77C0(void*);
extern "C" int func_000EDE90(void*);
extern char D_0087F7B0[];
struct En { int f0; char p[0x2C]; };
struct S { char pad[0x1A8]; En e[3]; };
extern "C" int func_000EE4A0(S* s) {
    if (func_0010D4B0(D_0087F7B0)) {
        int v = func_000E77C0(D_0087F7B0) + 1;
        if (v < func_000EDE90((char*)s + 0x5B0)) {
            int i = 0;
            goto test;
        body:
            if (s->e[i].f0 == v) return 0;
            i++;
        test:
            if (i < 3) goto body;
            return 1;
        }
    }
    return 0;
}
