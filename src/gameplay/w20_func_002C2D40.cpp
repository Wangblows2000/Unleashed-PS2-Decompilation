// Reads the pointer at +0x18 of the 20-byte entry i; returns -960 when it is null, else the result of func_006AC7C0 on it.
// Names unknown.
#include "common.h"
extern "C" int func_006AC7C0(void* p);
extern "C" int func_002C2D40(u8* o, int i) {
    int r = -960;
    void* p = *(void**)(o + i * 20 + 0x18);
    if (p) r = func_006AC7C0(p);
    return r;
}
