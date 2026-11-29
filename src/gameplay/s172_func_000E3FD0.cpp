#include "common.h"
struct G { int (*fn)(const char*, unsigned); char pad[0x6C]; };
extern "C" G D_0087C370;
extern "C" char D_0087C3E0[];
extern "C" char* func_00681F90(char*, const char*, int);
extern "C" const char* func_000E3B60(G*, const char*);
extern "C" int func_000E3FD0(const char* s, unsigned flags) {
    if (D_0087C370.fn) {
        const char* r;
        if (flags & 0x20) {
            func_00681F90(D_0087C3E0, s, 0x100);
            r = D_0087C3E0;
        } else {
            r = func_000E3B60(&D_0087C370, s);
        }
        return D_0087C370.fn(r, flags);
    }
    return 0;
}
