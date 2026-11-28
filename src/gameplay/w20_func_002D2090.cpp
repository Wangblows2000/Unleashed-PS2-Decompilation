// Returns object + 0x1C when func_00681890 of the pointed-to word and the first word of D_007CEE60 returns zero, otherwise null.
// Names unknown.
#include "common.h"
extern "C" int func_00681890(int a, int b);
extern "C" int D_007CEE60[4];
extern "C" u8* func_002D2090(u8* o, int* p) {
    int z = func_00681890(*p, D_007CEE60[0]) == 0;
    return z ? o + 0x1C : 0;
}
