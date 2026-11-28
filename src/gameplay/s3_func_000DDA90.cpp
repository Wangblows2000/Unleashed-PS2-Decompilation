#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" void func_001006F0(void*);
extern "C" char D_0084A3A0[];
extern "C" char* func_000DDA90() {
    char* o;
    void* r = func_000D6BD0(0x28);
    o = (char*)r;
    if (r) {
        func_001006F0(o);
        *(void**)(o + 0x24) = D_0084A3A0;
    }
    return o;
}
