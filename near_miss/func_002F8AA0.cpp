// near miss: 0/19, hoisted global in $a1 not $a0; missing id move
#include "common.h"
extern "C" char* D_008732D0;
extern "C" void func_002F8E10(void*);
static inline void Rm(char* o, s32 id) { s32 i; for (i = 0; i < 4; i++) { s32 j = i << 2; if (*(s32*)((int)o + j + 0x137C) == id) { *(s32*)((int)o + j + 0x137C) = 0; *(s32*)(D_008732D0 + 0x138C) -= 1; break; } } }
extern "C" void func_002F8AA0(s32 id) {
    Rm(D_008732D0, id);
    func_002F8E10(D_008732D0);
}
